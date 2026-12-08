#pragma once

#include "../global.h"
#include "../sprite.h"
#include "../constants/items.h"
#include "../constants/map_objects.h"
#include "../constants/metatile_behaviors.h"

//Berry tree system - port of the pokeemerald-expansion berry logic (Gen 3 behaviour, with optional Gen 4+ mechanics).
//Berries are planted on metatiles with the behaviour MB_BERRY_TREE_SOIL. Every planted plot is stored in the save together
//with the map/position it lives at, so no object events, scripts or coordinates have to be set up in the map.

enum BerryId
{
    BERRY_ID_NONE,
    BERRY_ID_CHERI,
    BERRY_ID_CHESTO,
    BERRY_ID_PECHA,
    BERRY_ID_RAWST,
    BERRY_ID_ASPEAR,
    BERRY_ID_LEPPA,
    BERRY_ID_ORAN,
    BERRY_ID_PERSIM,
    BERRY_ID_LUM,
    BERRY_ID_SITRUS,
    BERRY_ID_FIGY,
    BERRY_ID_WIKI,
    BERRY_ID_MAGO,
    BERRY_ID_AGUAV,
    BERRY_ID_IAPAPA,
    BERRY_ID_RAZZ,
    BERRY_ID_BLUK,
    BERRY_ID_NANAB,
    BERRY_ID_WEPEAR,
    BERRY_ID_PINAP,
    BERRY_ID_POMEG,
    BERRY_ID_KELPSY,
    BERRY_ID_QUALOT,
    BERRY_ID_HONDEW,
    BERRY_ID_GREPA,
    BERRY_ID_TAMATO,
    BERRY_ID_CORNN,
    BERRY_ID_MAGOST,
    BERRY_ID_RABUTA,
    BERRY_ID_NOMEL,
    BERRY_ID_SPELON,
    BERRY_ID_PAMTRE,
    BERRY_ID_WATMEL,
    BERRY_ID_DURIN,
    BERRY_ID_BELUE,
    BERRY_ID_OCCA,
    BERRY_ID_PASSHO,
    BERRY_ID_WACAN,
    BERRY_ID_RINDO,
    BERRY_ID_YACHE,
    BERRY_ID_CHOPLE,
    BERRY_ID_KEBIA,
    BERRY_ID_SHUCA,
    BERRY_ID_COBA,
    BERRY_ID_PAYAPA,
    BERRY_ID_TANGA,
    BERRY_ID_CHARTI,
    BERRY_ID_KASIB,
    BERRY_ID_HABAN,
    BERRY_ID_COLBUR,
    BERRY_ID_BABIRI,
    BERRY_ID_CHILAN,
    BERRY_ID_LIECHI,
    BERRY_ID_GANLON,
    BERRY_ID_SALAC,
    BERRY_ID_PETAYA,
    BERRY_ID_APICOT,
    BERRY_ID_LANSAT,
    BERRY_ID_STARF,
    BERRY_ID_ENIGMA,
    BERRY_ID_MICLE,
    BERRY_ID_CUSTAP,
    BERRY_ID_JABOCA,
    BERRY_ID_ROWAP,
    BERRY_ID_ROSELI,
    BERRY_ID_KEE,
    BERRY_ID_MARANGA,
    NUM_BERRY_IDS,
};
#define NUM_BERRY_SHEETS 45
enum BerryTreeSheet {BERRY_SHEET_AGUAV, BERRY_SHEET_ASPEAR, BERRY_SHEET_CHERI, BERRY_SHEET_CHESTO, BERRY_SHEET_CHOPLE, BERRY_SHEET_COLBUR, BERRY_SHEET_CORNN, BERRY_SHEET_CUSTAP, BERRY_SHEET_DURIN, BERRY_SHEET_FIGY, BERRY_SHEET_GREPA, BERRY_SHEET_HABAN, BERRY_SHEET_HONDEW, BERRY_SHEET_IAPAPA, BERRY_SHEET_JABOCA, BERRY_SHEET_KASIB, BERRY_SHEET_KEBIA, BERRY_SHEET_KELPSY, BERRY_SHEET_LANSAT, BERRY_SHEET_LEPPA, BERRY_SHEET_LIECHI, BERRY_SHEET_LUM, BERRY_SHEET_MAGO, BERRY_SHEET_MICLE, BERRY_SHEET_NOMEL, BERRY_SHEET_OCCA, BERRY_SHEET_ORAN, BERRY_SHEET_PAMTRE, BERRY_SHEET_PAYAPA, BERRY_SHEET_PECHA, BERRY_SHEET_PERSIM, BERRY_SHEET_POMEG, BERRY_SHEET_RABUTA, BERRY_SHEET_RAWST, BERRY_SHEET_RAZZ, BERRY_SHEET_ROSELI, BERRY_SHEET_ROWAP, BERRY_SHEET_SHUCA, BERRY_SHEET_SITRUS, BERRY_SHEET_SPELON, BERRY_SHEET_TAMATO, BERRY_SHEET_TANGA, BERRY_SHEET_WEPEAR, BERRY_SHEET_WIKI, BERRY_SHEET_YACHE};


enum BerryColor
{
	BERRY_COLOR_RED,
	BERRY_COLOR_BLUE,
	BERRY_COLOR_PURPLE,
	BERRY_COLOR_PINK,
	BERRY_COLOR_GREEN,
	BERRY_COLOR_YELLOW,
};

#define BERRY_STAGE_NO_BERRY    0
#define BERRY_STAGE_PLANTED     1
#define BERRY_STAGE_SPROUTED    2
#define BERRY_STAGE_TALLER      3
#define BERRY_STAGE_FLOWERING   4
#define BERRY_STAGE_BERRIES     5
#define BERRY_STAGE_TRUNK       6 //Only used with BERRY_SIX_STAGES
#define BERRY_STAGE_BUDDING     7 //Only used with BERRY_SIX_STAGES
#define BERRY_STAGE_SPARKLING   255

//Number of growth steps between planting and ripe berries. Six stage plants (trunk and budding replace flowering) go through
//5 steps instead of 4, so the time to harvest stays the same either way (pokeemerald-expansion divides by 6 and ends up too quick).
#ifdef BERRY_SIX_STAGES
	#define BERRY_NUM_GROWTH_STAGES 5
#else
	#define BERRY_NUM_GROWTH_STAGES 4
#endif

#define BERRY_FLAG_SET_GFX     (1 << 0)
#define BERRY_FLAG_SPARKLING   (1 << 1)
#define BERRY_FLAG_JUST_PICKED (1 << 2)

#define BERRY_TREE_PAL_TAG_BASE 0x1B00 //Tags 0x1B01 - 0x1B04 hold the four shared berry tree palettes
#define NUM_WATER_STAGES 4
#define BERRY_PLOT_NONE 0xFF
#define BERRY_PLOT_LOCAL_ID_BASE 0x70 //Event objects spawned for plots use local IDs 0x70 + slot (0x70 - 0xEF; overworld wild encounters use 0xFA - 0xFD, the follower 0xFE)
#define BERRY_PLOT_SPAWN_RANGE_X 8
#define BERRY_PLOT_SPAWN_RANGE_Y 6

#define ITEM_TO_MULCH(item) ((item) - ITEM_GROWTH_MULCH + 1)
#define MULCH_TO_ITEM(mulch) ((mulch) + ITEM_GROWTH_MULCH - 1)
enum BerryMulch
{
	MULCH_NONE,
	MULCH_GROWTH,
	MULCH_DAMP,
	MULCH_STABLE,
	MULCH_GOOEY,
	MULCH_RICH,
	MULCH_SURPRISE,
	MULCH_BOOST,
	MULCH_AMAZE,
};

struct BerryTreeInfo
{
	u16 item;
	u8 growthHours; //Total hours from planting to ripe (Gen 3)
	u8 maxYield;
	u8 minYield;
	u8 sheet;  //enum BerryTreeSheet - which tree sprite sheet is used
	u8 treePal; //1-based NPC palette slot of the tree frames (2-5)
	u8 color;
	u8 drainRate; //Moisture lost per hour with Gen 4 rates
	u8 waterBonus;
	u8 weedsBonus;
	u8 pestsBonus;
};

extern const struct BerryTreeInfo gBerryTreeInfo[NUM_BERRY_IDS];
extern const struct SpriteFrameImage* const gBerryTreePicTables[NUM_BERRY_SHEETS];

//Plot access (a "slot" is an index into gSaveBlock2->berryTrees)
u8 BerryIdFromItem(u16 item);
u16 ItemFromBerryId(u8 berryId);
u8 GetBerryPlotSlot(s16 x, s16 y); //x/y include the map offset; returns BERRY_PLOT_NONE if nothing is planted/mulched there
u8 GetStageByBerryTreeId(u8 slot);
u8 GetBerryTypeByBerryTreeId(u8 slot);
void ClearBerryTrees(void);
void BerryTreeUpdateFromClock(void);
void BerryTreeTimeUpdate(s32 minutes);
void BerryPlotsUpdate(void);

//Scripting helpers (callasm). They all act on the soil tile the player is facing.
void BerryTreeGetData(void);
void BerryTreeGetBerryName(void);
void BerryTreeGetCountString(void);
void BerryTreePlant(void);
void BerryTreePick(void);
void BerryTreeRemove(void);
void BerryTreeWater(void);
void BerryTreeCanWater(void);
void BerryTreeHasBerries(void);
void BerryTreeChooseBerry(void);
void BerryTreeCheckChosen(void);
void BerryTreeGetCareAdverb(void);
void BerryTreeIncrementStats(void);
void BerryTreeHasMulch(void);
void BerryTreeChooseMulch(void);
void BerryTreeCheckChosenMulch(void);
void BerryTreeApplyMulch(void);
void BerryTreePullWeeds(void);
void BerryTreeHasWeeds(void);
void BerryTreeHasPests(void);
void BerryTreePrepPestBattle(void);
void BerryTreeClearPests(void);
void BerryTreeWaterAnim(void);

//Item use
void ItemUseOutOfBattle_WailmerPail(u8 taskId);
bool8 IsPlayerFacingBerryTree(void);

//Soil metatile behaviour
bool8 MetatileBehavior_IsBerryTreeSoil(u8 behaviour);
bool8 IsBerryTreeSoilAt(s16 x, s16 y);

//Interaction script (run when the player interacts with a berry soil tile)
extern const u8 EventScript_BerryTreeSoil[];
extern const u8 EventScript_BerryTree_ItemUseWailmerPail[];

//Sprites
u32 FldEff_BerryTreeGrowthSparkle(void);
void MovementType_BerryTreeGrowth(struct Sprite* sprite);
bool8 IsBerryObjectSparkling(u8 objectId);
void MarkBerryObjectPicked(u8 objectId);
bool8 IsBerryObjectRemovable(u8 objectId);

//ROM functions
void __attribute__((long_call)) CameraObjectReset1(void);
u8 __attribute__((long_call)) GetFaceDirectionAnimNum(u8 direction);
void __attribute__((long_call)) EnableBothScriptContexts(void);
u8 __attribute__((long_call)) SpawnSpecialEventObjectParameterized(u8 graphicsId, u8 movementBehavior, u8 localId, s16 x, s16 y, u8 z);
