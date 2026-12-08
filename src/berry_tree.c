#include "defines.h"
#include "../include/random.h"
#include "../include/easy_text.h"
#include "../include/event_data.h"
#include "../include/event_object_movement.h"
#include "../include/field_player_avatar.h"
#include "../include/fieldmap.h"
#include "../include/item.h"
#include "../include/item_menu.h"
#include "../include/item_use.h"
#include "../include/main.h"
#include "../include/overworld.h"
#include "../include/script.h"
#include "../include/sprite.h"
#include "../include/string_util.h"
#include "../include/constants/event_object_movement_constants.h"
#include "../include/constants/game_stat.h"
#include "../include/constants/species.h"
#include "../include/new/berry_tree.h"

/*
	Berry tree system - port of the pokeemerald-expansion berry logic.

	Berries are planted on metatiles with the behaviour MB_BERRY_TREE_SOIL. Each planted (or mulched) tile is a "plot":
	an entry of gSaveBlock2->berryTrees that remembers which map and tile it belongs to (the plot key). While the player
	is near a plot, an event object with the berry tree movement type is kept on that tile to draw it (see BerryPlotsUpdate
	and berry_tree_graphics.c). Interaction goes through the soil metatile script, not through the object.
*/

//The plots live in the RAM of the removed PC box 24 (0x6CC bytes, saved as part of SaveBlock1's frontierRecords area):
//BERRY_TREE_COUNT plots followed by a marker that tells whether the area already holds berry data (it used to hold box 24).
#define BERRY_TREES_RAM 0x2027B00
#define BERRY_TREES_RAM_SIZE 0x6CC
#define BERRY_TREES_MARKER 0x59525242 //"BRRY"
#define gBerryTrees ((struct BerryTree*) BERRY_TREES_RAM)
#define gBerryTreesMarker (*((u32*) (BERRY_TREES_RAM + BERRY_TREE_COUNT * sizeof(struct BerryTree))))

extern const u8 gText_BerryTree_WailmerPailNoTree[];
extern const u8 gText_BerryTree_AdverbPoor[];
extern const u8 gText_BerryTree_AdverbGood[];
extern const u8 gText_BerryTree_AdverbGreat[];

_Static_assert(sizeof(struct BerryTree) == 12, "struct BerryTree must be 12 bytes");
_Static_assert(sizeof(struct BerryTree) * BERRY_TREE_COUNT + sizeof(u32) <= BERRY_TREES_RAM_SIZE, "berry plots and the marker must fit into the RAM of the removed PC box 24");
_Static_assert(__builtin_offsetof(struct SaveBlock2, encryptionKey) == 0xF20, "SaveBlock2 layout changed: encryptionKey must stay at 0xF20");
_Static_assert(BERRY_PLOT_LOCAL_ID_BASE + BERRY_TREE_COUNT <= 0xFA, "berry plot local IDs must stay below the overworld wild encounter IDs (0xFA - 0xFD)");

#define BERRY_WEEDS_CHANCE 15
#define BERRY_PESTS_CHANCE 15

/*********************************************************************************************
                                           Item <-> Berry
*********************************************************************************************/
u8 BerryIdFromItem(u16 item)
{
	for (u8 i = 1; i < NUM_BERRY_IDS; ++i)
	{
		if (gBerryTreeInfo[i].item == item)
			return i;
	}

	return BERRY_ID_NONE;
}

u16 ItemFromBerryId(u8 berryId)
{
	if (berryId == BERRY_ID_NONE || berryId >= NUM_BERRY_IDS)
		return ITEM_NONE;

	return gBerryTreeInfo[berryId].item;
}

static const struct BerryTreeInfo* GetBerryTreeInfo(u8 berryId)
{
	if (berryId >= NUM_BERRY_IDS)
		berryId = BERRY_ID_NONE;
	return &gBerryTreeInfo[berryId];
}

/*********************************************************************************************
                                              Plots
*********************************************************************************************/
static u32 MakePlotKey(s16 x, s16 y)
{
	return ((u8) gSaveBlock1->location.mapGroup << 24)
		 | ((u8) gSaveBlock1->location.mapNum << 16)
		 | ((u8) x << 8)
		 | (u8) y;
}

static void BlankBerryTree(struct BerryTree* tree)
{
	u32* words = (u32*) tree; //Written by hand so the compiler doesn't turn this into a memset call
	words[0] = 0;
	words[1] = 0;
	words[2] = 0;
}

u8 GetBerryPlotSlot(s16 x, s16 y)
{
	u32 key = MakePlotKey(x, y);

	for (u8 i = 0; i < BERRY_TREE_COUNT; ++i)
	{
		if (gBerryTrees[i].plot == key)
			return i;
	}

	return BERRY_PLOT_NONE;
}

static struct BerryTree* AllocBerryPlot(s16 x, s16 y)
{
	u8 slot = GetBerryPlotSlot(x, y);
	if (slot != BERRY_PLOT_NONE)
		return &gBerryTrees[slot];

	for (u8 i = 0; i < BERRY_TREE_COUNT; ++i)
	{
		if (gBerryTrees[i].plot == 0)
		{
			BlankBerryTree(&gBerryTrees[i]);
			gBerryTrees[i].plot = MakePlotKey(x, y);
			return &gBerryTrees[i];
		}
	}

	return NULL; //Every slot is in use
}

static struct BerryTree* GetFacingPlot(void)
{
	s16 x, y;
	u8 slot;

	GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
	slot = GetBerryPlotSlot(x, y);
	return (slot == BERRY_PLOT_NONE) ? NULL : &gBerryTrees[slot];
}

static struct BerryTree* GetOrAllocFacingPlot(void)
{
	s16 x, y;
	GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
	return AllocBerryPlot(x, y);
}

static void FreeBerryPlot(struct BerryTree* tree)
{
	BlankBerryTree(tree);
}

static u8 PlotX(const struct BerryTree* tree) { return (tree->plot >> 8) & 0xFF; }
static u8 PlotY(const struct BerryTree* tree) { return tree->plot & 0xFF; }

u8 GetStageByBerryTreeId(u8 slot)
{
	return (slot >= BERRY_TREE_COUNT) ? BERRY_STAGE_NO_BERRY : gBerryTrees[slot].stage;
}

u8 GetBerryTypeByBerryTreeId(u8 slot)
{
	return (slot >= BERRY_TREE_COUNT) ? BERRY_ID_NONE : gBerryTrees[slot].berry;
}

void ClearBerryTrees(void)
{
	for (u8 i = 0; i < BERRY_TREE_COUNT; ++i)
		BlankBerryTree(&gBerryTrees[i]);

	gSaveBlock2->lastBerryTreeUpdate.days = 0;
	gSaveBlock2->lastBerryTreeUpdate.hours = 0;
	gSaveBlock2->lastBerryTreeUpdate.minutes = 0;
	gSaveBlock2->lastBerryTreeUpdate.seconds = 0;
	gBerryTreesMarker = BERRY_TREES_MARKER;
}

/*********************************************************************************************
                                        Growth Logic
*********************************************************************************************/
static u16 GetStageDurationByBerryType(u8 berry)
{
	return GetBerryTreeInfo(berry)->growthHours * 60 / BERRY_NUM_GROWTH_STAGES;
}

static u8 BerryTreeGetNumStagesWatered(struct BerryTree* tree)
{
	u8 count = 0;
	for (u8 i = 0; i < NUM_WATER_STAGES; ++i)
	{
		if (tree->watered & (1 << i))
			++count;
	}

	return count;
}

//Berries can be watered at 4 stages of growth. The distribution is largely
//even but slightly prefers middle berry yields, since it uniformly draws from
//a subset of the total yield range.
static u8 CalcBerryYieldInternal(u16 max, u16 min, u8 water)
{
	#ifdef BERRY_MOISTURE
	(void) max; (void) water;
	return min;
	#else
	if (water == 0)
		return min;

	u32 randMin = (max - min) * (water - 1);
	u32 randMax = (max - min) * water;
	u32 rand = randMin + Random() % (randMax - randMin + 1);
	u32 extraYield;

	//Round upwards
	if ((rand % NUM_WATER_STAGES) >= NUM_WATER_STAGES / 2)
		extraYield = rand / NUM_WATER_STAGES + 1;
	else
		extraYield = rand / NUM_WATER_STAGES;

	return extraYield + min;
	#endif
}

static u8 CalcBerryYield(struct BerryTree* tree)
{
	const struct BerryTreeInfo* info = GetBerryTreeInfo(tree->berry);
	u8 min = tree->berryYield;
	u8 max = info->maxYield;

	#ifdef BERRY_MULCH
	if (tree->mulch == MULCH_RICH || tree->mulch == MULCH_AMAZE)
		min += 2;
	#endif

	#if !(defined BERRY_MOISTURE && defined BERRY_ALWAYS_WATERABLE)
	min += info->minYield;
	#endif

	if (min >= max)
		return max;

	return CalcBerryYieldInternal(max, min, BerryTreeGetNumStagesWatered(tree));
}

//Bonus yield from watering, weeding and chasing off pests
static void AddTreeBonus(struct BerryTree* tree, u8 bonus)
{
	#ifdef BERRY_MOISTURE //The watered field keeps track of intermediate bonuses
	tree->watered += bonus;
	while (tree->watered > 10)
	{
		tree->watered -= 10;
		bonus = tree->berryYield + 1;
		if (bonus > GetBerryTreeInfo(tree->berry)->maxYield)
			bonus = GetBerryTreeInfo(tree->berry)->maxYield;
		tree->berryYield = bonus;
	}
	#else
	bonus = tree->berryYield + bonus / 10;
	if (bonus > GetBerryTreeInfo(tree->berry)->maxYield)
		bonus = GetBerryTreeInfo(tree->berry)->maxYield;
	tree->berryYield = bonus;
	#endif
}

__attribute__((unused)) static u8 GetWaterBonusByBerryType(u8 berry)
{
	return GetBerryTreeInfo(berry)->waterBonus;
}

static u8 GetWeedingBonusByBerryType(u8 berry)
{
	u8 bonus = GetBerryTreeInfo(berry)->weedsBonus;
	return (bonus == 0) ? 1 : bonus * 5;
}

static u8 GetPestsBonusByBerryType(u8 berry)
{
	u8 bonus = GetBerryTreeInfo(berry)->pestsBonus;
	return (bonus == 0) ? 2 : bonus * 5;
}

/*********************************************************************************************
                                          Mutations
*********************************************************************************************/
#ifdef BERRY_MUTATIONS
static const u8 sBerryMutations[][3] =
{
	{BERRY_ID_IAPAPA, BERRY_ID_MAGO,   BERRY_ID_POMEG},
	{BERRY_ID_CHESTO, BERRY_ID_PERSIM, BERRY_ID_KELPSY},
	{BERRY_ID_ORAN,   BERRY_ID_PECHA,  BERRY_ID_QUALOT},
	{BERRY_ID_CHESTO, BERRY_ID_PERSIM, BERRY_ID_KELPSY},
	{BERRY_ID_ASPEAR, BERRY_ID_LEPPA,  BERRY_ID_HONDEW},
	{BERRY_ID_AGUAV,  BERRY_ID_FIGY,   BERRY_ID_GREPA},
	{BERRY_ID_LUM,    BERRY_ID_SITRUS, BERRY_ID_TAMATO},
	{BERRY_ID_HONDEW, BERRY_ID_YACHE,  BERRY_ID_LIECHI},
	{BERRY_ID_QUALOT, BERRY_ID_TANGA,  BERRY_ID_GANLON},
	{BERRY_ID_GREPA,  BERRY_ID_ROSELI, BERRY_ID_SALAC},
	{BERRY_ID_POMEG,  BERRY_ID_KASIB,  BERRY_ID_PETAYA},
	{BERRY_ID_KELPSY, BERRY_ID_WACAN,  BERRY_ID_APICOT},
	{BERRY_ID_GANLON, BERRY_ID_LIECHI, BERRY_ID_KEE},
	{BERRY_ID_SALAC,  BERRY_ID_PETAYA, BERRY_ID_MARANGA},
	//One more mutation can be added here for a total of 15 (only 4 bits are available)
};

static u8 GetMutationOutcome(u8 berry1, u8 berry2)
{
	for (u8 i = 0; i < NELEMS(sBerryMutations); ++i)
	{
		if ((sBerryMutations[i][0] == berry1 && sBerryMutations[i][1] == berry2)
		||  (sBerryMutations[i][0] == berry2 && sBerryMutations[i][1] == berry1))
			return i + 1;
	}

	return 0;
}

//Tries for a mutation with each of the four plots next to this one
static u8 TryForMutation(struct BerryTree* tree, u8 berry)
{
	u8 x = PlotX(tree);
	u8 y = PlotY(tree);
	u32 rate = BERRY_MUTATION_CHANCE;

	if (tree->mulch == MULCH_SURPRISE || tree->mulch == MULCH_AMAZE)
		rate *= 2;

	for (u8 i = 0; i < BERRY_TREE_COUNT; ++i)
	{
		struct BerryTree* other = &gBerryTrees[i];
		s8 dx, dy;

		if (other == tree || other->plot == 0 || other->stage == BERRY_STAGE_NO_BERRY
		|| (other->plot & 0xFFFF0000) != (tree->plot & 0xFFFF0000)) //Different map
			continue;

		dx = (s8) (PlotX(other) - x);
		dy = (s8) (PlotY(other) - y);

		if (((dx == 0 && (dy == 1 || dy == -1)) || (dy == 0 && (dx == 1 || dx == -1)))
		&& Random() % 100 < rate)
			return GetMutationOutcome(berry, other->berry);
	}

	return 0;
}

static u8 GetTreeMutationValue(struct BerryTree* tree)
{
	u8 value = tree->mutationA | (tree->mutationB << 2);
	return (value == 0) ? 0 : sBerryMutations[value - 1][2];
}

static void SetTreeMutations(struct BerryTree* tree, u8 berry)
{
	u8 value = TryForMutation(tree, berry);
	tree->mutationA = value & 3;
	tree->mutationB = (value >> 2) & 3;
}
#else
static u8 GetTreeMutationValue(struct BerryTree* tree) { (void) tree; return 0; }
static void SetTreeMutations(struct BerryTree* tree, u8 berry) { (void) tree; (void) berry; }
#endif

/*********************************************************************************************
                                      Weeds, Pests, Growth
*********************************************************************************************/
#ifdef BERRY_WEEDS
static void TryForWeeds(struct BerryTree* tree)
{
	if (!tree->weeds && Random() % 100 < BERRY_WEEDS_CHANCE)
		tree->weeds = TRUE;
}
#else
static void TryForWeeds(struct BerryTree* tree) { (void) tree; }
#endif

#ifdef BERRY_PESTS
static void TryForPests(struct BerryTree* tree)
{
	if (!tree->pests && Random() % 100 < BERRY_PESTS_CHANCE && tree->stage > BERRY_STAGE_PLANTED)
		tree->pests = TRUE;
}

static u16 GetBerryPestSpecies(u8 berryId)
{
	switch (GetBerryTreeInfo(berryId)->color) {
		case BERRY_COLOR_RED:
			return SPECIES_LEDYBA;
		case BERRY_COLOR_BLUE:
			return SPECIES_VOLBEAT;
		case BERRY_COLOR_PURPLE:
			return SPECIES_ILLUMISE;
		case BERRY_COLOR_GREEN:
			return SPECIES_BURMY;
		case BERRY_COLOR_YELLOW:
			return SPECIES_COMBEE;
		case BERRY_COLOR_PINK:
			return SPECIES_SPEWPA;
	}

	return SPECIES_NONE;
}
#else
static void TryForPests(struct BerryTree* tree) { (void) tree; }
#endif

//Returns FALSE if the tree didn't change
static bool8 BerryTreeGrow(struct BerryTree* tree)
{
	switch (tree->stage) {
		case BERRY_STAGE_NO_BERRY:
			return FALSE;
		case BERRY_STAGE_FLOWERING:
			tree->berryYield = CalcBerryYield(tree);
			//Fallthrough
		case BERRY_STAGE_PLANTED:
		case BERRY_STAGE_SPROUTED:
		case BERRY_STAGE_TRUNK:
			tree->stage++;
			break;
		case BERRY_STAGE_TALLER:
			#ifdef BERRY_SIX_STAGES
			tree->stage = BERRY_STAGE_TRUNK;
			#else
			tree->stage++;
			#endif
			break;
		case BERRY_STAGE_BUDDING:
			tree->berryYield = CalcBerryYield(tree);
			tree->stage = BERRY_STAGE_BERRIES;
			break;
		case BERRY_STAGE_BERRIES:
			#ifdef BERRY_IMMORTAL
			break;
			#else
			tree->watered = 0;
			tree->berryYield = 0;
			tree->stage = BERRY_STAGE_SPROUTED;
			tree->moistureLevel = 100;
			if (++tree->regrowthCount == ((tree->mulch == MULCH_GOOEY) ? 15 : 10))
				FreeBerryPlot(tree);
			break;
			#endif
	}

	return TRUE;
}

#ifdef BERRY_MULCH
static u16 GetMulchAffectedGrowthRate(u16 berryDuration, u8 mulch, u8 stage)
{
	if (stage == BERRY_STAGE_BERRIES)
		return berryDuration;
	if (mulch == MULCH_GROWTH)
		return berryDuration / 4 * 3;
	if (mulch == MULCH_DAMP)
		return berryDuration / 2 * 3;
	return berryDuration;
}
#else
static u16 GetMulchAffectedGrowthRate(u16 berryDuration, u8 mulch, u8 stage) { (void) mulch; (void) stage; return berryDuration; }
#endif

static u16 GetBerriesStageDuration(struct BerryTree* tree)
{
	#ifdef BERRY_MULCH
	return GetStageDurationByBerryType(tree->berry) * ((tree->mulch == MULCH_STABLE) ? 6 : 4);
	#else
	return GetStageDurationByBerryType(tree->berry) * 4;
	#endif
}

static void UpdateMoistureAndPlot(struct BerryTree* tree, s32 minutes)
{
	s32 time = minutes;

	//Check moisture gradient, pests and weeds
	while (time > 0 && tree->stage != BERRY_STAGE_BERRIES && tree->plot != 0)
	{
		tree->moistureClock += 1;
		time -= 1;

		if (tree->moistureClock % 60 == 0)
		{
			#ifdef BERRY_MOISTURE
			#ifdef BERRY_DRAIN_PER_HOUR
			u32 drainVal = BERRY_DRAIN_PER_HOUR;
			#else
			u32 drainVal = GetBerryTreeInfo(tree->berry)->drainRate;
			#endif

			#ifdef BERRY_MULCH
			if (tree->mulch == MULCH_GROWTH)
				drainVal *= 2;
			if (tree->mulch == MULCH_DAMP)
				drainVal /= 2;
			if (tree->mulch == MULCH_BOOST || tree->mulch == MULCH_AMAZE)
				drainVal = 25;
			#endif

			#ifdef BERRY_ALWAYS_WATERABLE
			if (tree->moistureLevel == 0)
			{
				const struct BerryTreeInfo* info = GetBerryTreeInfo(tree->berry);
				if (tree->berryYield > info->minYield + info->maxYield / 5)
					tree->berryYield -= info->maxYield / 5;
				else
					tree->berryYield = info->minYield;
			}
			else
			#endif
			if (tree->moistureLevel <= drainVal)
				tree->moistureLevel = 0;
			else
				tree->moistureLevel -= drainVal;
			#endif

			if (tree->moistureClock == 120)
			{
				TryForWeeds(tree);
				TryForPests(tree);
				tree->moistureClock = 0;
			}
		}
	}
}

void BerryTreeTimeUpdate(s32 minutes)
{
	for (u8 i = 0; i < BERRY_TREE_COUNT; ++i)
	{
		struct BerryTree* tree = &gBerryTrees[i];

		#ifdef BERRY_IMMORTAL
		if (tree->plot != 0 && tree->berry && tree->stage && tree->stage != BERRY_STAGE_BERRIES)
		#else
		if (tree->plot != 0 && tree->berry && tree->stage)
		#endif
		{
			#ifndef BERRY_IMMORTAL
			if (minutes >= GetStageDurationByBerryType(tree->berry) * 71)
			{
				FreeBerryPlot(tree); //Withered away
				continue;
			}
			#endif

			UpdateMoistureAndPlot(tree, minutes);

			//Check berry growth
			s32 time = minutes;

			while (time != 0)
			{
				if (tree->minutesUntilNextStage > time)
				{
					tree->minutesUntilNextStage -= time;
					break;
				}

				time -= tree->minutesUntilNextStage;
				tree->minutesUntilNextStage = GetMulchAffectedGrowthRate(GetStageDurationByBerryType(tree->berry), tree->mulch, tree->stage);

				if (!BerryTreeGrow(tree))
					break;

				if (tree->plot == 0) //Regrown too many times
					break;

				if (tree->stage == BERRY_STAGE_BERRIES)
					tree->minutesUntilNextStage = GetBerriesStageDuration(tree);
			}
		}
	}
}

static void PlantBerryTree(struct BerryTree* tree, u8 berryId)
{
	u8 mulch = tree->mulch;
	u32 plot = tree->plot;

	BlankBerryTree(tree);
	tree->plot = plot;
	tree->mulch = mulch;
	tree->berry = berryId;
	tree->stage = BERRY_STAGE_PLANTED;
	tree->minutesUntilNextStage = GetMulchAffectedGrowthRate(GetStageDurationByBerryType(berryId), tree->mulch, BERRY_STAGE_PLANTED);
	tree->moistureLevel = 100;
	SetTreeMutations(tree, berryId);
}

/*********************************************************************************************
                                        Real Time Clock
*********************************************************************************************/
static u8 DaysInMonth(u16 year, u8 month)
{
	static const u8 days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (month < 1 || month > 12)
		return 0;
	return days[month - 1] + (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

static s32 DateInDays(u16 year, u8 month, u8 day)
{
	s32 result = 365 * (year - 1) + (year - 1) / 4 - (year - 1) / 100 + (year - 1) / 400;
	for (u8 i = 1; i < month; ++i)
		result += DaysInMonth(year, i);
	return result + day - 1;
}

static bool8 IsClockValid(void)
{
	return gClock.year >= 2000 && gClock.year <= 2089
		&& gClock.month >= 1 && gClock.month <= 12
		&& gClock.day >= 1 && gClock.day <= DaysInMonth(gClock.year, gClock.month)
		&& gClock.hour < 24 && gClock.minute < 60;
}

//Called every overworld frame. The last update is stored in SaveBlock2->lastBerryTreeUpdate (seconds = 1 marks it as used).
void BerryTreeUpdateFromClock(void)
{
	struct Time* last = &gSaveBlock2->lastBerryTreeUpdate;
	s32 nowDays;

	if (gBerryTreesMarker != BERRY_TREES_MARKER) //First time with this RAM (it used to hold PC box 24): start with no plots
		ClearBerryTrees();

	if (!IsClockValid())
		return;

	nowDays = DateInDays(gClock.year, gClock.month, gClock.day) - DateInDays(2000, 1, 1);

	if (last->seconds == 1 //Initialized
	&& last->days == nowDays && last->hours == gClock.hour && last->minutes == gClock.minute)
		return; //Nothing changed since last minute - cheap early out

	if (last->seconds == 1)
	{
		s32 diff = (nowDays - last->days) * 1440 + (gClock.hour - last->hours) * 60 + (gClock.minute - last->minutes);

		if (diff > 0)
			BerryTreeTimeUpdate(diff);
		//A negative difference means the clock was set back: just resynchronize
	}

	last->days = nowDays;
	last->hours = gClock.hour;
	last->minutes = gClock.minute;
	last->seconds = 1;
}

/*********************************************************************************************
                                     Soil Metatile Behaviour
*********************************************************************************************/
bool8 MetatileBehavior_IsBerryTreeSoil(u8 behaviour)
{
	return behaviour == MB_BERRY_TREE_SOIL;
}

//Coordinates include the map offset (like EventObject currentCoords)
bool8 IsBerryTreeSoilAt(s16 x, s16 y)
{
	return MetatileBehavior_IsBerryTreeSoil(MapGridGetMetatileBehaviorAt(x, y));
}

bool8 IsPlayerFacingBerryTree(void)
{
	s16 x, y;
	GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
	return IsBerryTreeSoilAt(x, y);
}

/*********************************************************************************************
                                      Event Object Upkeep
*********************************************************************************************/
static u8 GetBerryObjectAt(s16 x, s16 y)
{
	for (u8 i = 0; i < NUM_FIELD_OBJECTS; ++i)
	{
		struct EventObject* object = &gEventObjects[i];

		if (object->active && object->movementType == MOVEMENT_TYPE_BERRY_TREE_GROWTH
		&& object->currentCoords.x == x && object->currentCoords.y == y)
			return i;
	}

	return NUM_FIELD_OBJECTS;
}

//Keeps an event object on every nearby plot that has a plant on it, and keeps the objects pointing at the right plot.
//Called every frame by the overworld but only does work every 8th frame.
void BerryPlotsUpdate(void)
{
	s16 px, py;

	if (gMain.vblankCounter2 & 7)
		return;

	//Objects whose plot is gone (picked, withered) stop pointing at a plot, and are removed so their local ID is free again
	for (u8 i = 0; i < NUM_FIELD_OBJECTS; ++i)
	{
		struct EventObject* object = &gEventObjects[i];

		if (object->active && object->movementType == MOVEMENT_TYPE_BERRY_TREE_GROWTH)
		{
			u8 slot = GetBerryPlotSlot(object->currentCoords.x, object->currentCoords.y);

			if (slot != BERRY_PLOT_NONE && gBerryTrees[slot].stage != BERRY_STAGE_NO_BERRY)
				object->trainerRange_berryTreeId = slot;
			else
			{
				object->trainerRange_berryTreeId = BERRY_PLOT_NONE;
				if (object->localId >= BERRY_PLOT_LOCAL_ID_BASE && IsBerryObjectRemovable(i))
					RemoveEventObject(object);
			}
		}
	}

	PlayerGetDestCoords(&px, &py);

	for (u8 slot = 0; slot < BERRY_TREE_COUNT; ++slot)
	{
		struct BerryTree* tree = &gBerryTrees[slot];
		s16 x, y;
		u8 id;

		if (tree->plot == 0 || tree->stage == BERRY_STAGE_NO_BERRY
		|| ((tree->plot >> 24) & 0xFF) != (u8) gSaveBlock1->location.mapGroup
		|| ((tree->plot >> 16) & 0xFF) != (u8) gSaveBlock1->location.mapNum)
			continue;

		x = PlotX(tree);
		y = PlotY(tree);

		if (x < px - BERRY_PLOT_SPAWN_RANGE_X || x > px + BERRY_PLOT_SPAWN_RANGE_X
		||  y < py - BERRY_PLOT_SPAWN_RANGE_Y || y > py + BERRY_PLOT_SPAWN_RANGE_Y)
			continue;

		if (GetBerryObjectAt(x, y) != NUM_FIELD_OBJECTS)
			continue; //Already shown

		if (GetEventObjectIdByXY(x, y) != NUM_FIELD_OBJECTS)
			continue; //Something else is standing there

		id = SpawnSpecialEventObjectParameterized(MAP_OBJ_GFX_BERRY_TREE, MOVEMENT_TYPE_BERRY_TREE_GROWTH,
												  BERRY_PLOT_LOCAL_ID_BASE + slot, x, y, MapGridGetZCoordAt(x, y));

		if (id < NUM_FIELD_OBJECTS)
			gEventObjects[id].trainerRange_berryTreeId = slot;
	}
}

static void SyncBerryPlotObjectsNow(void)
{
	u16 counter = gMain.vblankCounter2;
	gMain.vblankCounter2 &= ~7; //Force the throttled update to run
	BerryPlotsUpdate();
	gMain.vblankCounter2 = counter;
}

/*********************************************************************************************
                                       Script Helpers
*********************************************************************************************/
//Copies the item name, turning "Berry" into "Berries" for amounts other than one
static void BufferBerryName(u8* dst, u16 item, u32 count)
{
	CopyItemName(item, dst);

	if (count != 1)
	{
		u8* end = dst;
		while (*end != 0xFF) ++end;

		if (end - dst >= 5 && end[-1] == _y && end[-2] == _r && end[-3] == _r && end[-4] == _e && end[-5] == _B)
		{
			end[-1] = _i;
			end[0] = _e;
			end[1] = _s;
			end[2] = _END;
		}
	}
}

//Var8004: stage (255 = sparkling), Var8005: times watered, Var8006: berry count, Var8008: berry item, Var8003: mulch
void BerryTreeGetData(void)
{
	struct BerryTree* tree = GetFacingPlot();

	if (tree == NULL)
	{
		Var8004 = BERRY_STAGE_NO_BERRY;
		Var8005 = 0;
		Var8006 = 0;
		Var8008 = ITEM_NONE;
		Var8003 = MULCH_NONE;
		return;
	}

	s16 x, y;
	u8 objectId;

	GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
	objectId = GetBerryObjectAt(x, y);

	Var8004 = (objectId < NUM_FIELD_OBJECTS && IsBerryObjectSparkling(objectId)) ? BERRY_STAGE_SPARKLING : tree->stage;
	Var8005 = BerryTreeGetNumStagesWatered(tree);
	Var8006 = tree->berryYield;
	Var8003 = tree->mulch;
	Var8008 = ItemFromBerryId(tree->berry);
	BufferBerryName(gStringVar1, Var8008, Var8006);
	ConvertIntToDecimalStringN(gStringVar2, Var8006, STR_CONV_MODE_LEFT_ALIGN, 2);
}

void BerryTreeGetBerryName(void)
{
	struct BerryTree* tree = GetFacingPlot();
	BufferBerryName(gStringVar1, (tree == NULL) ? ITEM_NONE : ItemFromBerryId(tree->berry), 1);
}

//Buffer1 = berry name (plural if ripe), Buffer3 = mutated berry name. LASTRESULT = TRUE if the plant has a mutation.
void BerryTreeGetCountString(void)
{
	struct BerryTree* tree = GetFacingPlot();
	u8 count;
	u8 mutation;

	if (tree == NULL)
		return;

	count = tree->berryYield;

	//Messages for growing berries all refer to a single plant
	if (tree->stage != BERRY_STAGE_BERRIES)
		count = 1;

	Var8008 = ItemFromBerryId(tree->berry);
	Var8006 = count;
	BufferBerryName(gStringVar1, Var8008, count);

	mutation = GetTreeMutationValue(tree);
	if (mutation > 0)
	{
		BufferBerryName(gStringVar3, ItemFromBerryId(mutation), 1);
		gSpecialVar_LastResult = TRUE;
	}
	else
		gSpecialVar_LastResult = FALSE;
}

//Var800E is the chosen berry item. LASTRESULT = TRUE if it could be planted (there may be no room for another plot).
void BerryTreePlant(void)
{
	struct BerryTree* tree = GetOrAllocFacingPlot();

	if (tree == NULL)
	{
		gSpecialVar_LastResult = FALSE;
		return;
	}

	PlantBerryTree(tree, BerryIdFromItem(Var800E));
	SyncBerryPlotObjectsNow();
	BerryTreeGetData();
	BerryTreeGetCountString();
	gSpecialVar_LastResult = TRUE;
}

//LASTRESULT = 0 if there's no room for the berries, 1 if picked.
//With mutations: 2 = no room for the berries or the mutated berry, 3 = picked both.
void BerryTreePick(void)
{
	struct BerryTree* tree = GetFacingPlot();
	u16 item;
	u8 mutation;

	if (tree == NULL)
	{
		gSpecialVar_LastResult = FALSE;
		return;
	}

	item = ItemFromBerryId(tree->berry);
	mutation = GetTreeMutationValue(tree);

	if (mutation == 0)
	{
		gSpecialVar_LastResult = AddBagItem(item, tree->berryYield);
		return;
	}

	gSpecialVar_LastResult = (CheckBagHasSpace(item, tree->berryYield) && CheckBagHasSpace(ItemFromBerryId(mutation), 1)) + 2;
	if (gSpecialVar_LastResult == 3)
	{
		AddBagItem(item, tree->berryYield);
		AddBagItem(ItemFromBerryId(mutation), 1);
	}
}

void BerryTreeRemove(void)
{
	struct BerryTree* tree = GetFacingPlot();
	s16 x, y;
	u8 objectId;

	if (tree == NULL)
		return;

	GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
	objectId = GetBerryObjectAt(x, y);
	if (objectId < NUM_FIELD_OBJECTS)
		MarkBerryObjectPicked(objectId); //Don't play the "withered away" sparkle

	FreeBerryPlot(tree);
	SyncBerryPlotObjectsNow();
}

//Water the plot. Doesn't play any messages.
void BerryTreeWater(void)
{
	struct BerryTree* tree = GetFacingPlot();
	gSpecialVar_LastResult = TRUE;

	if (tree == NULL)
	{
		gSpecialVar_LastResult = FALSE;
		return;
	}

	#ifdef BERRY_MOISTURE
	tree->moistureLevel = 100;
	#ifdef BERRY_ALWAYS_WATERABLE
	return;
	#else
	AddTreeBonus(tree, GetWaterBonusByBerryType(tree->berry));
	#endif
	#endif

	switch (tree->stage) {
		case BERRY_STAGE_PLANTED:
			tree->watered |= (1 << 0);
			break;
		case BERRY_STAGE_SPROUTED:
			tree->watered |= (1 << 1);
			break;
		case BERRY_STAGE_TALLER:
		case BERRY_STAGE_TRUNK:
			tree->watered |= (1 << 2);
			break;
		case BERRY_STAGE_BUDDING:
		case BERRY_STAGE_FLOWERING:
			tree->watered |= (1 << 3);
			break;
		default:
			gSpecialVar_LastResult = FALSE;
	}
}

//LASTRESULT = TRUE if the plant can be watered right now
void BerryTreeCanWater(void)
{
	struct BerryTree* tree = GetFacingPlot();
	u8 bit;

	gSpecialVar_LastResult = FALSE;
	if (tree == NULL || tree->stage < BERRY_STAGE_PLANTED || tree->stage == BERRY_STAGE_BERRIES)
		return;

	#if defined BERRY_MOISTURE
	#ifdef BERRY_ALWAYS_WATERABLE
	gSpecialVar_LastResult = TRUE;
	#else
	gSpecialVar_LastResult = tree->moistureLevel <= BERRY_WATER_MAX_MOISTURE;
	#endif
	#else
	switch (tree->stage) {
		case BERRY_STAGE_TALLER:
		case BERRY_STAGE_TRUNK:
			bit = 2;
			break;
		case BERRY_STAGE_BUDDING:
		case BERRY_STAGE_FLOWERING:
			bit = 3;
			break;
		default:
			bit = tree->stage - 1;
	}

	gSpecialVar_LastResult = !(tree->watered & (1 << bit));
	#endif
	(void) bit;
}

void BerryTreeHasBerries(void)
{
	gSpecialVar_LastResult = FALSE;

	for (u16 item = ITEM_CHERI_BERRY; item < ITEM_ENIGMA_BERRY_OLD; ++item)
	{
		if (CheckBagHasItem(item, 1))
		{
			gSpecialVar_LastResult = TRUE;
			return;
		}
	}

	for (u16 item = ITEM_OCCA_BERRY; item <= ITEM_MARANGA_BERRY; ++item)
	{
		if (CheckBagHasItem(item, 1))
		{
			gSpecialVar_LastResult = TRUE;
			return;
		}
	}
}

//Opens the berry pouch to pick a berry to plant. Must be run as "fadescreen; callasm; waitstate".
//The chosen item ends up in Var800E (0 if cancelled).
void BerryTreeChooseBerry(void)
{
	Var800E = ITEM_NONE;
	GoToBerryMenu(BERRY_POUCH_CHOOSE_ITEM, CB2_ReturnToFieldContinueScript, 0);
}

//LASTRESULT = TRUE if the item picked in the pouch is a plantable berry
void BerryTreeCheckChosen(void)
{
	gSpecialVar_LastResult = BerryIdFromItem(Var800E) != BERRY_ID_NONE;
}

//Buffers the care adverb for the flowering message into [BUFFER2] according to the times watered (Var8005)
void BerryTreeGetCareAdverb(void)
{
	if (Var8005 == 0)
		StringCopy(gStringVar2, gText_BerryTree_AdverbPoor);
	else if (Var8005 >= NUM_WATER_STAGES)
		StringCopy(gStringVar2, gText_BerryTree_AdverbGreat);
	else
		StringCopy(gStringVar2, gText_BerryTree_AdverbGood);
}

void BerryTreeIncrementStats(void)
{
	IncrementGameStat(GAME_STAT_PLANTED_BERRIES);
}

/*********************************************************************************************
                                            Mulch
*********************************************************************************************/
void BerryTreeHasMulch(void)
{
	gSpecialVar_LastResult = FALSE;

	#ifdef BERRY_MULCH
	for (u16 item = ITEM_GROWTH_MULCH; item <= ITEM_AMAZE_MULCH; ++item)
	{
		if (CheckBagHasItem(item, 1))
		{
			gSpecialVar_LastResult = TRUE;
			return;
		}
	}
	#endif
}

//Opens the bag to pick a mulch. Must be run as "fadescreen; callasm; waitstate". The chosen item ends up in Var800E.
void BerryTreeChooseMulch(void)
{
	Var800E = ITEM_NONE;
	GoToBagMenu(BAG_OPEN_SELECT_ITEM, 0, CB2_ReturnToFieldContinueScript);
}

//LASTRESULT = TRUE if the item picked in the bag is a mulch
void BerryTreeCheckChosenMulch(void)
{
	gSpecialVar_LastResult = Var800E >= ITEM_GROWTH_MULCH && Var800E <= ITEM_AMAZE_MULCH;
}

//Applies the mulch in Var800E to the (possibly empty) soil in front of the player. Buffer1 = mulch name.
//LASTRESULT = FALSE if there's no room for another plot.
void BerryTreeApplyMulch(void)
{
	struct BerryTree* tree = GetOrAllocFacingPlot();

	if (tree == NULL)
	{
		gSpecialVar_LastResult = FALSE;
		return;
	}

	tree->mulch = ITEM_TO_MULCH(Var800E);
	CopyItemName(Var800E, gStringVar1);
	gSpecialVar_LastResult = TRUE;
}

/*********************************************************************************************
                                        Weeds and Pests
*********************************************************************************************/
void BerryTreeHasWeeds(void)
{
	struct BerryTree* tree = GetFacingPlot();
	#ifdef BERRY_WEEDS
	gSpecialVar_LastResult = tree != NULL && tree->weeds;
	#else
	(void) tree;
	gSpecialVar_LastResult = FALSE;
	#endif
}

void BerryTreePullWeeds(void)
{
	struct BerryTree* tree = GetFacingPlot();
	if (tree == NULL)
		return;

	tree->weeds = FALSE;
	AddTreeBonus(tree, GetWeedingBonusByBerryType(tree->berry));
}

//LASTRESULT = TRUE if the plant has pests that can be fought
void BerryTreeHasPests(void)
{
	struct BerryTree* tree = GetFacingPlot();
	gSpecialVar_LastResult = FALSE;

	#ifdef BERRY_PESTS
	if (tree != NULL && tree->pests && GetBerryPestSpecies(tree->berry) != SPECIES_NONE)
		gSpecialVar_LastResult = TRUE;
	#else
	(void) tree;
	#endif
}

//Sets up the scripted wild battle against the pest ("setwildbattle 0x8008 15 0"; dowildbattle)
void BerryTreePrepPestBattle(void)
{
	#ifdef BERRY_PESTS
	struct BerryTree* tree = GetFacingPlot();

	//setwildbattle reads moves from Var8000-Var8007
	for (u8 i = 0; i < 8; ++i)
		(&Var8000)[i] = 0;

	Var8008 = (tree == NULL) ? SPECIES_NONE : GetBerryPestSpecies(tree->berry);
	#endif
}

void BerryTreeClearPests(void)
{
	struct BerryTree* tree = GetFacingPlot();
	if (tree == NULL)
		return;

	tree->pests = FALSE;
	AddTreeBonus(tree, GetPestsBonusByBerryType(tree->berry));
}

/*********************************************************************************************
                                      Wailmer Pail (Item Use)
*********************************************************************************************/
static void ItemUseOnFieldCB_WailmerPail(u8 taskId)
{
	ScriptContext1_SetupScript(EventScript_BerryTree_ItemUseWailmerPail);
	DestroyTask(taskId);
}

void ItemUseOutOfBattle_WailmerPail(u8 taskId)
{
	if (IsPlayerFacingBerryTree())
	{
		sItemUseOnFieldCB = ItemUseOnFieldCB_WailmerPail;
		SetUpItemUseOnFieldCallback(taskId);
	}
	else
		DisplayItemMessageInBag(taskId, POCKET_KEY_ITEMS, gText_BerryTree_WailmerPailNoTree, (void (*)(u8)) Task_ReturnToBagFromContextMenu);
}
