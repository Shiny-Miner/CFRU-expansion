#include "defines.h"
#include "../include/follower_mon.h"
#include "../include/follower_mon_sprites.h"
#include "../include/pokemon.h"
#include "../include/event_data.h"
#include "../include/event_object_movement.h"
#include "../include/field_effect.h"
#include "../include/field_player_avatar.h"
#include "../include/field_weather.h"
#include "../include/gpu_regs.h"
#include "../include/palette.h"
#include "../include/random.h"
#include "../include/script.h"
#include "../include/sound.h"
#include "../include/sprite.h"
#include "../include/task.h"
#include "../include/constants/abilities.h"
#include "../include/constants/field_effects.h"
#include "../include/constants/field_weather.h"
#include "../include/constants/event_object_movement_constants.h"
#include "../include/constants/moves.h"
#include "../include/constants/songs.h"
#include "../include/new/catching.h"
#include "../include/new/follow_me.h"
#include "../include/new/follower_mon_extras.h"
#include "../include/new/wild_encounter.h"

/*
follower_mon_extras.c
	Extra features for the overworld following Pokemon (ported from pokeemerald-expansion).

	IMPORTANT: CFRU's linker script places .bss in ROM, so `static` variables can NEVER be written.
	All runtime state in this file therefore lives in task data (gTasks[].data) or sprite data.
*/

#ifdef ENABLE_FOLLOWER_POKEMON

extern const u16 gFollowerMonSpriteIdTable[];
extern const struct CompressedSpriteSheet gBallSpriteSheets[];
extern const struct CompressedSpritePalette gBallSpritePalettes[];
extern struct Pokemon* GetFollowerPartyMon(void);
extern void FollowMe_WarpSetEnd(void);
extern void ChangeFollowerPalette(void);
extern void FollowMe_RemoveFollowerWithEffect(void);
extern void SetEventObjectShadowVisibility(struct EventObject *eventObject, bool8 invisible);

#define RGB_WHITE_FM 0x7FFF
#define FM_SHOW_PENDING 0x01 //gFollowerState.locked bits, see UpdatePendingFollowerShow
#define FM_FADE_SEEN 0x02
#define FM_GFX_NONE 0

//---------------------------------------------------------------------------------------------
// Eligibility
//---------------------------------------------------------------------------------------------

//Matches the "restrictions" of expansion's GetFirstLiveMon. Returning FALSE makes GetFollowerPartyMon skip the mon.
bool8 FollowerMon_IsMonEligible(unusedArg struct Pokemon* mon)
{
	#ifdef FLAG_FOLLOWER_DISABLED
	if (FlagGet(FLAG_FOLLOWER_DISABLED))
		return FALSE;
	#endif

	#ifdef VAR_FOLLOWER_ALLOWED_SPECIES
	{
		u16 allowed = VarGet(VAR_FOLLOWER_ALLOWED_SPECIES);
		if (allowed != 0 && GetMonData(mon, MON_DATA_SPECIES, NULL) != allowed)
			return FALSE;
	}
	#endif

	#ifdef VAR_FOLLOWER_ALLOWED_MET_LEVEL
	{
		u16 allowed = VarGet(VAR_FOLLOWER_ALLOWED_MET_LEVEL);
		if (allowed != 0 && GetMonData(mon, MON_DATA_MET_LEVEL, NULL) != (allowed == 255 ? 0 : allowed))
			return FALSE;
	}
	#endif

	#ifdef VAR_FOLLOWER_ALLOWED_MET_LOCATION
	{
		u16 allowed = VarGet(VAR_FOLLOWER_ALLOWED_MET_LOCATION);
		if (allowed != 0 && GetMonData(mon, MON_DATA_MET_LOCATION, NULL) != allowed)
			return FALSE;
	}
	#endif

	return TRUE;
}

void RefreshFollowerMon(void)
{
	UpdateAutomaticFollowerMon();
}

//---------------------------------------------------------------------------------------------
// Weather forms
//---------------------------------------------------------------------------------------------

enum
{
	FM_WEATHER_OTHER,
	FM_WEATHER_SUN,
	FM_WEATHER_RAIN,
	FM_WEATHER_SNOW,
};

struct FollowerWeatherForm
{
	u16 base;
	u16 forms[4]; //Indexed by FM_WEATHER_*. 0 = keep the base species
};

//A form is only used if gFollowerMonSpriteIdTable has a sprite for it (see FOLLOWER_EXTRAS.md).
static const struct FollowerWeatherForm sFollowerWeatherForms[] =
{
	#ifdef SPECIES_CHERRIM_SUN
	{SPECIES_CHERRIM, {0, SPECIES_CHERRIM_SUN, 0, 0}},
	#endif
	#if (defined SPECIES_CASTFORM_SUNNY && defined SPECIES_CASTFORM_RAINY && defined SPECIES_CASTFORM_SNOWY)
	{SPECIES_CASTFORM, {0, SPECIES_CASTFORM_SUNNY, SPECIES_CASTFORM_RAINY, SPECIES_CASTFORM_SNOWY}},
	#endif
	{SPECIES_NONE, {0, 0, 0, 0}},
};

static u8 GetOverworldWeatherClass(void)
{
	switch (GetCurrentWeather())
	{
		case WEATHER_SUNNY:
		case WEATHER_DROUGHT:
			return FM_WEATHER_SUN;
		case WEATHER_RAIN_LIGHT:
		case WEATHER_RAIN_MED:
		case WEATHER_RAIN_HEAVY:
			return FM_WEATHER_RAIN;
		case WEATHER_SNOW:
			return FM_WEATHER_SNOW;
		default:
			return FM_WEATHER_OTHER;
	}
}

static u16 GetWeatherFormSpecies(u16 species)
{
	#ifdef FOLLOWER_WEATHER_FORMS
	u8 weather = GetOverworldWeatherClass();

	for (u32 i = 0; sFollowerWeatherForms[i].base != SPECIES_NONE; ++i)
	{
		//Match on the base species, or on any of its forms (so a form can turn back)
		bool8 matches = sFollowerWeatherForms[i].base == species;
		for (u32 j = 0; j < 4 && !matches; ++j)
			matches = sFollowerWeatherForms[i].forms[j] == species && species != SPECIES_NONE;

		if (matches)
		{
			u16 form = sFollowerWeatherForms[i].forms[weather];
			if (form == SPECIES_NONE)
				return sFollowerWeatherForms[i].base;
			if (gFollowerMonSpriteIdTable[form] != FM_GFX_NONE)
				return form;
			return sFollowerWeatherForms[i].base; //No sprite for the form yet
		}
	}
	#endif
	return species;
}

//---------------------------------------------------------------------------------------------
// Effects task: owns the follower's "displayed species", transform effect and bobbing.
//---------------------------------------------------------------------------------------------

//Task data layout
#define tInit		data[0] //1 once initialised
#define tDisplayed	data[1] //Species currently displayed
#define tEffectType	data[2] //0 none, 1 weather, 2 copy wild
#define tEffectFrame	data[3]
#define tPending	data[4] //Species to switch to mid effect
#define tCopySpecies	data[5] //Wild species currently being copied (0 = none)
#define tBobTimer	data[6]
#define tBobOffset	data[7] //The y offset this task last wrote to the follower sprite
#define tMap		data[8] //mapGroup << 8 | mapNum when initialised
#define tBaseSpecies	data[9] //Raw party species the state was built for
#define tFmSlot		data[10] //Party slot + 1 of the mon that is out to use a field move (0 = none)
#define tFmState	data[11] //FM_STATE_*
#define tFmTimer	data[12]
#define tFmPending	data[13] //Party slot + 1 waiting for the field move banner to finish
#define tFmBanner	data[14] //1 once the black field move banner has been seen
#define tFmAction	data[15] //FM_ACTION_*

#define FM_EFFECT_NONE 0
#define FM_EFFECT_WEATHER 1
#define FM_EFFECT_WILD 2
#define FM_EFFECT_LENGTH 16

static void Task_FollowerMonEffects(u8 taskId);
static void UpdatePendingFollowerShow(void);
static struct EventObject* GetVisibleFollowerObject(void);

void FollowerMon_EnsureEffectsTask(void)
{
	if (FindTaskIdByFunc(Task_FollowerMonEffects) == 0xFF)
	{
		u8 taskId = CreateTask(Task_FollowerMonEffects, 0xFE);
		gTasks[taskId].tInit = FALSE;
	}
}

//---------------------------------------------------------------------------------------------
// Player <-> follower position swap for field moves
//---------------------------------------------------------------------------------------------
/*
	Timeline (FollowMe does not follow while a script runs, so both objects are driven here):
	  1. After the field move effect: the player walks onto the follower's tile, the follower walks onto the player's tile.
	  2. Both turn: the follower faces what is being cut/smashed/pushed, the player takes the follower's old facing.
	  3. Before the script gives control back (the ScrCmd_releaseall override waits for this) they walk back and turn back.
	If anything looks wrong (player moved, follower hidden, a battle starts...) the swap is dropped.
*/
#if (defined FOLLOWER_FIELD_MOVE_MON && defined FOLLOWER_FIELD_MOVE_SWAP)

#define swState		data[0]
#define swTimer		data[1]
#define swTargetDir	data[2] //Direction the player faced = what is being cut / smashed / pushed
#define swFollowerFace	data[3] //The follower's facing before the swap
#define swStepDir	data[4] //Direction from the player's tile to the follower's tile
#define swPX		data[5] //The player's original tile
#define swPY		data[6]
#define swFX		data[7] //The follower's original tile
#define swFY		data[8]
#define swBackRequested	data[9]

enum
{
	SW_FORWARD_WALK = 1,
	SW_FORWARD_TURN,
	SW_SWAPPED,
	SW_BACK_WALK,
	SW_BACK_TURN,
};

#define SW_MAX_FRAMES 240 //Safety net
#if (defined FOLLOWER_SWAP_DEBUG_REASON && defined FOLLOWER_SWAP_DEBUG_STAGE)
#define SWAP_STAGE(bit) (FOLLOWER_SWAP_DEBUG_STAGE |= (1 << (bit)))
#define SWAP_STAGE_RESET() (FOLLOWER_SWAP_DEBUG_STAGE = 0)
#define SWAP_REASON(val) (FOLLOWER_SWAP_DEBUG_REASON = (val))
#else
#define SWAP_STAGE(bit) ((void) 0)
#define SWAP_STAGE_RESET() ((void) 0)
#define SWAP_REASON(val) ((void) 0)
#endif
#define FOLLOWER_SPRITE_NORMAL_INDEX 0 //First entry of the sprite index enum in follow_me.c (FOLLOWER_SPRITE_INDEX_NORMAL)

static const u8 sSwapWalkAction[] = {MOVEMENT_ACTION_NONE, MOVEMENT_ACTION_WALK_NORMAL_DOWN, MOVEMENT_ACTION_WALK_NORMAL_UP, MOVEMENT_ACTION_WALK_NORMAL_LEFT, MOVEMENT_ACTION_WALK_NORMAL_RIGHT}; //Indexed by DIR_*
static const u8 sSwapFaceAction[] = {MOVEMENT_ACTION_NONE, MOVEMENT_ACTION_FACE_DOWN, MOVEMENT_ACTION_FACE_UP, MOVEMENT_ACTION_FACE_LEFT, MOVEMENT_ACTION_FACE_RIGHT};

static void Task_FollowerSwap(u8 taskId);

static u8 OppositeDirection(u8 dir)
{
	switch (dir) {
		case DIR_SOUTH: return DIR_NORTH;
		case DIR_NORTH: return DIR_SOUTH;
		case DIR_WEST: return DIR_EAST;
		case DIR_EAST: return DIR_WEST;
		default: return DIR_NONE;
	}
}

static u8 DirectionBetween(s16 fromX, s16 fromY, s16 toX, s16 toY)
{
	if (toX == fromX && toY == fromY + 1) return DIR_SOUTH;
	if (toX == fromX && toY == fromY - 1) return DIR_NORTH;
	if (toY == fromY && toX == fromX - 1) return DIR_WEST;
	if (toY == fromY && toX == fromX + 1) return DIR_EAST;
	return DIR_NONE; //Same tile or not adjacent
}

static bool8 IsMoveDone(struct EventObject* obj)
{
	return !obj->heldMovementActive || obj->heldMovementFinished;
}

static void StartMove(struct EventObject* obj, u8 action)
{
	EventObjectClearHeldMovementIfActive(obj);
	EventObjectSetHeldMovement(obj, action);
}

static void FinishMove(struct EventObject* obj)
{
	EventObjectClearHeldMovementIfFinished(obj);
}

//What FollowMe_SyncFacingWithPlayer would pick for an idle player: the follower copies the player's facing, unless the player faces
//towards it, then it faces the player. Used to leave both objects in their final facing without waiting for that sync.
static u8 GetSyncedFollowerDirection(struct EventObject* player, struct EventObject* follower, u8 playerDir)
{
	switch (playerDir) {
		case DIR_SOUTH:
			if (follower->currentCoords.x == player->currentCoords.x && follower->currentCoords.y > player->currentCoords.y)
				return DIR_NORTH;
			break;
		case DIR_NORTH:
			if (follower->currentCoords.x == player->currentCoords.x && follower->currentCoords.y < player->currentCoords.y)
				return DIR_SOUTH;
			break;
		case DIR_WEST:
			if (follower->currentCoords.y == player->currentCoords.y && follower->currentCoords.x < player->currentCoords.x)
				return DIR_EAST;
			break;
		case DIR_EAST:
			if (follower->currentCoords.y == player->currentCoords.y && follower->currentCoords.x > player->currentCoords.x)
				return DIR_WEST;
			break;
	}

	return playerDir;
}

static void EndSwap(u8 taskId, struct EventObject* player, struct EventObject* follower)
{
	if (player != NULL)
		EventObjectClearHeldMovementIfActive(player);
	if (follower != NULL)
		EventObjectClearHeldMovementIfActive(follower);
	DestroyTask(taskId);
}

static void Task_FollowerSwap(u8 taskId)
{
	struct Task* task = &gTasks[taskId];
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
	struct EventObject* follower;

	if (!IsFollowerPokemon() || gFollowerState.objId >= MAP_OBJECTS_COUNT || ++task->swTimer > SW_MAX_FRAMES)
	{
		EndSwap(taskId, player, NULL);
		return;
	}

	follower = &gEventObjects[gFollowerState.objId];
	if (!follower->active)
	{
		EndSwap(taskId, player, NULL);
		return;
	}

	switch (task->swState) {
		case SW_FORWARD_WALK:
			if (IsMoveDone(player) && IsMoveDone(follower))
			{
				FinishMove(player);
				FinishMove(follower);
				EventObjectTurn(follower, task->swTargetDir);
				EventObjectTurn(player, task->swFollowerFace);
				task->swState = SW_SWAPPED;
				SWAP_STAGE(5);
			}
			break;

		case SW_SWAPPED:
			if (follower->facingDirection != task->swTargetDir)
				EventObjectTurn(follower, task->swTargetDir);
			if (player->facingDirection != task->swFollowerFace)
				EventObjectTurn(player, task->swFollowerFace);

			if (task->swBackRequested)
			{
				if (player->currentCoords.x != task->swFX || player->currentCoords.y != task->swFY
				|| follower->currentCoords.x != task->swPX || follower->currentCoords.y != task->swPY)
				{
					EndSwap(taskId, player, follower); //Somebody moved: don't pull them around
					return;
				}

				StartMove(player, sSwapWalkAction[OppositeDirection(task->swStepDir)]);
				StartMove(follower, sSwapWalkAction[task->swStepDir]);
				task->swState = SW_BACK_WALK;
			}
			break;

		case SW_BACK_WALK:
			if (IsMoveDone(player) && IsMoveDone(follower))
			{
				FinishMove(player);
				FinishMove(follower);

				//Both are back on their own tiles: final facing, set directly (see SW_FORWARD_WALK)
				EventObjectTurn(player, task->swTargetDir);
				EventObjectTurn(follower, GetSyncedFollowerDirection(player, follower, task->swTargetDir));

				SWAP_STAGE(7);
				DestroyTask(taskId);
			}
			break;

		case SW_BACK_TURN:
			if (IsMoveDone(player) && IsMoveDone(follower))
			{
				FinishMove(player);
				FinishMove(follower);

				//Both are back on their own tiles. Set the final facing directly (the movement actions above can leave the follower
				//with the facing of its last step, i.e. looking the other way) so nothing depends on the movement actions here.
				EventObjectTurn(player, task->swTargetDir);
				EventObjectTurn(follower, GetSyncedFollowerDirection(player, follower, task->swTargetDir));

				SWAP_STAGE(7);
				DestroyTask(taskId);
			}
			break;
	}
}

//FOLLOWER_SWAP_DEBUG_REASON values: 0 swap started, 1 no visible follower, 2 a swap already runs, 3 player not on foot,
//4 follower not using its normal sprite, 5 player is still moving, 6 follower is still moving, 7 follower not next to the player
//FOLLOWER_SWAP_DEBUG_STAGE bits: 0 tile swap action chosen, 1 field move user active, 2 effect over + script running, 3 StartSwap tried,
//4 swap task started, 5 swapped, 6 swap back requested, 7 swap finished

bool8 FollowerMon_StartSwap(void)
{
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
	struct EventObject* follower = GetVisibleFollowerObject();
	u8 stepDir;
	u8 taskId;

	SWAP_STAGE(3);

	if (follower == NULL) { SWAP_REASON(1); return FALSE; }
	if (FindTaskIdByFunc(Task_FollowerSwap) != 0xFF) { SWAP_REASON(2); return FALSE; }
	if (!(gPlayerAvatar->flags & PLAYER_AVATAR_FLAG_ON_FOOT)) { SWAP_REASON(3); return FALSE; } //Bike / surfing
	if (gFollowerState.currentSprite != FOLLOWER_SPRITE_NORMAL_INDEX) { SWAP_REASON(4); return FALSE; }

	//A finished held movement stays flagged as "active" until somebody clears it, so only an UNFINISHED movement counts as busy.
	if (!IsMoveDone(player)) { SWAP_REASON(5); return FALSE; }
	if (!IsMoveDone(follower)) { SWAP_REASON(6); return FALSE; }
	FinishMove(player);
	FinishMove(follower);

	stepDir = DirectionBetween(player->currentCoords.x, player->currentCoords.y, follower->currentCoords.x, follower->currentCoords.y);
	if (stepDir == DIR_NONE) { SWAP_REASON(7); return FALSE; } //Not right next to the player: nothing sensible to swap

	taskId = CreateTask(Task_FollowerSwap, 0xFB);
	gTasks[taskId].swState = SW_FORWARD_WALK;
	gTasks[taskId].swTimer = 0;
	gTasks[taskId].swTargetDir = player->facingDirection;
	gTasks[taskId].swFollowerFace = follower->facingDirection;
	gTasks[taskId].swStepDir = stepDir;
	gTasks[taskId].swPX = player->currentCoords.x;
	gTasks[taskId].swPY = player->currentCoords.y;
	gTasks[taskId].swFX = follower->currentCoords.x;
	gTasks[taskId].swFY = follower->currentCoords.y;
	gTasks[taskId].swBackRequested = FALSE;

	StartMove(player, sSwapWalkAction[stepDir]);
	StartMove(follower, sSwapWalkAction[OppositeDirection(stepDir)]);
	SWAP_REASON(0);
	SWAP_STAGE(4);
	return TRUE;
}

bool8 FollowerMon_BeginSwapBack(void)
{
	u8 taskId = FindTaskIdByFunc(Task_FollowerSwap);

	if (taskId == 0xFF)
		return FALSE;

	gTasks[taskId].swBackRequested = TRUE;
	SWAP_STAGE(6);
	return TRUE;
}

bool8 FollowerMon_IsSwapDone(void)
{
	return FindTaskIdByFunc(Task_FollowerSwap) == 0xFF;
}

#else

bool8 FollowerMon_StartSwap(void) { return FALSE; }
bool8 FollowerMon_BeginSwapBack(void) { return FALSE; }
bool8 FollowerMon_IsSwapDone(void) { return TRUE; }

#endif //FOLLOWER_FIELD_MOVE_SWAP

//---------------------------------------------------------------------------------------------
// Field move user appears in the overworld
//---------------------------------------------------------------------------------------------
/*
	While a field move effect is running (Cut, Rock Smash, Strength) the mon that uses it takes the follower's place:
		1. The mon is read from gFieldEffectArguments[0] (the party slot every field move script sets with setfieldeffectarg).
		2. If it is not the current follower, GetFollowerPartyMon returns it instead (override), the follower sprite is rebuilt and it
		   pops out of its Poke Ball.
		3. It faces what you are facing and hops twice.
		4. A moment after the script finished the override is removed and the normal follower comes back out.
*/

#define FM_STATE_IDLE 0
#define FM_STATE_ACTIVE 1
#define FM_STATE_WAIT_END 2
#define FM_STATE_WAIT_BANNER 3
#define FM_BANNER_TIMEOUT 150 //Frames to wait for the banner before swapping anyway
#define FM_LEAVE_BANNER_TIMEOUT 40 //Leaving the map (Fly/Dig/Teleport/Escape Rope): not every way of using them shows a banner
#define FM_ACTION_SWAP 0 //Cut, Rock Smash, Strength: the user pops out
#define FM_ACTION_LEAVE 1 //Fly, Dig, Teleport: the follower goes back into its ball before the player leaves the map
#define FM_SWAP_RETRY_FRAMES 90 //How long FollowerMon_StartSwap is retried after the field move effect ended
#define FM_ACTION_SWAP_TILES 2 //Like SWAP, and the player/follower also trade tiles (tree, rock, boulder in front of the player)
#define FM_HOP_START 10 //Frames after appearing before the first hop
#define FM_HOP_LENGTH 12
#define FM_END_DELAY 24 //Frames to stay out after the script has finished
#define FM_MAX_FRAMES 900 //Safety net

static const s8 sFieldMoveHop[FM_HOP_LENGTH] = {0, -2, -4, -5, -6, -6, -5, -4, -2, 0, 0, 0};

struct Pokemon* FollowerMon_GetFieldMoveMon(void)
{
	#ifdef FOLLOWER_FIELD_MOVE_MON
	u8 taskId = FindTaskIdByFunc(Task_FollowerMonEffects);

	if (taskId != 0xFF && gTasks[taskId].tFmSlot > 0 && gTasks[taskId].tFmSlot <= PARTY_SIZE)
		return &gPlayerParty[gTasks[taskId].tFmSlot - 1];
	#endif
	return NULL;
}

#ifdef FOLLOWER_FIELD_MOVE_MON
static bool8 IsFieldMoveEffectActive(void)
{
	return FieldEffectActiveListContains(FLDEFF_USE_CUT_ON_GRASS)
		|| FieldEffectActiveListContains(FLDEFF_USE_CUT_ON_TREE)
		|| FieldEffectActiveListContains(FLDEFF_USE_ROCK_SMASH)
		|| FieldEffectActiveListContains(FLDEFF_USE_STRENGTH);
}

//Moves that take the player to another map. The follower used to stay behind on screen while the player was gone.
static bool8 IsLeaveMapEffectActive(void)
{
	return FieldEffectActiveListContains(FLDEFF_USE_FLY)
		|| FieldEffectActiveListContains(FLDEFF_USE_FLY_ANCIENT_TOMB)
		|| FieldEffectActiveListContains(FLDEFF_USE_DIG)
		|| FieldEffectActiveListContains(FLDEFF_USE_TELEPORT);
}

static void ClearFieldMoveMon(struct Task* task, bool8 refresh)
{
	bool8 wasOverride = task->tFmSlot != 0;

	task->tFmSlot = 0;
	task->tFmPending = 0;
	task->tFmState = FM_STATE_IDLE;
	task->tFmTimer = 0;

	if (refresh && wasOverride)
	{
		UpdateAutomaticFollowerMon(); //Back to the normal follower
		ChangeFollowerPalette();
		if (GetVisibleFollowerObject() != NULL)
			FollowerMon_PlayEmergeEffect();
	}
}

static void StartFieldMoveMon(struct Task* task, u8 slot)
{
	struct Pokemon* mon;
	struct EventObject* follower;
	u32 savedArgs[8];

	//Spawning / rebuilding the follower runs ground effects and shadows that write to gFieldEffectArguments, which the running
	//field move effect still needs. Keep them intact.
	CpuCopy32(gFieldEffectArguments, savedArgs, sizeof(savedArgs));

	if (slot >= PARTY_SIZE)
		return;

	mon = &gPlayerParty[slot];
	if (GetMonData(mon, MON_DATA_SPECIES, NULL) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG, NULL))
		return;

	if (mon != GetFollowerPartyMon()) //Somebody else uses the move: take the follower's place
	{
		task->tFmSlot = slot + 1;

		if (GetFollowerPartyMon() != mon) //Rejected (blacklisted species, restrictions, flag...)
		{
			task->tFmSlot = 0;
			return;
		}

		UpdateAutomaticFollowerMon();
		ChangeFollowerPalette(); //Also covers same species / different shininess
		follower = GetVisibleFollowerObject();
		if (follower != NULL)
			FollowerMon_PlayEmergeEffect();
	}

	follower = GetVisibleFollowerObject();
	if (follower != NULL && task->tFmAction != FM_ACTION_SWAP_TILES)
		EventObjectTurn(follower, GetPlayerFacingDirection()); //Face what is being cut / smashed / pushed
	//With a tile swap the follower is NOT turned here: the swap records its real facing first and turns it itself.

	CpuCopy32(savedArgs, gFieldEffectArguments, sizeof(savedArgs));

	task->tFmState = FM_STATE_ACTIVE;
	task->tFmTimer = 0;
	SWAP_STAGE(1);
}

//Returns the extra y offset for the hop and keeps the state machine going
static s16 UpdateFieldMoveMon(struct Task* task, struct EventObject* follower)
{
	s16 hop = 0;

	switch (task->tFmState) {
		case FM_STATE_IDLE:
			//After a menu the follower is kept hidden until the screen has faded in (FollowerMon_ShowAfterFade). A Fly / Dig / Teleport
			//effect (or the healing machine) can start before that: don't wait for a visible follower, cancel the pending show and
			//put it away now, otherwise it pops out in the middle of the move and stays behind.
			if (follower == NULL && IsFollowerPokemon()
			&& (FieldEffectActiveListContains(FLDEFF_POKECENTER_HEAL) || IsLeaveMapEffectActive()))
			{
				gFollowerState.locked = 0; //Cancel a pending show
				FollowMe_RemoveFollowerWithEffect(); //No ball: it is hidden already
				break;
			}

			if (follower == NULL)
				break;

			if (FieldEffectActiveListContains(FLDEFF_POKECENTER_HEAL))
			{
				//The nurse takes the party: the follower goes into its ball and comes back out afterwards
				//(UpdateAutomaticFollowerMon recreates it once the script is over).
				FollowMe_RemoveFollowerWithEffect();
			}
			else if (IsLeaveMapEffectActive())
			{
				//Wait for the banner like the swap below, then put the follower away so it doesn't stay on screen while the player is gone.
				task->tFmAction = FM_ACTION_LEAVE;
				task->tFmBanner = FALSE;
				task->tFmTimer = 0;
				task->tFmState = FM_STATE_WAIT_BANNER;
			}
			else if (IsFieldMoveEffectActive())
			{
				//Remember who uses the move NOW (the script just set gFieldEffectArguments[0]) but only swap after the field move banner
				//(the black strip with the Pokemon). That banner reads the party slot from gFieldEffectArguments a few frames later and
				//showed a "?" when the follower was rebuilt before it.
				if (gFieldEffectArguments[0] < PARTY_SIZE)
				{
					task->tFmAction = (FieldEffectActiveListContains(FLDEFF_USE_CUT_ON_TREE)
									|| FieldEffectActiveListContains(FLDEFF_USE_ROCK_SMASH)
									|| FieldEffectActiveListContains(FLDEFF_USE_STRENGTH)) ? FM_ACTION_SWAP_TILES : FM_ACTION_SWAP;
					SWAP_STAGE_RESET(); //New field move: reset the readout
					if (task->tFmAction == FM_ACTION_SWAP_TILES)
						SWAP_STAGE(0);
					task->tFmPending = gFieldEffectArguments[0] + 1;
					task->tFmBanner = FALSE;
					task->tFmTimer = 0;
					task->tFmState = FM_STATE_WAIT_BANNER;
				}
			}
			break;

		case FM_STATE_WAIT_BANNER:
		{
			bool8 bannerActive = FieldEffectActiveListContains(FLDEFF_FIELD_MOVE_SHOW_MON)
							  || FieldEffectActiveListContains(FLDEFF_FIELD_MOVE_SHOW_MON_INIT);
			bool8 isLeave = task->tFmAction == FM_ACTION_LEAVE;
			bool8 effectActive = isLeave ? IsLeaveMapEffectActive() : IsFieldMoveEffectActive();
			u16 timeout = isLeave ? FM_LEAVE_BANNER_TIMEOUT : FM_BANNER_TIMEOUT;

			++task->tFmTimer;
			if (bannerActive)
				task->tFmBanner = TRUE;

			if (!bannerActive && (task->tFmBanner || !effectActive || task->tFmTimer >= timeout))
			{
				task->tFmState = FM_STATE_IDLE;

				if (isLeave)
					FollowMe_RemoveFollowerWithEffect();
				else
				{
					u8 slot = task->tFmPending - 1;
					task->tFmPending = 0;
					if (follower != NULL)
						StartFieldMoveMon(task, slot); //Sets ACTIVE on success
				}
			}
			break;
		}

		case FM_STATE_ACTIVE:
		case FM_STATE_WAIT_END:
			++task->tFmTimer;

			if (task->tFmState == FM_STATE_ACTIVE //Only hop while the move runs, not again while waiting to leave
			&& task->tFmTimer >= FM_HOP_START && task->tFmTimer < FM_HOP_START + 2 * FM_HOP_LENGTH)
				hop = sFieldMoveHop[(task->tFmTimer - FM_HOP_START) % FM_HOP_LENGTH];

			if (task->tFmState == FM_STATE_ACTIVE)
			{
				bool8 scriptRunning = ScriptContext1_IsScriptSetUp() || ScriptContext2_IsEnabled();

				if (!IsFieldMoveEffectActive())
				{
					//The effect (pose + banner) is over: now the follower and the player trade places.
					//Retry every frame for a while: right after the follower was rebuilt a movement can still be finishing.
					if (task->tFmAction == FM_ACTION_SWAP_TILES && task->tFmBanner != 2 && scriptRunning)
					{
						SWAP_STAGE(2);
						if (FollowerMon_StartSwap())
							task->tFmBanner = 2; //Started
						else if (task->tFmTimer >= FM_SWAP_RETRY_FRAMES)
						{
							task->tFmBanner = 2; //Given up: it still faces the target like the pop-out without a swap
							if (follower != NULL)
								EventObjectTurn(follower, GetPlayerFacingDirection());
						}
					}

					if (!scriptRunning)
					{
						FollowerMon_BeginSwapBack(); //Scripts that don't end with releaseall: undo the swap now
						task->tFmTimer = 0;
						task->tFmState = FM_STATE_WAIT_END;
					}
				}
			}
			else if (task->tFmTimer >= FM_END_DELAY && FollowerMon_IsSwapDone())
				ClearFieldMoveMon(task, TRUE);

			if (task->tFmTimer >= FM_MAX_FRAMES)
				ClearFieldMoveMon(task, TRUE);
			break;
	}

	return hop;
}
#endif //FOLLOWER_FIELD_MOVE_MON

static bool8 FollowerCanCopyWildMon(struct Pokemon* mon)
{
	#ifdef FOLLOWER_COPY_WILD_MON
	if (MonKnowsMove(mon, MOVE_TRANSFORM))
		return TRUE;

	ability_t ability = GetMonAbility(mon);
	return ability == ABILITY_IMPOSTER || ability == ABILITY_ILLUSION;
	#else
	(void) mon;
	return FALSE;
	#endif
}

static u16 GetTargetSpecies(struct Task* task, u16 baseSpecies)
{
	if (task != NULL && task->tCopySpecies != SPECIES_NONE)
		return (u16) task->tCopySpecies;

	return GetWeatherFormSpecies(baseSpecies);
}

//Called by follower_mon.c to pick the sprite. baseSpecies is the species the follower would have without any extras.
u16 FollowerMon_GetDisplaySpecies(struct Pokemon* mon, u16 baseSpecies)
{
	u8 taskId = FindTaskIdByFunc(Task_FollowerMonEffects);
	struct Task* task = NULL;
	(void) mon;

	if (taskId != 0xFF)
	{
		task = &gTasks[taskId];
		if (task->tInit && (u16) task->tBaseSpecies == baseSpecies && task->tDisplayed != SPECIES_NONE)
			return (u16) task->tDisplayed; //Mid-effect this is still the old species
	}

	return GetTargetSpecies(task, baseSpecies);
}

static struct EventObject* GetVisibleFollowerObject(void)
{
	struct EventObject* follower;

	if (!IsFollowerPokemon() || gFollowerState.objId >= MAP_OBJECTS_COUNT)
		return NULL;

	follower = &gEventObjects[gFollowerState.objId];
	if (!follower->active || follower->invisible || follower->spriteId >= MAX_SPRITES)
		return NULL;

	return follower;
}

static bool8 IsFollowerBusyMoving(struct EventObject* follower)
{
	return follower->movementActionId != MOVEMENT_ACTION_NONE;
}

static bool8 IsJumpAction(u8 action)
{
	return (action >= MOVEMENT_ACTION_JUMP_2_DOWN && action <= MOVEMENT_ACTION_JUMP_2_RIGHT)
		|| (action >= MOVEMENT_ACTION_JUMP_SPECIAL_DOWN && action <= MOVEMENT_ACTION_JUMP_SPECIAL_RIGHT)
		|| (action >= MOVEMENT_ACTION_JUMP_DOWN && action <= MOVEMENT_ACTION_JUMP_IN_PLACE_RIGHT_LEFT);
}

static void UpdateFollowerBobbing(struct Task* task, struct EventObject* follower, s16 hop)
{
	#ifdef FOLLOWER_BOBBING
	struct Sprite* sprite;
	s16 newOffset = 0;

	if (follower == NULL)
	{
		task->tBobOffset = 0;
		return;
	}

	sprite = &gSprites[follower->spriteId];

	//Only touch pos2.y if nothing else owns it (ledge jumps, stairs, escalators...)
	if (IsJumpAction(follower->movementActionId)
	|| (sprite->pos2.y != 0 && sprite->pos2.y != task->tBobOffset))
	{
		task->tBobOffset = 0;
		return;
	}

	++task->tBobTimer;

	if (IsFollowerBusyMoving(follower))
		newOffset = (task->tBobTimer & 8) ? -1 : 0; //Same 1px hop as expansion while walking
	#ifdef FOLLOWER_IDLE_BOBBING
	else
		newOffset = (task->tBobTimer & 32) ? -1 : 0; //Slow "breathing" while idle
	#endif

	newOffset += hop;
	sprite->pos2.y = newOffset;
	task->tBobOffset = newOffset;
	#else
	(void) task;
	(void) follower;
	(void) hop;
	#endif
}

static void StepTransformEffect(struct Task* task, struct EventObject* follower)
{
	u8 frame = task->tEffectFrame;
	u8 stretch;

	if (frame < 8)
		stretch = frame >> 1;
	else if (frame < FM_EFFECT_LENGTH)
		stretch = (FM_EFFECT_LENGTH - frame) >> 1;
	else
	{
		//Finished
		SetGpuReg(REG_OFFSET_MOSAIC, 0);
		if (follower != NULL)
			gSprites[follower->spriteId].oam.mosaic = FALSE;
		task->tEffectType = FM_EFFECT_NONE;
		task->tEffectFrame = 0;
		return;
	}

	if (follower != NULL)
		gSprites[follower->spriteId].oam.mosaic = TRUE; //Re-applied each frame because the sprite is recreated mid effect

	SetGpuReg(REG_OFFSET_MOSAIC, (stretch << 8) | (stretch << 12)); //OBJ H and V

	if (frame == 8) //Swap the graphics at the peak of the effect. UpdateAutomaticFollowerMon notices the change.
	{
		task->tDisplayed = task->tPending;
		if (task->tEffectType == FM_EFFECT_WILD)
			task->tCopySpecies = task->tPending;
	}

	++task->tEffectFrame;
}

static void Task_FollowerMonEffects(u8 taskId)
{
	struct Task* task = &gTasks[taskId];

	UpdatePendingFollowerShow();
	struct Pokemon* mon = GetFollowerPartyMon();
	struct EventObject* follower = GetVisibleFollowerObject();
	u16 base, target;
	u16 mapId = (gSaveBlock1->location.mapGroup << 8) | gSaveBlock1->location.mapNum;

	if (mon == NULL || !IsFollowerPokemon())
	{
		#ifdef FOLLOWER_FIELD_MOVE_MON
		task->tFmSlot = 0;
		task->tFmState = FM_STATE_IDLE;
		#endif
		if (task->tEffectType != FM_EFFECT_NONE)
		{
			SetGpuReg(REG_OFFSET_MOSAIC, 0);
			task->tEffectType = FM_EFFECT_NONE;
		}
		task->tInit = FALSE;
		task->tBobOffset = 0;
		return;
	}

	base = GetMonData(mon, MON_DATA_SPECIES, NULL);
	if (base == SPECIES_PYROAR && GetMonGender(mon) == MON_FEMALE)
		base = SPECIES_PYROAR_FEMALE;

	//(Re)initialise: first run, lead mon changed, or a new map. No effect is played - the sprite just changes.
	if (!task->tInit || (u16) task->tBaseSpecies != base || (u16) task->tMap != mapId)
	{
		#ifdef FOLLOWER_FIELD_MOVE_MON
		if ((u16) task->tMap != mapId)
		{
			task->tFmSlot = 0; //A warp cancels the field move user
			task->tFmState = FM_STATE_IDLE;
		}
		#endif
		task->tInit = TRUE;
		task->tBaseSpecies = base;
		task->tMap = mapId;
		task->tCopySpecies = SPECIES_NONE;
		task->tEffectType = FM_EFFECT_NONE;
		task->tEffectFrame = 0;
		task->tBobTimer = 0;
		task->tBobOffset = 0;
		task->tDisplayed = GetTargetSpecies(task, base);
		return;
	}

	{
		s16 hop = 0;
		#ifdef FOLLOWER_FIELD_MOVE_MON
		hop = UpdateFieldMoveMon(task, follower);
		follower = GetVisibleFollowerObject(); //The swap rebuilds the follower object/sprite
		#endif
		UpdateFollowerBobbing(task, follower, hop);
	}

	if (task->tEffectType != FM_EFFECT_NONE)
	{
		StepTransformEffect(task, follower);
		return;
	}

	#ifdef FOLLOWER_FIELD_MOVE_MON
	if (task->tFmSlot != 0)
		return;
	#endif

	if (follower == NULL || ScriptContext2_IsEnabled() || ScriptContext1_IsScriptSetUp())
		return;

	//Weather change
	target = GetTargetSpecies(task, base);
	if (target != (u16) task->tDisplayed && task->tCopySpecies == SPECIES_NONE)
	{
		task->tEffectType = FM_EFFECT_WEATHER;
		task->tPending = target;
		task->tEffectFrame = 0;
		PlaySE(SE_BALLOON_YELLOW);
		return;
	}

	//Transform / Imposter / Illusion followers sometimes copy a wild mon (same ~1 in 3600 frames as expansion)
	#ifdef FOLLOWER_COPY_WILD_MON
	if (FollowerCanCopyWildMon(mon) && !IsFollowerBusyMoving(follower) && (Random() & 0xFFFF) < 18)
	{
		bool8 isWater;
		u16 wild = GetLocalWildMon(&isWater);

		if (wild != SPECIES_NONE && wild != (u16) task->tDisplayed && gFollowerMonSpriteIdTable[wild] != FM_GFX_NONE)
		{
			task->tEffectType = FM_EFFECT_WILD;
			task->tPending = wild;
			task->tEffectFrame = 0;
			PlaySE(SE_BALLOON_YELLOW);
		}
	}
	#endif
}

//---------------------------------------------------------------------------------------------
// Poke Ball emerge / return effect
//---------------------------------------------------------------------------------------------

#ifdef FOLLOWER_POKEBALL_EFFECT

#define bType		data[2]
#define bBallSprite	data[1]
#define bFrame		data[0]
#define bBallId		data[3]
#define bPalNum		data[4]
#define bSpriteId	data[5] //Follower's sprite id when the effect started
#define BALL_EMERGE 0
#define BALL_RETURN 1
#define BALL_EFFECT_FRAMES 16
#define BALL_WHITE_FRAMES 3 //Frames the mon is a solid white silhouette
#define BALL_SHOW_FRAMES 9 //Frames the ball itself is visible
#define BALL_FEET_OFFSET 14 //The ball sits at the mon's feet (the old +4 drew it above the head)

static const struct OamData sFollowerBallOam =
{
	.affineMode = ST_OAM_AFFINE_OFF,
	.objMode = ST_OAM_OBJ_NORMAL,
	.shape = ST_OAM_SQUARE,
	.size = ST_OAM_SIZE_1, //16x16
	.priority = 1,
};

static void SpriteCB_FollowerBall(struct Sprite* sprite)
{
	//Little hop that settles while the ball "opens", then it is gone. The sparkle carries the rest of the effect.
	static const s8 sBallHop[BALL_SHOW_FRAMES] = {0, -2, -3, -4, -4, -3, -2, -1, 0};
	u8 frame = sprite->data[0]++;

	if (frame >= BALL_SHOW_FRAMES)
		sprite->invisible = TRUE;
	else
		sprite->pos2.y = sBallHop[frame];
}

static void Task_FollowerBallEffect(u8 taskId);

static u16 GetFollowerBallPalOffset(u8 palNum)
{
	return 0x100 + 16 * palNum;
}

static void RestoreFollowerPalette(u8 palNum)
{
	u16 offset = GetFollowerBallPalOffset(palNum);

	CpuCopy16(&gPlttBufferUnfaded[offset], &gPlttBufferFaded[offset], 32);
	ApplyWeatherGammaShiftToPal(16 + palNum); //Put the weather tint back on
}

static void EndFollowerBallEffect(u8 taskId)
{
	struct Task* task = &gTasks[taskId];

	if (task->bBallSprite != MAX_SPRITES)
	{
		u8 ballId = task->bBallId;
		DestroySprite(&gSprites[task->bBallSprite]);
		FreeSpriteTilesByTag(gBallSpriteSheets[ballId].tag);
		FreeSpritePaletteByTag(gBallSpritePalettes[ballId].tag);
		task->bBallSprite = MAX_SPRITES;
	}

	if (task->bType == BALL_EMERGE)
	{
		//Only restore if the follower still uses the sprite/palette we whitened
		struct EventObject* follower = GetVisibleFollowerObject();
		if (follower != NULL && follower->spriteId == task->bSpriteId
		&& gSprites[follower->spriteId].oam.paletteNum == task->bPalNum)
			RestoreFollowerPalette(task->bPalNum);
	}

	DestroyTask(taskId);
}

static void Task_FollowerBallEffect(u8 taskId)
{
	struct Task* task = &gTasks[taskId];

	if (task->bType == BALL_EMERGE)
	{
		struct EventObject* follower = GetVisibleFollowerObject();

		if (follower == NULL || follower->spriteId != task->bSpriteId
		|| gSprites[follower->spriteId].oam.paletteNum != task->bPalNum)
		{
			EndFollowerBallEffect(taskId); //Follower went away or was recreated
			return;
		}

		if (task->bFrame < BALL_WHITE_FRAMES)
			BlendPalette(GetFollowerBallPalOffset(task->bPalNum), 16, 16, RGB_WHITE_FM); //Solid silhouette
		else
		{
			//Fade silhouette -> real colours
			u8 step = task->bFrame - BALL_WHITE_FRAMES;
			u8 total = BALL_EFFECT_FRAMES - BALL_WHITE_FRAMES;
			u8 coeff = 16 - ((step * 16) / total);
			BlendPalette(GetFollowerBallPalOffset(task->bPalNum), 16, coeff, RGB_WHITE_FM);
		}
	}

	++task->bFrame;
	if (task->bFrame >= BALL_EFFECT_FRAMES)
		EndFollowerBallEffect(taskId);
}

static bool8 StartFollowerBallEffect(u8 type)
{
	struct EventObject* follower;
	struct Sprite* followerSprite;
	struct Pokemon* mon = GetFollowerPartyMon();
	struct SpriteTemplate template;
	u8 ballId, taskId, spriteId;
	u8 oldTask = FindTaskIdByFunc(Task_FollowerBallEffect);

	if (mon == NULL || !IsFollowerPokemon() || gFollowerState.objId >= MAP_OBJECTS_COUNT)
		return FALSE;

	if (oldTask != 0xFF)
		EndFollowerBallEffect(oldTask); //Only one at a time so shared ball tiles are never freed twice

	follower = &gEventObjects[gFollowerState.objId];
	if (!follower->active || follower->spriteId >= MAX_SPRITES)
		return FALSE;

	followerSprite = &gSprites[follower->spriteId];
	ballId = GetMonData(mon, MON_DATA_POKEBALL, NULL);
	if (ballId >= NUM_BALLS)
		ballId = BALL_TYPE_POKE_BALL;

	LoadBallGfx(ballId);
	if (GetSpriteTileStartByTag(gBallSpriteSheets[ballId].tag) == 0xFFFF
	|| IndexOfSpritePaletteTag(gBallSpritePalettes[ballId].tag) == 0xFF)
		return FALSE; //No room: caller falls back to the sparkle

	template = (struct SpriteTemplate)
	{
		.tileTag = gBallSpriteSheets[ballId].tag,
		.paletteTag = gBallSpritePalettes[ballId].tag,
		.oam = &sFollowerBallOam,
		.anims = gDummySpriteAnimTable,
		.images = NULL,
		.affineAnims = gDummySpriteAffineAnimTable,
		.callback = SpriteCB_FollowerBall,
	};

	spriteId = CreateSprite(&template, followerSprite->pos1.x, followerSprite->pos1.y + BALL_FEET_OFFSET, 0);
	if (spriteId >= MAX_SPRITES)
		return FALSE;

	gSprites[spriteId].data[0] = 0;
	gSprites[spriteId].centerToCornerVecX = -8;
	gSprites[spriteId].centerToCornerVecY = -8;
	gSprites[spriteId].coordOffsetEnabled = TRUE;
	gSprites[spriteId].oam.priority = followerSprite->oam.priority;
	gSprites[spriteId].subpriority = 0;

	taskId = CreateTask(Task_FollowerBallEffect, 0xFD);
	gTasks[taskId].bFrame = 0;
	gTasks[taskId].bBallSprite = spriteId;
	gTasks[taskId].bType = type;
	gTasks[taskId].bBallId = ballId;
	gTasks[taskId].bPalNum = followerSprite->oam.paletteNum;
	gTasks[taskId].bSpriteId = follower->spriteId;

	PlaySE(type == BALL_EMERGE ? SE_POKE_BALL_OPEN : SE_POKE_BALL_CLOSE);

	#ifdef FOLLOWER_BALL_SPARKLE
	CreateSparkleSprite(); //Sparkle burst over the mon (same sprite the old effect used)
	#endif

	if (type == BALL_EMERGE)
		BlendPalette(GetFollowerBallPalOffset(followerSprite->oam.paletteNum), 16, 16, RGB_WHITE_FM);

	return TRUE;
}

#endif //FOLLOWER_POKEBALL_EFFECT

void FollowerMon_PlayEmergeEffect(void)
{
	if (gPaletteFade->active)
	{
		//The screen is still fading (warp, menu, battle): the effect would run under the fade. Play it once the fade is over.
		gFollowerState.locked = FM_SHOW_PENDING | FM_FADE_SEEN;
		return;
	}

	#ifdef FOLLOWER_POKEBALL_EFFECT
	if (StartFollowerBallEffect(BALL_EMERGE))
		return;
	#endif

	CreateSparkleSprite();
}

void FollowerMon_PlayReturnEffect(void)
{
	if (GetVisibleFollowerObject() == NULL)
		return; //Already hidden (HideFollower can be called repeatedly): no ball / sparkle without a mon

	#ifdef FOLLOWER_POKEBALL_EFFECT
	if (StartFollowerBallEffect(BALL_RETURN))
		return;
	#endif

	CreateSparkleSprite();
}

//---------------------------------------------------------------------------------------------
// Show the follower once the screen has faded in (returning from a menu / battle, warps)
//---------------------------------------------------------------------------------------------
/*
	The follower is hidden and gFollowerState.locked (unused until now, real RAM) holds the request. A Task can't hold it: returning from a menu
	runs ResumeMap -> ResetTasks, which destroys every task created before the map is resumed. The effects task (re-created every frame by the
	weather hook in ow_shadows.c) completes the request.
	locked: bit0 show pending, bit1 a screen fade has been seen, bits 2-7 frames waited for a fade to start
*/
#define FM_SHOW_WAIT_STEP 0x04
#define FM_SHOW_WAIT_LIMIT 40 //Frames to wait for a fade to start before showing anyway

void FollowerMon_ShowAfterFade(void)
{
	struct EventObject* follower;

	//Called from RestoreFollowerAfterBattle BEFORE it sets gFollowerState.inProgress / active, so don't test IsFollowerPokemon() here.
	if (gFollowerState.objId >= MAP_OBJECTS_COUNT)
	{
		ShowFollower_Now();
		return;
	}

	follower = &gEventObjects[gFollowerState.objId];
	follower->invisible = TRUE; //Stay hidden until the fade-in is over
	#ifdef OW_SHADOWS
	SetEventObjectShadowVisibility(follower, TRUE);
	#endif

	gFollowerState.locked = FM_SHOW_PENDING;
}

static void UpdatePendingFollowerShow(void)
{
	u8 locked = gFollowerState.locked;

	if (!(locked & FM_SHOW_PENDING))
		return;

	if (!IsFollowerPokemon() || gFollowerState.objId >= MAP_OBJECTS_COUNT)
	{
		gFollowerState.locked = 0; //Follower is gone (battle, warp...)
		return;
	}

	#ifdef FOLLOWER_FIELD_MOVE_MON
	if (FieldEffectActiveListContains(FLDEFF_POKECENTER_HEAL) || IsLeaveMapEffectActive())
	{
		gFollowerState.locked = 0; //The player is about to leave / the party is being healed: the follower stays away
		return;
	}
	#endif

	if (gPaletteFade->active)
	{
		gFollowerState.locked = locked | FM_FADE_SEEN;
		return;
	}

	if (!(locked & FM_FADE_SEEN) && (locked >> 2) < FM_SHOW_WAIT_LIMIT)
	{
		gFollowerState.locked = locked + FM_SHOW_WAIT_STEP; //The fade-in hasn't started yet (screen still black)
		return;
	}

	gFollowerState.locked = 0;
	ShowFollower_Now(); //Palette, visibility, shadow and the ball / sparkle effect
}

#endif //ENABLE_FOLLOWER_POKEMON
