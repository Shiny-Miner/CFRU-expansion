#include "../include/global.h"
#include "defines.h"
#include "defines_battle.h"
#include "../include/bg.h"
#include "../include/battle.h"
#include "../include/event_data.h"
#include "../include/gpu_regs.h"
#include "../include/item.h"
#include "../include/list_menu.h"
#include "../include/main.h"
#include "../include/malloc.h"
#include "../include/menu.h"
#include "../include/palette.h"
#include "../include/pokemon.h"
#include "../include/pokemon_icon.h"
#include "../include/reshow_battle_screen.h"
#include "../include/scanline_effect.h"
#include "../include/sound.h"
#include "../include/sprite.h"
#include "../include/string_util.h"
#include "../include/task.h"
#include "../include/text.h"
#include "../include/text_window.h"
#include "../include/window.h"
#include "../include/constants/abilities.h"
#include "../include/constants/battle.h"
#include "../include/constants/battle_ai.h"
#include "../include/constants/moves.h"
#include "../include/constants/songs.h"

#include "../include/new/ai_master.h"
#include "../include/new/battle_util.h"
#include "../include/new/build_pokemon.h"
#include "../include/new/damage_calc.h"
#include "../include/new/debug_battle_menu.h"
#include "../include/new/debug_battle_menu_text.h"
#include "../include/new/item.h"
#include "../include/new/move_menu.h"
#include "../include/new/ram_locs.h"
#include "../include/new/ram_locs_battle.h"
#include "../include/new/Vanilla_functions.h"
#include "../include/new/Vanilla_functions_battle.h"

#ifdef DEBUG_BATTLE_MENU

#define BD_BG				0
#define BD_MAX_SUB			26
#define BD_LABEL_LEN		44
#define BD_FONT				2
#define BD_FONT_SMALL		0
#define BD_NO_TASK			0xFF
#define BD_VALUE_X_NAME		48
#define BD_VALUE_X_ITEM		36
#define BD_VALUE_X_NUM		96

#define BD_FRAME_TILE		410
#define BD_FRAME_PAL		15

#define BD_HEADER_ICON_X	26
#define BD_HEADER_ICON_Y	24
#define BD_SUB_PIXEL_X		(13 * 8)
#define BD_SUB_PIXEL_Y		(7 * 8)
#define BD_GRID_COLS		3
#define BD_GRID_CELL_W		42
#define BD_GRID_CELL_H		48

#define BD_MODIFY_MAX_DIGITS	5

#define BD_SIDE_HAZARD_BYTE		0x0A

enum
{
	WIN_HEADER,
	WIN_MAIN,
	WIN_SUB,
	WIN_MODIFY,
};

enum
{
	ACTIVE_MAIN,
	ACTIVE_SUB,
	ACTIVE_MODIFY,
	ACTIVE_VIEW,
};

enum
{
	VIEW_NONE,
	VIEW_AI_MOVES,
	VIEW_PARTY_GRID,
	VIEW_PARTY_DETAIL,
};

enum
{
	LI_MOVES,
	LI_ABILITY,
	LI_ITEM,
	LI_PP,
	LI_TYPES,
	LI_STATS,
	LI_STAGES,
	LI_STATUS1,
	LI_STATUS2,
	LI_STATUS3,
	LI_HAZARDS,
	LI_SIDES,
	LI_FIELD,
	LI_GIMMICKS,
	LI_AI_FLAGS,
	LI_AI_MOVES,
	LI_AI_PARTY,
	LI_VARIOUS,
	LI_ACTIONS,
	LI_COUNT
};

enum
{
	BASE_MON,
	BASE_STATUS3,
	BASE_SIDE_TIMER,
	BASE_DISABLE,
	BASE_NEWBS,
	BASE_WEATHER,
	BASE_TERRAIN,
	BASE_WISH,
	BASE_NONE,
};

enum
{
	IDX_NONE,
	IDX_BATTLER,
	IDX_SIDE,
};

enum
{
	SP_NONE,
	SP_WEATHER,
	SP_ALL_STAGES,
	SP_SIDE_TIMER,
	SP_SUBSTITUTE,
	SP_IN_LOVE,
	SP_SHOW_HP,
	SP_HOLD_EFFECT,
	SP_HOLD_PARAM,
	SP_HP,
	SP_SHINY,
};

enum
{
	DISP_NUM,
	DISP_MOVE,
	DISP_ABILITY,
	DISP_ITEM,
	DISP_TYPE,
	DISP_ENUM,
};

struct BDField
{
	const u8* label;
	u8 base;
	u8 idx;
	u8 size;
	u8 shift;
	u8 bits;
	u8 disp;
	u8 special;
	bool8 readOnly;
	u16 offset;
	u16 arg;
	u32 min;
	u32 max;
	const u8* const* names;
};

struct BDList
{
	const struct BDField* fields;
	u8 count;
};

struct BDMenu
{
	u8 battler;
	u8 mainList;
	u8 subList;
	u8 active;
	u8 mainItem;
	u8 subCount;
	u8 view;
	u8 digit;
	u8 digits;
	u8 partySlot;
	u8 gridCursor;
	u8 headerIcon;
	u8 detailIcon;
	u8 gridIcons[PARTY_SIZE];
	u16 subScroll;
	u16 subRow;
	u32 value;
	u32 min;
	u32 max;
	const struct BDField* field;
	bool8 changed[MAX_BATTLERS_COUNT];
	u8 header[24];
	struct ListMenuItem subItems[BD_MAX_SUB];
	u8 labels[BD_MAX_SUB][BD_LABEL_LEN];
};

#define tStateLo data[0]
#define tStateHi data[1]

void TransferPlttBuffer(void);

extern u8 gMoveNames[][MOVE_NAME_LENGTH + 1];
extern const u8 gAbilityNames[][ABILITY_NAME_LENGTH + 1];
extern const u8 gTypeNames[][TYPE_NAME_LENGTH + 1];

extern void (* const sEndTurnFuncsTable[])(void);

static void CB2_BattleDebugMenu(void);
static void Task_BDFadeIn(u8 taskId);
static void Task_BDInput(u8 taskId);
static void Task_BDFadeOut(u8 taskId);
static void Controller_DebugFadeOut(void);
static void Controller_WaitForDebug(void);
static void BD_DrawHeader(struct BDMenu* d);
static void BD_OpenSubList(struct BDMenu* d, u16 scroll, u16 row);
static void BD_CloseSubList(struct BDMenu* d, bool8 save);
static void BD_RefreshSubList(struct BDMenu* d);
static void BD_DrawAIMovesView(struct BDMenu* d);
static void BD_DrawPartyDetailView(struct BDMenu* d);
static void BD_DrawPartyGrid(struct BDMenu* d, bool8 rebuildIcons);

static const u8* const sWeatherNames[] =
{
	gBDText_WxNone, gBDText_WxRain, gBDText_WxSand, gBDText_WxSun, gBDText_WxHail, gBDText_WxFog,
};

static const u8* const sTerrainNames[] =
{
	[0] = gBDText_TrNone,
	[ELECTRIC_TERRAIN] = gBDText_TrElectric,
	[GRASSY_TERRAIN] = gBDText_TrGrassy,
	[MISTY_TERRAIN] = gBDText_TrMisty,
	[PSYCHIC_TERRAIN] = gBDText_TrPsychic,
};

#define MON_VAL(lbl, member, sz, dsp, mx) \
	{ .label = lbl, .base = BASE_MON, .size = sz, .disp = dsp, .offset = offsetof(struct BattlePokemon, member), .max = mx }
#define MON_ARR(lbl, member, i, sz, dsp, mx) \
	{ .label = lbl, .base = BASE_MON, .size = sz, .disp = dsp, .offset = offsetof(struct BattlePokemon, member) + (i) * (sz), .max = mx }
#define MON_BITS(lbl, member, sh, bt) \
	{ .label = lbl, .base = BASE_MON, .size = 4, .shift = sh, .bits = bt, .offset = offsetof(struct BattlePokemon, member), .max = (1u << (bt)) - 1 }
#define STATUS3_BITS(lbl, sh, bt) \
	{ .label = lbl, .base = BASE_STATUS3, .idx = IDX_BATTLER, .size = 4, .shift = sh, .bits = bt, .max = (1u << (bt)) - 1 }
#define HAZARD(lbl, sh, bt) \
	{ .label = lbl, .base = BASE_SIDE_TIMER, .size = 1, .shift = sh, .bits = bt, .offset = BD_SIDE_HAZARD_BYTE, .max = (1u << (bt)) - 1 }
#define SIDE_TIMER(lbl, member, bit) \
	{ .label = lbl, .base = BASE_SIDE_TIMER, .size = 1, .special = SP_SIDE_TIMER, .arg = bit, .offset = offsetof(struct SideTimer, member), .max = 255 }
#define NEWBS_SIDE(lbl, member) \
	{ .label = lbl, .base = BASE_NEWBS, .idx = IDX_SIDE, .size = 1, .offset = offsetof(struct NewBattleStruct, member), .max = 255 }
#define NEWBS_BATTLER(lbl, member) \
	{ .label = lbl, .base = BASE_NEWBS, .idx = IDX_BATTLER, .size = 1, .offset = offsetof(struct NewBattleStruct, member), .max = 255 }
#define NEWBS_BATTLER_BOOL(lbl, member) \
	{ .label = lbl, .base = BASE_NEWBS, .idx = IDX_BATTLER, .size = 1, .offset = offsetof(struct NewBattleStruct, member), .max = 1 }
#define NEWBS_VAL(lbl, member) \
	{ .label = lbl, .base = BASE_NEWBS, .size = 1, .offset = offsetof(struct NewBattleStruct, member), .max = 255 }

#define BD_MASK(sh, bt) (((1u << (bt)) - 1) << (sh))
#define BD_ASSERT(name, cond) typedef char BD_Assert_##name[(cond) ? 1 : -1]

BD_ASSERT(Hazard, offsetof(struct SideTimer, stickyWebBank) == BD_SIDE_HAZARD_BYTE + 1);
BD_ASSERT(S1Sleep, BD_MASK(0, 3) == STATUS1_SLEEP);
BD_ASSERT(S1Poison, BD_MASK(3, 1) == STATUS1_POISON);
BD_ASSERT(S1Burn, BD_MASK(4, 1) == STATUS1_BURN);
BD_ASSERT(S1Freeze, BD_MASK(5, 1) == STATUS1_FREEZE);
BD_ASSERT(S1Para, BD_MASK(6, 1) == STATUS1_PARALYSIS);
BD_ASSERT(S1Toxic, BD_MASK(7, 1) == STATUS1_TOXIC_POISON);
BD_ASSERT(S1ToxicCnt, BD_MASK(8, 4) == STATUS1_TOXIC_COUNTER);
BD_ASSERT(S2Confusion, BD_MASK(0, 3) == STATUS2_CONFUSION);
BD_ASSERT(S2Flinched, BD_MASK(3, 1) == STATUS2_FLINCHED);
BD_ASSERT(S2Uproar, BD_MASK(4, 3) == STATUS2_UPROAR);
BD_ASSERT(S2Bide, BD_MASK(8, 2) == STATUS2_BIDE);
BD_ASSERT(S2LockConf, BD_MASK(10, 2) == STATUS2_LOCK_CONFUSE);
BD_ASSERT(S2MultiTurn, BD_MASK(12, 1) == STATUS2_MULTIPLETURNS);
BD_ASSERT(S2Wrapped, BD_MASK(13, 3) == STATUS2_WRAPPED);
BD_ASSERT(S2Infat, BD_MASK(16, 4) == STATUS2_INFATUATION);
BD_ASSERT(S2Focus, BD_MASK(20, 1) == STATUS2_FOCUS_ENERGY);
BD_ASSERT(S2Transf, BD_MASK(21, 1) == STATUS2_TRANSFORMED);
BD_ASSERT(S2Recharge, BD_MASK(22, 1) == STATUS2_RECHARGE);
BD_ASSERT(S2Rage, BD_MASK(23, 1) == STATUS2_RAGE);
BD_ASSERT(S2Subst, BD_MASK(24, 1) == STATUS2_SUBSTITUTE);
BD_ASSERT(S2Destiny, BD_MASK(25, 1) == STATUS2_DESTINY_BOND);
BD_ASSERT(S2NoEsc, BD_MASK(26, 1) == STATUS2_ESCAPE_PREVENTION);
BD_ASSERT(S2Nightmare, BD_MASK(27, 1) == STATUS2_NIGHTMARE);
BD_ASSERT(S2Cursed, BD_MASK(28, 1) == STATUS2_CURSED);
BD_ASSERT(S2Foresight, BD_MASK(29, 1) == STATUS2_FORESIGHT);
BD_ASSERT(S2DefCurl, BD_MASK(30, 1) == STATUS2_DEFENSE_CURL);
BD_ASSERT(S2Torment, BD_MASK(31, 1) == STATUS2_TORMENT);
BD_ASSERT(S3LeechBat, BD_MASK(0, 2) == STATUS3_LEECHSEED_BATTLER);
BD_ASSERT(S3Leech, BD_MASK(2, 1) == STATUS3_LEECHSEED);
BD_ASSERT(S3LockOn, BD_MASK(3, 2) == STATUS3_LOCKON);
BD_ASSERT(S3Perish, BD_MASK(5, 1) == STATUS3_PERISH_SONG);
BD_ASSERT(S3InAir, BD_MASK(6, 1) == STATUS3_IN_AIR);
BD_ASSERT(S3Underground, BD_MASK(7, 1) == STATUS3_UNDERGROUND);
BD_ASSERT(S3Minimized, BD_MASK(8, 1) == STATUS3_MINIMIZED);
BD_ASSERT(S3Charged, BD_MASK(9, 1) == STATUS3_CHARGED_UP);
BD_ASSERT(S3Rooted, BD_MASK(10, 1) == STATUS3_ROOTED);
BD_ASSERT(S3Yawn, BD_MASK(11, 2) == STATUS3_YAWN);
BD_ASSERT(S3Imprison, BD_MASK(13, 1) == STATUS3_IMPRISONED);
BD_ASSERT(S3Grudge, BD_MASK(14, 1) == STATUS3_GRUDGE);
BD_ASSERT(S3NoCrit, BD_MASK(15, 1) == STATUS3_CANT_SCORE_A_CRIT);
BD_ASSERT(S3Glaive, BD_MASK(16, 1) == STATUS3_GLAIVERUSH);
BD_ASSERT(S3Underwater, BD_MASK(18, 1) == STATUS3_UNDERWATER);
BD_ASSERT(S3Trace, BD_MASK(20, 1) == STATUS3_TRACE);
BD_ASSERT(S3Levitate, BD_MASK(21, 1) == STATUS3_LEVITATING);
BD_ASSERT(S3Smacked, BD_MASK(22, 1) == STATUS3_SMACKED_DOWN);
BD_ASSERT(S3AquaRing, BD_MASK(23, 1) == STATUS3_AQUA_RING);
BD_ASSERT(S3PowerTrick, BD_MASK(26, 1) == STATUS3_POWER_TRICK);
BD_ASSERT(S3AbilityOff, BD_MASK(27, 1) == STATUS3_ABILITY_SUPPRESS);
BD_ASSERT(S3Telekinesis, BD_MASK(29, 1) == STATUS3_TELEKINESIS);
BD_ASSERT(S3Miracle, BD_MASK(30, 1) == STATUS3_MIRACLE_EYED);
BD_ASSERT(S3Illusion, BD_MASK(31, 1) == STATUS3_ILLUSION);

static const struct BDField sMovesFields[] =
{
	MON_ARR(gBDText_Move1, moves, 0, 2, DISP_MOVE, MOVES_COUNT - 1),
	MON_ARR(gBDText_Move2, moves, 1, 2, DISP_MOVE, MOVES_COUNT - 1),
	MON_ARR(gBDText_Move3, moves, 2, 2, DISP_MOVE, MOVES_COUNT - 1),
	MON_ARR(gBDText_Move4, moves, 3, 2, DISP_MOVE, MOVES_COUNT - 1),
};

static const struct BDField sAbilityFields[] =
{
	MON_VAL(gBDText_Ability, ability, 1, DISP_ABILITY, 254),
};

static const struct BDField sItemFields[] =
{
	MON_VAL(gBDText_Item, item, 2, DISP_ITEM, ITEMS_COUNT - 1),
	{ .label = gBDText_HoldEffect, .base = BASE_NONE, .special = SP_HOLD_EFFECT, .readOnly = TRUE, .max = 255 },
	{ .label = gBDText_HoldParam,  .base = BASE_NONE, .special = SP_HOLD_PARAM,  .readOnly = TRUE, .max = 255 },
};

static const struct BDField sPPFields[] =
{
	MON_ARR(gBDText_PP1, pp, 0, 1, DISP_NUM, 99),
	MON_ARR(gBDText_PP2, pp, 1, 1, DISP_NUM, 99),
	MON_ARR(gBDText_PP3, pp, 2, 1, DISP_NUM, 99),
	MON_ARR(gBDText_PP4, pp, 3, 1, DISP_NUM, 99),
};

static const struct BDField sTypesFields[] =
{
	MON_VAL(gBDText_Type1, type1, 1, DISP_TYPE, NUMBER_OF_MON_TYPES - 1),
	MON_VAL(gBDText_Type2, type2, 1, DISP_TYPE, NUMBER_OF_MON_TYPES - 1),
	MON_VAL(gBDText_Type3, type3, 1, DISP_TYPE, NUMBER_OF_MON_TYPES - 1),
};

static const struct BDField sStatsFields[] =
{
	{ .label = gBDText_HPCur, .base = BASE_MON, .size = 2, .special = SP_HP, .offset = offsetof(struct BattlePokemon, hp), .max = 999 },
	MON_VAL(gBDText_HPMax,   maxHP,     2, DISP_NUM, 999),
	MON_VAL(gBDText_Attack,  attack,    2, DISP_NUM, 999),
	MON_VAL(gBDText_Defense, defense,   2, DISP_NUM, 999),
	MON_VAL(gBDText_Speed,   speed,     2, DISP_NUM, 999),
	MON_VAL(gBDText_SpAtk,   spAttack,  2, DISP_NUM, 999),
	MON_VAL(gBDText_SpDef,   spDefense, 2, DISP_NUM, 999),
	MON_VAL(gBDText_Level,   level,     1, DISP_NUM, 100),
	MON_VAL(gBDText_Friendship, friendship, 1, DISP_NUM, 255),
};

static const struct BDField sStagesFields[] =
{
	{ .label = gBDText_AllStages, .base = BASE_MON, .size = 1, .special = SP_ALL_STAGES, .max = 12 },
	MON_ARR(gBDText_Attack,   statStages, 0, 1, DISP_NUM, 12),
	MON_ARR(gBDText_Defense,  statStages, 1, 1, DISP_NUM, 12),
	MON_ARR(gBDText_Speed,    statStages, 2, 1, DISP_NUM, 12),
	MON_ARR(gBDText_SpAtk,    statStages, 3, 1, DISP_NUM, 12),
	MON_ARR(gBDText_SpDef,    statStages, 4, 1, DISP_NUM, 12),
	MON_ARR(gBDText_Accuracy, statStages, 5, 1, DISP_NUM, 12),
	MON_ARR(gBDText_Evasion,  statStages, 6, 1, DISP_NUM, 12),
};

static const struct BDField sStatus1Fields[] =
{
	MON_BITS(gBDText_Sleep,        status1, 0, 3),
	MON_BITS(gBDText_Poison,       status1, 3, 1),
	MON_BITS(gBDText_Burn,         status1, 4, 1),
	MON_BITS(gBDText_Freeze,       status1, 5, 1),
	MON_BITS(gBDText_Paralysis,    status1, 6, 1),
	MON_BITS(gBDText_Toxic,        status1, 7, 1),
	MON_BITS(gBDText_ToxicCounter, status1, 8, 4),
};

static const struct BDField sStatus2Fields[] =
{
	MON_BITS(gBDText_Confusion,   status2, 0, 3),
	MON_BITS(gBDText_Flinched,    status2, 3, 1),
	MON_BITS(gBDText_Uproar,      status2, 4, 3),
	MON_BITS(gBDText_Bide,        status2, 8, 2),
	MON_BITS(gBDText_LockConfuse, status2, 10, 2),
	MON_BITS(gBDText_MultiTurns,  status2, 12, 1),
	MON_BITS(gBDText_Wrapped,     status2, 13, 3),
	MON_BITS(gBDText_Infatuation, status2, 16, 4),
	MON_BITS(gBDText_FocusEnergy, status2, 20, 1),
	MON_BITS(gBDText_Transformed, status2, 21, 1),
	MON_BITS(gBDText_Recharge,    status2, 22, 1),
	MON_BITS(gBDText_Rage,        status2, 23, 1),
	MON_BITS(gBDText_Substitute,  status2, 24, 1),
	MON_BITS(gBDText_DestinyBond, status2, 25, 1),
	MON_BITS(gBDText_NoEscape,    status2, 26, 1),
	MON_BITS(gBDText_Nightmare,   status2, 27, 1),
	MON_BITS(gBDText_Cursed,      status2, 28, 1),
	MON_BITS(gBDText_Foresight,   status2, 29, 1),
	MON_BITS(gBDText_DefCurl,     status2, 30, 1),
	MON_BITS(gBDText_Torment,     status2, 31, 1),
};

static const struct BDField sStatus3Fields[] =
{
	STATUS3_BITS(gBDText_LeechBattler, 0, 2),
	STATUS3_BITS(gBDText_LeechSeed,    2, 1),
	STATUS3_BITS(gBDText_LockOn,       3, 2),
	STATUS3_BITS(gBDText_PerishSong,   5, 1),
	STATUS3_BITS(gBDText_OnAir,        6, 1),
	STATUS3_BITS(gBDText_Underground,  7, 1),
	STATUS3_BITS(gBDText_Minimized,    8, 1),
	STATUS3_BITS(gBDText_ChargedUp,    9, 1),
	STATUS3_BITS(gBDText_Rooted,       10, 1),
	STATUS3_BITS(gBDText_Yawn,         11, 2),
	STATUS3_BITS(gBDText_Imprisoned,   13, 1),
	STATUS3_BITS(gBDText_Grudge,       14, 1),
	STATUS3_BITS(gBDText_NoCrit,       15, 1),
	STATUS3_BITS(gBDText_GlaiveRush,   16, 1),
	STATUS3_BITS(gBDText_Underwater,   18, 1),
	STATUS3_BITS(gBDText_Trace,        20, 1),
	STATUS3_BITS(gBDText_Levitating,   21, 1),
	STATUS3_BITS(gBDText_SmackedDown,  22, 1),
	STATUS3_BITS(gBDText_AquaRing,     23, 1),
	STATUS3_BITS(gBDText_PowerTrick,   26, 1),
	STATUS3_BITS(gBDText_AbilityOff,   27, 1),
	STATUS3_BITS(gBDText_Telekinesis,  29, 1),
	STATUS3_BITS(gBDText_MiracleEye,   30, 1),
	STATUS3_BITS(gBDText_Illusion,     31, 1),
};

static const struct BDField sHazardFields[] =
{
	HAZARD(gBDText_Spikes,      0, 2),
	HAZARD(gBDText_ToxicSpikes, 2, 2),
	HAZARD(gBDText_StealthRock, 4, 1),
	HAZARD(gBDText_StickyWeb,   5, 1),
	HAZARD(gBDText_Steelsurge,  6, 1),
};

static const struct BDField sSideFields[] =
{
	SIDE_TIMER(gBDText_Reflect,     reflectTimer,     SIDE_STATUS_REFLECT),
	SIDE_TIMER(gBDText_LightScreen, lightscreenTimer, SIDE_STATUS_LIGHTSCREEN),
	SIDE_TIMER(gBDText_Mist,        mistTimer,        SIDE_STATUS_MIST),
	SIDE_TIMER(gBDText_Safeguard,   safeguardTimer,   SIDE_STATUS_SAFEGUARD),
	NEWBS_SIDE(gBDText_Tailwind,    TailwindTimers),
	NEWBS_SIDE(gBDText_AuroraVeil,  AuroraVeilTimers),
	NEWBS_SIDE(gBDText_LuckyChant,  LuckyChantTimers),
	NEWBS_SIDE(gBDText_Rainbow,     RainbowTimers),
	NEWBS_SIDE(gBDText_SeaOfFire,   SeaOfFireTimers),
	NEWBS_SIDE(gBDText_Swamp,       SwampTimers),
};

static const struct BDField sFieldFields[] =
{
	{ .label = gBDText_Weather, .base = BASE_WEATHER, .size = 2, .special = SP_WEATHER, .disp = DISP_ENUM, .names = sWeatherNames, .max = ARRAY_COUNT(sWeatherNames) - 1 },
	{ .label = gBDText_WeatherTurns, .base = BASE_WISH, .size = 1, .offset = offsetof(struct WishFutureKnock, weatherDuration), .max = 255 },
	{ .label = gBDText_Terrain, .base = BASE_TERRAIN, .size = 1, .disp = DISP_ENUM, .names = sTerrainNames, .max = ARRAY_COUNT(sTerrainNames) - 1 },
	NEWBS_VAL(gBDText_TerrainTurns, TerrainTimer),
	NEWBS_VAL(gBDText_Gravity,      GravityTimer),
	NEWBS_VAL(gBDText_TrickRoom,    TrickRoomTimer),
	NEWBS_VAL(gBDText_MagicRoom,    MagicRoomTimer),
	NEWBS_VAL(gBDText_WonderRoom,   WonderRoomTimer),
	NEWBS_VAL(gBDText_MudSport,     MudSportTimer),
	NEWBS_VAL(gBDText_WaterSport,   WaterSportTimer),
	NEWBS_VAL(gBDText_FairyLock,    FairyLockTimer),
	NEWBS_VAL(gBDText_IonDeluge,    IonDelugeTimer),
};

static const struct BDField sGimmickFields[] =
{
	NEWBS_BATTLER_BOOL(gBDText_MegaDone,     megaData.done),
	NEWBS_BATTLER_BOOL(gBDText_UltraDone,    ultraData.done),
	NEWBS_BATTLER_BOOL(gBDText_ZMoveUsed,    zMoveData.used),
	NEWBS_BATTLER_BOOL(gBDText_DynamaxUsed,  dynamaxData.used),
	NEWBS_BATTLER(gBDText_DynamaxTimer,      dynamaxData.timer),
};

static const struct BDField sVariousFields[] =
{
	{ .label = gBDText_Shiny, .base = BASE_NONE, .special = SP_SHINY, .max = 1 },
	{ .label = gBDText_ShowHP, .base = BASE_NONE, .special = SP_SHOW_HP, .max = 1 },
	{ .label = gBDText_SubHP, .base = BASE_DISABLE, .size = 1, .special = SP_SUBSTITUTE, .offset = offsetof(struct DisableStruct, substituteHP), .max = 255 },
	{ .label = gBDText_InLove, .base = BASE_NONE, .special = SP_IN_LOVE, .max = 1 },
};

static const struct BDList sLists[LI_COUNT] =
{
	[LI_MOVES]    = { sMovesFields,    ARRAY_COUNT(sMovesFields) },
	[LI_ABILITY]  = { sAbilityFields,  ARRAY_COUNT(sAbilityFields) },
	[LI_ITEM]     = { sItemFields,     ARRAY_COUNT(sItemFields) },
	[LI_PP]       = { sPPFields,       ARRAY_COUNT(sPPFields) },
	[LI_TYPES]    = { sTypesFields,    ARRAY_COUNT(sTypesFields) },
	[LI_STATS]    = { sStatsFields,    ARRAY_COUNT(sStatsFields) },
	[LI_STAGES]   = { sStagesFields,   ARRAY_COUNT(sStagesFields) },
	[LI_STATUS1]  = { sStatus1Fields,  ARRAY_COUNT(sStatus1Fields) },
	[LI_STATUS2]  = { sStatus2Fields,  ARRAY_COUNT(sStatus2Fields) },
	[LI_STATUS3]  = { sStatus3Fields,  ARRAY_COUNT(sStatus3Fields) },
	[LI_HAZARDS]  = { sHazardFields,   ARRAY_COUNT(sHazardFields) },
	[LI_SIDES]    = { sSideFields,     ARRAY_COUNT(sSideFields) },
	[LI_FIELD]    = { sFieldFields,    ARRAY_COUNT(sFieldFields) },
	[LI_GIMMICKS] = { sGimmickFields,  ARRAY_COUNT(sGimmickFields) },
	[LI_VARIOUS]  = { sVariousFields,  ARRAY_COUNT(sVariousFields) },
};

static const struct ListMenuItem sMainListItems[] =
{
	{ gBDText_Moves,   LI_MOVES },
	{ gBDText_Ability, LI_ABILITY },
	{ gBDText_HeldItem, LI_ITEM },
	{ gBDText_PP,      LI_PP },
	{ gBDText_Types,   LI_TYPES },
	{ gBDText_Stats,   LI_STATS },
	{ gBDText_Stages,  LI_STAGES },
	{ gBDText_Status1, LI_STATUS1 },
	{ gBDText_Status2, LI_STATUS2 },
	{ gBDText_Status3, LI_STATUS3 },
	{ gBDText_Hazards, LI_HAZARDS },
	{ gBDText_Sides,   LI_SIDES },
	{ gBDText_Field,   LI_FIELD },
	{ gBDText_Gimmicks, LI_GIMMICKS },
	{ gBDText_AiFlags, LI_AI_FLAGS },
	{ gBDText_AiMoves, LI_AI_MOVES },
	{ gBDText_AiParty, LI_AI_PARTY },
	{ gBDText_Various, LI_VARIOUS },
	{ gBDText_Actions, LI_ACTIONS },
};

struct BDAiFlag
{
	const u8* name;
	u32 mask;
};

static const struct BDAiFlag sAiFlags[] =
{
	{ gBDText_AiCheckBad,   AI_SCRIPT_CHECK_BAD_MOVE },
	{ gBDText_AiSemiSmart,  AI_SCRIPT_SEMI_SMART },
	{ gBDText_AiCheckGood,  AI_SCRIPT_CHECK_GOOD_MOVE },
	{ gBDText_AiSetupFirst, AI_SCRIPT_SETUP_FIRST_TURN },
	{ gBDText_AiRisky,      AI_SCRIPT_RISKY },
	{ gBDText_AiStrongest,  AI_SCRIPT_PREFER_STRONGEST_MOVE },
	{ gBDText_AiBatonPass,  AI_SCRIPT_PREFER_BATON_PASS },
	{ gBDText_AiDouble,     AI_SCRIPT_DOUBLE_BATTLE },
	{ gBDText_AiHPAware,    AI_SCRIPT_HP_AWARE },
	{ gBDText_AiUnknown,    AI_SCRIPT_UNKNOWN },
	{ gBDText_AiRoaming,    AI_SCRIPT_ROAMING },
	{ gBDText_AiSafari,     AI_SCRIPT_SAFARI },
	{ gBDText_AiFirstBattle, AI_SCRIPT_FIRST_BATTLE },
};

static const struct TextColor ALIGNED(4) sColorNormal =
{
	.bgColor = TEXT_COLOR_TRANSPARENT,
	.fgColor = TEXT_COLOR_DARK_GREY,
	.shadowColor = TEXT_COLOR_LIGHT_GREY,
};

static const struct TextColor ALIGNED(4) sColorSelected =
{
	.bgColor = TEXT_COLOR_TRANSPARENT,
	.fgColor = TEXT_COLOR_RED,
	.shadowColor = TEXT_COLOR_LIGHT_GREY,
};

static const struct BgTemplate sBgTemplates[] =
{
	{
		.bg = BD_BG,
		.charBaseIndex = 0,
		.mapBaseIndex = 31,
		.screenSize = 0,
		.paletteMode = 0,
		.priority = 0,
		.baseTile = 0,
	},
};

static const struct WindowTemplate ALIGNED(4) sWindowTemplates[] =
{
	[WIN_HEADER] =
	{
		.bg = BD_BG, .tilemapLeft = 1, .tilemapTop = 1, .width = 19, .height = 4,
		.paletteNum = 15, .baseBlock = 1,
	},
	[WIN_MAIN] =
	{
		.bg = BD_BG, .tilemapLeft = 1, .tilemapTop = 7, .width = 10, .height = 12,
		.paletteNum = 15, .baseBlock = 77,
	},
	[WIN_SUB] =
	{
		.bg = BD_BG, .tilemapLeft = 13, .tilemapTop = 7, .width = 16, .height = 12,
		.paletteNum = 15, .baseBlock = 197,
	},
	[WIN_MODIFY] =
	{
		.bg = BD_BG, .tilemapLeft = 22, .tilemapTop = 1, .width = 7, .height = 2,
		.paletteNum = 15, .baseBlock = 389,
	},
	DUMMY_WIN_TEMPLATE
};

static const u16 sBgColor[] = { RGB_WHITE };

static struct BDMenu* BD_Get(u8 taskId)
{
	return (struct BDMenu*) (((u32) (u16) gTasks[taskId].tStateHi << 16) | (u16) gTasks[taskId].tStateLo);
}

static void BD_Set(u8 taskId, struct BDMenu* d)
{
	gTasks[taskId].tStateLo = (u32) d & 0xFFFF;
	gTasks[taskId].tStateHi = ((u32) d >> 16) & 0xFFFF;
}

static void BD_Print(u8 windowId, u8 font, u8 x, u8 y, const struct TextColor* color, const u8* str)
{
	WindowPrint(windowId, font, x, y, color, TEXT_SPEED_FF, str);
}

static u32 BD_Pow10(u8 exp)
{
	u32 result = 1;

	while (exp-- > 0)
		result *= 10;

	return result;
}

static u8 BD_CountDigits(u32 value)
{
	u8 digits = 1;

	while (value >= 10 && digits < BD_MODIFY_MAX_DIGITS)
	{
		value /= 10;
		++digits;
	}

	return digits;
}

static u8* BD_AppendAlign(u8* dst, u8 x)
{
	dst += StringLength(dst);
	*dst++ = EXT_CTRL_CODE_BEGIN;
	*dst++ = EXT_CTRL_CODE_CLEAR_TO;
	*dst++ = x;
	*dst = EOS;
	return dst;
}

static bool8 BD_IsFoe(u8 battler, u8 other)
{
	return GetBattlerSide(battler) != GetBattlerSide(other);
}

static u8* BD_FieldPtr(const struct BDField* f, u8 battler)
{
	u8* base;
	u8 side = GetBattlerSide(battler);

	switch (f->base) {
		case BASE_MON:			base = (u8*) &gBattleMons[battler]; break;
		case BASE_STATUS3:		base = (u8*) &gStatuses3[battler]; break;
		case BASE_SIDE_TIMER:	base = (u8*) &gSideTimers[side]; break;
		case BASE_DISABLE:		base = (u8*) &gDisableStructs[battler]; break;
		case BASE_NEWBS:		base = (u8*) gNewBS; break;
		case BASE_WEATHER:		base = (u8*) &gBattleWeather; break;
		case BASE_TERRAIN:		base = (u8*) &gTerrainType; break;
		case BASE_WISH:			base = (u8*) &gWishFutureKnock; break;
		default:				return NULL;
	}

	base += f->offset;
	if (f->idx == IDX_BATTLER)
		base += battler * f->size;
	else if (f->idx == IDX_SIDE)
		base += side * f->size;

	return base;
}

static const u16 sWeatherMasks[] =
{
	0, WEATHER_RAIN_ANY, WEATHER_SANDSTORM_ANY, WEATHER_SUN_ANY, WEATHER_HAIL_ANY, WEATHER_FOG_ANY,
};

static const u16 sWeatherSet[] =
{
	0, WEATHER_RAIN_TEMPORARY, WEATHER_SANDSTORM_TEMPORARY, WEATHER_SUN_TEMPORARY, WEATHER_HAIL_TEMPORARY, WEATHER_FOG_TEMPORARY,
};

static u32 BD_GetValue(const struct BDField* f, u8 battler)
{
	u32 value;
	u8* ptr;

	switch (f->special) {
		case SP_WEATHER:
			for (u32 i = 1; i < ARRAY_COUNT(sWeatherMasks); ++i)
			{
				if (gBattleWeather & sWeatherMasks[i])
					return i;
			}
			return 0;
		case SP_ALL_STAGES:
			return gBattleMons[battler].statStages[0];
		case SP_IN_LOVE:
			return (gBattleMons[battler].status2 & STATUS2_INFATUATION) != 0;
		case SP_SHOW_HP:
			return gBattleSpritesDataPtr->bankData[battler].hpNumbersNoBars;
		case SP_SHINY:
			return IsMonShiny(GetBankPartyData(battler));
		case SP_HOLD_EFFECT:
			return ItemId_GetHoldEffect(gBattleMons[battler].item);
		case SP_HOLD_PARAM:
			return ItemId_GetHoldEffectParam(gBattleMons[battler].item);
	}

	ptr = BD_FieldPtr(f, battler);
	if (ptr == NULL)
		return 0;

	switch (f->size) {
		case 1:		value = *ptr; break;
		case 2:		value = *(u16*) ptr; break;
		default:	value = *(u32*) ptr; break;
	}

	if (f->bits != 0)
		value = (value >> f->shift) & ((1u << f->bits) - 1);

	return value;
}

static void BD_SetValue(const struct BDField* f, u8 battler, u32 value)
{
	u8* ptr;

	switch (f->special) {
		case SP_WEATHER:
			gBattleWeather = sWeatherSet[value];
			if (value != 0 && gWishFutureKnock.weatherDuration == 0)
				gWishFutureKnock.weatherDuration = 5;
			return;
		case SP_ALL_STAGES:
			for (u32 i = 0; i < ARRAY_COUNT(gBattleMons[battler].statStages); ++i)
				gBattleMons[battler].statStages[i] = value;
			return;
		case SP_IN_LOVE:
			gBattleMons[battler].status2 &= ~STATUS2_INFATUATION;
			if (value != 0)
			{
				u8 foe = GetBattlerAtPosition(BATTLE_OPPOSITE(GetBattlerPosition(battler)));
				gBattleMons[battler].status2 |= STATUS2_INFATUATED_WITH(foe);
			}
			return;
		case SP_SHOW_HP:
			gBattleSpritesDataPtr->bankData[battler].hpNumbersNoBars = value;
			return;
		case SP_SHINY:
		{
			struct Pokemon* mon = GetBankPartyData(battler);
			u32 personality = GetMonData(mon, MON_DATA_PERSONALITY, NULL);

			GiveMonNatureAndAbility(mon, GetNature(mon), personality & 1, value != 0, TRUE, TRUE);
			gBattleMons[battler].personality = GetMonData(mon, MON_DATA_PERSONALITY, NULL);
			return;
		}
		case SP_HOLD_EFFECT:
		case SP_HOLD_PARAM:
			return;
	}

	ptr = BD_FieldPtr(f, battler);
	if (ptr == NULL)
		return;

	if (f->bits != 0)
	{
		u32 mask = ((1u << f->bits) - 1) << f->shift;
		u32 current;

		switch (f->size) {
			case 1:		current = *ptr; break;
			case 2:		current = *(u16*) ptr; break;
			default:	current = *(u32*) ptr; break;
		}

		current = (current & ~mask) | ((value << f->shift) & mask);

		switch (f->size) {
			case 1:		*ptr = current; break;
			case 2:		*(u16*) ptr = current; break;
			default:	*(u32*) ptr = current; break;
		}
	}
	else
	{
		switch (f->size) {
			case 1:		*ptr = value; break;
			case 2:		*(u16*) ptr = value; break;
			default:	*(u32*) ptr = value; break;
		}
	}

	switch (f->special) {
		case SP_HP:
			if (gBattleMons[battler].hp > gBattleMons[battler].maxHP)
				gBattleMons[battler].hp = gBattleMons[battler].maxHP;
			break;
		case SP_SIDE_TIMER:
			ptr[1] = battler;
			if (value != 0)
				gSideStatuses[GetBattlerSide(battler)] |= f->arg;
			else
				gSideStatuses[GetBattlerSide(battler)] &= ~f->arg;
			break;
		case SP_SUBSTITUTE:
			if (value != 0)
			{
				gBattleMons[battler].status2 |= STATUS2_SUBSTITUTE;
				gBattleSpritesDataPtr->bankData[battler].behindSubstitute = 1;
			}
			else
			{
				gBattleMons[battler].status2 &= ~STATUS2_SUBSTITUTE;
				gBattleSpritesDataPtr->bankData[battler].behindSubstitute = 0;
			}
			break;
	}
}

enum
{
	ACTION_HEAL_BATTLER,
	ACTION_HEAL_ALL,
	ACTION_FAINT_BATTLER,
	ACTION_CURE_STATUS,
	ACTION_MAX_STAGES,
	ACTION_RESET_STAGES,
	ACTION_INSTANT_WIN,
	ACTION_INSTANT_LOSE,
	ACTION_RUN_AWAY,
	ACTION_COUNT
};

static const u8* const sActionLabels[ACTION_COUNT] =
{
	[ACTION_HEAL_BATTLER] = gBDText_HealBattler,
	[ACTION_HEAL_ALL]     = gBDText_HealAll,
	[ACTION_FAINT_BATTLER] = gBDText_FaintBattler,
	[ACTION_CURE_STATUS]  = gBDText_CureStatus,
	[ACTION_MAX_STAGES]   = gBDText_MaxStages,
	[ACTION_RESET_STAGES] = gBDText_ResetStages,
	[ACTION_INSTANT_WIN]  = gBDText_InstantWin,
	[ACTION_INSTANT_LOSE] = gBDText_InstantLose,
	[ACTION_RUN_AWAY]     = gBDText_RunAway,
};

static void BD_BuildFieldRow(u8* dst, const struct BDField* f, u8 battler)
{
	u32 value = BD_GetValue(f, battler);
	const u8* name = NULL;
	u8 x = BD_VALUE_X_NUM;

	switch (f->disp) {
		case DISP_MOVE:		name = gMoveNames[value]; break;
		case DISP_ABILITY:	name = gAbilityNames[value]; break;
		case DISP_ITEM:		name = ItemId_GetName(value); break;
		case DISP_TYPE:		name = gTypeNames[value]; break;
		case DISP_ENUM:
			if (f->names != NULL && value <= f->max)
				name = f->names[value];
			break;
	}

	StringCopy(dst, f->label);
	if (name != NULL)
		x = (f->disp == DISP_ITEM) ? BD_VALUE_X_ITEM : BD_VALUE_X_NAME;

	dst = BD_AppendAlign(dst, x);
	if (name != NULL)
		StringCopy(dst, name);
	else
		ConvertIntToDecimalStringN(dst, value, STR_CONV_MODE_LEFT_ALIGN, 5);
}

static struct Pokemon* BD_GetPartyForBattler(u8 battler)
{
	return (GetBattlerSide(battler) == B_SIDE_PLAYER) ? gPlayerParty : gEnemyParty;
}

static u8 BD_BuildRows(struct BDMenu* d)
{
	u8 count = 0;
	u8 battler = d->battler;

	switch (d->mainItem) {
		case LI_AI_FLAGS:
		{
			u8 oldActive = gActiveBattler;
			u32 flags;

			gActiveBattler = battler;
			flags = GetAIFlags();
			gActiveBattler = oldActive;

			for (u32 i = 0; i < ARRAY_COUNT(sAiFlags) && count < BD_MAX_SUB; ++i)
			{
				StringCopy(d->labels[count], sAiFlags[i].name);
				StringAppend(d->labels[count], (flags & sAiFlags[i].mask) ? gBDText_On : gBDText_Off);
				++count;
			}
			break;
		}
		case LI_AI_PARTY:
		{
			struct Pokemon* party = BD_GetPartyForBattler(battler);

			for (u32 i = 0; i < PARTY_SIZE; ++i)
			{
				u16 species = GetMonData(&party[i], MON_DATA_SPECIES2, NULL);
				u8* dst = d->labels[count];

				dst[0] = CHAR_1 + i;
				dst[1] = CHAR_SPACE;
				dst[2] = EOS;

				if (species == SPECIES_NONE)
				{
					StringAppend(dst, gBDText_NoMon);
				}
				else
				{
					StringAppend(dst, gSpeciesNames[species]);
					BD_AppendAlign(dst, 84);
					dst += StringLength(dst);
					dst = ConvertIntToDecimalStringN(dst, GetMonData(&party[i], MON_DATA_HP, NULL), STR_CONV_MODE_LEFT_ALIGN, 3);
					dst = StringCopy(dst, gBDText_Slash);
					ConvertIntToDecimalStringN(dst, GetMonData(&party[i], MON_DATA_MAX_HP, NULL), STR_CONV_MODE_LEFT_ALIGN, 3);
				}
				++count;
			}
			break;
		}
		case LI_ACTIONS:
			for (u32 i = 0; i < ACTION_COUNT; ++i)
			{
				StringCopy(d->labels[count], sActionLabels[i]);
				++count;
			}
			break;
		default:
		{
			const struct BDList* list = &sLists[d->mainItem];

			for (u32 i = 0; i < list->count && count < BD_MAX_SUB; ++i)
			{
				BD_BuildFieldRow(d->labels[count], &list->fields[i], battler);
				++count;
			}
			break;
		}
	}

	for (u32 i = 0; i < count; ++i)
	{
		d->subItems[i].name = d->labels[i];
		d->subItems[i].id = i;
	}

	return count;
}

static void BD_MoveCursorFunc(unusedArg s32 itemIndex, bool8 onInit, unusedArg struct ListMenu* list)
{
	if (!onInit)
		PlaySE(SE_SELECT);
}

static void BD_FillTemplate(struct ListMenuTemplate* t, const struct ListMenuItem* items, u8 count, u8 maxShowed, u8 windowId)
{
	t->items = items;
	t->moveCursorFunc = BD_MoveCursorFunc;
	t->itemPrintFunc = NULL;
	t->totalItems = count;
	t->maxShowed = count < maxShowed ? count : maxShowed;
	t->windowId = windowId;
	t->header_X = 0;
	t->item_X = 8;
	t->cursor_X = 0;
	t->upText_Y = 1;
	t->cursorPal = 2;
	t->fillValue = 1;
	t->cursorShadowPal = 3;
	t->lettersSpacing = 0;
	t->itemVerticalPadding = 2;
	t->scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
	t->fontId = BD_FONT;
	t->cursorKind = 0;
}

static void BD_OpenSubList(struct BDMenu* d, u16 scroll, u16 row)
{
	struct ListMenuTemplate template = {0};

	d->subCount = BD_BuildRows(d);
	FillWindowPixelBuffer(WIN_SUB, PIXEL_FILL(1));
	BD_FillTemplate(&template, d->subItems, d->subCount, 6, WIN_SUB);
	d->subList = ListMenuInit(&template, scroll, row);
	CopyWindowToVram(WIN_SUB, COPYWIN_BOTH);
}

static void BD_CloseSubList(struct BDMenu* d, bool8 save)
{
	if (d->subList == BD_NO_TASK)
		return;

	if (save)
		DestroyListMenuTask(d->subList, &d->subScroll, &d->subRow);
	else
		DestroyListMenuTask(d->subList, NULL, NULL);

	d->subList = BD_NO_TASK;
	FillWindowPixelBuffer(WIN_SUB, PIXEL_FILL(1));
	CopyWindowToVram(WIN_SUB, COPYWIN_BOTH);
}

static void BD_RefreshSubList(struct BDMenu* d)
{
	u16 scroll = 0, row = 0;

	if (d->subList != BD_NO_TASK)
		DestroyListMenuTask(d->subList, &scroll, &row);

	BD_OpenSubList(d, scroll, row);
}

static void BD_CreateMainList(struct BDMenu* d)
{
	struct ListMenuTemplate template = {0};

	BD_FillTemplate(&template, sMainListItems, LI_COUNT, 6, WIN_MAIN);
	d->mainList = ListMenuInit(&template, 0, 0);
	CopyWindowToVram(WIN_MAIN, COPYWIN_BOTH);
}

static u8 BD_CreateIcon(u16 species, s16 x, s16 y)
{
	u8 palTagIndex, spriteId, palSlot;

	if (species == SPECIES_NONE || species >= NUM_SPECIES)
		return MAX_SPRITES;

	palTagIndex = GetValidMonIconPalIndex(species);
	LoadMonIconPalette(species);
	spriteId = CreateMonIcon(species, SpriteCB_PokeIcon, x, y, 0, 0, FALSE);
	if (spriteId >= MAX_SPRITES)
		return MAX_SPRITES;

	palSlot = IndexOfSpritePaletteTag(POKE_ICON_BASE_PAL_TAG + palTagIndex);
	if (palSlot != 0xFF)
		gSprites[spriteId].oam.paletteNum = palSlot;
	gSprites[spriteId].oam.priority = 0;
	gSprites[spriteId].invisible = FALSE;
	return spriteId;
}

static void BD_DestroyIcon(u8* spriteId)
{
	if (*spriteId < MAX_SPRITES)
		DestroyMonIcon(&gSprites[*spriteId]);

	*spriteId = MAX_SPRITES;
}

static void BD_DestroyGridIcons(struct BDMenu* d)
{
	for (u32 i = 0; i < PARTY_SIZE; ++i)
		BD_DestroyIcon(&d->gridIcons[i]);
}

enum
{
	FT_TL, FT_T, FT_TR,
	FT_L, FT_R,
	FT_BL, FT_B, FT_BR,
	FT_COUNT
};

static bool8 BD_FramePixel(u32 tile, u32 x, u32 y)
{
	bool8 atRight = x >= 6, atLeft = x <= 1, atBottom = y >= 6, atTop = y <= 1;

	switch (tile) {
		case FT_T:	return atBottom;
		case FT_B:	return atTop;
		case FT_L:	return atRight;
		case FT_R:	return atLeft;
		case FT_TL:	return atRight && atBottom;
		case FT_TR:	return atLeft && atBottom;
		case FT_BL:	return atRight && atTop;
		default:	return atLeft && atTop;
	}
}

static void BD_LoadFrameTiles(void)
{
	u32 tiles[FT_COUNT][8];

	for (u32 t = 0; t < FT_COUNT; ++t)
	{
		for (u32 y = 0; y < 8; ++y)
		{
			u32 row = 0;

			for (u32 x = 0; x < 8; ++x)
			{
				if (BD_FramePixel(t, x, y))
					row |= 2u << (4 * x);
			}
			tiles[t][y] = row;
		}
	}

	CpuCopy16(tiles, (void*) (VRAM + BD_FRAME_TILE * 32), sizeof(tiles));
}

static void BD_DrawFrame(u8 x0, u8 y0, u8 x1, u8 y1)
{
	u8 w = x1 - x0 - 1;
	u8 h = y1 - y0 - 1;

	FillBgTilemapBufferRect(BD_BG, BD_FRAME_TILE + FT_T, x0 + 1, y0, w, 1, BD_FRAME_PAL);
	FillBgTilemapBufferRect(BD_BG, BD_FRAME_TILE + FT_B, x0 + 1, y1, w, 1, BD_FRAME_PAL);
	FillBgTilemapBufferRect(BD_BG, BD_FRAME_TILE + FT_L, x0, y0 + 1, 1, h, BD_FRAME_PAL);
	FillBgTilemapBufferRect(BD_BG, BD_FRAME_TILE + FT_R, x1, y0 + 1, 1, h, BD_FRAME_PAL);
	FillBgTilemapBufferRect(BD_BG, BD_FRAME_TILE + FT_TL, x0, y0, 1, 1, BD_FRAME_PAL);
	FillBgTilemapBufferRect(BD_BG, BD_FRAME_TILE + FT_TR, x1, y0, 1, 1, BD_FRAME_PAL);
	FillBgTilemapBufferRect(BD_BG, BD_FRAME_TILE + FT_BL, x0, y1, 1, 1, BD_FRAME_PAL);
	FillBgTilemapBufferRect(BD_BG, BD_FRAME_TILE + FT_BR, x1, y1, 1, 1, BD_FRAME_PAL);
}

static void BD_DrawAllFrames(void)
{
	BD_LoadFrameTiles();
	BD_DrawFrame(0, 0, 20, 5);
	BD_DrawFrame(21, 0, 29, 3);
	BD_DrawFrame(0, 6, 11, 19);
	BD_DrawFrame(12, 6, 29, 19);
	CopyBgTilemapBufferToVram(BD_BG);
}

static void BD_DrawHeader(struct BDMenu* d)
{
	u8* h = d->header;

	h[0] = CHAR_0 + d->battler;
	h[1] = EOS;
	StringAppend(h, gBDText_BattlerSep);
	StringAppend(h, gBattleMons[d->battler].nickname);

	FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(1));
	BD_Print(WIN_HEADER, BD_FONT, 38, 3, &sColorNormal, h);
	BD_Print(WIN_HEADER, BD_FONT_SMALL, 38, 20, &sColorNormal, gBDText_HelpMain);
	CopyWindowToVram(WIN_HEADER, COPYWIN_BOTH);

	BD_DestroyIcon(&d->headerIcon);
	d->headerIcon = BD_CreateIcon(gBattleMons[d->battler].species, BD_HEADER_ICON_X, BD_HEADER_ICON_Y);
}

static void BD_DrawModify(struct BDMenu* d)
{
	u8 buf[2];

	FillWindowPixelBuffer(WIN_MODIFY, PIXEL_FILL(1));
	for (u32 i = 0; i < d->digits; ++i)
	{
		u8 exp = d->digits - 1 - i;

		buf[0] = CHAR_0 + ((d->value / BD_Pow10(exp)) % 10);
		buf[1] = EOS;
		BD_Print(WIN_MODIFY, BD_FONT, 4 + i * 9, 0, exp == d->digit ? &sColorSelected : &sColorNormal, buf);
	}
	CopyWindowToVram(WIN_MODIFY, COPYWIN_BOTH);
}

static void BD_CloseModify(struct BDMenu* d)
{
	FillWindowPixelBuffer(WIN_MODIFY, PIXEL_FILL(1));
	CopyWindowToVram(WIN_MODIFY, COPYWIN_BOTH);
	d->field = NULL;
	d->active = ACTIVE_SUB;
}

static void BD_OpenModify(struct BDMenu* d, const struct BDField* f)
{
	d->field = f;
	d->min = f->min;
	d->max = f->max;
	d->value = BD_GetValue(f, d->battler);
	if (d->value > d->max)
		d->value = d->max;
	d->digits = BD_CountDigits(d->max);
	d->digit = 0;
	d->active = ACTIVE_MODIFY;
	BD_DrawModify(d);
}

static void BD_ApplyModify(struct BDMenu* d)
{
	BD_SetValue(d->field, d->battler, d->value);
	if (d->field->base == BASE_MON || d->field->special == SP_SUBSTITUTE || d->field->special == SP_ALL_STAGES)
		d->changed[d->battler] = TRUE;

	BD_DrawModify(d);
	BD_RefreshSubList(d);
}

static void BD_HealBattler(u8 battler)
{
	struct BattlePokemon* mon = &gBattleMons[battler];

	mon->hp = mon->maxHP;
	mon->status1 = 0;
	for (u32 i = 0; i < MAX_MON_MOVES; ++i)
	{
		if (mon->moves[i] != MOVE_NONE)
			mon->pp[i] = CalculatePPWithBonus(mon->moves[i], mon->ppBonuses, i);
	}
}

static void BD_SetAllStages(u8 battler, u8 value)
{
	for (u32 i = 0; i < ARRAY_COUNT(gBattleMons[battler].statStages); ++i)
		gBattleMons[battler].statStages[i] = value;
}

static void BD_StartFadeOut(u8 taskId)
{
	BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, 0);
	gTasks[taskId].func = Task_BDFadeOut;
}

static void BD_EndBattleWith(u8 taskId, u8 outcome)
{
	gBattleOutcome |= outcome;
	gBattleMainFunc = sEndTurnFuncsTable[gBattleOutcome & 0x7F];
	BD_StartFadeOut(taskId);
}

static void BD_RunAction(u8 taskId, struct BDMenu* d, u8 action)
{
	u8 b = d->battler;

	switch (action) {
		case ACTION_HEAL_BATTLER:
			BD_HealBattler(b);
			d->changed[b] = TRUE;
			break;
		case ACTION_HEAL_ALL:
			for (u32 i = 0; i < gBattlersCount; ++i)
			{
				BD_HealBattler(i);
				d->changed[i] = TRUE;
			}
			break;
		case ACTION_FAINT_BATTLER:
			gBattleMons[b].hp = 0;
			d->changed[b] = TRUE;
			break;
		case ACTION_CURE_STATUS:
			gBattleMons[b].status1 = 0;
			gBattleMons[b].status2 &= ~(STATUS2_CONFUSION | STATUS2_INFATUATION | STATUS2_FLINCHED);
			d->changed[b] = TRUE;
			break;
		case ACTION_MAX_STAGES:
			BD_SetAllStages(b, STAT_STAGE_MAX);
			break;
		case ACTION_RESET_STAGES:
			BD_SetAllStages(b, 6);
			break;
		case ACTION_INSTANT_WIN:
			BD_EndBattleWith(taskId, B_OUTCOME_WON);
			return;
		case ACTION_INSTANT_LOSE:
			BD_EndBattleWith(taskId, B_OUTCOME_LOST);
			return;
		case ACTION_RUN_AWAY:
			BD_EndBattleWith(taskId, B_OUTCOME_RAN);
			return;
	}

	PlaySE(SE_SELECT);
}

static void BD_PrintNumberAt(u8 window, u8 x, u8 y, u32 value, bool8 mark)
{
	u8 buf[10];
	u8* end = ConvertIntToDecimalStringN(buf, value, STR_CONV_MODE_LEFT_ALIGN, 4);

	if (mark)
	{
		*end++ = CHAR_EXCL_MARK;
		*end = EOS;
	}
	BD_Print(window, BD_FONT_SMALL, x, y, &sColorNormal, buf);
}

static void BD_PrintMoveLine(u8 window, u8 y, const u8* tag, u8 foe, u16 move)
{
	u8 buf[40];
	u8* p = StringCopy(buf, tag);

	*p++ = CHAR_SPACE;
	*p++ = CHAR_0 + foe;
	*p++ = CHAR_SPACE;
	*p = EOS;
	StringAppend(buf, move != MOVE_NONE ? gMoveNames[move] : gBDText_NoMon);
	BD_Print(window, BD_FONT_SMALL, 0, y, &sColorNormal, buf);
}

static void BD_DrawAIMovesView(struct BDMenu* d)
{
	u8 foes[2];
	u8 foeCount = 0;
	u8 atk = d->battler;
	u8 buf[2];
	u8 y;

	for (u32 b = 0; b < gBattlersCount && foeCount < 2; ++b)
	{
		if (BD_IsFoe(atk, b))
			foes[foeCount++] = b;
	}

	FillWindowPixelBuffer(WIN_SUB, PIXEL_FILL(1));

	buf[1] = EOS;
	for (u32 k = 0; k < foeCount; ++k)
	{
		buf[0] = CHAR_0 + foes[k];
		BD_Print(WIN_SUB, BD_FONT_SMALL, 70 + k * 32, 0, &sColorNormal, buf);
	}

	for (u32 i = 0; i < MAX_MON_MOVES; ++i)
	{
		u16 move = gBattleMons[atk].moves[i];

		y = 10 * (i + 1);
		BD_Print(WIN_SUB, BD_FONT_SMALL, 4, y, &sColorNormal, move != MOVE_NONE ? gMoveNames[move] : gBDText_NoMon);

		for (u32 k = 0; k < foeCount; ++k)
		{
			u8 foe = foes[k];
			u32 dmg = 0;

			if (move != MOVE_NONE && gBattleMoves[move].power != 0 && gBattleMons[foe].species != SPECIES_NONE && gBattleMons[atk].hp != 0)
				dmg = AI_CalcDmg(atk, foe, move, NULL);

			if (dmg == 0)
				BD_Print(WIN_SUB, BD_FONT_SMALL, 70 + k * 32, y, &sColorNormal, gBDText_NoMon);
			else
				BD_PrintNumberAt(WIN_SUB, 70 + k * 32, y, dmg, dmg >= gBattleMons[foe].hp);
		}
	}

	y = 10 * (MAX_MON_MOVES + 1) + 14;
	for (u32 k = 0; k < foeCount; ++k)
	{
		BD_PrintMoveLine(WIN_SUB, y, gBDText_Pred, foes[k], gNewBS->ai.movePredictions[atk][foes[k]]);
		BD_PrintMoveLine(WIN_SUB, y + 10, gBDText_Best, foes[k], gNewBS->ai.strongestMove[atk][foes[k]]);
		y += 20;
	}

	CopyWindowToVram(WIN_SUB, COPYWIN_BOTH);
}

static void BD_DrawPartyDetailView(struct BDMenu* d)
{
	struct Pokemon* mon = &BD_GetPartyForBattler(d->battler)[d->partySlot];
	u16 species = GetMonData(mon, MON_DATA_SPECIES2, NULL);
	u8 buf[40];
	u8* p;

	FillWindowPixelBuffer(WIN_SUB, PIXEL_FILL(1));
	BD_DestroyIcon(&d->detailIcon);

	if (species != SPECIES_NONE)
	{
		BD_Print(WIN_SUB, BD_FONT, 4, 0, &sColorNormal, gSpeciesNames[species]);

		p = StringCopy(buf, gBDText_LvPrefix);
		p = ConvertIntToDecimalStringN(p, GetMonData(mon, MON_DATA_LEVEL, NULL), STR_CONV_MODE_LEFT_ALIGN, 3);
		*p++ = CHAR_SPACE;
		p = ConvertIntToDecimalStringN(p, GetMonData(mon, MON_DATA_HP, NULL), STR_CONV_MODE_LEFT_ALIGN, 3);
		p = StringCopy(p, gBDText_Slash);
		ConvertIntToDecimalStringN(p, GetMonData(mon, MON_DATA_MAX_HP, NULL), STR_CONV_MODE_LEFT_ALIGN, 3);
		BD_Print(WIN_SUB, BD_FONT_SMALL, 4, 18, &sColorNormal, buf);

		for (u32 i = 0; i < MAX_MON_MOVES; ++i)
		{
			u16 move = GetMonData(mon, MON_DATA_MOVE1 + i, NULL);

			BD_Print(WIN_SUB, BD_FONT_SMALL, 4, 32 + i * 10, &sColorNormal, move != MOVE_NONE ? gMoveNames[move] : gBDText_NoMon);
		}

		BD_Print(WIN_SUB, BD_FONT_SMALL, 4, 32 + MAX_MON_MOVES * 10 + 4, &sColorNormal,
			ItemId_GetName(GetMonData(mon, MON_DATA_HELD_ITEM, NULL)));

		d->detailIcon = BD_CreateIcon(species, BD_SUB_PIXEL_X + 108, BD_SUB_PIXEL_Y + 20);
	}

	CopyWindowToVram(WIN_SUB, COPYWIN_BOTH);
}

static void BD_DrawPartyGrid(struct BDMenu* d, bool8 rebuildIcons)
{
	struct Pokemon* party = BD_GetPartyForBattler(d->battler);
	u8 buf[12];

	FillWindowPixelBuffer(WIN_SUB, PIXEL_FILL(1));
	if (rebuildIcons)
		BD_DestroyGridIcons(d);

	for (u32 i = 0; i < PARTY_SIZE; ++i)
	{
		u16 species = GetMonData(&party[i], MON_DATA_SPECIES2, NULL);
		u8 x = (i % BD_GRID_COLS) * BD_GRID_CELL_W;
		u8 y = (i / BD_GRID_COLS) * BD_GRID_CELL_H;
		bool8 selected = (i == d->gridCursor);

		if (selected)
			BD_Print(WIN_SUB, BD_FONT_SMALL, x, y + 14, &sColorSelected, gBDText_ArrowRight);

		if (species == SPECIES_NONE)
		{
			BD_Print(WIN_SUB, BD_FONT_SMALL, x + 20, y + 16, &sColorNormal, gBDText_NoMon);
			continue;
		}

		if (rebuildIcons)
			d->gridIcons[i] = BD_CreateIcon(species, BD_SUB_PIXEL_X + x + 24, BD_SUB_PIXEL_Y + y + 18);

		if (GetMonData(&party[i], MON_DATA_HP, NULL) == 0)
		{
			StringCopy(buf, gBDText_Fnt);
		}
		else
		{
			u8* p = StringCopy(buf, gBDText_LvPrefix);

			ConvertIntToDecimalStringN(p, GetMonData(&party[i], MON_DATA_LEVEL, NULL), STR_CONV_MODE_LEFT_ALIGN, 3);
		}
		BD_Print(WIN_SUB, BD_FONT_SMALL, x + 12, y + 36, selected ? &sColorSelected : &sColorNormal, buf);
	}

	CopyWindowToVram(WIN_SUB, COPYWIN_BOTH);
}

static void BD_RedrawView(struct BDMenu* d)
{
	if (d->view == VIEW_AI_MOVES)
		BD_DrawAIMovesView(d);
	else if (d->view == VIEW_PARTY_GRID)
		BD_DrawPartyGrid(d, TRUE);
	else if (d->view == VIEW_PARTY_DETAIL)
		BD_DrawPartyDetailView(d);
}

static void BD_ChangeBattler(struct BDMenu* d, s8 delta)
{
	d->battler = (d->battler + gBattlersCount + delta) % gBattlersCount;
	BD_DrawHeader(d);

	if (d->active == ACTIVE_MODIFY)
		BD_CloseModify(d);

	if (d->active == ACTIVE_SUB)
		BD_RefreshSubList(d);
	else if (d->active == ACTIVE_VIEW)
		BD_RedrawView(d);
}

static void BD_HandleMainInput(struct BDMenu* d)
{
	s32 id = ListMenu_ProcessInput(d->mainList);

	if (id == LIST_NOTHING_CHOSEN || id == LIST_CANCEL || id >= LI_COUNT)
		return;

	d->mainItem = id;
	if (id == LI_AI_MOVES)
	{
		d->view = VIEW_AI_MOVES;
		d->active = ACTIVE_VIEW;
		BD_DrawAIMovesView(d);
		return;
	}

	if (id == LI_AI_PARTY)
	{
		d->view = VIEW_PARTY_GRID;
		d->active = ACTIVE_VIEW;
		d->gridCursor = 0;
		BD_DrawPartyGrid(d, TRUE);
		return;
	}

	BD_OpenSubList(d, 0, 0);
	d->active = ACTIVE_SUB;
}

static void BD_HandleSubInput(u8 taskId, struct BDMenu* d)
{
	s32 id = ListMenu_ProcessInput(d->subList);

	if (id == LIST_NOTHING_CHOSEN)
		return;

	if (id == LIST_CANCEL)
	{
		BD_CloseSubList(d, FALSE);
		d->active = ACTIVE_MAIN;
		return;
	}

	switch (d->mainItem) {
		case LI_AI_FLAGS:
			break;
		case LI_AI_PARTY:
			BD_CloseSubList(d, TRUE);
			d->partySlot = id;
			d->view = VIEW_PARTY_DETAIL;
			d->active = ACTIVE_VIEW;
			BD_DrawPartyDetailView(d);
			break;
		case LI_ACTIONS:
			BD_RunAction(taskId, d, id);
			if (gTasks[taskId].func == Task_BDInput)
				BD_RefreshSubList(d);
			break;
		default:
		{
			const struct BDField* f = &sLists[d->mainItem].fields[id];

			if (f->readOnly)
				PlaySE(SE_ERROR);
			else
				BD_OpenModify(d, f);
			break;
		}
	}
}

static void BD_HandleModifyInput(struct BDMenu* d)
{
	s32 value = d->value;
	u32 step = BD_Pow10(d->digit);

	if (JOY_NEW(A_BUTTON | B_BUTTON))
	{
		BD_CloseModify(d);
	}
	else if (JOY_NEW(DPAD_LEFT))
	{
		if (d->digit + 1 < d->digits)
			++d->digit;
		BD_DrawModify(d);
	}
	else if (JOY_NEW(DPAD_RIGHT))
	{
		if (d->digit > 0)
			--d->digit;
		BD_DrawModify(d);
	}
	else if (JOY_NEW_AND_REPEATED(DPAD_UP))
	{
		value += step;
		if (value > (s32) d->max)
			value = d->min;
		d->value = value;
		BD_ApplyModify(d);
	}
	else if (JOY_NEW_AND_REPEATED(DPAD_DOWN))
	{
		value -= step;
		if (value < (s32) d->min)
			value = d->max;
		d->value = value;
		BD_ApplyModify(d);
	}
}

static void BD_HandleViewInput(struct BDMenu* d)
{
	if (d->view == VIEW_PARTY_GRID)
	{
		struct Pokemon* party = BD_GetPartyForBattler(d->battler);
		u8 old = d->gridCursor;

		if (JOY_NEW(DPAD_RIGHT))
			d->gridCursor = (d->gridCursor + 1) % PARTY_SIZE;
		else if (JOY_NEW(DPAD_LEFT))
			d->gridCursor = (d->gridCursor + PARTY_SIZE - 1) % PARTY_SIZE;
		else if (JOY_NEW(DPAD_DOWN) || JOY_NEW(DPAD_UP))
			d->gridCursor = (d->gridCursor + BD_GRID_COLS) % PARTY_SIZE;

		if (d->gridCursor != old)
		{
			PlaySE(SE_SELECT);
			BD_DrawPartyGrid(d, FALSE);
		}
		else if (JOY_NEW(A_BUTTON))
		{
			if (GetMonData(&party[d->gridCursor], MON_DATA_SPECIES2, NULL) == SPECIES_NONE)
			{
				PlaySE(SE_ERROR);
			}
			else
			{
				BD_DestroyGridIcons(d);
				d->partySlot = d->gridCursor;
				d->view = VIEW_PARTY_DETAIL;
				BD_DrawPartyDetailView(d);
			}
		}
		else if (JOY_NEW(B_BUTTON))
		{
			BD_DestroyGridIcons(d);
			d->view = VIEW_NONE;
			FillWindowPixelBuffer(WIN_SUB, PIXEL_FILL(1));
			CopyWindowToVram(WIN_SUB, COPYWIN_BOTH);
			d->active = ACTIVE_MAIN;
		}
		return;
	}

	if (!JOY_NEW(B_BUTTON))
		return;

	if (d->view == VIEW_PARTY_DETAIL)
	{
		BD_DestroyIcon(&d->detailIcon);
		d->view = VIEW_PARTY_GRID;
		BD_DrawPartyGrid(d, TRUE);
	}
	else
	{
		d->view = VIEW_NONE;
		FillWindowPixelBuffer(WIN_SUB, PIXEL_FILL(1));
		CopyWindowToVram(WIN_SUB, COPYWIN_BOTH);
		d->active = ACTIVE_MAIN;
	}
}

static void Task_BDInput(u8 taskId)
{
	struct BDMenu* d = BD_Get(taskId);

	if (JOY_NEW(SELECT_BUTTON) || (JOY_NEW(B_BUTTON) && d->active == ACTIVE_MAIN))
	{
		BD_StartFadeOut(taskId);
		return;
	}

	if (JOY_NEW(R_BUTTON))
		BD_ChangeBattler(d, 1);
	else if (JOY_NEW(L_BUTTON))
		BD_ChangeBattler(d, -1);

	switch (d->active) {
		case ACTIVE_MAIN:	BD_HandleMainInput(d); break;
		case ACTIVE_SUB:	BD_HandleSubInput(taskId, d); break;
		case ACTIVE_MODIFY:	BD_HandleModifyInput(d); break;
		case ACTIVE_VIEW:	BD_HandleViewInput(d); break;
	}
}

static void Task_BDFadeIn(u8 taskId)
{
	if (!gPaletteFade->active)
		gTasks[taskId].func = Task_BDInput;
}

static void BD_WriteBack(struct BDMenu* d)
{
	for (u32 i = 0; i < MAX_BATTLERS_COUNT; ++i)
	{
		struct Pokemon* mon;
		struct BattlePokemon* bm;

		if (!d->changed[i])
			continue;

		mon = GetBankPartyData(i);
		bm = &gBattleMons[i];

		SetMonData(mon, MON_DATA_HELD_ITEM, &bm->item);
		SetMonData(mon, MON_DATA_STATUS, &bm->status1);
		SetMonData(mon, MON_DATA_HP, &bm->hp);
		SetMonData(mon, MON_DATA_MAX_HP, &bm->maxHP);
		for (u32 j = 0; j < MAX_MON_MOVES; ++j)
		{
			SetMonData(mon, MON_DATA_MOVE1 + j, &bm->moves[j]);
			SetMonData(mon, MON_DATA_PP1 + j, &bm->pp[j]);
		}
	}
}

static void Task_BDFadeOut(u8 taskId)
{
	struct BDMenu* d;

	if (gPaletteFade->active)
		return;

	d = BD_Get(taskId);
	BD_DestroyIcon(&d->headerIcon);
	BD_DestroyIcon(&d->detailIcon);
	BD_DestroyGridIcons(d);
	DestroyListMenuTask(d->mainList, NULL, NULL);
	if (d->subList != BD_NO_TASK)
		DestroyListMenuTask(d->subList, NULL, NULL);

	FreeAllWindowBuffers();
	BD_WriteBack(d);
	Free(d);
	DestroyTask(taskId);
	SetMainCallback2(ReshowBattleScreenAfterMenu);
}

static void VBlankCB_BattleDebug(void)
{
	LoadOam();
	ProcessSpriteCopyRequests();
	TransferPlttBuffer();
}

static void MainCB2_BattleDebug(void)
{
	RunTasks();
	AnimateSprites();
	BuildOamBuffer();
	DoScheduledBgTilemapCopiesToVram();
	UpdatePaletteFade();
}

static void CB2_BattleDebugMenu(void)
{
	struct BDMenu* d;
	u8 taskId;

	switch (gMain.state)
	{
	case 0:
		SetVBlankCallback(NULL);
		SetHBlankCallback(NULL);
		DmaFill16(3, 0, VRAM, VRAM_SIZE);
		DmaFill32(3, 0, OAM, OAM_SIZE);
		DmaFill16(3, 0, PLTT, PLTT_SIZE);
		gMain.state++;
		break;
	case 1:
		ScanlineEffect_Stop();
		DeactivateAllTextPrinters();
		FreeAllWindowBuffers();
		ResetTasks();
		ResetSpriteData();
		ResetTempTileDataBuffers();
		ResetPaletteFade();
		FreeAllSpritePalettes();
		d = AllocZeroed(sizeof(struct BDMenu));
		if (d == NULL)
		{
			FreeAllWindowBuffers();
			SetMainCallback2(ReshowBattleScreenAfterMenu);
			break;
		}
		taskId = CreateTask(Task_BDFadeIn, 0);
		BD_Set(taskId, d);
		d->battler = 0;
		for (u32 i = 0; i < gBattlersCount; ++i)
		{
			if (gBattlerControllerFuncs[i] == Controller_WaitForDebug)
			{
				d->battler = i;
				break;
			}
		}
		d->subList = BD_NO_TASK;
		d->headerIcon = MAX_SPRITES;
		d->detailIcon = MAX_SPRITES;
		for (u32 i = 0; i < PARTY_SIZE; ++i)
			d->gridIcons[i] = MAX_SPRITES;
		gMain.state++;
		break;
	case 2:
		ResetBgsAndClearDma3BusyFlags(0);
		InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
		ChangeBgX(BD_BG, 0, 0);
		ChangeBgY(BD_BG, 0, 0);
		gMain.state++;
		break;
	case 3:
		LoadPalette(sBgColor, 0, sizeof(sBgColor));
		LoadPalette(stdpal_get(0), 0xF0, 0x20);
		gMain.state++;
		break;
	case 4:
		SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
		SetGpuReg(REG_OFFSET_BLDCNT, 0);
		SetGpuReg(REG_OFFSET_BLDALPHA, 0);
		SetGpuReg(REG_OFFSET_BLDY, 0);
		ShowBg(BD_BG);
		InitWindows(sWindowTemplates);
		DeactivateAllTextPrinters();
		for (u32 i = WIN_HEADER; i <= WIN_MODIFY; ++i)
		{
			FillWindowPixelBuffer(i, PIXEL_FILL(1));
			PutWindowTilemap(i);
			CopyWindowToVram(i, COPYWIN_BOTH);
		}
		BD_DrawAllFrames();
		gMain.state++;
		break;
	case 5:
		taskId = FindTaskIdByFunc(Task_BDFadeIn);
		d = BD_Get(taskId);
		BD_DrawHeader(d);
		BD_CreateMainList(d);
		d->active = ACTIVE_MAIN;
		BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB_BLACK);
		gMain.state++;
		break;
	case 6:
		SetVBlankCallback(VBlankCB_BattleDebug);
		SetMainCallback2(MainCB2_BattleDebug);
		break;
	}
}

static void Controller_WaitForDebug(void)
{
	if (gMain.callback2 == BattleMainCB2 && !gPaletteFade->active)
	{
		if (gBattleOutcome != 0)
			PlayerBufferExecCompleted();
		else
			PlayerHandleChooseAction();
	}
}

static void Controller_DebugFadeOut(void)
{
	if (!gPaletteFade->active)
	{
		SetMainCallback2(CB2_BattleDebugMenu);
		gBattlerControllerFuncs[gActiveBattler] = Controller_WaitForDebug;
	}
}

void DebugBattleMenu_Open(void)
{
	PlaySE(SE_SELECT);
	BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, 0);
	gBattlerControllerFuncs[gActiveBattler] = Controller_DebugFadeOut;
}

#endif
