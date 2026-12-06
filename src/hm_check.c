#include "defines.h"
#include "../include/bike.h"
#include "../include/event_data.h"
#include "../include/field_control_avatar.h"
#include "../include/field_effect.h"
#include "../include/field_player_avatar.h"
#include "../include/fieldmap.h"
#include "../include/metatile_behavior.h"
#include "../include/overworld.h"
#include "../include/pokemon.h"
#include "../include/script.h"
#include "../include/constants/event_objects.h"
#include "../include/constants/flags.h"
#include "../include/constants/items.h"
#include "../include/constants/moves.h"
#include "../include/new/follow_me.h"
#include "../include/new/hm_check.h"
#include "../include/new/follower_mon_extras.h"
#include "../include/new/item.h"
#include "../include/new/overworld.h"
#include "../include/new/ram_locs.h"
#include "../include/new/util.h"

/*
hm_check.c
	With ONLY_CHECK_ITEM_FOR_HM_USAGE a mon may use a field move when
		1. it knows the move, or
		2. the HM item is in the bag AND (the mon can learn it  OR  (HM_TYPE_FALLBACK) it has a type listed in gHMTypeAccess).
	Before this file only Fly/Dig (party menu) and Surf/Cut/Strength/Rock Smash/Waterfall/Rock Climb/Dive/Flash (overworld
	interaction) had pieces of this logic, and they disagreed with each other.
*/

extern bool8 IsPlayerFacingRockClimbableWall(void);
extern bool8 CanUseEscapeRopeOnCurrMap(void);

struct HMInfo
{
	u16 move;
	u16 item;
	u8 types[3]; //TYPE_MYSTERY terminates / pads the list
};

//EDIT ME: field move -> HM item -> types that may use it without being able to learn it (only used with HM_TYPE_FALLBACK)
static const struct HMInfo sHMTable[] =
{
	{MOVE_CUT,        ITEM_HM01_CUT,        {TYPE_GRASS,    TYPE_BUG,      TYPE_MYSTERY}},
	{MOVE_FLY,        ITEM_HM02_FLY,        {TYPE_FLYING,   TYPE_MYSTERY,  TYPE_MYSTERY}},
	{MOVE_SURF,       ITEM_HM03_SURF,       {TYPE_WATER,    TYPE_MYSTERY,  TYPE_MYSTERY}},
	{MOVE_STRENGTH,   ITEM_HM04_STRENGTH,   {TYPE_FIGHTING, TYPE_ROCK,     TYPE_GROUND}},
	{MOVE_DIVE,       ITEM_HM05_DIVE,       {TYPE_WATER,    TYPE_MYSTERY,  TYPE_MYSTERY}},
	{MOVE_ROCKSMASH,  ITEM_HM06_ROCK_SMASH, {TYPE_FIGHTING, TYPE_ROCK,     TYPE_MYSTERY}},
	{MOVE_WATERFALL,  ITEM_HM07_WATERFALL,  {TYPE_WATER,    TYPE_MYSTERY,  TYPE_MYSTERY}},
	{MOVE_ROCKCLIMB,  ITEM_HM08_ROCK_CLIMB, {TYPE_ROCK,     TYPE_FIGHTING, TYPE_GROUND}},
	{MOVE_FLASH,      ITEM_TM70,            {TYPE_ELECTRIC, TYPE_FIRE,     TYPE_MYSTERY}},
	{MOVE_DIG,        ITEM_TM28,            {TYPE_GROUND,   TYPE_MYSTERY,  TYPE_MYSTERY}},
};

static const struct HMInfo* GetHMInfo(u16 move)
{
	for (u32 i = 0; i < ARRAY_COUNT(sHMTable); ++i)
	{
		if (sHMTable[i].move == move)
			return &sHMTable[i];
	}
	return NULL;
}

u8 GetFieldMoveHMCount(void)
{
	return ARRAY_COUNT(sHMTable);
}

u16 GetFieldMoveHMMove(u8 index)
{
	return index < ARRAY_COUNT(sHMTable) ? sHMTable[index].move : MOVE_NONE;
}

u16 GetFieldMoveItem(u16 move)
{
	const struct HMInfo* info = GetHMInfo(move);
	return info != NULL ? info->item : ITEM_NONE;
}

static bool8 DoesMonHaveHMType(struct Pokemon* mon, const struct HMInfo* info)
{
	#ifdef HM_TYPE_FALLBACK
	for (u32 i = 0; i < ARRAY_COUNT(info->types); ++i)
	{
		if (info->types[i] != TYPE_MYSTERY && IsMonOfType(mon, info->types[i]))
			return TRUE;
	}
	#else
	(void) mon;
	(void) info;
	#endif
	return FALSE;
}

//The mon doesn't need to know the move, but must be able to learn it or match a type. Does NOT check the bag.
bool8 CanMonUseFieldMoveWithoutKnowingIt(struct Pokemon* mon, u16 move)
{
	const struct HMInfo* info = GetHMInfo(move);

	if (info == NULL
	|| GetMonData(mon, MON_DATA_SPECIES, NULL) == SPECIES_NONE
	|| GetMonData(mon, MON_DATA_IS_EGG, NULL))
		return FALSE;

	return CanMonLearnTMTutor(mon, info->item, 0) == CAN_LEARN_MOVE
		|| DoesMonHaveHMType(mon, info);
}

//Full check for one mon (knows move, or has item + can learn / type)
bool8 DoesMonQualifyForHM(struct Pokemon* mon, u16 move, u16 item)
{
	if (GetMonData(mon, MON_DATA_SPECIES, NULL) == SPECIES_NONE
	|| GetMonData(mon, MON_DATA_IS_EGG, NULL))
		return FALSE;

	if (MonKnowsMove(mon, move))
		return TRUE;

	#ifdef ONLY_CHECK_ITEM_FOR_HM_USAGE
	if (item == ITEM_NONE)
		item = GetFieldMoveItem(move);

	return item != ITEM_NONE
		&& CheckBagHasItem(item, 1) > 0 //Must have the HM to prevent softlocks
		&& CanMonUseFieldMoveWithoutKnowingIt(mon, move);
	#else
	(void) item;
	return FALSE;
	#endif
}

//Returns the party index of the mon that should use the move, or PARTY_SIZE.
//Mons that actually KNOW the move are preferred over mons that merely qualify.
u8 FindPartyMonForFieldMove(u16 move, u16 item, u8 surfingType)
{
	bool8 isSurfing = TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING);

	#ifdef ONLY_CHECK_ITEM_FOR_HM_USAGE
	if (item == ITEM_NONE)
		item = GetFieldMoveItem(move); //Default to the move's own HM item
	#endif

	if (surfingType == 0
	|| (surfingType == SHOULDNT_BE_SURFING && !isSurfing)
	|| (surfingType == SHOULD_BE_SURFING && isSurfing))
	{
		for (u32 i = 0; i < PARTY_SIZE; ++i) //Pass 1: knows it
		{
			struct Pokemon* mon = &gPlayerParty[i];

			if (GetMonData(mon, MON_DATA_SPECIES, NULL) != SPECIES_NONE
			&& !GetMonData(mon, MON_DATA_IS_EGG, NULL)
			&& MonKnowsMove(mon, move)
			#ifdef ONLY_CHECK_ITEM_FOR_HM_USAGE
			&& (item == ITEM_NONE || CheckBagHasItem(item, 1) > 0) //Same softlock protection as before
			#endif
			)
				return i;
		}

		#ifdef ONLY_CHECK_ITEM_FOR_HM_USAGE
		for (u32 i = 0; i < PARTY_SIZE; ++i) //Pass 2: HM item + can learn / matching type
		{
			if (DoesMonQualifyForHM(&gPlayerParty[i], move, item))
				return i;
		}
		#endif
	}

	#ifdef DEBUG_HMS
	return 0;
	#endif

	return PARTY_SIZE;
}

//Used by the party menu so it only offers moves that can actually do something right now.
bool8 IsFieldMoveUsableHere(u16 move)
{
	switch (move) {
		case MOVE_SURF:
			return !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) && IsPlayerFacingSurfableFishableWater();
		case MOVE_WATERFALL:
		{
			s16 x, y;
			GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
			return MetatileBehavior_IsWaterfall(MapGridGetMetatileBehaviorAt(x, y)) && IsPlayerSurfingNorthOrSouth();
		}
		case MOVE_ROCKCLIMB:
			return IsPlayerFacingRockClimbableWall();
		case MOVE_DIVE:
			return TrySetDiveWarp() != 0;
		case MOVE_FLY:
			return Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType) == TRUE;
		case MOVE_DIG:
			return CanUseEscapeRopeOnCurrMap();
		case MOVE_FLASH:
			return gMapHeader.cave == TRUE && !FlagGet(FLAG_SYS_FLASH_ACTIVE);
		case MOVE_ROCKSMASH:
			return CheckObjectGraphicsInFrontOfPlayer(EVENT_OBJ_GFX_ROCK_SMASH_ROCK);
		case MOVE_STRENGTH:
			return CheckObjectGraphicsInFrontOfPlayer(EVENT_OBJ_GFX_PUSHABLE_BOULDER);
		default: //Cut can also target tall grass around the player, so it is always offered
			return TRUE;
	}
}

//Replaces the vanilla "checkpartymove / checkattack" script command (opcode 0x7C, table entry in routinepointers).
//The ROM's own Cut tree, Rock Smash rock and Strength boulder scripts use this command (verified in the ROM: they do
//`checkattack <move>`, then read the party index from LASTRESULT), so with this override they accept HM-item based usage
//without having to edit those scripts.
//1. Vanilla behaviour first: the first mon that KNOWS the move (no HM item needed, exactly like vanilla).
//2. Otherwise, with ONLY_CHECK_ITEM_FOR_HM_USAGE and an HM move: HM item in the bag + a mon that can learn it.
//Result: LastResult = party index (PARTY_SIZE if nobody), Var8004 = that mon's species (like vanilla).
bool8 ScrCmd_checkattack(struct ScriptContext* ctx)
{
	u16 move = ScriptReadHalfword(ctx);
	u8 partyId = PARTY_SIZE;

	gSpecialVar_LastResult = PARTY_SIZE;

	for (u32 i = 0; i < PARTY_SIZE; ++i)
	{
		if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2, NULL) == SPECIES_NONE)
			break;

		if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG, NULL) && MonKnowsMove(&gPlayerParty[i], move))
		{
			partyId = i;
			break;
		}
	}

	#ifdef ONLY_CHECK_ITEM_FOR_HM_USAGE
	if (partyId >= PARTY_SIZE && GetHMInfo(move) != NULL)
	{
		for (u32 i = 0; i < PARTY_SIZE; ++i) //Nobody knows it: HM item + can learn it
		{
			if (DoesMonQualifyForHM(&gPlayerParty[i], move, ITEM_NONE))
			{
				partyId = i;
				break;
			}
		}
	}
	#endif

	if (partyId < PARTY_SIZE)
	{
		gSpecialVar_LastResult = partyId;
		Var8004 = GetMonData(&gPlayerParty[partyId], MON_DATA_SPECIES2, NULL);
	}

	return FALSE;
}

//Replaces the vanilla "releaseall" script command (opcode 0x6B, table entry in routinepointers). Cut / Rock Smash / Strength scripts end with it
//(verified in the ROM). If the follower and the player have swapped places for a field move, wait here until they have swapped back, then
//run the vanilla command so the player only gets control once everybody is back where they started.
#define ScrCmd_releaseall_Vanilla ((bool8 (*)(struct ScriptContext*)) 0x806B75D) //The vanilla function ignores its argument

static bool8 WaitForFollowerSwapBackThenRelease(void)
{
	if (!FollowerMon_IsSwapDone())
		return FALSE;

	ScrCmd_releaseall_Vanilla(NULL);
	return TRUE;
}

bool8 ScrCmd_releaseall(struct ScriptContext* ctx)
{
	if (FollowerMon_BeginSwapBack())
	{
		SetupNativeScript(ctx, WaitForFollowerSwapBackThenRelease);
		return TRUE;
	}

	return ScrCmd_releaseall_Vanilla(ctx);
}
