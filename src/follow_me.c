#include "defines.h"
#include "../include/event_object_movement.h"
#include "../include/field_door.h"
#include "../include/field_effect.h"
#include "../include/field_control_avatar.h"
#include "../include/field_fadetransition.h"
#include "../include/field_player_avatar.h"
#include "../include/field_screen_effect.h"
#include "../include/field_weather.h"
#include "../include/fieldmap.h"
#include "../include/fldeff_misc.h"
#include "../include/follower_mon.h"
#include "../include/item.h"
#include "../include/metatile_behavior.h"
#include "../include/overworld.h"
#include "../include/script.h"
#include "../include/constants/event_object_movement_constants.h"
#include "../include/constants/event_objects.h"
#include "../include/constants/songs.h"

#include "../include/new/character_customization.h"
#include "../include/new/item.h"
#include "../include/new/follow_me.h"
#include "../include/new/follower_mon_extras.h"
#include "../include/new/frontier.h"
#include "../include/new/util.h"
#include "../include/new/overworld.h"

#ifdef OW_SHADOWS
void SetEventObjectShadowVisibility(struct EventObject *eventObject, bool8 invisible);
void EnsureEventObjectShadow(struct EventObject *eventObject);
#endif

/**
 * \file follow_me.c
 * \brief Functions for NPCs following the player.
 */

//This file's functions:
static u8 GetFollowerMapObjId(void);
static u16 GetFollowerSprite(void);
static void TryUpdateFollowerSpriteUnderwater(void);
static void Task_ReallowPlayerMovement(u8 taskId);
static u8 DetermineFollowerDirection(struct EventObject* player, struct EventObject* follower);
static void PlayerLogCoordinates(struct EventObject* player);
static u8 DetermineFollowerState(struct EventObject* follower, u8 state, u8 direction);
static bool8 IsStateMovement(u8 state);
static bool8 PlayerIsUnderAndFacingWaterfall(void);
static u8 ReturnFollowerDelayedState(u8 direction);
static void SetSurfJump(void);
static void Task_BindSurfBlobToFollower(u8 taskId);
static void SetUpSurfBlobFieldEffect(struct EventObject* npc);
static void SetSurfDismount(void);
static void Task_FinishSurfDismount(u8 taskId);
static void Task_FollowerOutOfDoor(u8 taskId);
static void Task_FollowerHandleIndoorStairs(u8 taskId);
static void Task_FollowerHandleEscalator(u8 taskId);
static void Task_FollowerHandleEscalatorFinish(u8 taskId);
static void CalculateFollowerEscalatorTrajectoryUp(struct Task *task);
static void CalculateFollowerEscalatorTrajectoryDown(struct Task *task);
static void SetFollowerSprite(u8 spriteIndex);
static u8 sLastSyncedPlayerDir = 0xFF;
static bool8 sPlayerWasMoving;
static bool8 sFacingSyncSuppressed; //Set by the few scripted "face each other" moments, cleared when the player takes control again (d-pad)

static bool8 IsObjectMidHeldMovement(struct EventObject* obj)
{
	return obj->heldMovementActive && !obj->heldMovementFinished;
}

static void SuppressFollowerFacingSync(struct EventObject* player)
{
	sFacingSyncSuppressed = TRUE;
	sPlayerWasMoving = FALSE;
	sLastSyncedPlayerDir = player->facingDirection;
}
static void HideFollowerInternal(bool8 playEffect);
static void TurnNPCIntoFollower(u8 localId, u8 followerFlags);
#ifdef ENABLE_FOLLOWER_POKEMON
static void Task_HandleFollowerTriggerScript(u8 taskId);
static void EnsureFollowerTriggerScriptTask(void);
#endif
static void TryCreateFollowerSparkle(void);
void FixFollowerMonLocalIdAfterWarp(void);
void RestoreFollowerAfterBattle(void);
void RestoreFollowerAfterMenu(void);
extern void ChangeFollowerPalette(void);
extern const u8* __attribute__((long_call)) GetCoordEventScriptAtPosition(struct MapHeader *mapHeader, u16 x, u16 y, u8 z);

extern u8 EventScript_FollowerMon[];

#define MOVEMENT_INVALID 0xFE


bool8 IsFollowerPokemon(void)
{
#ifdef ENABLE_FOLLOWER_POKEMON
	return gFollowerState.inProgress && gFollowerState.script == EventScript_FollowerMon;
#else
	return FALSE;
#endif
}

static bool8 FollowerHasRunningFrames(void)
{
	return !IsFollowerPokemon()
		&& (gFollowerState.flags & FOLLOWER_FLAG_HAS_RUNNING_FRAMES);
}

static void TryCreateFollowerSparkle(void)
{
	FollowerMon_PlayEmergeEffect(); //Poke Ball emerge, or the sparkle if FOLLOWER_POKEBALL_EFFECT is off / no room
}

enum
{
	FOLLOWER_SPRITE_INDEX_NORMAL,
	FOLLOWER_SPRITE_INDEX_BIKE,
	FOLLOWER_SPRITE_INDEX_SURF,
	FOLLOWER_SPRITE_INDEX_UNDERWATER,
};

enum
{
	SURF_BLOB_STATE_NONE,
	SURF_BLOB_STATE_GET_ON,
	SURF_BLOB_STATE_ON,
	SURF_BLOB_STATE_GET_OFF,
	SURF_BLOB_STATE_HIDDEN_ON,
};

struct FollowerSprites
{
	u16 normalId;
	u16 bikeId;
	u16 surfId;
	u16 underwaterId;
};

static const struct FollowerSprites gFollowerAlternateSprites[] =
{
	//FORMAT:
	//{WALKING/RUNNING SPRITE ID, BIKING SPRITE ID, SURFING SPRITE ID},
	//EXAMPLE: {MALE PLAYER WALKING, MALE PLAYER BIKING, MALE PLAYER SURFING},
	{0, 1, 2, 2},

	#ifdef UNBOUND
	{EVENT_OBJ_GFX_RIVAL, EVENT_OBJ_GFX_RIVAL, EVENT_OBJ_GFX_RIVAL_SURF, EVENT_OBJ_GFX_RED_UNDERWATER},
	{EVENT_OBJ_GFX_JOGGER, EVENT_OBJ_GFX_CYCLIST_M, EVENT_OBJ_GFX_SWIMMER_M, EVENT_OBJ_GFX_SWIMMER_F}, //For debugging
	#endif
};

//General Utility
u8 GetFollowerObjectId(void)
{
	if (!gFollowerState.inProgress)
		return EVENT_OBJECTS_COUNT;

	return gFollowerState.objId;
}

u8 GetFollowerLocalId(void)
{
	if (!gFollowerState.inProgress)
		return 0;

	return gEventObjects[gFollowerState.objId].localId;
}

const u8* GetFollowerScriptPointer(void)
{
	if (!gFollowerState.inProgress)
		return NULL;

	return gFollowerState.script;
}

void HideFollower(void)
{
	HideFollowerInternal(TRUE);
}

//playEffect = FALSE for menus / battles: the screen fades out, a ball hovering over nothing looked wrong
static void HideFollowerInternal(bool8 playEffect)
{
	gFollowerState.locked = 0; //A hide cancels a pending "show after the fade"
	if (!gFollowerState.inProgress)
		return;

	if ((gFollowerState.createSurfBlob == SURF_BLOB_STATE_ON || gFollowerState.createSurfBlob == SURF_BLOB_STATE_GET_OFF)
		&& !IsFollowerPokemon())
	{
		SetSurfBobState(gEventObjects[GetFollowerMapObjId()].fieldEffectSpriteId, 2);
		DestroySprite(&gSprites[gEventObjects[GetFollowerMapObjId()].fieldEffectSpriteId]);
		gEventObjects[GetFollowerMapObjId()].fieldEffectSpriteId = 0;
		gFollowerState.createSurfBlob = SURF_BLOB_STATE_HIDDEN_ON;
	}
	else if (IsFollowerPokemon())
	{
		gFollowerState.createSurfBlob = SURF_BLOB_STATE_NONE; // prevent mistaken respawn
	}

	if (playEffect)
		FollowerMon_PlayReturnEffect();
	gEventObjects[GetFollowerMapObjId()].invisible = TRUE;
#ifdef OW_SHADOWS
	SetEventObjectShadowVisibility(&gEventObjects[GetFollowerMapObjId()], TRUE);
#endif
}

void ShowFollower(void)
{
	ShowFollower_Now();
}

void ShowFollower_Now(void)
{
	gFollowerState.locked = 0; //Any pending "show after the fade" request (follower_mon_extras.c) is done now
	TryCreateFollowerSparkle();
	ChangeFollowerPalette();
	gEventObjects[gFollowerState.objId].invisible = FALSE;
#ifdef OW_SHADOWS
	SetEventObjectShadowVisibility(&gEventObjects[gFollowerState.objId], FALSE);
	EnsureEventObjectShadow(&gEventObjects[gFollowerState.objId]);
#endif
}

void IsFollowerStoppingRockClimb(void)
{
	gSpecialVar_LastResult = FALSE;
	if (!gFollowerState.inProgress)
		return;

	gSpecialVar_LastResult = (gFollowerState.flags & FOLLOWER_FLAG_CAN_ROCK_CLIMB) == 0;
}

void FollowMe_SetIndicatorToComeOutDoor(void)
{
	if (gFollowerState.inProgress)
		gFollowerState.comeOutDoorStairs = 1;
}

void FollowMe_SetIndicatorToRecreateSurfBlob(void)
{
	if (gFollowerState.inProgress)
		gFollowerState.createSurfBlob = SURF_BLOB_STATE_HIDDEN_ON;
}

void FollowMe_TryRemoveFollowerOnWhiteOut(void)
{
	if (gFollowerState.inProgress)
	{
		if (gFollowerState.flags & FOLLOWER_FLAG_CLEAR_ON_WHITE_OUT)
			gFollowerState.inProgress = FALSE;
		else
		{
			FollowMe_WarpSetEnd();
			gFollowerState.createSurfBlob = SURF_BLOB_STATE_NONE; //Assume respawn point isn't on water
		}
	}
}

static u8 GetFollowerMapObjId(void)
{
	return gFollowerState.objId;
}

static u16 GetFollowerSprite(void)
{
	switch (gFollowerState.currentSprite) {
		case FOLLOWER_SPRITE_INDEX_BIKE:
			for (u32 i = 0; i < ARRAY_COUNT(gFollowerAlternateSprites); ++i)
			{
				if (gFollowerAlternateSprites[i].normalId == gFollowerState.gfxId)
					return gFollowerAlternateSprites[i].bikeId;
			}
			break;
		case FOLLOWER_SPRITE_INDEX_SURF:
			for (u32 i = 0; i < ARRAY_COUNT(gFollowerAlternateSprites); ++i)
			{
				if (gFollowerAlternateSprites[i].normalId == gFollowerState.gfxId)
					return gFollowerAlternateSprites[i].surfId;
			}
			break;
		case FOLLOWER_SPRITE_INDEX_UNDERWATER:
			for (u32 i = 0; i < ARRAY_COUNT(gFollowerAlternateSprites); ++i)
			{
				if (gFollowerAlternateSprites[i].normalId == gFollowerState.gfxId)
					return gFollowerAlternateSprites[i].underwaterId;
			}
			break;
	}

	return gFollowerState.gfxId;
}

static void TryUpdateFollowerSpriteUnderwater(void)
{
	if (gMapHeader.mapType == MAP_TYPE_UNDERWATER && gFollowerState.inProgress)
	{
		struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
		SetFollowerSprite(FOLLOWER_SPRITE_INDEX_UNDERWATER);

		follower = &gEventObjects[GetFollowerMapObjId()]; //Can change on reload sprite
		follower->fieldEffectSpriteId = DoBobbingFieldEffect(follower->spriteId);
	}
}

//Actual Follow Me
void FollowMe(struct EventObject* npc, u8 state, bool8 ignoreScriptActive)
{
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];

	if (player != npc) //Only when the player moves
		return;

	if (!gFollowerState.inProgress)
		return;

	if (ScriptContext2_IsEnabled() && !ignoreScriptActive)
		return; //Don't follow during a script

	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];

	//Check if state would cause hidden follower to reappear
	if (IsStateMovement(state) && gFollowerState.warpEnd)
	{
		gFollowerState.warpEnd = 0;

		if (gFollowerState.comeOutDoorStairs == 1)
		{
			gPlayerAvatar->preventStep = TRUE;
			u8 taskId = CreateTask(Task_FollowerOutOfDoor, 1);
			gTasks[taskId].data[0] = 0;
			gTasks[taskId].data[2] = follower->currentCoords.x;
			gTasks[taskId].data[3] = follower->currentCoords.y;
			goto RESET;
		}
		else if (gFollowerState.comeOutDoorStairs == 2)
			gFollowerState.comeOutDoorStairs = FALSE;

		follower->invisible = FALSE;
#ifdef OW_SHADOWS
		SetEventObjectShadowVisibility(follower, FALSE);
#endif
		MoveEventObjectToMapCoords(follower, player->currentCoords.x, player->currentCoords.y);
		EventObjectTurn(follower, player->facingDirection); //The follower should be facing the same direction as the player when it comes out of hiding
		FixFollowerMonLocalIdAfterWarp();
		if (gFollowerState.createSurfBlob == SURF_BLOB_STATE_ON || gFollowerState.createSurfBlob == SURF_BLOB_STATE_HIDDEN_ON) //Recreate surf blob
		{
			gFollowerState.createSurfBlob = SURF_BLOB_STATE_ON; //Get rid of hidden
			SetUpSurfBlobFieldEffect(follower);
			follower->fieldEffectSpriteId = FieldEffectStart(FLDEFF_SURF_BLOB);
			SetSurfBobState(follower->fieldEffectSpriteId, 1);
		}
		else
			TryUpdateFollowerSpriteUnderwater();
	}

	u8 dir = DetermineFollowerDirection(player, follower);

	if (dir == DIR_NONE)
		goto RESET;

	u8 newState = DetermineFollowerState(follower, state, dir);

	if (newState == MOVEMENT_INVALID)
		goto RESET;

	if (gFollowerState.createSurfBlob == SURF_BLOB_STATE_GET_ON) //Get on Surf Blob
	{
		gFollowerState.createSurfBlob = SURF_BLOB_STATE_ON;
		gPlayerAvatar->preventStep = TRUE; //Wait for finish
		SetSurfJump();
		goto RESET;
	}
	else if (gFollowerState.createSurfBlob == SURF_BLOB_STATE_GET_OFF)
	{
		gFollowerState.createSurfBlob = 0;
	
		if (!IsFollowerPokemon())
		{
			gPlayerAvatar->preventStep = TRUE;
			SetSurfDismount();
		}
		else // Happens just after player runs 1 tile on land (after surf is over)
		{

			sp0D2_DestroyFollowerSprite();
			VarSet(0x8001, 0xFD);
			sp0D1_SetUpFollowerSprite();
			FlagClear(FLAG_FOLLOWER_WAS_SURFING); //Make sure the flag is cleared
			ShowFollower(); //Make sure the follower is visible
			SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
		}

		goto RESET;
	}

	EventObjectClearHeldMovementIfActive(follower);
	EventObjectSetHeldMovement(follower, newState);
	PlayerLogCoordinates(player);

	*((u8*) 0x2023D6C) = newState;

	switch (newState) {
		case MOVEMENT_ACTION_JUMP_2_DOWN ... MOVEMENT_ACTION_JUMP_2_RIGHT:
		case 0x84 ... 0x87:
		case MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_WALK_NORMAL_RIGHT_UP_FACE_RIGHT:
		case MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_RUN_LEFT_UP_FACE_LEFT:
			CreateTask(Task_ReallowPlayerMovement, 1); //Synchronize movements on stairs and ledges
			gPlayerAvatar->preventStep = TRUE;
	}

RESET:
	EventObjectClearHeldMovementIfFinished(follower);
}

static void Task_ReallowPlayerMovement(u8 taskId)
{
	bool8 animStatus = EventObjectClearHeldMovementIfFinished(&gEventObjects[GetFollowerMapObjId()]);
	if (animStatus == 0)
	{
		if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH)
		&& EventObjectClearHeldMovementIfFinished(&gEventObjects[gPlayerAvatar->eventObjectId]))
			SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_ON_FOOT); //Temporarily stop running
		return;
	}

	gPlayerAvatar->preventStep = FALSE;
	DestroyTask(taskId);
}

static u8 DetermineFollowerDirection(struct EventObject* player, struct EventObject* follower)
{
	//Move the follower towards the player
	s8 delta_x = follower->currentCoords.x - player->currentCoords.x;
	s8 delta_y = follower->currentCoords.y - player->currentCoords.y;

	if (delta_x < 0)
		return DIR_EAST;
	else if (delta_x > 0)
		return DIR_WEST;

	if (delta_y < 0)
		return DIR_SOUTH;
	else if (delta_y > 0)
		return DIR_NORTH;

	return DIR_NONE;
}

static void PlayerLogCoordinates(struct EventObject* player)
{
	gFollowerState.log.x = player->currentCoords.x;
	gFollowerState.log.y = player->currentCoords.y;
}

#define RETURN_STATE(state, dir) return newState == MOVEMENT_INVALID ? state + (dir - 1) : ReturnFollowerDelayedState(dir - 1);

static u8 DetermineFollowerState(struct EventObject* follower, u8 state, u8 direction)
{
	u8 newState = MOVEMENT_INVALID;

	if (IsStateMovement(state) && gFollowerState.delayedState)
		newState = gFollowerState.delayedState + direction;

	*((u8*) 0x2023D6B) = state; //For Debug

	//Clear ice tile stuff
	follower->disableAnim = FALSE; //follower->field1 &= 0xFB;

	switch (state) {
		case MOVEMENT_ACTION_WALK_SLOWEST_DOWN ... MOVEMENT_ACTION_WALK_SLOWEST_RIGHT:
			// Slow walk
			RETURN_STATE(MOVEMENT_ACTION_WALK_SLOWEST_DOWN, direction);

		case MOVEMENT_ACTION_WALK_SLOW_DOWN ... MOVEMENT_ACTION_WALK_SLOW_RIGHT:
			// Slow slow
			RETURN_STATE(MOVEMENT_ACTION_WALK_SLOW_DOWN, direction);

		case MOVEMENT_ACTION_WALK_NORMAL_DOWN ... MOVEMENT_ACTION_WALK_NORMAL_RIGHT:
			// Normal walk
			RETURN_STATE(MOVEMENT_ACTION_WALK_NORMAL_DOWN, direction);

		case MOVEMENT_ACTION_JUMP_2_DOWN ... MOVEMENT_ACTION_JUMP_2_RIGHT:
			// Ledge jump
			if (((newState - direction) >= MOVEMENT_ACTION_JUMP_2_DOWN && (newState - direction) <= MOVEMENT_ACTION_JUMP_2_RIGHT)
			||  ((newState - direction) >= 0x84 && (newState - direction) <= 0x87)) //Previously jumped
			{
				newState = MOVEMENT_INVALID;
				RETURN_STATE(MOVEMENT_ACTION_JUMP_2_DOWN, direction); //Jump right away
			}

			gFollowerState.delayedState = MOVEMENT_ACTION_JUMP_2_DOWN;
			RETURN_STATE(MOVEMENT_ACTION_WALK_NORMAL_DOWN, direction);

		case MOVEMENT_ACTION_WALK_FAST_DOWN ... MOVEMENT_ACTION_WALK_FAST_RIGHT:
			if (PlayerIsUnderAndFacingWaterfall())
				return MOVEMENT_INVALID;
			 //Handle ice tile (some walking animation)
			 //Set a bit to freeze the follower's animation
			if (MetatileBehavior_IsSlidingIce(follower->currentMetatileBehavior)
			||  MetatileBehavior_IsSlideAround(follower->currentMetatileBehavior))
				follower->disableAnim = TRUE;
			RETURN_STATE(MOVEMENT_ACTION_WALK_FAST_DOWN, direction);

		case MOVEMENT_ACTION_RIDE_WATER_CURRENT_DOWN ... MOVEMENT_ACTION_RIDE_WATER_CURRENT_RIGHT:
			if (PlayerIsUnderAndFacingWaterfall())
				return MOVEMENT_INVALID;
			//Slow slide or Bike Speed or Waterfall
			RETURN_STATE(MOVEMENT_ACTION_RIDE_WATER_CURRENT_DOWN, direction);

		case MOVEMENT_ACTION_WALK_FASTER_DOWN ... MOVEMENT_ACTION_WALK_FASTER_RIGHT:
			//Slide
			RETURN_STATE(MOVEMENT_ACTION_WALK_FASTER_DOWN, direction);

		case MOVEMENT_ACTION_SLIDE_DOWN ... MOVEMENT_ACTION_SLIDE_DOWN:
			//Slide Fast
			RETURN_STATE(MOVEMENT_ACTION_SLIDE_DOWN, direction);

		case MOVEMENT_ACTION_PLAYER_RUN_DOWN ... MOVEMENT_ACTION_PLAYER_RUN_RIGHT:
			//Running frames
			if (FollowerHasRunningFrames())
				RETURN_STATE(MOVEMENT_ACTION_PLAYER_RUN_DOWN, direction);

			RETURN_STATE(MOVEMENT_ACTION_WALK_FAST_DOWN, direction);


		case MOVEMENT_ACTION_PLAYER_RUN_DOWN_SLOW ... MOVEMENT_ACTION_PLAYER_RUN_RIGHT_SLOW:
			//Stairs (slow walking)
			if (FollowerHasRunningFrames())
			{
				//Running sideways on stairs does not use the slow
				//frames, so split this into two.
				if (direction <= DIR_NORTH)
				{
					RETURN_STATE(MOVEMENT_ACTION_PLAYER_RUN_DOWN_SLOW, direction);
				}
				else
				{
					RETURN_STATE(MOVEMENT_ACTION_PLAYER_RUN_DOWN, direction);
				}
			}
			else
			{
				RETURN_STATE(MOVEMENT_ACTION_WALK_FAST_DOWN, direction);
			}

		case MOVEMENT_ACTION_JUMP_SPECIAL_DOWN ... MOVEMENT_ACTION_JUMP_SPECIAL_RIGHT:
			gFollowerState.delayedState = MOVEMENT_ACTION_JUMP_SPECIAL_DOWN;
			RETURN_STATE(MOVEMENT_ACTION_WALK_NORMAL_DOWN, direction);

		case MOVEMENT_ACTION_JUMP_DOWN ... MOVEMENT_ACTION_JUMP_RIGHT:
			gFollowerState.delayedState = MOVEMENT_ACTION_JUMP_DOWN;
			RETURN_STATE(MOVEMENT_ACTION_WALK_NORMAL_DOWN, direction);

		case 0x84 ... 0x87: ;
			//Ledge run
			if (((newState - direction) >= MOVEMENT_ACTION_JUMP_2_DOWN && (newState - direction) <= MOVEMENT_ACTION_JUMP_2_RIGHT)
			||  ((newState - direction) >= 0x84 && (newState - direction) <= 0x87)) //Previously jumped
			{
				newState = MOVEMENT_INVALID;
				if (FollowerHasRunningFrames())
				{
					RETURN_STATE(0x84, direction); //Jump right away
				}
				else
				{
					RETURN_STATE(MOVEMENT_ACTION_JUMP_2_DOWN, direction); //Jump right away
				}
			}

			if (FollowerHasRunningFrames())
				gFollowerState.delayedState = 0x84;
			else
				gFollowerState.delayedState = MOVEMENT_ACTION_JUMP_2_DOWN;

			if (FollowerHasRunningFrames())
				RETURN_STATE(MOVEMENT_ACTION_PLAYER_RUN_DOWN, direction);

			RETURN_STATE(MOVEMENT_ACTION_WALK_FAST_DOWN, direction);

			case MOVEMENT_ACTION_SPIN_DOWN ... MOVEMENT_ACTION_SPIN_RIGHT:
			//Warp pad spinning movement
			if (newState == state + direction)
			{
				newState = MOVEMENT_INVALID;
				RETURN_STATE(MOVEMENT_ACTION_SPIN_DOWN, direction);
			}

			gFollowerState.delayedState = MOVEMENT_ACTION_SPIN_DOWN;
			RETURN_STATE(MOVEMENT_ACTION_WALK_FAST_DOWN, direction);

		case MOVEMENT_ACTION_WALK_SLOWEST_UP_BACKWARDS ... MOVEMENT_ACTION_WALK_SLOWEST_LEFT_BACKWARDS:
			RETURN_STATE(MOVEMENT_ACTION_WALK_SLOWEST_UP_BACKWARDS, direction);

		case MOVEMENT_ACTION_WALK_SLOW_UP_BACKWARDS ... MOVEMENT_ACTION_WALK_SLOW_LEFT_BACKWARDS:
			RETURN_STATE(MOVEMENT_ACTION_WALK_SLOW_UP_BACKWARDS, direction);

		case MOVEMENT_ACTION_WALK_NORMAL_UP_BACKWARDS ... MOVEMENT_ACTION_WALK_NORMAL_LEFT_BACKWARDS:
			RETURN_STATE(MOVEMENT_ACTION_WALK_NORMAL_UP_BACKWARDS, direction);

		case MOVEMENT_ACTION_WALK_FAST_UP_BACKWARDS ... MOVEMENT_ACTION_WALK_FAST_LEFT_BACKWARDS:
			RETURN_STATE(MOVEMENT_ACTION_WALK_FAST_UP_BACKWARDS, direction);

		case MOVEMENT_ACTION_JUMP_2_UP_BACKWARDS ... MOVEMENT_ACTION_JUMP_2_LEFT_BACKWARDS:
			RETURN_STATE(MOVEMENT_ACTION_JUMP_2_UP_BACKWARDS, direction);

		case MOVEMENT_ACTION_JUMP_UP_BACKWARDS ... MOVEMENT_ACTION_JUMP_LEFT_BACKWARDS:
			RETURN_STATE(MOVEMENT_ACTION_JUMP_UP_BACKWARDS, direction);

		case MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_WALK_NORMAL_RIGHT_UP_FACE_RIGHT:
			//Walk up/down side stairs
			if (newState == state + direction) //Still walking up/down stairs same direction
			{
				newState = MOVEMENT_INVALID;
				RETURN_STATE(state, 1); //Each is its own movement
			}
			else if (newState - direction >= MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT
			&&  newState - direction <= MOVEMENT_ACTION_RUN_LEFT_UP_FACE_LEFT) //Change direction on stairs
			{
				gFollowerState.delayedState = state;

				//Get new state but at different speed
				newState -= direction;
				u8 simpleState = MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT;
				switch (newState) {
					case MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_WALK_NORMAL_RIGHT_UP_FACE_RIGHT:
						state = (newState - MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT) + simpleState;
						break;
					case MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_RUN_LEFT_UP_FACE_LEFT:
						state = (newState - MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_LEFT) + simpleState;
						break;
				}

				newState = MOVEMENT_INVALID;
				RETURN_STATE(state, 1); //Each is its own movement
			}

			//Beginning on stairs
			gFollowerState.delayedState = state;
			RETURN_STATE(MOVEMENT_ACTION_WALK_NORMAL_DOWN, direction); //Each is its own movement

			case MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_RUN_RIGHT_UP_FACE_RIGHT: ;
			// Run up/down side stairs
			u8 delayState;
			u8 simpleState;
			u8 action;

			if (FollowerHasRunningFrames())
			{
				delayState = state;
				simpleState = MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_LEFT;
				action = MOVEMENT_ACTION_PLAYER_RUN_DOWN;
			}
			else
			{
				delayState = state  - 4;
				simpleState = MOVEMENT_ACTION_WALK_FAST_RIGHT_DOWN_FACE_RIGHT;
				action = MOVEMENT_ACTION_WALK_FAST_DOWN;
			}
			
			if (newState == state + direction)
			{
				newState = MOVEMENT_INVALID;
				RETURN_STATE(delayState, 1); //Each is its own movement
			}
			else if (newState - direction >= MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT
				&&  newState - direction <= MOVEMENT_ACTION_WALK_FAST_RIGHT_UP_FACE_RIGHT)
				{
				newState -= direction;

				switch (newState) {
					case MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_WALK_NORMAL_RIGHT_UP_FACE_RIGHT:
						state = (newState - MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT) + simpleState;
						break;
					case MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_RUN_LEFT_UP_FACE_LEFT:
						state = (newState - MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_LEFT) + simpleState;
						break;
					case MOVEMENT_ACTION_WALK_FAST_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_WALK_FAST_RIGHT_UP_FACE_RIGHT:
						state = (newState - MOVEMENT_ACTION_WALK_FAST_LEFT_DOWN_FACE_LEFT) + simpleState;
						break;
					default:
						state = action;
						break;
				}
				if (direction == DIR_NORTHEAST)
					gFollowerState.delayedState = delayState + 1;
				else
					gFollowerState.delayedState = delayState;
				newState = MOVEMENT_INVALID;
				RETURN_STATE(state, 1); //Each is its own movement
			}

				if (state == MOVEMENT_ACTION_RUN_LEFT_UP_FACE_LEFT)
					gFollowerState.delayedState = delayState + 1;
				else if (state == MOVEMENT_ACTION_RUN_RIGHT_UP_FACE_RIGHT)
					gFollowerState.delayedState = delayState - 1;
				else
					gFollowerState.delayedState = delayState;
			RETURN_STATE(action, direction);
		
		case MOVEMENT_ACTION_WALK_FAST_LEFT_DOWN_FACE_DOWN ... MOVEMENT_ACTION_WALK_FAST_RIGHT_UP_FACE_RIGHT2: ;
			//Bike up/down side stairs
			if (newState == state + direction)
			{
				newState = MOVEMENT_INVALID;
				RETURN_STATE(state, 1); //Each is its own movement
			}
			else if (newState - direction >= MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_DOWN
			&&  newState - direction <= MOVEMENT_ACTION_WALK_FAST_RIGHT_UP_FACE_RIGHT2)
			{
				gFollowerState.delayedState = state;

				newState -= direction;
				u8 simpleState = MOVEMENT_ACTION_WALK_FAST_LEFT_DOWN_FACE_DOWN;
				switch (newState) {
					case MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_DOWN ... MOVEMENT_ACTION_WALK_NORMAL_RIGHT_UP_FACE_RIGHT2:
						state = (newState - MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_DOWN) + simpleState;
						break;
					case MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_DOWN ... MOVEMENT_ACTION_RUN_RIGHT_UP_FACE_RIGHT2:
						state = (newState - MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_DOWN) + simpleState;
						break;
					case MOVEMENT_ACTION_WALK_FAST_LEFT_DOWN_FACE_DOWN ... MOVEMENT_ACTION_WALK_FAST_RIGHT_UP_FACE_RIGHT2:
						state = (newState - MOVEMENT_ACTION_WALK_FAST_LEFT_DOWN_FACE_DOWN) + simpleState;
						break;
				}

				newState = MOVEMENT_INVALID;
				RETURN_STATE(state, 1); //Each is its own movement
			}

			gFollowerState.delayedState = state;
			RETURN_STATE(MOVEMENT_ACTION_WALK_FAST_DOWN, direction); //Each is its own movement

		default:
			return MOVEMENT_INVALID;
	}

	return newState;
}

static bool8 IsStateMovement(u8 state)
{
	switch (state) {
		case MOVEMENT_ACTION_FACE_DOWN:
		case MOVEMENT_ACTION_FACE_UP:
		case MOVEMENT_ACTION_FACE_LEFT:
		case MOVEMENT_ACTION_FACE_RIGHT:
		case MOVEMENT_ACTION_FACE_DOWN_FAST:
		case MOVEMENT_ACTION_FACE_UP_FAST:
		case MOVEMENT_ACTION_FACE_LEFT_FAST:
		case MOVEMENT_ACTION_FACE_RIGHT_FAST:
		case MOVEMENT_ACTION_DELAY_1:
		case MOVEMENT_ACTION_DELAY_2:
		case MOVEMENT_ACTION_DELAY_4:
		case MOVEMENT_ACTION_DELAY_8:
		case MOVEMENT_ACTION_DELAY_16:
		case MOVEMENT_ACTION_FACE_PLAYER:
		case MOVEMENT_ACTION_FACE_AWAY_PLAYER:
		case MOVEMENT_ACTION_LOCK_FACING_DIRECTION:
		case MOVEMENT_ACTION_UNLOCK_FACING_DIRECTION:
		case MOVEMENT_ACTION_SET_INVISIBLE:
		case MOVEMENT_ACTION_SET_VISIBLE:
		case MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK:
		case MOVEMENT_ACTION_EMOTE_QUESTION_MARK:
		case MOVEMENT_ACTION_EMOTE_X:
		case MOVEMENT_ACTION_EMOTE_DOUBLE_EXCL_MARK:
		case MOVEMENT_ACTION_EMOTE_SMILE:
		case MOVEMENT_ACTION_WALK_IN_PLACE_NORMAL_DOWN:
		case MOVEMENT_ACTION_WALK_IN_PLACE_NORMAL_UP:
		case MOVEMENT_ACTION_WALK_IN_PLACE_NORMAL_LEFT:
		case MOVEMENT_ACTION_WALK_IN_PLACE_NORMAL_RIGHT:
		case MOVEMENT_ACTION_WALK_IN_PLACE_FAST_DOWN:
		case MOVEMENT_ACTION_WALK_IN_PLACE_FAST_UP:
		case MOVEMENT_ACTION_WALK_IN_PLACE_FAST_LEFT:
		case MOVEMENT_ACTION_WALK_IN_PLACE_FAST_RIGHT:
		case MOVEMENT_ACTION_WALK_IN_PLACE_FASTER_DOWN:
		case MOVEMENT_ACTION_WALK_IN_PLACE_FASTER_UP:
		case MOVEMENT_ACTION_WALK_IN_PLACE_FASTER_LEFT:
		case MOVEMENT_ACTION_WALK_IN_PLACE_FASTER_RIGHT:
		case MOVEMENT_ACTION_JUMP_IN_PLACE_DOWN:
		case MOVEMENT_ACTION_JUMP_IN_PLACE_UP:
		case MOVEMENT_ACTION_JUMP_IN_PLACE_LEFT:
		case MOVEMENT_ACTION_JUMP_IN_PLACE_RIGHT:
		case MOVEMENT_ACTION_JUMP_IN_PLACE_DOWN_UP:
		case MOVEMENT_ACTION_JUMP_IN_PLACE_UP_DOWN:
		case MOVEMENT_ACTION_JUMP_IN_PLACE_LEFT_RIGHT:
		case MOVEMENT_ACTION_JUMP_IN_PLACE_RIGHT_LEFT:
			return FALSE;
	}

	return TRUE;
}

static bool8 PlayerIsUnderAndFacingWaterfall(void)
{
	s16 x, y;
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];

	if (!IsPlayerSurfingNorth())
		return FALSE;

	x = player->currentCoords.x;
	y = player->currentCoords.y;
	MoveCoords(DIR_NORTH, &x, &y);
	if (MetatileBehavior_IsWaterfall(MapGridGetMetatileBehaviorAt(x, y)))
		return TRUE;

	return FALSE;
}

static u8 ReturnFollowerDelayedState(u8 direction)
{
	u8 newState = gFollowerState.delayedState;
	gFollowerState.delayedState = 0;

	switch (newState) {
		case MOVEMENT_ACTION_WALK_NORMAL_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_WALK_NORMAL_RIGHT_UP_FACE_RIGHT:
		case MOVEMENT_ACTION_RUN_LEFT_DOWN_FACE_LEFT ... MOVEMENT_ACTION_RUN_LEFT_UP_FACE_LEFT:
			return newState; //Each its own movement, so don't modify direction
	}

	return newState + direction;
}

#define LEDGE_FRAMES_MULTIPLIER 2

extern void (**stepspeeds[5])(struct Sprite*, u8);
extern const u16 stepspeed_seq_length[5];

void FollowMe_Ledges(struct EventObject* npc, struct Sprite* sprite, u16* ledgeFramesTbl)
{
	u8 speed;

	if (!gFollowerState.inProgress)
		return;

	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];

	if (follower == npc)
		speed = gPlayerAvatar->runningState ? 3 : 1;
	else
		speed = 0;

	//Calculate the frames for the jump
	u16 frameCount = (u16) GetMiniStepCount(speed) * LEDGE_FRAMES_MULTIPLIER;
	ledgeFramesTbl[sprite->data[4]] = frameCount;

	//Call the step shifter
	u8 currentFrame = sprite->data[6] / LEDGE_FRAMES_MULTIPLIER;
	RunMiniStep(sprite, speed, currentFrame);
}

bool8 FollowMe_IsCollisionExempt(struct EventObject* obstacle, struct EventObject* collider)
{
	if (!gFollowerState.inProgress)
		return FALSE;

	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];

	if (obstacle == follower && collider == player)
		return TRUE;

	return FALSE;
}

void FollowMe_FollowerToWater(void)
{
	if (!gFollowerState.inProgress)
		return;
    if (IsFollowerPokemon())
    {
        gFollowerState.createSurfBlob = SURF_BLOB_STATE_NONE; // Skip blob
        gPlayerAvatar->preventStep = FALSE; // Make sure player can still move
		FlagSet(FLAG_FOLLOWER_WAS_SURFING);
        return;
    }
	//Prepare for making the follower do the jump and spawn the surf head
	//right in front of the follower's location.
	FollowMe(&gEventObjects[gPlayerAvatar->eventObjectId], MOVEMENT_ACTION_JUMP_DOWN, TRUE);
	gFollowerState.createSurfBlob = SURF_BLOB_STATE_GET_ON;
}

void FollowMe_BindToSurbBlobOnReloadScreen(void)
{
	if (!gFollowerState.inProgress)
		return;

	TryUpdateFollowerSpriteUnderwater();

    if (IsFollowerPokemon())
    {
	  return; 
	}

	if (gFollowerState.createSurfBlob != SURF_BLOB_STATE_ON && gFollowerState.createSurfBlob != SURF_BLOB_STATE_GET_OFF)
		return;

	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];

	//Spawn surfhead under follower
	SetUpSurfBlobFieldEffect(follower);
	follower->fieldEffectSpriteId = FieldEffectStart(FLDEFF_SURF_BLOB);
	SetSurfBobState(follower->fieldEffectSpriteId, 1);
}

static void SetSurfJump(void)
{
	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];

	//Reset NPC movement bits
	EventObjectClearHeldMovement(follower);

	//Jump animation according to direction
	u8 direction = DetermineFollowerDirection(&gEventObjects[gPlayerAvatar->eventObjectId], follower);
	u8 jumpState = GetJumpMovementAction(direction);
	SetUpSurfBlobFieldEffect(follower);

	//Adjust surf head spawn location infront of follower
	switch (direction) {
		case DIR_SOUTH:
			gFieldEffectArguments[1]++; //effect_y
			break;

		case DIR_NORTH:
			gFieldEffectArguments[1]--;
			break;

		case DIR_WEST:
			gFieldEffectArguments[0]--; //effect_x
			break;

		default: //DIR_EAST
			gFieldEffectArguments[0]++;
	};

	//Execute, store sprite ID in fieldEffectSpriteId and bind surf blob
	follower->fieldEffectSpriteId = FieldEffectStart(FLDEFF_SURF_BLOB);
	CreateTask(Task_BindSurfBlobToFollower, 0x1);
	SetFollowerSprite(FOLLOWER_SPRITE_INDEX_SURF);

	follower = &gEventObjects[GetFollowerMapObjId()];
	follower->disableJumpLandingGroundEffect = TRUE;
	EventObjectSetHeldMovement(follower, jumpState);
}

static void Task_BindSurfBlobToFollower(u8 taskId)
{
	struct EventObject* npc = &gEventObjects[GetFollowerMapObjId()];

	//Wait jump animation
	bool8 animStatus = EventObjectClearHeldMovementIfFinished(npc);
	if (animStatus == 0)
		return;

	//Bind objs
	SetSurfBobState(npc->fieldEffectSpriteId, 0x1);
	UnfreezeEventObjects();
	DestroyTask(taskId);
	gPlayerAvatar->preventStep = FALSE; //Player can move again
	return;
}

static void SetUpSurfBlobFieldEffect(struct EventObject* npc)
{
	//Set up gFieldEffectArguments for execution
	gFieldEffectArguments[0] = npc->currentCoords.x; 	//effect_x
	gFieldEffectArguments[1] = npc->currentCoords.y;	//effect_y
	gFieldEffectArguments[2] = gFollowerState.objId;    //objId
}

void PrepareFollowerDismountSurf(void)
{
	if (!gFollowerState.inProgress)
		return;

	FollowMe(&gEventObjects[gPlayerAvatar->eventObjectId], MOVEMENT_ACTION_WALK_NORMAL_DOWN, TRUE);
	gFollowerState.createSurfBlob = SURF_BLOB_STATE_GET_OFF;
}

static void SetSurfDismount(void)
{
	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
	EventObjectClearHeldMovement(follower);

	//Jump animation according to direction
	u8 direction = DetermineFollowerDirection(&gEventObjects[gPlayerAvatar->eventObjectId], follower);
	u8 jumpState = GetJumpMovementAction(direction);

	//Unbind and destroy Surf Blob
	u8 task = CreateTask(Task_FinishSurfDismount, 1);
	gTasks[task].data[0] = follower->fieldEffectSpriteId;
	SetSurfBobState(follower->fieldEffectSpriteId, 2);
	follower->fieldEffectSpriteId = 0; //Unbind
	FollowMe_HandleSprite();

	follower = &gEventObjects[GetFollowerMapObjId()]; //Can change after sprite reload
	follower->disableJumpLandingGroundEffect = FALSE;
	EventObjectSetHeldMovement(follower, jumpState);
}

static void Task_FinishSurfDismount(u8 taskId)
{
	struct EventObject* npc = &gEventObjects[GetFollowerMapObjId()];

	//Wait animation
	bool8 animStatus = EventObjectClearHeldMovementIfFinished(npc);
	if (animStatus == 0)
	{
		if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH)
		&& EventObjectClearHeldMovementIfFinished(&gEventObjects[gPlayerAvatar->eventObjectId]))
			SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_ON_FOOT); //Temporarily stop running
		return;
	}

	DestroySprite(&gSprites[gTasks[taskId].data[0]]);
	UnfreezeEventObjects();
	DestroyTask(taskId);
	gPlayerAvatar->preventStep = FALSE;
}

#ifdef SHRINK_PLAYER_THROUGH_DOOR
static const union AffineAnimCmd sSpriteAffineAnim_ShrinkPlayerAtDoor[] =
{
	AFFINEANIMCMD_FRAME(-4, -4, 0, 60), //Shrink sprite
	AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sSpriteAffineAnim_GrowPlayerFromDoor[] =
{
	AFFINEANIMCMD_FRAME(196, 196, 0, 0),
	AFFINEANIMCMD_FRAME(4, 4, 0, 15), //Grow sprite
	AFFINEANIMCMD_END,
};

static const union AffineAnimCmd* const sSpriteAffineAnimTable_ShrinkPlayerAtDoor[] =
{
	sSpriteAffineAnim_ShrinkPlayerAtDoor,
};

static const union AffineAnimCmd* const sSpriteAffineAnimTable_GrowPlayerFromDoor[] =
{
	sSpriteAffineAnim_GrowPlayerFromDoor,
};

static void Task_DestroyEventObjSpriteMatrixOnAffineAnimCompletion(u8 taskId)
{
	struct Sprite* sprite = &gSprites[gEventObjects[gTasks[taskId].data[0]].spriteId];

	if (sprite->affineAnimEnded)
	{
		FreeSpriteOamMatrix(sprite);
		sprite->affineAnims = gDummySpriteAffineAnimTable;
		sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
		CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
		DestroyTask(taskId);
	}
}
#endif
static void FaceFollowerNorthWhenIdle(u8 followerObjId)
{
	if (!gFollowerState.inProgress || followerObjId >= MAP_OBJECTS_COUNT)
		return;

	struct EventObject* follower = &gEventObjects[followerObjId];
	if (follower->invisible || !follower->active || IsObjectMidHeldMovement(follower))
		return;

	if (follower->heldMovementActive)
		EventObjectClearHeldMovementIfFinished(follower);

	if (follower->facingDirection != DIR_NORTH)
		EventObjectTurn(follower, DIR_NORTH);
}

void PlayerGoThroughDoor(u8 taskId)
{
	struct Task *task = &gTasks[taskId];
	s16 *x = &task->data[2];
	s16 *y = &task->data[3];
	u8 playerObjId = gPlayerAvatar->eventObjectId;
	u8 followerObjId = GetFollowerObjectId();

	switch (task->data[0])
	{
	case 0:
		if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH))
			SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_ON_FOOT); //Stop running

		gFollowerState.comeOutDoorStairs = FALSE; //Just in case came out and when right back in
		FreezeEventObjects();
		PlayerGetDestCoords(x, y);
		PlaySE(GetDoorSoundEffect(*x, *y - 1));
		task->data[1] = FieldAnimateDoorOpen(*x, *y - 1);
		task->data[0] = 1;
		break;
	case 1:
		if (task->data[1] < 0 || gTasks[task->data[1]].isActive != TRUE)
		{
			EventObjectClearHeldMovementIfActive(&gEventObjects[playerObjId]);
			EventObjectSetHeldMovement(&gEventObjects[playerObjId], MOVEMENT_ACTION_WALK_NORMAL_UP);

			if (gFollowerState.inProgress && !gEventObjects[followerObjId].invisible)
			{
				u8 newState = DetermineFollowerState(&gEventObjects[followerObjId], MOVEMENT_ACTION_WALK_NORMAL_UP,
													DetermineFollowerDirection(&gEventObjects[playerObjId], &gEventObjects[followerObjId]));
				EventObjectClearHeldMovementIfActive(&gEventObjects[followerObjId]);
				EventObjectSetHeldMovement(&gEventObjects[followerObjId], newState);
			}

			#ifdef SHRINK_PLAYER_THROUGH_DOOR
			struct Sprite* sprite = &gSprites[gEventObjects[playerObjId].spriteId];
			sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
			sprite->affineAnims = sSpriteAffineAnimTable_ShrinkPlayerAtDoor;
			CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
			InitSpriteAffineAnim(sprite);
			#endif

			task->data[0] = 2;
		}
		break;
	case 2:
		FaceFollowerNorthWhenIdle(followerObjId);
		if (walkrun_is_standing_still())
		{
			if (!gFollowerState.inProgress || gEventObjects[followerObjId].invisible) //Don't close door on follower
				task->data[1] = FieldAnimateDoorClose(*x, *y - 1);
			EventObjectClearHeldMovementIfFinished(&gEventObjects[playerObjId]);
			SetPlayerVisibility(0); //sub_80AF0F4
			task->data[0] = 3;
		}
		break;
	case 3:
		FaceFollowerNorthWhenIdle(followerObjId);
		if (task->data[1] < 0 || gTasks[task->data[1]].isActive != TRUE)
		{
			task->data[0] = 4;
		}
		break;
	case 4:
		if (gFollowerState.inProgress)
		{
			EventObjectClearHeldMovementIfActive(&gEventObjects[followerObjId]);
			EventObjectSetHeldMovement(&gEventObjects[followerObjId], MOVEMENT_ACTION_WALK_NORMAL_UP);
			UpdateFollowerMonSprite();
			#ifdef SHRINK_PLAYER_THROUGH_DOOR
			struct Sprite* sprite = &gSprites[gEventObjects[followerObjId].spriteId];
			sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
			sprite->affineAnims = sSpriteAffineAnimTable_ShrinkPlayerAtDoor;
			CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
			InitSpriteAffineAnim(sprite);
			#endif
		}

		TryFadeOutOldMapMusic();
		WarpFadeScreen();
		PlayRainStoppingSoundEffect();
		task->data[0] = 0;
		task->func = (void*) 0x807E719;
		break;
	case 5:
		TryFadeOutOldMapMusic();
		PlayRainStoppingSoundEffect();
		task->data[0] = 0;
		task->func = (void*) 0x807E719;
		break;
	}
}

void Task_PlayerExitDoor(u8 taskId)
{
	struct Task * task = &gTasks[taskId];
	s16 *x = &task->data[2];
	s16 *y = &task->data[3];

	switch (task->data[0])
	{
		case 0:
			SetPlayerVisibility(FALSE);
			FreezeEventObjects();
			DoOutwardBarnDoorWipe();
			FadeInFromWhite();
			++task->data[0];
			break;
		case 1:
			task->data[15]++;
			if (task->data[15] == 25)
			{
				PlayerGetDestCoords(x, y);
				PlaySE(GetDoorSoundEffect(*x, *y));
				FieldAnimateDoorOpen(*x, *y);
				++task->data[0];
			}
			break;
		case 2:
			if (!FieldIsDoorAnimationRunning())
			{
				PlayerGetDestCoords(&task->data[12], &task->data[13]);
				SetPlayerVisibility(TRUE);
				EventObjectSetHeldMovement(&gEventObjects[GetEventObjectIdByLocalIdAndMap(EVENT_OBJ_ID_PLAYER, 0, 0)], MOVEMENT_ACTION_WALK_NORMAL_DOWN);
				++task->data[0];

				#ifdef SHRINK_PLAYER_THROUGH_DOOR
				u8 playerObjId = gPlayerAvatar->eventObjectId;
				struct Sprite* sprite = &gSprites[gEventObjects[playerObjId].spriteId];
				sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
				sprite->affineAnims = sSpriteAffineAnimTable_GrowPlayerFromDoor;
				CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
				InitSpriteAffineAnim(sprite);
				u8 newTaskId = CreateTask(Task_DestroyEventObjSpriteMatrixOnAffineAnimCompletion, 0xFF);
				if (newTaskId != 0xFF)
					gTasks[newTaskId].data[0] = playerObjId;
				#endif
			}
			break;
		case 3:
			task->data[14]++;
			if (task->data[14] == 14)
			{
				FieldAnimateDoorClose(task->data[12], task->data[13]);
				++task->data[0];
			}
			break;
		case 4:
			if (FieldFadeTransitionBackgroundEffectIsFinished() && !FieldIsDoorAnimationRunning()
			&& walkrun_is_standing_still() && !FuncIsActiveTask(Task_BarnDoorWipe))
			{
				EventObjectClearHeldMovementIfFinished(&gEventObjects[GetEventObjectIdByLocalIdAndMap(EVENT_OBJ_ID_PLAYER, 0, 0)]);
				++task->data[0];
			}
			break;
		case 5:
			#ifdef FOLLOWING_POKEMON
			if (IsFollowerPokemon())
 			{
				if (gFollowerState.objId < MAP_OBJECTS_COUNT)
				{
					gEventObjects[gFollowerState.objId].localId = DEFAULT_FOLLOWER_LOCAL_ID;
					UpdateFollowerMonSprite();
				}
 			}
	        #endif
			FollowMe_SetIndicatorToComeOutDoor();
			FollowMe_WarpSetEnd();
			UnfreezeEventObjects();
			ScriptContext2_Disable();
			DestroyTask(taskId);
			break;
	}
}

static u8 GetPlayerFaceToDoorDirection(struct EventObject* player, struct EventObject* follower)
{
	s16 delta_x = player->currentCoords.x - follower->currentCoords.x;

	if (delta_x < 0)
		return DIR_EAST;
	else if (delta_x > 0)
		return DIR_WEST;

	return DIR_NORTH;
}

static void Task_FollowerOutOfDoor(u8 taskId)
{
	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
	struct Task *task = &gTasks[taskId];
	s16 x = task->data[2];
	s16 y = task->data[3];

	if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_DASH)
	&& EventObjectClearHeldMovementIfFinished(player))
		SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_ON_FOOT); //Temporarily stop running

	if (EventObjectClearHeldMovementIfFinished(player))
		EventObjectTurn(player, GetPlayerFaceToDoorDirection(player, follower)); //The player should face towards the follow as the exit the door

	switch (task->data[0]) {
		case 0:
			FreezeEventObjects();
			PlaySE(GetDoorSoundEffect(x, y));
			gTasks[taskId].data[1] = FieldAnimateDoorOpen(follower->currentCoords.x, follower->currentCoords.y);
			task->data[0] = 1;
			break;
		case 1:
			if (task->data[1] < 0 || gTasks[task->data[1]].isActive != TRUE) //Door isn't still opening
			{
				follower->invisible = FALSE;
				#ifdef OW_SHADOWS
				SetEventObjectShadowVisibility(follower, FALSE);
				#endif
				EventObjectTurn(follower, DIR_SOUTH); //The follower should be facing down when it comes out the door
				ChangeFollowerPalette();
				EventObjectSetHeldMovement(follower, MOVEMENT_ACTION_WALK_NORMAL_DOWN);
				task->data[0] = 2;

				#ifdef SHRINK_PLAYER_THROUGH_DOOR
				struct Sprite* sprite = &gSprites[follower->spriteId];
				sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
				sprite->affineAnims = sSpriteAffineAnimTable_GrowPlayerFromDoor;
				CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
				InitSpriteAffineAnim(sprite);
				u8 newTaskId = CreateTask(Task_DestroyEventObjSpriteMatrixOnAffineAnimCompletion, 0xFF);
				if (newTaskId != 0xFF)
					gTasks[newTaskId].data[0] = GetFollowerMapObjId();
				#endif
			}
			break;
		case 2:
			if (EventObjectClearHeldMovementIfFinished(follower))
			{
				task->data[1] = FieldAnimateDoorClose(x, y);
				task->data[0] = 3;
			}
			break;
		case 3:
			if (task->data[1] < 0 || gTasks[task->data[1]].isActive != TRUE) //Door is closed
			{
				UnfreezeEventObjects();
				task->data[0] = 4;
			}
			break;
		case 4:
			FollowMe_HandleSprite();
			gFollowerState.comeOutDoorStairs = FALSE;
			SuppressFollowerFacingSync(player); //The player turned to look at the follower, the follower keeps facing down
			gPlayerAvatar->preventStep = FALSE; //Player can move again
			DestroyTask(taskId);
		break;
	}
}

void StairsMoveFollower(void)
{
	if (!gFollowerState.inProgress)
		return;

	if (!FuncIsActiveTask(Task_FollowerHandleIndoorStairs) && gFollowerState.comeOutDoorStairs != 2)
		CreateTask(Task_FollowerHandleIndoorStairs, 1);
}

void FollowMe_HidePlayerShadowForStairs(void)
{
	#ifdef OW_SHADOWS
	struct EventObject *player = &gEventObjects[gPlayerAvatar->eventObjectId];

	if (player->hasShadow)
	{
		player->hasShadow = FALSE;
		SetEventObjectShadowVisibility(player, TRUE);
	}
	#endif
}

static void Task_FollowerHandleIndoorStairs(u8 taskId)
{
	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
	struct Task *task = &gTasks[taskId];

	switch (task->data[0]) {
		case 0:
			gFollowerState.comeOutDoorStairs = 2; //So the task doesn't get created more than once
			EventObjectClearHeldMovementIfActive(follower);
			EventObjectSetHeldMovement(follower, DetermineFollowerState(follower, MOVEMENT_ACTION_WALK_NORMAL_DOWN, DetermineFollowerDirection(player, follower)));
			task->data[0]++;
			break;
		case 1:
			if (EventObjectClearHeldMovementIfFinished(follower))
			{
				EventObjectSetHeldMovement(follower, DetermineFollowerState(follower, MOVEMENT_ACTION_WALK_SLOWEST_DOWN, player->movementDirection));
				DestroyTask(taskId);
			}
			break;
	}
}

void EscalatorMoveFollower(u8 movementType)
{
	if (!gFollowerState.inProgress)
		return;

	u8 taskId = CreateTask(Task_FollowerHandleEscalator, 1);
	gTasks[taskId].data[1] = movementType;
}

static void Task_FollowerHandleEscalator(u8 taskId)
{
	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
	EventObjectClearHeldMovementIfActive(follower);
	EventObjectSetHeldMovement(follower, DetermineFollowerState(follower, MOVEMENT_ACTION_WALK_SLOWEST_DOWN, DetermineFollowerDirection(player, follower)));
	DestroyTask(taskId);
}

void EscalatorMoveFollowerFinish(void)
{
	if (!gFollowerState.inProgress)
		return;

	CreateTask(Task_FollowerHandleEscalatorFinish, 1);
}

static void Task_FollowerHandleEscalatorFinish(u8 taskId)
{
	s16 x, y;
	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
	struct Sprite* sprite = &gSprites[follower->spriteId];
	struct Task *task = &gTasks[taskId];

	switch (task->data[0]) {
		case 0:
			MoveEventObjectToMapCoords(follower, player->currentCoords.x, player->currentCoords.y);
			PlayerGetDestCoords(&x, &y);
			task->data[2] = MapGridGetMetatileBehaviorAt(x, y);
			task->data[7] = 0;
			task->data[0]++;
			break;
		case 1:
			if (task->data[7]++ < 0x20) //Wait half a second before revealing the follower
				break;

			task->data[0]++;
			task->data[1] = 16;
			CalculateFollowerEscalatorTrajectoryUp(task);
			gFollowerState.warpEnd = 0;
			gPlayerAvatar->preventStep = TRUE;
			EventObjectSetHeldMovement(follower, GetFaceDirectionMovementAction(DIR_EAST));
			if (task->data[2] == 0x6b)
				task->data[0] = 4;
			break;
		case 2:
			follower->invisible = FALSE;
#ifdef OW_SHADOWS
			SetEventObjectShadowVisibility(follower, FALSE);
#endif
			CalculateFollowerEscalatorTrajectoryDown(task);
			task->data[0]++;
			break;
		case 3:
			CalculateFollowerEscalatorTrajectoryDown(task);
			task->data[2]++;
			if (task->data[2] & 1)
			{
				task->data[1]--;
			}

			if (task->data[1] == 0)
			{
				sprite->pos2.x = 0;
				sprite->pos2.y = 0;
				task->data[0] = 6;
			}
			break;
		case 4:
			follower->invisible = FALSE;
#ifdef OW_SHADOWS
			SetEventObjectShadowVisibility(follower, FALSE);
#endif
			CalculateFollowerEscalatorTrajectoryUp(task);
			task->data[0]++;
			break;
		case 5:
			CalculateFollowerEscalatorTrajectoryUp(task);
			task->data[2]++;
			if (task->data[2] & 1)
			{
				task->data[1]--;
			}

			if (task->data[1] == 0)
			{
				sprite->pos2.x = 0;
				sprite->pos2.y = 0;
				task->data[0]++;
			}
			break;
		case 6:
			if (EventObjectClearHeldMovementIfFinished(follower))
			{
				gPlayerAvatar->preventStep = FALSE;
				DestroyTask(taskId);
			}
	}
}

static void CalculateFollowerEscalatorTrajectoryDown(struct Task *task)
{
	struct Sprite* sprite = &gSprites[gEventObjects[GetFollowerMapObjId()].spriteId];
	sprite->pos2.x = Cosine(0x84, task->data[1]);
	sprite->pos2.y = Sine(0x94, task->data[1]);
}

static void CalculateFollowerEscalatorTrajectoryUp(struct Task *task)
{
	struct Sprite* sprite = &gSprites[gEventObjects[GetFollowerMapObjId()].spriteId];
	sprite->pos2.x = Cosine(0x7c, task->data[1]);
	sprite->pos2.y = Sine(0x76, task->data[1]);
}

void FollowMe_HandleBike(void)
{
	if (gFollowerState.currentSprite == FOLLOWER_SPRITE_INDEX_SURF) //Follower is surfing
		return; //Sprite will automatically be adjusted when they finish surfing

	if (gPlayerAvatar->flags & PLAYER_AVATAR_FLAG_BIKE
	&& gFollowerState.flags & FOLLOWER_FLAG_CAN_BIKE
	&& gFollowerState.comeOutDoorStairs != 1) //Coming out door
		SetFollowerSprite(FOLLOWER_SPRITE_INDEX_BIKE); //Bike on
	else
		SetFollowerSprite(FOLLOWER_SPRITE_INDEX_NORMAL);
}

void FollowMe_HandleSprite(void)
{
	if (gPlayerAvatar->flags & PLAYER_AVATAR_FLAG_BIKE
	&& gFollowerState.flags & FOLLOWER_FLAG_CAN_BIKE)
		SetFollowerSprite(FOLLOWER_SPRITE_INDEX_BIKE);
	else if (gMapHeader.mapType == MAP_TYPE_UNDERWATER)
		TryUpdateFollowerSpriteUnderwater();
	else
		SetFollowerSprite(FOLLOWER_SPRITE_INDEX_NORMAL);
}

static void SetFollowerSprite(u8 spriteIndex)
{
	if (!gFollowerState.inProgress)
		return;

	if (gFollowerState.currentSprite == spriteIndex)
		return;

	//Save sprite
	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
	gFollowerState.currentSprite = spriteIndex;
	u8 oldSpriteId = follower->spriteId;
	u16 newGraphicsId = GetFollowerSprite();

	//Reload the entire event object.
	//It would usually be enough just to change the sprite Id, but if the original
	//sprite and the new sprite have different palettes, the palette would need to
	//be reloaded.
	struct EventObject backupFollower = *follower;
	backupFollower.graphicsIdLowerByte = newGraphicsId & 0xFF;
	backupFollower.graphicsIdUpperByte = newGraphicsId >> 8;
	DestroySprite(&gSprites[oldSpriteId]);
	RemoveEventObject(&gEventObjects[GetFollowerMapObjId()]);

	struct EventObjectTemplate clone;
	if (IsFollowerPokemon())
	{
		clone = (struct EventObjectTemplate)
		{
			.localId = DEFAULT_FOLLOWER_LOCAL_ID,
			.graphicsIdLowerByte = newGraphicsId & 0xFF,
			.graphicsIdUpperByte = newGraphicsId >> 8,
			.x = backupFollower.currentCoords.x - 7,
			.y = backupFollower.currentCoords.y - 7,
			.elevation = backupFollower.currentElevation,
			.movementType = 0,
			.script = EventScript_FollowerMon,
		};
	}
	else
	{
		clone = *GetEventObjectTemplateByLocalIdAndMap(gFollowerState.map.id, gFollowerState.map.number, gFollowerState.map.group);
	}
	clone.graphicsIdLowerByte = newGraphicsId & 0xFF;
	clone.graphicsIdUpperByte = newGraphicsId >> 8;
	gFollowerState.objId = TrySpawnEventObjectTemplate(&clone, gSaveBlock1->location.mapNum, gSaveBlock1->location.mapGroup, clone.x, clone.y);
	if (gFollowerState.objId == EVENT_OBJECTS_COUNT)
	{
		gFollowerState.inProgress = FALSE;
		return;
	}

	follower = &gEventObjects[GetFollowerMapObjId()];
	u8 newSpriteId = follower->spriteId;
	*follower = backupFollower;
	follower->spriteId = newSpriteId;
	MoveEventObjectToMapCoords(follower, follower->currentCoords.x, follower->currentCoords.y);
	EventObjectTurn(follower, follower->facingDirection);
}

void FollowMe_WarpSetEnd(void)
{
	FOLLOWER_SAVED_VALID = 0; //The saved tile belongs to the map the player just left

	if (!gFollowerState.inProgress)
		return;

	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
	struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];

	gFollowerState.warpEnd = 1;
	sPlayerWasMoving = FALSE; //The follower is placed facing the player below, so there is nothing left to sync
	sLastSyncedPlayerDir = player->facingDirection;
	sFacingSyncSuppressed = FALSE;
	PlayerLogCoordinates(player);

	//Only step the follower "into the doorway" if that tile can actually be stood on.
	//Otherwise (cave exits, ladders, warps next to cliffs...) it ends up inside a wall.
	s16 toY = player->currentCoords.y;
	#if FOLLOWER_FIX_DOOR_Y
	if (gFollowerState.comeOutDoorStairs == 1
	&& !MapGridIsImpassableAt(player->currentCoords.x, player->currentCoords.y - 1))
		toY = player->currentCoords.y - 1;
	#else
	if (gFollowerState.comeOutDoorStairs == 1)
		toY = player->currentCoords.y - 1; //Original CFRU: Task_FollowerOutOfDoor expects the follower in the doorway
	#endif
	MoveEventObjectToMapCoords(follower, player->currentCoords.x, toY);

	follower->facingDirection = player->facingDirection;
	follower->movementDirection = player->movementDirection;
}

bool8 IsFollowerAtCoords(s16 x, s16 y)
{
	if (gFollowerState.inProgress)
	{
		struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];

		return follower->currentCoords.x == x
			&& follower->currentCoords.y == y;
	}

	return FALSE;
}

void CreateFollowerAvatar(void)
{
	struct EventObject* player;
	struct EventObjectTemplate clone;

	if (!gFollowerState.inProgress)
		return;

	FollowerMon_EnsureEffectsTask();

	player = &gEventObjects[gPlayerAvatar->eventObjectId];
	if (IsFollowerPokemon())
	{
		clone = (struct EventObjectTemplate)
		{
			.localId = DEFAULT_FOLLOWER_LOCAL_ID,
			.graphicsIdLowerByte = GetFollowerSprite() & 0xFF,
			.graphicsIdUpperByte = GetFollowerSprite() >> 8,
			.x = player->currentCoords.x - 7,
			.y = player->currentCoords.y - 7,
			.elevation = player->currentElevation,
			.movementType = MOVEMENT_TYPE_FACE_DOWN,
			.script = EventScript_FollowerMon,
		};
	}
	else
	{
		clone = *GetEventObjectTemplateByLocalIdAndMap(gFollowerState.map.id, gFollowerState.map.number, gFollowerState.map.group);
	}

	clone.graphicsIdLowerByte = GetFollowerSprite() & 0xFF;
	clone.graphicsIdUpperByte = GetFollowerSprite() >> 8;
	clone.x = player->currentCoords.x - 7;
	clone.y = player->currentCoords.y - 7;
	clone.movementType = 0; //Doesn't get to move on its own

	switch (GetPlayerFacing()) {
		case DIR_NORTH:
			clone.movementType = MOVEMENT_TYPE_FACE_UP;
			break;
		case DIR_WEST:
			clone.movementType = MOVEMENT_TYPE_FACE_LEFT;
			break;
		case DIR_EAST:
			clone.movementType = MOVEMENT_TYPE_FACE_RIGHT;
			break;
	}

	// Create NPC and store ID
	gFollowerState.objId = TrySpawnEventObjectTemplate(&clone, gSaveBlock1->location.mapNum, gSaveBlock1->location.mapGroup, clone.x, clone.y);
	if (gFollowerState.objId == EVENT_OBJECTS_COUNT)
	{
		gFollowerState.inProgress = FALSE; //Cancel the following because couldn't load sprite
		return;
	}

	if (gMapHeader.mapType == MAP_TYPE_UNDERWATER)
		gFollowerState.createSurfBlob = SURF_BLOB_STATE_NONE;

	gEventObjects[gFollowerState.objId].invisible = TRUE;
}

static void TurnNPCIntoFollower(u8 localId, u8 followerFlags)
{
	struct EventObject* follower;

	if (gFollowerState.inProgress)
		return; //Only 1 NPC following at a time

	for (u8 eventObjId = 0; eventObjId < MAP_OBJECTS_COUNT; ++eventObjId) //For each NPC on the map
	{
		if (!gEventObjects[eventObjId].active || gEventObjects[eventObjId].isPlayer)
			continue;

		if (gEventObjects[eventObjId].localId == localId)
		{
			// Always use the standard Pokémon follower capabilities.  In particular,
			// do not inherit HAS_RUNNING_FRAMES from setup values such as 0xFD.
			if (localId == DEFAULT_FOLLOWER_LOCAL_ID)
				followerFlags = FOLLOWER_FLAG_CAN_BIKE
							| FOLLOWER_FLAG_CAN_LEAVE_ROUTE
							| FOLLOWER_FLAG_CAN_SURF
							| FOLLOWER_FLAG_CAN_WATERFALL
							| FOLLOWER_FLAG_CAN_DIVE
							| FOLLOWER_FLAG_CAN_ROCK_CLIMB; // 0x7E

			follower = &gEventObjects[eventObjId];
			follower->movementType = 0; //Doesn't get to move on its own anymore
			gSprites[follower->spriteId].callback = (void*) 0x805FFB5; //MovementType_None
			Overworld_SetEventObjTemplateMovementType(localId, 0);
			const u8* script = GetEventObjectScriptPointerByEventObjectId(eventObjId);
			u16 flag = GetEventObjectTemplateByLocalIdAndMap(follower->localId, follower->mapNum, follower->mapGroup)->flagId;
			//gEventObjects[eventObjId].localId = gEventObjects[eventObjId].localId;

			gFollowerState.inProgress = TRUE;
			gFollowerState.objId = eventObjId;
			gFollowerState.gfxId = GetEventObjectGraphicsId(follower);
			gFollowerState.map.id = gEventObjects[eventObjId].localId;
			gFollowerState.map.number = gSaveBlock1->location.mapNum;
			gFollowerState.map.group = gSaveBlock1->location.mapGroup;
			if (localId == DEFAULT_FOLLOWER_LOCAL_ID)
			gFollowerState.script = EventScript_FollowerMon;
			else
			gFollowerState.script = script;
			gFollowerState.flag = flag;
			gFollowerState.flags = followerFlags;
			gFollowerState.createSurfBlob = SURF_BLOB_STATE_NONE;
			gFollowerState.comeOutDoorStairs = FALSE;

			if (!(gFollowerState.flags & FOLLOWER_FLAG_CAN_BIKE) //Follower can't bike
			&&  TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_BIKE)) //Player on bike
				SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_ON_FOOT); //Dismmount Bike
		}
	}
}

//@Details: Sets up the follow me feature.
//@Input:	Var8000 - Local id or var containing local id of NPC to start following player.
//			Var8001 - Follower flags.
void sp0D1_SetUpFollowerSprite(void)
{
	if (IsFollowerPokemon())
	{
		CreateFollowerMonObject();
		TurnNPCIntoFollower(DEFAULT_FOLLOWER_LOCAL_ID, Var8001);
		TurnFollowerMonToPlayer();
		CreateSparkleSprite();
	}
	else
	{
		TurnNPCIntoFollower(VarGet(Var8000), Var8001);
	}
}

//@Details: Ends the follow me feature.
void sp0D2_DestroyFollowerSprite(void)
{
	if (gFollowerState.inProgress)
	{
		RemoveEventObject(&gEventObjects[gFollowerState.objId]);
		FlagSet(gFollowerState.flag);
		gFollowerState.inProgress = FALSE;
	}
}

//@Details: Faces the player and the follower sprite towards each other.
void sp0D3_FaceFollowerSprite(void)
{
	if (gFollowerState.inProgress)
	{
		u8 playerDirection, followerDirection;
		struct EventObject* player, *follower;

		player = &gEventObjects[gPlayerAvatar->eventObjectId];
		follower = &gEventObjects[gFollowerState.objId];
		playerDirection = DetermineFollowerDirection(player, follower);
		followerDirection = playerDirection;

		//Flip direction
		switch (playerDirection) {
			case DIR_NORTH:
				playerDirection = DIR_SOUTH;
				followerDirection = DIR_NORTH;
				break;
			case DIR_SOUTH:
				playerDirection = DIR_NORTH;
				followerDirection = DIR_SOUTH;
				break;
			case DIR_WEST:
				playerDirection = DIR_EAST;
				followerDirection = DIR_WEST;
				break;
			case DIR_EAST:
				playerDirection = DIR_WEST;
				followerDirection = DIR_EAST;
				break;
		}

		EventObjectTurn(player, playerDirection);
		EventObjectTurn(follower, followerDirection);
		SuppressFollowerFacingSync(player); //They now face each other on purpose
	}
}

//@Details: Checks if the player is being followed.
//@Returns: LastResult: 0 if the Player isn't being followed. 1 otherwise.
void sp0E1_DoesPlayerHaveFollower(void)
{
	gSpecialVar_LastResult = gFollowerState.inProgress;
}

bool8 ShouldFollowerIgnoreActiveScript(void)
{
	#ifdef FLAG_FOLLOWER_IGNORE_ACTIVE_SCRIPT
	return FlagGet(FLAG_FOLLOWER_IGNORE_ACTIVE_SCRIPT);
	#else
	return FALSE;
	#endif
}

void TryAttachFollowerToPlayer(void)
{
	if (gFollowerState.inProgress)
	{
		//Keep the follow close by while its hidden to prevent it from going too far out of view
		struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
		struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
		MoveEventObjectToMapCoords(follower, player->currentCoords.x, player->currentCoords.y);
	}
}

void UpdateFollowerMonSprite(void)
{
	u16 followerMonGfx = GetFollowerMonSprite();

    if (followerMonGfx == 0)
        return;

    gFollowerState.gfxId = followerMonGfx;
    struct EventObject* follower = &gEventObjects[GetFollowerMapObjId()];
    u8 oldSpriteId = follower->spriteId;
    u16 newGraphicsId = GetFollowerSprite();

    struct EventObject backupFollower = *follower;
    backupFollower.graphicsIdLowerByte = newGraphicsId & 0xFF;
    backupFollower.graphicsIdUpperByte = newGraphicsId >> 8;
    DestroySprite(&gSprites[oldSpriteId]);
    RemoveEventObject(&gEventObjects[GetFollowerMapObjId()]);

    struct EventObjectTemplate clone =
    {
        .localId = DEFAULT_FOLLOWER_LOCAL_ID,
        .graphicsIdLowerByte = newGraphicsId & 0xFF,
        .graphicsIdUpperByte = newGraphicsId >> 8,
        .x = backupFollower.currentCoords.x - 7,
        .y = backupFollower.currentCoords.y - 7,
        .elevation = backupFollower.currentElevation,
        .movementType = 0,
        .script = EventScript_FollowerMon,
    };
    gFollowerState.objId = TrySpawnEventObjectTemplate(&clone, gSaveBlock1->location.mapNum, gSaveBlock1->location.mapGroup, clone.x, clone.y);

    if (gFollowerState.objId == EVENT_OBJECTS_COUNT)
    {
        gFollowerState.inProgress = FALSE;
        return;
    }

    follower = &gEventObjects[GetFollowerMapObjId()];
    u8 newSpriteId = follower->spriteId;
    *follower = backupFollower;
    follower->spriteId = newSpriteId;
    MoveEventObjectToMapCoords(follower, follower->currentCoords.x, follower->currentCoords.y);
    EventObjectTurn(follower, follower->facingDirection);
}
void FixFollowerMonLocalIdAfterWarp(void)
{
	if (IsFollowerPokemon())
	{
	   if (gFollowerState.objId < MAP_OBJECTS_COUNT)
	   {
	   gEventObjects[gFollowerState.objId].localId = DEFAULT_FOLLOWER_LOCAL_ID;
	   }
	}
}
//The saved tile may only be used on the map it was saved on. Without this check a tile saved before a battle/menu
//that was never consumed (player on water, no follower sprite...) is applied to the NEXT map after a warp,
//which puts the follower somewhere random in front of the player.
bool8 FollowerSavedTileUsable(void)
{
    return FOLLOWER_FIX_SAVED_TILE && FOLLOWER_SAVED_VALID
        && FOLLOWER_SAVED_MAP_GROUP == gSaveBlock1->location.mapGroup
        && FOLLOWER_SAVED_MAP_NUM == gSaveBlock1->location.mapNum;
}

void FollowMe_SyncFacingWithPlayer(void)
{
	if (!gFollowerState.inProgress || !IsFollowerPokemon() || gFollowerState.objId >= MAP_OBJECTS_COUNT)
		return;

	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
	struct EventObject* follower = &gEventObjects[gFollowerState.objId];

	if (!gPlayerAvatar->preventStep && (gMain.heldKeys & DPAD_ANY))
		sFacingSyncSuppressed = FALSE; //The player is in control again

	if (gPlayerAvatar->tileTransitionState != T_NOT_MOVING || IsObjectMidHeldMovement(player))
	{
		sPlayerWasMoving = TRUE;
		return;
	}

	if (sFacingSyncSuppressed)
		return;

	u8 dir = player->facingDirection;
	if (dir < DIR_SOUTH || dir > DIR_EAST)
		return;

	if (!sPlayerWasMoving && dir == sLastSyncedPlayerDir)
		return;

	if (!follower->active || follower->invisible || IsObjectMidHeldMovement(follower)
	|| gPlayerAvatar->preventStep || gFollowerState.warpEnd || gFollowerState.comeOutDoorStairs
	|| gFollowerState.createSurfBlob != SURF_BLOB_STATE_NONE)
		return; //Try again next frame

	if (follower->heldMovementActive)
		EventObjectClearHeldMovementIfFinished(follower); //Its last step is done, free it up so the turn below can run

	sPlayerWasMoving = FALSE;
	sLastSyncedPlayerDir = dir;

	//If the player is facing towards the follower, the follower turns to face the player.
	//Otherwise it just copies the player's facing direction like before.
	u8 followerDir = dir;
	switch (dir) {
		case DIR_SOUTH:
			if (follower->currentCoords.x == player->currentCoords.x && follower->currentCoords.y > player->currentCoords.y)
				followerDir = DIR_NORTH;
			break;
		case DIR_NORTH:
			if (follower->currentCoords.x == player->currentCoords.x && follower->currentCoords.y < player->currentCoords.y)
				followerDir = DIR_SOUTH;
			break;
		case DIR_WEST:
			if (follower->currentCoords.y == player->currentCoords.y && follower->currentCoords.x < player->currentCoords.x)
				followerDir = DIR_EAST;
			break;
		case DIR_EAST:
			if (follower->currentCoords.y == player->currentCoords.y && follower->currentCoords.x > player->currentCoords.x)
				followerDir = DIR_WEST;
			break;
	}

	if (follower->facingDirection != followerDir)
		EventObjectTurn(follower, followerDir);
}

void RemoveFollowerBeforeBattle(void)
{
    FOLLOWER_SAVED_VALID = 0;

    if (gFollowerState.inProgress)
    {
        if (IsFollowerPokemon() && gFollowerState.objId < MAP_OBJECTS_COUNT)
        {
            //Remember where it stood so it can come back to the same tile after the battle/menu
            struct EventObject* follower = &gEventObjects[gFollowerState.objId];
            FOLLOWER_SAVED_X = follower->currentCoords.x;
            FOLLOWER_SAVED_Y = follower->currentCoords.y;
            FOLLOWER_SAVED_DIR = follower->facingDirection;
            FOLLOWER_SAVED_MAP_GROUP = gSaveBlock1->location.mapGroup;
            FOLLOWER_SAVED_MAP_NUM = gSaveBlock1->location.mapNum;
            FOLLOWER_SAVED_VALID = 1;
        }

        HideFollowerInternal(FALSE); // handles sparkle/surf blob. No ball effect: the screen is fading out
        gEventObjects[gFollowerState.objId].active = FALSE;
        gFollowerState.inProgress = FALSE;
    }
}

//Hide the follower (with its Poke Ball effect) and take it out of the world until UpdateAutomaticFollowerMon brings it back.
//Used when the player leaves the map with Fly / Dig / Teleport and while a Pokemon Center nurse heals the party.
void FollowMe_RemoveFollowerWithEffect(void)
{
	if (gFollowerState.inProgress && IsFollowerPokemon() && gFollowerState.objId < MAP_OBJECTS_COUNT)
	{
		FOLLOWER_SAVED_VALID = 0; //No saved tile: it comes back behind the player (after healing / on the new map)
		HideFollower(); //Plays the ball effect at the follower's position first
		RemoveEventObject(&gEventObjects[gFollowerState.objId]); //Destroys the sprite too. Only clearing `active` (fine before a map reload) left the
		                                                         //old sprite on screen as a "garbage follower" after the nurse scene.
		gFollowerState.inProgress = FALSE;
	}
}

void RestoreFollowerAfterBattle(void)
{
	FollowerMon_EnsureEffectsTask(); //Must exist when a Fly / Dig / Teleport effect starts right after the menu closes
	UpdateAutomaticFollowerMon();
	if (!IsFollowerPokemon())
		FOLLOWER_SAVED_VALID = 0; //Nothing to restore, don't leave the tile around for a later spawn
	if (IsFollowerPokemon())
	{
		if (MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(
            gEventObjects[gPlayerAvatar->eventObjectId].currentCoords.x,
            gEventObjects[gPlayerAvatar->eventObjectId].currentCoords.y)))
        {
            // Player still on water, keep FLAG_FOLLOWER_WAS_SURFING set
            FOLLOWER_SAVED_VALID = 0;
            return;
        }
		FlagClear(FLAG_FOLLOWER_WAS_SURFING);
		CreateFollowerMonObject();
		FollowerMon_ShowAfterFade(); //Stays hidden until the screen has faded in, then pops out (no fade running: shows at once)
		gEventObjects[gFollowerState.objId].localId = DEFAULT_FOLLOWER_LOCAL_ID;
		gFollowerState.inProgress = TRUE;
		gEventObjects[gFollowerState.objId].active = TRUE;
		if (FollowerSavedTileUsable())
		{
			EventObjectTurn(&gEventObjects[gFollowerState.objId], FOLLOWER_SAVED_DIR); //Face the way it was facing
		}
		FOLLOWER_SAVED_VALID = 0;
		// The follower is recreated with its normal palette when returning from
		// menus. Apply the party lead's palette now that the sprite is active,
		// rather than waiting until the Start Menu is closed.
		ChangeFollowerPalette();
	}
}

void RestoreFollowerAfterMenu(void)
{
	RestoreFollowerAfterBattle(); //The follower pops out of its ball once the screen has faded in
}

void UpdateAutomaticFollowerMon(void)
{
#ifdef ENABLE_FOLLOWER_POKEMON
	u16 followerMonGfx = GetFollowerMonSprite();

	// Never replace a scripted NPC follower.
	if (gFollowerState.inProgress && !IsFollowerPokemon())
		return;

	if (followerMonGfx == 0)
	{
		if (IsFollowerPokemon())
		{
			RemoveEventObject(&gEventObjects[gFollowerState.objId]);
			gFollowerState.inProgress = FALSE;
		}
		return;
	}

	EnsureFollowerTriggerScriptTask();
	FollowerMon_EnsureEffectsTask();
	if (MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(
		gEventObjects[gPlayerAvatar->eventObjectId].currentCoords.x,
		gEventObjects[gPlayerAvatar->eventObjectId].currentCoords.y)))
	{
		FlagSet(FLAG_FOLLOWER_WAS_SURFING);
		return;
	}
	FlagClear(FLAG_FOLLOWER_WAS_SURFING);

	if (!gFollowerState.inProgress)
	{
		CreateFollowerMonObject();
		TurnNPCIntoFollower(DEFAULT_FOLLOWER_LOCAL_ID, 0xFD);
		if (gFollowerState.inProgress)
		{
			TurnFollowerMonToPlayer();
			TryCreateFollowerSparkle();
#ifdef OW_SHADOWS
			EnsureEventObjectShadow(&gEventObjects[gFollowerState.objId]);
#endif
		}
	}
	else if (gFollowerState.gfxId != followerMonGfx)
	{
		UpdateFollowerMonSprite();
		ChangeFollowerPalette();
	}
#ifdef OW_SHADOWS
	else if (IsFollowerPokemon() && gFollowerState.objId < MAP_OBJECTS_COUNT
	&& !gEventObjects[gFollowerState.objId].invisible)
		EnsureEventObjectShadow(&gEventObjects[gFollowerState.objId]);
#endif
#endif
}

#ifdef ENABLE_FOLLOWER_POKEMON
static void EnsureFollowerTriggerScriptTask(void)
{
	if (FindTaskIdByFunc(Task_HandleFollowerTriggerScript) == 0xFF)
		CreateTask(Task_HandleFollowerTriggerScript, 0xFF);
}

static void Task_HandleFollowerTriggerScript(u8 taskId)
{
	struct Task *task = &gTasks[taskId];
	struct MapPosition position;

	if (!IsFollowerPokemon()
	 || gFollowerState.objId >= MAP_OBJECTS_COUNT)
	{
		task->data[0] = FALSE;
		return;
	}

	if (!task->data[0])
	{
		if (!gEventObjects[gFollowerState.objId].invisible
		 && (ScriptContext1_IsScriptSetUp() || ScriptContext2_IsEnabled()))
		{
			GetPlayerPosition(&position);
			if (GetCoordEventScriptAtPosition(&gMapHeader, position.x - 7, position.y - 7, position.height) != NULL)
			{
				task->data[1] = gSaveBlock1->location.mapGroup;
				task->data[2] = gSaveBlock1->location.mapNum;
				HideFollower();
				task->data[0] = TRUE;
			}
		}
		return;
	}

	// A warp owns follower visibility on the destination map.
	if (task->data[1] != gSaveBlock1->location.mapGroup
	 || task->data[2] != gSaveBlock1->location.mapNum)
	{
		task->data[0] = FALSE;
		return;
	}

	if (!ScriptContext1_IsScriptSetUp() && !ScriptContext2_IsEnabled())
	{
		if (gFollowerState.inProgress
		 && gFollowerState.objId < MAP_OBJECTS_COUNT
		 && gEventObjects[gFollowerState.objId].invisible)
			ShowFollower();
		task->data[0] = FALSE;
	}
}
#endif
