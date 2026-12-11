#include "defines.h"
#include "../include/coins.h"
#include "../include/event_data.h"
#include "../include/event_object_movement.h"
#include "../include/field_screen_effect.h"
#include "../include/field_weather.h"
#include "../include/item.h"
#include "../include/item_icon.h"
#include "../include/list_menu.h"
#include "../include/m4a.h"
#include "../include/malloc.h"
#include "../include/menu.h"
#include "../include/money.h"
#include "../include/overworld.h"
#include "../include/pokemon.h"
#include "../include/pokemon_icon.h"
#include "../include/pokemon_storage_system.h"
#include "../include/random.h"
#include "../include/script.h"
#include "../include/sound.h"
#include "../include/sprite.h"
#include "../include/string_util.h"
#include "../include/task.h"
#include "../include/text.h"
#include "../include/window.h"
#include "../include/constants/battle.h"
#include "../include/constants/flags.h"
#include "../include/constants/items.h"
#include "../include/constants/maps.h"
#include "../include/constants/moves.h"
#include "../include/constants/opponents.h"
#include "../include/constants/pokemon.h"
#include "../include/constants/songs.h"
#include "../include/constants/species.h"
#include "../include/constants/vars.h"
#include "../include/constants/field_weather.h"

#include "../include/new/build_pokemon.h"
#include "../include/new/debug_main_menu_text.h"
#include "../include/new/catching.h"
#include "../include/new/debug_main_menu.h"
#include "../include/new/item.h"
#include "../include/new/pokemon_storage_system.h"
#include "../include/new/ram_locs.h"
#include "../include/new/util.h"
#include "../include/new/wild_encounter.h"

#ifdef DEBUG_EXPANSION_MENU

void DebugMenu_Fly(void);
void DebugMenu_Dex(void);
void DebugMenu_SetTeamToLevel100(void);
void DebugMenu_ShinyTeam(void);

extern const u8 SystemScript_DebugMenu[];
extern const u8 SystemScript_DebugMainMenu_WildBattle[];
extern const u8 SystemScript_DebugMainMenu_Fly[];
extern const u8 SystemScript_DebugMainMenu_TrainerBattle[];
extern u8 gMoveNames[][MOVE_NAME_LENGTH + 1];

extern const u8 gDebugMenuText_Utilities[];
extern const u8 gDebugMenuText_PCBag[];
extern const u8 gDebugMenuText_Party[];
extern const u8 gDebugMenuText_Give[];
extern const u8 gDebugMenuText_Player[];
extern const u8 gDebugMenuText_Battle[];
extern const u8 gDebugMenuText_FlagsVars[];
extern const u8 gDebugMenuText_Sound[];
extern const u8 gDebugMenuText_Legacy[];
extern const u8 gDebugMenuText_FlySpots[];
extern const u8 gDebugMenuText_Warp[];
extern const u8 gDebugMenuText_Weather[];
extern const u8 gDebugMenuText_HealParty[];
extern const u8 gDebugMenuText_CheatStart[];
extern const u8 gDebugMenuText_SetFlag[];
extern const u8 gDebugMenuText_SetVar[];
extern const u8 gDebugMenuText_DexAll[];
extern const u8 gDebugMenuText_TogglePokedex[];
extern const u8 gDebugMenuText_ToggleNatDex[];
extern const u8 gDebugMenuText_ToggleRunShoes[];
extern const u8 gDebugMenuText_ToggleBadges[];
extern const u8 gDebugMenuText_ToggleGameClear[];
extern const u8 gDebugMenuText_ToggleNoEncounters[];
extern const u8 gDebugMenuText_ToggleNoCatching[];
extern const u8 gDebugMenuText_ToggleNoBag[];
extern const u8 gDebugMenuText_FillItems[];
extern const u8 gDebugMenuText_FillBalls[];
extern const u8 gDebugMenuText_FillTMs[];
extern const u8 gDebugMenuText_FillBerries[];
extern const u8 gDebugMenuText_FillKeyItems[];
extern const u8 gDebugMenuText_ClearBag[];
extern const u8 gDebugMenuText_ClearBoxes[];
extern const u8 gDebugMenuText_Level100Team[];
extern const u8 gDebugMenuText_ShinyTeam[];
extern const u8 gDebugMenuText_MaxFriendship[];
extern const u8 gDebugMenuText_GivePokerus[];
extern const u8 gDebugMenuText_ClearPokerus[];
extern const u8 gDebugMenuText_FaintParty[];
extern const u8 gDebugMenuText_ClearParty[];
extern const u8 gDebugMenuText_GiveItem[];
extern const u8 gDebugMenuText_GivePokemon[];
extern const u8 gDebugMenuText_MaxMoney[];
extern const u8 gDebugMenuText_MaxCoins[];
extern const u8 gDebugMenuText_ToggleGender[];
extern const u8 gDebugMenuText_NewTrainerId[];
extern const u8 gDebugMenuText_WildBattle[];
extern const u8 gDebugMenuText_SoundEffects[];
extern const u8 gDebugMenuText_Music[];
extern const u8 gDebugMenuText_Arrow[];
extern const u8 gDebugMenuText_On[];
extern const u8 gDebugMenuText_Off[];
extern const u8 gDebugMenuText_InFlag[];
extern const u8 gDebugMenuText_InVar[];
extern const u8 gDebugMenuText_InValue[];
extern const u8 gDebugMenuText_InItem[];
extern const u8 gDebugMenuText_InQuantity[];
extern const u8 gDebugMenuText_InSpecies[];
extern const u8 gDebugMenuText_InLevel[];
extern const u8 gDebugMenuText_InShiny[];
extern const u8 gDebugMenuText_InMapGroup[];
extern const u8 gDebugMenuText_InMapNum[];
extern const u8 gDebugMenuText_InWarpId[];
extern const u8 gDebugMenuText_InWeather[];
extern const u8 gDebugMenuText_InSfx[];
extern const u8 gDebugMenuText_InMusic[];
extern const u8 gDebugMenuText_True[];
extern const u8 gDebugMenuText_False[];
extern const u8 gDebugMenuText_Hex[];
extern const u8 gDebugMenuText_InvalidMap[];
extern const u8 gDebugMenuText_WarpCount[];
extern const u8 gDebugMenuText_HelpNormal[];
extern const u8 gDebugMenuText_HelpToggle[];
extern const u8 gDebugMenuText_HelpSound[];
extern const u8 gDebugMenuText_Digit0[];
extern const u8 gDebugMenuText_Digit1[];
extern const u8 gDebugMenuText_Digit2[];
extern const u8 gDebugMenuText_Digit3[];
extern const u8 gDebugMenuText_Digit4[];

#define DEBUG_MENU_FONT			2
#define DEBUG_WINDOW_NONE		0xFF

#define DEBUG_MAIN_LEFT			0
#define DEBUG_MAIN_TOP			0
#define DEBUG_MAIN_WIDTH		18
#define DEBUG_MAIN_HEIGHT		18
#define DEBUG_MAIN_VISIBLE		8
#define DEBUG_ITEM_PADDING		2

#define DEBUG_INPUT_LEFT		15
#define DEBUG_INPUT_TOP			0
#define DEBUG_INPUT_WIDTH		13
#define DEBUG_INPUT_HEIGHT		10
#define DEBUG_INPUT_LINE_H		16
#define DEBUG_INPUT_VALUE_X		52
#define DEBUG_ICON_X			204
#define DEBUG_ICON_Y			56

#define DEBUG_MAX_ITEMS			16
#define DEBUG_LABEL_LEN			32
#define DEBUG_MAX_DEPTH			4

#define DEBUG_ICON_TAG			0xDAF1

#define DEBUG_FILL_QUANTITY		99
#define DEBUG_FRIENDSHIP_MAX	255

enum DebugOptionType
{
	DBG_SUBMENU,
	DBG_FUNC,
	DBG_FLAG,
	DBG_INPUT,
	DBG_SCRIPT,
	DBG_CLOSE,
};

struct DebugMenuOption
{
	const u8* text;
	u8 type;
	u16 arg;
	const void* data;
	void (*func)(void);
	bool8 (*stateFunc)(void);
};

#define EDIT_FIELD_COUNT 29

enum DebugInputType
{
	INPUT_FLAG,
	INPUT_VAR,
	INPUT_VAR_VALUE,
	INPUT_ITEM,
	INPUT_ITEM_QUANTITY,
	INPUT_MON_SPECIES,
	INPUT_MON_LEVEL,
	INPUT_MON_SHINY,
	INPUT_WARP_GROUP,
	INPUT_WARP_MAP,
	INPUT_WARP_ID,
	INPUT_WEATHER,
	INPUT_SE,
	INPUT_MUSIC,
	INPUT_WILD_SPECIES,
	INPUT_WILD_LEVEL,
	INPUT_EDIT_SLOT,
	INPUT_EDIT_FIELD,
	INPUT_EDIT_VALUE,
	INPUT_TRAINER,
	INPUT_COUNT
};

enum DebugDisplay
{
	DISPLAY_NUMBER,
	DISPLAY_FLAG,
	DISPLAY_VAR,
	DISPLAY_ITEM,
	DISPLAY_SPECIES,
	DISPLAY_BOOL,
	DISPLAY_MAP,
	DISPLAY_SOUND,
	DISPLAY_PARTY_SLOT,
	DISPLAY_EDIT_FIELD,
	DISPLAY_EDIT_VALUE,
};

struct DebugInputDef
{
	const u8* title;
	u32 min;
	u32 max;
	u32 initial;
	u8 digits;
	u8 display;
};

enum DebugIconKind
{
	ICON_NONE,
	ICON_MON,
	ICON_ITEM,
};

struct DebugMenuState
{
	const struct DebugMenuOption* menuStack[DEBUG_MAX_DEPTH];
	u16 scroll[DEBUG_MAX_DEPTH];
	u16 row[DEBUG_MAX_DEPTH];
	u8 depth;
	u8 listTaskId;
	u8 mainWindow;
	u8 extraWindow;

	u8 iconSprite;
	u8 iconKind;
	u16 iconId;

	u8 inputType;
	u8 digit;
	u8 inDigits;
	u32 inMin;
	u32 inMax;
	u32 inputValue;
	u32 scratch[3];
	u16 currentSong;

	struct ListMenuItem listItems[DEBUG_MAX_ITEMS];
	u8 labels[DEBUG_MAX_ITEMS][DEBUG_LABEL_LEN];
};

#define tStateLo data[0]
#define tStateHi data[1]

static const struct TextColor sDebugTextColor =
{
	.bgColor = TEXT_COLOR_TRANSPARENT,
	.fgColor = TEXT_COLOR_DARK_GREY,
	.shadowColor = TEXT_COLOR_LIGHT_GREY,
};

static void Task_DebugMenu(u8 taskId);
static void Task_DebugInput(u8 taskId);
static void Debug_ShowMenu(u8 taskId);
static void Debug_DrawInput(u8 taskId);
static void Debug_OpenInput(u8 taskId, u8 type);
static void Debug_BeginInput(u8 taskId, u8 type, u32 value);
static void Debug_BeginInputRange(u8 taskId, u8 type, u32 value, u32 min, u32 max);

static bool8 Debug_StateBadges(void);

static void Debug_Util_HealParty(void);
static void Debug_Util_CheatStart(void);
static void Debug_Util_UnlockFlySpots(void);
static void Debug_Party_HatchEggs(void);
static void Debug_Flags_DexAll(void);
static void Debug_Flags_ToggleBadges(void);
static void Debug_Bag_FillItems(void);
static void Debug_Bag_FillBalls(void);
static void Debug_Bag_FillTMs(void);
static void Debug_Bag_FillBerries(void);
static void Debug_Bag_FillKeyItems(void);
static void Debug_Bag_Clear(void);
static void Debug_Bag_ClearBoxes(void);
static void Debug_Party_Level100(void);
static void Debug_Party_Shiny(void);
static void Debug_Party_MaxFriendship(void);
static void Debug_Party_GivePokerus(void);
static void Debug_Party_ClearPokerus(void);
static void Debug_Party_Faint(void);
static void Debug_Party_Clear(void);
static void Debug_Give_MaxMoney(void);
static void Debug_Give_MaxCoins(void);
static void Debug_Player_ToggleGender(void);
static void Debug_Player_NewTrainerId(void);

static const struct DebugMenuOption sDebugMenu_Sound[] =
{
	{ .text = gDebugMenuText_SoundEffects, .type = DBG_INPUT, .arg = INPUT_SE },
	{ .text = gDebugMenuText_Music,        .type = DBG_INPUT, .arg = INPUT_MUSIC },
	{ .text = NULL },
};

static const struct DebugMenuOption sDebugMenu_Battle[] =
{
	{ .text = gDebugMenuText_WildBattle, .type = DBG_INPUT, .arg = INPUT_WILD_SPECIES },
	{ .text = gDebugMenuText_TrainerBattle, .type = DBG_INPUT, .arg = INPUT_TRAINER },
	{ .text = NULL },
};

static const struct DebugMenuOption sDebugMenu_Player[] =
{
	{ .text = gDebugMenuText_ToggleGender, .type = DBG_FUNC, .func = Debug_Player_ToggleGender },
	{ .text = gDebugMenuText_NewTrainerId, .type = DBG_FUNC, .func = Debug_Player_NewTrainerId },
	{ .text = NULL },
};

static const struct DebugMenuOption sDebugMenu_Give[] =
{
	{ .text = gDebugMenuText_GiveItem,    .type = DBG_INPUT, .arg = INPUT_ITEM },
	{ .text = gDebugMenuText_GivePokemon, .type = DBG_INPUT, .arg = INPUT_MON_SPECIES },
	{ .text = gDebugMenuText_MaxMoney,    .type = DBG_FUNC,  .func = Debug_Give_MaxMoney },
	{ .text = gDebugMenuText_MaxCoins,    .type = DBG_FUNC,  .func = Debug_Give_MaxCoins },
	{ .text = NULL },
};

static const struct DebugMenuOption sDebugMenu_Party[] =
{
	{ .text = gDebugMenuText_EditPokemon,     .type = DBG_INPUT, .arg = INPUT_EDIT_SLOT },
	{ .text = gDebugMenuText_HealParty,       .type = DBG_FUNC, .func = Debug_Util_HealParty },
	{ .text = gDebugMenuText_Level100Team,    .type = DBG_FUNC, .func = Debug_Party_Level100 },
	{ .text = gDebugMenuText_ShinyTeam,       .type = DBG_FUNC, .func = Debug_Party_Shiny },
	{ .text = gDebugMenuText_MaxFriendship,   .type = DBG_FUNC, .func = Debug_Party_MaxFriendship },
	{ .text = gDebugMenuText_GivePokerus,     .type = DBG_FUNC, .func = Debug_Party_GivePokerus },
	{ .text = gDebugMenuText_ClearPokerus,    .type = DBG_FUNC, .func = Debug_Party_ClearPokerus },
	{ .text = gDebugMenuText_FaintParty,      .type = DBG_FUNC, .func = Debug_Party_Faint },
	{ .text = gDebugMenuText_ClearParty,      .type = DBG_FUNC, .func = Debug_Party_Clear },
	{ .text = gDebugMenuText_HatchEggs,       .type = DBG_FUNC, .func = Debug_Party_HatchEggs },
	{ .text = NULL },
};

static const struct DebugMenuOption sDebugMenu_PCBag[] =
{
	{ .text = gDebugMenuText_FillItems,    .type = DBG_FUNC, .func = Debug_Bag_FillItems },
	{ .text = gDebugMenuText_FillBalls,    .type = DBG_FUNC, .func = Debug_Bag_FillBalls },
	{ .text = gDebugMenuText_FillTMs,      .type = DBG_FUNC, .func = Debug_Bag_FillTMs },
	{ .text = gDebugMenuText_FillBerries,  .type = DBG_FUNC, .func = Debug_Bag_FillBerries },
	{ .text = gDebugMenuText_FillKeyItems, .type = DBG_FUNC, .func = Debug_Bag_FillKeyItems },
	{ .text = gDebugMenuText_ClearBag,     .type = DBG_FUNC, .func = Debug_Bag_Clear },
	{ .text = gDebugMenuText_ClearBoxes,   .type = DBG_FUNC, .func = Debug_Bag_ClearBoxes },
	{ .text = NULL },
};

static const struct DebugMenuOption sDebugMenu_FlagsVars[] =
{
	{ .text = gDebugMenuText_SetFlag,          .type = DBG_INPUT, .arg = INPUT_FLAG },
	{ .text = gDebugMenuText_SetVar,           .type = DBG_INPUT, .arg = INPUT_VAR },
	{ .text = gDebugMenuText_DexAll,           .type = DBG_FUNC,  .func = Debug_Flags_DexAll },
	{ .text = gDebugMenuText_TogglePokedex,    .type = DBG_FLAG,  .arg = FLAG_SYS_POKEDEX_GET },
	{ .text = gDebugMenuText_ToggleNatDex,     .type = DBG_FLAG,  .arg = FLAG_SYS_NATIONAL_DEX },
	{ .text = gDebugMenuText_ToggleRunShoes,   .type = DBG_FLAG,  .arg = FLAG_SYS_B_DASH },
	{ .text = gDebugMenuText_ToggleBadges,     .type = DBG_FUNC,  .func = Debug_Flags_ToggleBadges, .stateFunc = Debug_StateBadges },
	{ .text = gDebugMenuText_ToggleGameClear,  .type = DBG_FLAG,  .arg = FLAG_SYS_GAME_CLEAR },
	#ifdef FLAG_NO_RANDOM_WILD_ENCOUNTERS
	{ .text = gDebugMenuText_ToggleNoEncounters, .type = DBG_FLAG, .arg = FLAG_NO_RANDOM_WILD_ENCOUNTERS },
	#endif
	#ifdef FLAG_NO_CATCHING
	{ .text = gDebugMenuText_ToggleNoCatching,   .type = DBG_FLAG, .arg = FLAG_NO_CATCHING },
	#endif
	#ifdef FLAG_DISABLE_BAG
	{ .text = gDebugMenuText_ToggleNoBag,        .type = DBG_FLAG, .arg = FLAG_DISABLE_BAG },
	#endif
	{ .text = NULL },
};

static const struct DebugMenuOption sDebugMenu_Utilities[] =
{
	{ .text = gDebugMenuText_FlyToMap,   .type = DBG_SCRIPT, .data = SystemScript_DebugMainMenu_Fly },
	{ .text = gDebugMenuText_FlySpots,   .type = DBG_FUNC,  .func = Debug_Util_UnlockFlySpots },
	{ .text = gDebugMenuText_Warp,       .type = DBG_INPUT, .arg = INPUT_WARP_GROUP },
	{ .text = gDebugMenuText_Weather,    .type = DBG_INPUT, .arg = INPUT_WEATHER },
	{ .text = gDebugMenuText_HealParty,  .type = DBG_FUNC,  .func = Debug_Util_HealParty },
	{ .text = gDebugMenuText_CheatStart, .type = DBG_FUNC,  .func = Debug_Util_CheatStart },
	{ .text = NULL },
};

static const struct DebugMenuOption sDebugMenu_Main[] =
{
	{ .text = gDebugMenuText_Utilities,  .type = DBG_SUBMENU, .data = sDebugMenu_Utilities },
	{ .text = gDebugMenuText_PCBag,      .type = DBG_SUBMENU, .data = sDebugMenu_PCBag },
	{ .text = gDebugMenuText_Party,      .type = DBG_SUBMENU, .data = sDebugMenu_Party },
	{ .text = gDebugMenuText_Give,       .type = DBG_SUBMENU, .data = sDebugMenu_Give },
	{ .text = gDebugMenuText_Player,     .type = DBG_SUBMENU, .data = sDebugMenu_Player },
	{ .text = gDebugMenuText_Battle,     .type = DBG_SUBMENU, .data = sDebugMenu_Battle },
	{ .text = gDebugMenuText_FlagsVars,  .type = DBG_SUBMENU, .data = sDebugMenu_FlagsVars },
	{ .text = gDebugMenuText_Sound,      .type = DBG_SUBMENU, .data = sDebugMenu_Sound },
	{ .text = gDebugMenuText_Legacy,     .type = DBG_SCRIPT,  .data = SystemScript_DebugMenu },
	{ .text = NULL },
};

#ifdef MUSIC_EXPANSION
#define MUSIC_MENU_MAX (MUSIC_EXPANSION_SONGS - 1) //Every song of the music packs can be tested
#else
#define MUSIC_MENU_MAX 0x3FF
#endif

static const struct DebugInputDef sInputDefs[INPUT_COUNT] =
{
	[INPUT_FLAG]         = { gDebugMenuText_InFlag,     0,       0x1FFF,             0,       4, DISPLAY_FLAG },
	[INPUT_VAR]          = { gDebugMenuText_InVar,      0x4000,  0x51FF,             0x4000,  5, DISPLAY_VAR },
	[INPUT_VAR_VALUE]    = { gDebugMenuText_InValue,    0,       0xFFFF,             0,       5, DISPLAY_NUMBER },
	[INPUT_ITEM]         = { gDebugMenuText_InItem,     1,       ITEMS_COUNT - 1,    1,       4, DISPLAY_ITEM },
	[INPUT_ITEM_QUANTITY]= { gDebugMenuText_InQuantity, 1,       999,                1,       3, DISPLAY_NUMBER },
	[INPUT_MON_SPECIES]  = { gDebugMenuText_InSpecies,  1,       NUM_SPECIES - 1,    1,       4, DISPLAY_SPECIES },
	[INPUT_MON_LEVEL]    = { gDebugMenuText_InLevel,    1,       100,                20,      3, DISPLAY_NUMBER },
	[INPUT_MON_SHINY]    = { gDebugMenuText_InShiny,    0,       1,                  0,       1, DISPLAY_BOOL },
	[INPUT_WARP_GROUP]   = { gDebugMenuText_InMapGroup, 0,       MAP_GROUPS_COUNT - 1, 0,     2, DISPLAY_NUMBER },
	[INPUT_WARP_MAP]     = { gDebugMenuText_InMapNum,   0,       255,                0,       3, DISPLAY_MAP },
	[INPUT_WARP_ID]      = { gDebugMenuText_InWarpId,   0,       31,                 0,       2, DISPLAY_NUMBER },
	[INPUT_WEATHER]      = { gDebugMenuText_InWeather,  0,       WEATHER_15,         0,       2, DISPLAY_NUMBER },
	[INPUT_SE]           = { gDebugMenuText_InSfx,      1,       0x1FF,              1,       3, DISPLAY_SOUND },
	[INPUT_MUSIC]        = { gDebugMenuText_InMusic,    0,       MUSIC_MENU_MAX,     0x101,   4, DISPLAY_SOUND },
	[INPUT_WILD_SPECIES] = { gDebugMenuText_InSpecies,  1,       NUM_SPECIES - 1,    1,       4, DISPLAY_SPECIES },
	[INPUT_WILD_LEVEL]   = { gDebugMenuText_InLevel,    1,       100,                5,       3, DISPLAY_NUMBER },
	[INPUT_EDIT_SLOT]    = { gDebugMenuText_InSlot,     1,       PARTY_SIZE,         1,       1, DISPLAY_PARTY_SLOT },
	[INPUT_EDIT_FIELD]   = { gDebugMenuText_InField,    0,       EDIT_FIELD_COUNT - 1, 0,     2, DISPLAY_EDIT_FIELD },
	[INPUT_EDIT_VALUE]   = { gDebugMenuText_InValue,    0,       255,                0,       3, DISPLAY_EDIT_VALUE },
	[INPUT_TRAINER]      = { gDebugMenuText_InTrainer,  1,       TRAINERS_COUNT - 1, 1,       4, DISPLAY_NUMBER },
};

static const u8* const sDigitTexts[] =
{
	gDebugMenuText_Digit0,
	gDebugMenuText_Digit1,
	gDebugMenuText_Digit2,
	gDebugMenuText_Digit3,
	gDebugMenuText_Digit4,
};

static const u16 sBadgeFlags[] =
{
	FLAG_BADGE01_GET, FLAG_BADGE02_GET, FLAG_BADGE03_GET, FLAG_BADGE04_GET,
	FLAG_BADGE05_GET, FLAG_BADGE06_GET, FLAG_BADGE07_GET, FLAG_BADGE08_GET,
};

static struct DebugMenuState* Debug_GetState(u8 taskId)
{
	return (struct DebugMenuState*) (((u32) (u16) gTasks[taskId].tStateHi << 16) | (u16) gTasks[taskId].tStateLo);
}

static void Debug_SetState(u8 taskId, struct DebugMenuState* state)
{
	gTasks[taskId].tStateLo = (u32) state & 0xFFFF;
	gTasks[taskId].tStateHi = ((u32) state >> 16) & 0xFFFF;
}

static u32 Debug_Pow10(u8 digit)
{
	u32 result = 1;

	while (digit-- > 0)
		result *= 10;

	return result;
}

static void Debug_ConvertToHexString(u8* dest, u16 number)
{
	for (u32 i = 0; i < 4; ++i)
	{
		u8 digit = (number >> ((3 - i) * 4)) & 0xF;
		dest[i] = digit < 10 ? CHAR_0 + digit : CHAR_A + digit - 10;
	}
	dest[4] = EOS;
}

enum
{
	EK_DATA,
	EK_STAT,
	EK_LEVEL,
	EK_HP,
	EK_NATURE,
	EK_ABILITY,
	EK_SHINY,
	EK_STATUS,
};

enum
{
	EDISP_NUM,
	EDISP_ITEM,
	EDISP_MOVE,
	EDISP_NAMES,
};

struct DebugEditField
{
	const u8* label;
	u8 kind;
	u8 disp;
	u16 dataId;
	u32 max;
	const u8* const* names;
};

static const u8* const sNatureNames[] =
{
	gDebugMenuText_NatHardy, gDebugMenuText_NatLonely, gDebugMenuText_NatBrave, gDebugMenuText_NatAdamant,
	gDebugMenuText_NatNaughty, gDebugMenuText_NatBold, gDebugMenuText_NatDocile, gDebugMenuText_NatRelaxed,
	gDebugMenuText_NatImpish, gDebugMenuText_NatLax, gDebugMenuText_NatTimid, gDebugMenuText_NatHasty,
	gDebugMenuText_NatSerious, gDebugMenuText_NatJolly, gDebugMenuText_NatNaive, gDebugMenuText_NatModest,
	gDebugMenuText_NatMild, gDebugMenuText_NatQuiet, gDebugMenuText_NatBashful, gDebugMenuText_NatRash,
	gDebugMenuText_NatCalm, gDebugMenuText_NatGentle, gDebugMenuText_NatSassy, gDebugMenuText_NatCareful,
	gDebugMenuText_NatQuirky,
};

static const u8* const sStatusNames[] =
{
	gDebugMenuText_StNone, gDebugMenuText_StSleep, gDebugMenuText_StPoison, gDebugMenuText_StBurn,
	gDebugMenuText_StFreeze, gDebugMenuText_StPara, gDebugMenuText_StToxic,
};

static const u32 sStatusValues[] = { 0, 3, STATUS1_POISON, STATUS1_BURN, STATUS1_FREEZE, STATUS1_PARALYSIS, STATUS1_TOXIC_POISON };

static const u8* const sAbilitySlotNames[] = { gDebugMenuText_AbSlot1, gDebugMenuText_AbSlot2, gDebugMenuText_AbHidden };
static const u8* const sBoolNames[] = { gDebugMenuText_False, gDebugMenuText_True };

#define EF(lbl, knd, dsp, id, mx, nm) { .label = lbl, .kind = knd, .disp = dsp, .dataId = id, .max = mx, .names = nm }

static const struct DebugEditField sEditFields[] =
{
	EF(gDebugMenuText_EfLevel,   EK_LEVEL,   EDISP_NUM,   0, 100, NULL),
	EF(gDebugMenuText_EfHP,      EK_HP,      EDISP_NUM,   0, 999, NULL),
	EF(gDebugMenuText_EfItem,    EK_DATA,    EDISP_ITEM,  MON_DATA_HELD_ITEM, ITEMS_COUNT - 1, NULL),
	EF(gDebugMenuText_EfMove1,   EK_DATA,    EDISP_MOVE,  MON_DATA_MOVE1 + 0, MOVES_COUNT - 1, NULL),
	EF(gDebugMenuText_EfMove2,   EK_DATA,    EDISP_MOVE,  MON_DATA_MOVE1 + 1, MOVES_COUNT - 1, NULL),
	EF(gDebugMenuText_EfMove3,   EK_DATA,    EDISP_MOVE,  MON_DATA_MOVE1 + 2, MOVES_COUNT - 1, NULL),
	EF(gDebugMenuText_EfMove4,   EK_DATA,    EDISP_MOVE,  MON_DATA_MOVE1 + 3, MOVES_COUNT - 1, NULL),
	EF(gDebugMenuText_EfPP1,     EK_DATA,    EDISP_NUM,   MON_DATA_PP1 + 0, 99, NULL),
	EF(gDebugMenuText_EfPP2,     EK_DATA,    EDISP_NUM,   MON_DATA_PP1 + 1, 99, NULL),
	EF(gDebugMenuText_EfPP3,     EK_DATA,    EDISP_NUM,   MON_DATA_PP1 + 2, 99, NULL),
	EF(gDebugMenuText_EfPP4,     EK_DATA,    EDISP_NUM,   MON_DATA_PP1 + 3, 99, NULL),
	EF(gDebugMenuText_EfEvHP,    EK_STAT,    EDISP_NUM,   MON_DATA_HP_EV,     255, NULL),
	EF(gDebugMenuText_EfEvAtk,   EK_STAT,    EDISP_NUM,   MON_DATA_ATK_EV,    255, NULL),
	EF(gDebugMenuText_EfEvDef,   EK_STAT,    EDISP_NUM,   MON_DATA_DEF_EV,    255, NULL),
	EF(gDebugMenuText_EfEvSpd,   EK_STAT,    EDISP_NUM,   MON_DATA_SPEED_EV,  255, NULL),
	EF(gDebugMenuText_EfEvSpA,   EK_STAT,    EDISP_NUM,   MON_DATA_SPATK_EV,  255, NULL),
	EF(gDebugMenuText_EfEvSpD,   EK_STAT,    EDISP_NUM,   MON_DATA_SPDEF_EV,  255, NULL),
	EF(gDebugMenuText_EfIvHP,    EK_STAT,    EDISP_NUM,   MON_DATA_HP_IV,     31, NULL),
	EF(gDebugMenuText_EfIvAtk,   EK_STAT,    EDISP_NUM,   MON_DATA_ATK_IV,    31, NULL),
	EF(gDebugMenuText_EfIvDef,   EK_STAT,    EDISP_NUM,   MON_DATA_DEF_IV,    31, NULL),
	EF(gDebugMenuText_EfIvSpd,   EK_STAT,    EDISP_NUM,   MON_DATA_SPEED_IV,  31, NULL),
	EF(gDebugMenuText_EfIvSpA,   EK_STAT,    EDISP_NUM,   MON_DATA_SPATK_IV,  31, NULL),
	EF(gDebugMenuText_EfIvSpD,   EK_STAT,    EDISP_NUM,   MON_DATA_SPDEF_IV,  31, NULL),
	EF(gDebugMenuText_EfNature,  EK_NATURE,  EDISP_NAMES, 0, ARRAY_COUNT(sNatureNames) - 1, sNatureNames),
	EF(gDebugMenuText_EfAbility, EK_ABILITY, EDISP_NAMES, 0, ARRAY_COUNT(sAbilitySlotNames) - 1, sAbilitySlotNames),
	EF(gDebugMenuText_EfShiny,   EK_SHINY,   EDISP_NAMES, 0, 1, sBoolNames),
	EF(gDebugMenuText_EfStatus,  EK_STATUS,  EDISP_NAMES, 0, ARRAY_COUNT(sStatusNames) - 1, sStatusNames),
	EF(gDebugMenuText_EfFriend,  EK_DATA,    EDISP_NUM,   MON_DATA_FRIENDSHIP, 255, NULL),
	EF(gDebugMenuText_EfPokerus, EK_DATA,    EDISP_NUM,   MON_DATA_POKERUS,    255, NULL),
};

typedef char Debug_Assert_EditFieldCount[(ARRAY_COUNT(sEditFields) == EDIT_FIELD_COUNT) ? 1 : -1];

static struct Pokemon* Debug_EditMon(u32 slot)
{
	return &gPlayerParty[slot - 1];
}

static bool8 Debug_EditSlotValid(u32 slot)
{
	return slot >= 1 && slot <= PARTY_SIZE && GetMonData(Debug_EditMon(slot), MON_DATA_SPECIES2, NULL) != SPECIES_NONE;
}

static u32 Debug_EditGet(struct Pokemon* mon, const struct DebugEditField* f)
{
	switch (f->kind) {
		case EK_LEVEL:		return GetMonData(mon, MON_DATA_LEVEL, NULL);
		case EK_HP:			return GetMonData(mon, MON_DATA_HP, NULL);
		case EK_NATURE:		return GetNature(mon);
		case EK_ABILITY:	return mon->hiddenAbility ? 2 : (GetMonData(mon, MON_DATA_PERSONALITY, NULL) & 1);
		case EK_SHINY:		return IsMonShiny(mon);
		case EK_STATUS:
		{
			u32 status = GetMonData(mon, MON_DATA_STATUS, NULL);

			if (status & STATUS1_SLEEP)			return 1;
			if (status & STATUS1_TOXIC_POISON)	return 6;
			if (status & STATUS1_POISON)		return 2;
			if (status & STATUS1_BURN)			return 3;
			if (status & STATUS1_FREEZE)		return 4;
			if (status & STATUS1_PARALYSIS)		return 5;
			return 0;
		}
		default:			return GetMonData(mon, f->dataId, NULL);
	}
}

static void Debug_EditSet(struct Pokemon* mon, const struct DebugEditField* f, u32 value)
{
	u32 personality = GetMonData(mon, MON_DATA_PERSONALITY, NULL);
	u8 nature = GetNature(mon);
	bool8 shiny = IsMonShiny(mon);

	switch (f->kind) {
		case EK_LEVEL:
		{
			u16 species = GetMonData(mon, MON_DATA_SPECIES, NULL);
			u32 exp = gExperienceTables[gBaseStats[species].growthRate][value];

			SetMonData(mon, MON_DATA_EXP, &exp);
			CalculateMonStats(mon);
			break;
		}
		case EK_HP:
		{
			u32 maxHp = GetMonData(mon, MON_DATA_MAX_HP, NULL);

			if (value > maxHp)
				value = maxHp;
			SetMonData(mon, MON_DATA_HP, &value);
			break;
		}
		case EK_NATURE:
			GiveMonNatureAndAbility(mon, value, personality & 1, shiny, TRUE, TRUE);
			CalculateMonStats(mon);
			break;
		case EK_ABILITY:
			if (value == 2)
			{
				GiveMonNatureAndAbility(mon, nature, 0xFF, shiny, TRUE, TRUE);
			}
			else
			{
				mon->hiddenAbility = FALSE;
				GiveMonNatureAndAbility(mon, nature, value, shiny, TRUE, TRUE);
			}
			break;
		case EK_SHINY:
			GiveMonNatureAndAbility(mon, nature, personality & 1, value != 0, TRUE, TRUE);
			break;
		case EK_STATUS:
		{
			u32 status = sStatusValues[value];

			SetMonData(mon, MON_DATA_STATUS, &status);
			break;
		}
		case EK_STAT:
			SetMonData(mon, f->dataId, &value);
			CalculateMonStats(mon);
			break;
		default:
			SetMonData(mon, f->dataId, &value);
			break;
	}
}

static void Debug_EditFormat(u8* dst, const struct DebugEditField* f, u32 value)
{
	const u8* name = NULL;

	switch (f->disp) {
		case EDISP_ITEM:	name = ItemId_GetName(value); break;
		case EDISP_MOVE:	name = gMoveNames[value]; break;
		case EDISP_NAMES:	if (f->names != NULL && value <= f->max) name = f->names[value]; break;
	}

	if (name != NULL)
		StringCopy(dst, name);
	else
		ConvertIntToDecimalStringN(dst, value, STR_CONV_MODE_LEFT_ALIGN, 5);
}

static u8 Debug_CountDigits(u32 max)
{
	u8 digits = 1;

	while (max >= 10 && digits < 5)
	{
		max /= 10;
		++digits;
	}

	return digits;
}

static void Debug_Print(u8 windowId, u8 x, u8 y, const u8* str)
{
	WindowPrint(windowId, DEBUG_MENU_FONT, x, y, &sDebugTextColor, TEXT_SPEED_FF, str);
}

static bool8 Debug_IsValidMapHeader(const struct MapHeader* header)
{
	u32 ptr = (u32) header;

	if (ptr < 0x08000000 || ptr >= 0x0A000000)
		return FALSE;

	return (u32) header->mapLayout >= 0x08000000 && (u32) header->mapLayout < 0x0A000000
		&& (u32) header->events >= 0x08000000 && (u32) header->events < 0x0A000000;
}

static const struct MapHeader* Debug_GetMapHeader(u8 group, u8 map)
{
	const struct MapHeader* header;

	if (group >= MAP_GROUPS_COUNT)
		return NULL;

	header = Overworld_GetMapHeaderByGroupAndId(group, map);
	return Debug_IsValidMapHeader(header) ? header : NULL;
}

static void Debug_DestroyIcon(struct DebugMenuState* state)
{
	if (state->iconSprite < MAX_SPRITES)
	{
		if (state->iconKind == ICON_MON)
		{
			DestroyMonIcon(&gSprites[state->iconSprite]);
			SafeFreeMonIconPalette(state->iconId);
		}
		else if (state->iconKind == ICON_ITEM)
		{
			DestroySprite(&gSprites[state->iconSprite]);
			FreeSpriteTilesByTag(DEBUG_ICON_TAG);
			FreeSpritePaletteByTag(DEBUG_ICON_TAG);
		}
	}

	state->iconSprite = MAX_SPRITES;
	state->iconKind = ICON_NONE;
}

static void Debug_SetIcon(struct DebugMenuState* state, u8 kind, u16 id)
{
	Debug_DestroyIcon(state);

	if (kind == ICON_MON)
	{
		u8 palTagIndex = GetValidMonIconPalIndex(id);
		u8 spriteId;

		LoadMonIconPalette(id);
		spriteId = CreateMonIcon(id, SpriteCB_PokeIcon, DEBUG_ICON_X, DEBUG_ICON_Y, 0, 0, FALSE);
		if (spriteId < MAX_SPRITES)
		{
			u8 palSlot = IndexOfSpritePaletteTag(POKE_ICON_BASE_PAL_TAG + palTagIndex);

			if (palSlot != 0xFF)
				gSprites[spriteId].oam.paletteNum = palSlot;
			gSprites[spriteId].oam.priority = 0;
			gSprites[spriteId].invisible = FALSE;
			state->iconSprite = spriteId;
			state->iconKind = ICON_MON;
			state->iconId = id;
		}
	}
	else if (kind == ICON_ITEM)
	{
		u8 spriteId;

		FreeSpriteTilesByTag(DEBUG_ICON_TAG);
		FreeSpritePaletteByTag(DEBUG_ICON_TAG);
		spriteId = AddItemIconSprite(DEBUG_ICON_TAG, DEBUG_ICON_TAG, id);
		if (spriteId < MAX_SPRITES)
		{
			gSprites[spriteId].pos1.x = DEBUG_ICON_X;
			gSprites[spriteId].pos1.y = DEBUG_ICON_Y;
			gSprites[spriteId].oam.priority = 0;
			gSprites[spriteId].invisible = FALSE;
			state->iconSprite = spriteId;
			state->iconKind = ICON_ITEM;
			state->iconId = id;
		}
	}
}

static u8 Debug_GetOptionState(const struct DebugMenuOption* option)
{
	if (option->type == DBG_FLAG)
		return FlagGet(option->arg) ? 2 : 1;

	if (option->stateFunc != NULL)
		return option->stateFunc() ? 2 : 1;

	return 0;
}

static void Debug_MoveCursorFunc(unusedArg s32 listIndex, bool8 onInit, unusedArg struct ListMenu* list)
{
	if (!onInit)
		PlaySE(SE_SELECT);
}

static void Debug_ShowMenu(u8 taskId)
{
	struct DebugMenuState* state = Debug_GetState(taskId);
	const struct DebugMenuOption* items = state->menuStack[state->depth];
	struct ListMenuTemplate template = {0};
	u32 count = 0;

	state->mainWindow = CreateWindowFromRect(DEBUG_MAIN_LEFT, DEBUG_MAIN_TOP, DEBUG_MAIN_WIDTH, DEBUG_MAIN_HEIGHT);
	FillWindowPixelBuffer(state->mainWindow, PIXEL_FILL(1));
	DrawStdWindowFrame(state->mainWindow, FALSE);

	for (u32 i = 0; items[i].text != NULL && i < DEBUG_MAX_ITEMS; ++i)
	{
		u8 optionState = Debug_GetOptionState(&items[i]);

		StringCopy(state->labels[i], items[i].text);
		if (items[i].type == DBG_SUBMENU)
			StringAppend(state->labels[i], gDebugMenuText_Arrow);
		else if (optionState == 2)
			StringAppend(state->labels[i], gDebugMenuText_On);
		else if (optionState == 1)
			StringAppend(state->labels[i], gDebugMenuText_Off);

		state->listItems[i].name = state->labels[i];
		state->listItems[i].id = i;
		++count;
	}

	template.items = state->listItems;
	template.moveCursorFunc = Debug_MoveCursorFunc;
	template.itemPrintFunc = NULL;
	template.totalItems = count;
	template.maxShowed = count < DEBUG_MAIN_VISIBLE ? count : DEBUG_MAIN_VISIBLE;
	template.windowId = state->mainWindow;
	template.header_X = 0;
	template.item_X = 8;
	template.cursor_X = 0;
	template.upText_Y = 1;
	template.cursorPal = 2;
	template.fillValue = 1;
	template.cursorShadowPal = 3;
	template.lettersSpacing = 0;
	template.itemVerticalPadding = DEBUG_ITEM_PADDING;
	template.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
	template.fontId = DEBUG_MENU_FONT;
	template.cursorKind = 0;

	state->listTaskId = ListMenuInit(&template, state->scroll[state->depth], state->row[state->depth]);
	CopyWindowToVram(state->mainWindow, COPYWIN_BOTH);
}

static void Debug_DestroyMenuWindow(struct DebugMenuState* state, bool8 saveCursor)
{
	if (state->mainWindow == DEBUG_WINDOW_NONE)
		return;

	if (saveCursor)
		DestroyListMenuTask(state->listTaskId, &state->scroll[state->depth], &state->row[state->depth]);
	else
		DestroyListMenuTask(state->listTaskId, NULL, NULL);

	ClearStdWindowAndFrame(state->mainWindow, TRUE);
	RemoveWindow(state->mainWindow);
	state->mainWindow = DEBUG_WINDOW_NONE;
}

static void Debug_DestroyInputWindow(struct DebugMenuState* state)
{
	Debug_DestroyIcon(state);

	if (state->extraWindow == DEBUG_WINDOW_NONE)
		return;

	ClearStdWindowAndFrame(state->extraWindow, TRUE);
	RemoveWindow(state->extraWindow);
	state->extraWindow = DEBUG_WINDOW_NONE;
}

static void Debug_Close(u8 taskId, bool8 unlock)
{
	struct DebugMenuState* state = Debug_GetState(taskId);

	Debug_DestroyMenuWindow(state, FALSE);
	Debug_DestroyInputWindow(state);
	Free(state);
	DestroyTask(taskId);

	if (unlock)
	{
		ScriptContext2_Disable();
		UnfreezeEventObjects();
	}
}

static void Debug_Back(u8 taskId)
{
	struct DebugMenuState* state = Debug_GetState(taskId);

	if (state->depth == 0)
	{
		Debug_Close(taskId, TRUE);
		return;
	}

	Debug_DestroyMenuWindow(state, FALSE);
	--state->depth;
	Debug_ShowMenu(taskId);
}

static void Debug_RefreshMenu(u8 taskId)
{
	struct DebugMenuState* state = Debug_GetState(taskId);

	Debug_DestroyMenuWindow(state, TRUE);
	Debug_ShowMenu(taskId);
}

static void Debug_CloseAndRunScript(u8 taskId, const u8* script)
{
	Debug_Close(taskId, FALSE);
	ScriptContext1_SetupScript(script);
}

void DebugMainMenu_Open(void)
{
	struct DebugMenuState* state = AllocZeroed(sizeof(struct DebugMenuState));
	u8 taskId;

	if (state == NULL)
	{
		ScriptContext2_Disable();
		return;
	}

	ScriptContext2_Enable();
	FreezeEventObjects();

	state->mainWindow = DEBUG_WINDOW_NONE;
	state->extraWindow = DEBUG_WINDOW_NONE;
	state->iconSprite = MAX_SPRITES;
	state->iconKind = ICON_NONE;
	state->menuStack[0] = sDebugMenu_Main;

	taskId = CreateTask(Task_DebugMenu, 3);
	Debug_SetState(taskId, state);
	Debug_ShowMenu(taskId);
}

static void Task_DebugMenu(u8 taskId)
{
	struct DebugMenuState* state = Debug_GetState(taskId);
	const struct DebugMenuOption* option;
	s32 input = ListMenu_ProcessInput(state->listTaskId);

	if (input == LIST_NOTHING_CHOSEN)
		return;

	PlaySE(SE_SELECT);

	if (input == LIST_CANCEL)
	{
		Debug_Back(taskId);
		return;
	}

	option = &state->menuStack[state->depth][input];

	switch (option->type) {
		case DBG_SUBMENU:
			if (state->depth + 1 >= DEBUG_MAX_DEPTH)
				return;

			Debug_DestroyMenuWindow(state, TRUE);
			++state->depth;
			state->scroll[state->depth] = 0;
			state->row[state->depth] = 0;
			state->menuStack[state->depth] = (const struct DebugMenuOption*) option->data;
			Debug_ShowMenu(taskId);
			break;
		case DBG_FUNC:
			if (option->func != NULL)
				option->func();
			Debug_RefreshMenu(taskId);
			break;
		case DBG_FLAG:
			if (FlagGet(option->arg))
				FlagClear(option->arg);
			else
				FlagSet(option->arg);
			Debug_RefreshMenu(taskId);
			break;
		case DBG_INPUT:
			Debug_OpenInput(taskId, option->arg);
			break;
		case DBG_SCRIPT:
			Debug_CloseAndRunScript(taskId, (const u8*) option->data);
			break;
		case DBG_CLOSE:
			Debug_Close(taskId, TRUE);
			break;
	}
}

static void Debug_OpenInput(u8 taskId, u8 type)
{
	struct DebugMenuState* state = Debug_GetState(taskId);

	Debug_DestroyMenuWindow(state, TRUE);

	state->extraWindow = CreateWindowFromRect(DEBUG_INPUT_LEFT, DEBUG_INPUT_TOP, DEBUG_INPUT_WIDTH, DEBUG_INPUT_HEIGHT);
	DrawStdWindowFrame(state->extraWindow, FALSE);

	if (type == INPUT_SE || type == INPUT_MUSIC)
	{
		StopMapMusic();
		state->currentSong = 0;
	}

	gTasks[taskId].func = Task_DebugInput;
	Debug_BeginInput(taskId, type, sInputDefs[type].initial);
}

static void Debug_CloseInput(u8 taskId)
{
	struct DebugMenuState* state = Debug_GetState(taskId);

	if (state->inputType == INPUT_SE || state->inputType == INPUT_MUSIC)
	{
		if (state->currentSong != 0)
			m4aSongNumStop(state->currentSong);
		Overworld_PlaySpecialMapMusic();
	}

	Debug_DestroyInputWindow(state);
	gTasks[taskId].func = Task_DebugMenu;
	Debug_ShowMenu(taskId);
}

static void Debug_BeginInputRange(u8 taskId, u8 type, u32 value, u32 min, u32 max)
{
	struct DebugMenuState* state = Debug_GetState(taskId);

	state->inputType = type;
	state->digit = 0;
	state->inMin = min;
	state->inMax = max;
	state->inDigits = Debug_CountDigits(max);
	state->inputValue = (value < min) ? min : (value > max ? max : value);
	Debug_DrawInput(taskId);
}

static void Debug_BeginInput(u8 taskId, u8 type, u32 value)
{
	const struct DebugInputDef* def = &sInputDefs[type];

	Debug_BeginInputRange(taskId, type, value, def->min, def->max);

	Debug_GetState(taskId)->inDigits = def->digits;
	Debug_DrawInput(taskId);
}

static void Debug_DrawInput(u8 taskId)
{
	struct DebugMenuState* state = Debug_GetState(taskId);
	const struct DebugInputDef* def = &sInputDefs[state->inputType];
	u8 window = state->extraWindow;
	u32 value = state->inputValue;
	u8 helpLine = 4 * DEBUG_INPUT_LINE_H;
	const u8* help = gDebugMenuText_HelpNormal;

	if (def->display == DISPLAY_SPECIES)
	{
		if (state->iconKind != ICON_MON || state->iconId != value)
			Debug_SetIcon(state, ICON_MON, value);
	}
	else if (def->display == DISPLAY_ITEM)
	{
		if (state->iconKind != ICON_ITEM || state->iconId != value)
			Debug_SetIcon(state, ICON_ITEM, value);
	}
	else if (def->display == DISPLAY_PARTY_SLOT || def->display == DISPLAY_EDIT_FIELD || def->display == DISPLAY_EDIT_VALUE)
	{
		u32 slot = (def->display == DISPLAY_PARTY_SLOT) ? value : state->scratch[0];
		u16 species = Debug_EditSlotValid(slot) ? GetMonData(Debug_EditMon(slot), MON_DATA_SPECIES2, NULL) : SPECIES_NONE;

		if (species == SPECIES_NONE || species >= NUM_SPECIES)
			Debug_DestroyIcon(state);
		else if (state->iconKind != ICON_MON || state->iconId != species)
			Debug_SetIcon(state, ICON_MON, species);
	}
	else
	{
		Debug_DestroyIcon(state);
	}

	FillWindowPixelBuffer(window, PIXEL_FILL(1));

	Debug_Print(window, 2, 0, def->title);
	ConvertIntToDecimalStringN(gStringVar1, value, STR_CONV_MODE_LEADING_ZEROS, state->inDigits);
	Debug_Print(window, DEBUG_INPUT_VALUE_X, 0, gStringVar1);

	switch (def->display) {
		case DISPLAY_FLAG:
			Debug_Print(window, 2, DEBUG_INPUT_LINE_H, gDebugMenuText_Hex);
			Debug_ConvertToHexString(gStringVar2, value);
			Debug_Print(window, DEBUG_INPUT_VALUE_X, DEBUG_INPUT_LINE_H, gStringVar2);
			Debug_Print(window, 2, 2 * DEBUG_INPUT_LINE_H, FlagGet(value) ? gDebugMenuText_True : gDebugMenuText_False);
			help = gDebugMenuText_HelpToggle;
			break;
		case DISPLAY_VAR:
			Debug_Print(window, 2, DEBUG_INPUT_LINE_H, gDebugMenuText_InValue);
			ConvertIntToDecimalStringN(gStringVar2, VarGet(value), STR_CONV_MODE_LEADING_ZEROS, 5);
			Debug_Print(window, DEBUG_INPUT_VALUE_X, DEBUG_INPUT_LINE_H, gStringVar2);
			break;
		case DISPLAY_ITEM:
			Debug_Print(window, 2, DEBUG_INPUT_LINE_H, ItemId_GetName(value));
			break;
		case DISPLAY_SPECIES:
			Debug_Print(window, 2, DEBUG_INPUT_LINE_H, gSpeciesNames[value]);
			break;
		case DISPLAY_BOOL:
			Debug_Print(window, 2, DEBUG_INPUT_LINE_H, value ? gDebugMenuText_True : gDebugMenuText_False);
			break;
		case DISPLAY_MAP:
		{
			const struct MapHeader* header = Debug_GetMapHeader(state->scratch[0], value);

			if (header == NULL)
			{
				Debug_Print(window, 2, DEBUG_INPUT_LINE_H, gDebugMenuText_InvalidMap);
			}
			else
			{
				Debug_Print(window, 2, DEBUG_INPUT_LINE_H, gDebugMenuText_WarpCount);
				ConvertIntToDecimalStringN(gStringVar2, header->events->warpCount, STR_CONV_MODE_LEADING_ZEROS, 3);
				Debug_Print(window, DEBUG_INPUT_VALUE_X, DEBUG_INPUT_LINE_H, gStringVar2);
			}
			break;
		}
		case DISPLAY_SOUND:
			help = gDebugMenuText_HelpSound;
			break;
		case DISPLAY_PARTY_SLOT:
		{
			if (Debug_EditSlotValid(value))
				Debug_Print(window, 2, DEBUG_INPUT_LINE_H, gSpeciesNames[GetMonData(Debug_EditMon(value), MON_DATA_SPECIES2, NULL)]);
			else
				Debug_Print(window, 2, DEBUG_INPUT_LINE_H, gDebugMenuText_Empty);
			break;
		}
		case DISPLAY_EDIT_FIELD:
		{
			const struct DebugEditField* f = &sEditFields[value];

			Debug_Print(window, 2, DEBUG_INPUT_LINE_H, f->label);
			Debug_EditFormat(gStringVar2, f, Debug_EditGet(Debug_EditMon(state->scratch[0]), f));
			Debug_Print(window, 2, 2 * DEBUG_INPUT_LINE_H, gStringVar2);
			break;
		}
		case DISPLAY_EDIT_VALUE:
		{
			const struct DebugEditField* f = &sEditFields[state->scratch[1]];

			Debug_Print(window, 2, DEBUG_INPUT_LINE_H, f->label);
			Debug_EditFormat(gStringVar2, f, value);
			Debug_Print(window, 2, 2 * DEBUG_INPUT_LINE_H, gStringVar2);
			break;
		}
	}

	Debug_Print(window, 2, 3 * DEBUG_INPUT_LINE_H, sDigitTexts[state->digit]);
	Debug_Print(window, 2, helpLine, help);
	CopyWindowToVram(window, COPYWIN_BOTH);
}

static void Debug_GiveMon(u16 species, u8 level, bool8 shiny)
{
	struct Pokemon mon;

	CreateMon(&mon, species, level, 32, FALSE, 0, OT_ID_PLAYER_ID, 0);
	if (shiny)
		ForceMonShiny(&mon);

	if (GiveMonToPlayer(&mon) == MON_CANT_GIVE)
		PlaySE(SE_ERROR);
	else
		PlaySE(SE_SELECT);
}

static void Debug_DoWarp(u8 taskId)
{
	struct DebugMenuState* state = Debug_GetState(taskId);
	u8 group = state->scratch[0];
	u8 map = state->scratch[1];
	u8 warpId = state->inputValue;

	Debug_Close(taskId, FALSE);
	SetWarpDestination(group, map, warpId, -1, -1);
	DoWarp();
	ResetInitialPlayerAvatarState();
}

static void Debug_InputConfirm(u8 taskId)
{
	struct DebugMenuState* state = Debug_GetState(taskId);
	u32 value = state->inputValue;

	switch (state->inputType) {
		case INPUT_FLAG:
			if (FlagGet(value))
				FlagClear(value);
			else
				FlagSet(value);
			PlaySE(SE_SELECT);
			Debug_DrawInput(taskId);
			break;
		case INPUT_VAR:
			state->scratch[0] = value;
			Debug_BeginInput(taskId, INPUT_VAR_VALUE, VarGet(value));
			break;
		case INPUT_VAR_VALUE:
			VarSet(state->scratch[0], value);
			PlaySE(SE_SELECT);
			Debug_BeginInput(taskId, INPUT_VAR, state->scratch[0]);
			break;
		case INPUT_ITEM:
			state->scratch[0] = value;
			Debug_BeginInput(taskId, INPUT_ITEM_QUANTITY, 1);
			break;
		case INPUT_ITEM_QUANTITY:
			PlaySE(AddBagItem(state->scratch[0], value) ? SE_SELECT : SE_ERROR);
			Debug_BeginInput(taskId, INPUT_ITEM, state->scratch[0]);
			break;
		case INPUT_MON_SPECIES:
			state->scratch[0] = value;
			Debug_BeginInput(taskId, INPUT_MON_LEVEL, sInputDefs[INPUT_MON_LEVEL].initial);
			break;
		case INPUT_MON_LEVEL:
			state->scratch[1] = value;
			Debug_BeginInput(taskId, INPUT_MON_SHINY, 0);
			break;
		case INPUT_MON_SHINY:
			Debug_GiveMon(state->scratch[0], state->scratch[1], value);
			Debug_BeginInput(taskId, INPUT_MON_SPECIES, state->scratch[0]);
			break;
		case INPUT_WARP_GROUP:
			state->scratch[0] = value;
			Debug_BeginInput(taskId, INPUT_WARP_MAP, 0);
			break;
		case INPUT_WARP_MAP:
			if (Debug_GetMapHeader(state->scratch[0], value) == NULL)
			{
				PlaySE(SE_ERROR);
				break;
			}
			state->scratch[1] = value;
			Debug_BeginInput(taskId, INPUT_WARP_ID, 0);
			break;
		case INPUT_WARP_ID:
			Debug_DoWarp(taskId);
			break;
		case INPUT_WEATHER:
			SetSav1Weather(value);
			DoCurrentWeather();
			PlaySE(SE_SELECT);
			break;
		case INPUT_SE:
		case INPUT_MUSIC:
			if (state->currentSong != 0)
				m4aSongNumStop(state->currentSong);
			state->currentSong = value;
			m4aSongNumStart(value);
			break;
		case INPUT_WILD_SPECIES:
			state->scratch[0] = value;
			Debug_BeginInput(taskId, INPUT_WILD_LEVEL, sInputDefs[INPUT_WILD_LEVEL].initial);
			break;
		case INPUT_WILD_LEVEL:
			Var8000 = state->scratch[0];
			Var8001 = value;
			Debug_CloseAndRunScript(taskId, SystemScript_DebugMainMenu_WildBattle);
			break;
		case INPUT_EDIT_SLOT:
			if (!Debug_EditSlotValid(value))
			{
				PlaySE(SE_ERROR);
				break;
			}
			state->scratch[0] = value;
			Debug_BeginInput(taskId, INPUT_EDIT_FIELD, state->scratch[1]);
			break;
		case INPUT_EDIT_FIELD:
		{
			const struct DebugEditField* f = &sEditFields[value];

			state->scratch[1] = value;
			Debug_BeginInputRange(taskId, INPUT_EDIT_VALUE, Debug_EditGet(Debug_EditMon(state->scratch[0]), f), f->kind == EK_LEVEL ? 1 : 0, f->max);
			break;
		}
		case INPUT_EDIT_VALUE:
			Debug_EditSet(Debug_EditMon(state->scratch[0]), &sEditFields[state->scratch[1]], value);
			PlaySE(SE_SELECT);
			Debug_BeginInput(taskId, INPUT_EDIT_FIELD, state->scratch[1]);
			break;
		case INPUT_TRAINER:
			gSpecialVar_LastResult = value;
			Debug_CloseAndRunScript(taskId, SystemScript_DebugMainMenu_TrainerBattle);
			break;
	}
}

static void Task_DebugInput(u8 taskId)
{
	struct DebugMenuState* state = Debug_GetState(taskId);
	const struct DebugInputDef* def = &sInputDefs[state->inputType];
	u32 step = Debug_Pow10(state->digit);
	s32 value = state->inputValue;

	if (JOY_NEW_AND_REPEATED(DPAD_UP))
	{
		value += step;
		if (value > (s32) state->inMax)
			value = state->inMin;
		state->inputValue = value;
		Debug_DrawInput(taskId);
	}
	else if (JOY_NEW_AND_REPEATED(DPAD_DOWN))
	{
		value -= step;
		if (value < (s32) state->inMin)
			value = state->inMax;
		state->inputValue = value;
		Debug_DrawInput(taskId);
	}
	else if (JOY_NEW(DPAD_LEFT))
	{
		if (state->digit + 1 < state->inDigits)
			++state->digit;
		Debug_DrawInput(taskId);
	}
	else if (JOY_NEW(DPAD_RIGHT))
	{
		if (state->digit > 0)
			--state->digit;
		Debug_DrawInput(taskId);
	}
	else if (JOY_NEW(A_BUTTON))
	{
		Debug_InputConfirm(taskId);
	}
	else if (JOY_NEW(START_BUTTON) && def->display == DISPLAY_SOUND)
	{
		if (state->currentSong != 0)
			m4aSongNumStop(state->currentSong);
		state->currentSong = 0;
	}
	else if (JOY_NEW(B_BUTTON))
	{
		PlaySE(SE_SELECT);

		if (state->inputType == INPUT_EDIT_VALUE)
			Debug_BeginInput(taskId, INPUT_EDIT_FIELD, state->scratch[1]);
		else if (state->inputType == INPUT_EDIT_FIELD)
			Debug_BeginInput(taskId, INPUT_EDIT_SLOT, state->scratch[0]);
		else
			Debug_CloseInput(taskId);
	}
}

static void Debug_Util_HealParty(void)
{
	HealPlayerParty();
	PlaySE(SE_SELECT);
}

static void Debug_UnlockAllFlySpots(void)
{
	for (u16 flag = 0x890; flag < 0x8C4; ++flag)
		FlagSet(flag);
}

static void Debug_Util_UnlockFlySpots(void)
{
	Debug_UnlockAllFlySpots();
	PlaySE(SE_SELECT);
}

static void Debug_Util_CheatStart(void)
{
	FlagSet(FLAG_SYS_POKEMON_GET);
	FlagSet(FLAG_SYS_POKEDEX_GET);
	FlagSet(FLAG_SYS_NATIONAL_DEX);
	FlagSet(FLAG_SYS_B_DASH);

	for (u32 i = 0; i < ARRAY_COUNT(sBadgeFlags); ++i)
		FlagSet(sBadgeFlags[i]);

	if (CalculatePlayerPartyCount() == 0)
	{
		Debug_GiveMon(SPECIES_BULBASAUR, 20, FALSE);
		Debug_GiveMon(SPECIES_CHARMANDER, 20, FALSE);
		Debug_GiveMon(SPECIES_SQUIRTLE, 20, FALSE);
	}

	AddBagItem(ITEM_BICYCLE, 1);
	Debug_UnlockAllFlySpots();
	PlaySE(SE_SELECT);
}

static void Debug_Flags_DexAll(void)
{
	DebugMenu_Dex();
	PlaySE(SE_SELECT);
}

static bool8 Debug_StateBadges(void)
{
	for (u32 i = 0; i < ARRAY_COUNT(sBadgeFlags); ++i)
	{
		if (!FlagGet(sBadgeFlags[i]))
			return FALSE;
	}

	return TRUE;
}

static void Debug_Flags_ToggleBadges(void)
{
	bool8 allSet = Debug_StateBadges();

	for (u32 i = 0; i < ARRAY_COUNT(sBadgeFlags); ++i)
	{
		if (allSet)
			FlagClear(sBadgeFlags[i]);
		else
			FlagSet(sBadgeFlags[i]);
	}
}

static void Debug_Bag_FillPocket(u8 pocket, u16 quantity)
{
	for (u32 i = 1; i < ITEMS_COUNT; ++i)
	{
		const u8* name = ItemId_GetName(i);

		if (name[0] == 0xAC || name[0] == 0xFF)
			continue;

		if (GetPocketByItemId(i) == pocket)
			AddBagItem(i, quantity);
	}

	PlaySE(SE_SELECT);
}

static void Debug_Bag_FillItems(void)
{
	Debug_Bag_FillPocket(POCKET_ITEMS, DEBUG_FILL_QUANTITY);
}

static void Debug_Bag_FillBalls(void)
{
	Debug_Bag_FillPocket(POCKET_POKE_BALLS, DEBUG_FILL_QUANTITY);
}

static void Debug_Bag_FillTMs(void)
{
	Debug_Bag_FillPocket(POCKET_TM_CASE, 1);
}

static void Debug_Bag_FillBerries(void)
{
	Debug_Bag_FillPocket(POCKET_BERRY_POUCH, DEBUG_FILL_QUANTITY);
}

static void Debug_Bag_FillKeyItems(void)
{
	Debug_Bag_FillPocket(POCKET_KEY_ITEMS, 1);
}

static void Debug_Bag_ClearSlots(struct ItemSlot* slots, u32 amount)
{
	while (slots != NULL && amount > 0)
	{
		u8 chunk = amount > 200 ? 200 : amount;

		ClearItemSlots(slots, chunk);
		slots += chunk;
		amount -= chunk;
	}
}

static void Debug_Bag_Clear(void)
{
	Debug_Bag_ClearSlots(gBagPockets->itemRam, gBagPockets->itemAmount);
	Debug_Bag_ClearSlots(gBagPockets->keyItemRam, gBagPockets->keyItemAmount);
	Debug_Bag_ClearSlots(gBagPockets->pokeBallRam, gBagPockets->pokeBallAmount);
	Debug_Bag_ClearSlots(gBagPockets->tmRam, gBagPockets->tmAmount);
	Debug_Bag_ClearSlots(gBagPockets->berryRam, gBagPockets->berryAmount);
	Debug_Bag_ClearSlots(gBagPockets->megaRam, gBagPockets->megaAmount);
	Debug_Bag_ClearSlots(gBagPockets->evoRam, gBagPockets->evoAmount);
	PlaySE(SE_SELECT);
}

static void Debug_Bag_ClearBoxes(void)
{
	for (u32 box = 0; box < TOTAL_BOXES_COUNT; ++box)
	{
		for (u32 pos = 0; pos < IN_BOX_COUNT; ++pos)
			ZeroBoxMonAt(box, pos);
	}

	PlaySE(SE_SELECT);
}

static void Debug_Party_Level100(void)
{
	DebugMenu_SetTeamToLevel100();
	PlaySE(SE_SELECT);
}

static void Debug_Party_Shiny(void)
{
	DebugMenu_ShinyTeam();
	PlaySE(SE_SELECT);
}

static bool8 Debug_PartySlotIsMon(u32 slot)
{
	u16 species = GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES2, NULL);

	return species != SPECIES_NONE && species != SPECIES_EGG;
}

static void Debug_Party_MaxFriendship(void)
{
	u8 friendship = DEBUG_FRIENDSHIP_MAX;

	for (u32 i = 0; i < PARTY_SIZE; ++i)
	{
		if (Debug_PartySlotIsMon(i))
			SetMonData(&gPlayerParty[i], MON_DATA_FRIENDSHIP, &friendship);
	}

	PlaySE(SE_SELECT);
}

static void Debug_Party_GivePokerus(void)
{
	for (u32 i = 0; i < PARTY_SIZE; ++i)
	{
		u8 strain = (Random() % 15) + 1;
		u8 pokerus = (strain << 4) | ((strain & 3) + 1);

		if (Debug_PartySlotIsMon(i))
			SetMonData(&gPlayerParty[i], MON_DATA_POKERUS, &pokerus);
	}

	PlaySE(SE_SELECT);
}

static void Debug_Party_ClearPokerus(void)
{
	u8 pokerus = 0;

	for (u32 i = 0; i < PARTY_SIZE; ++i)
	{
		if (Debug_PartySlotIsMon(i))
			SetMonData(&gPlayerParty[i], MON_DATA_POKERUS, &pokerus);
	}

	PlaySE(SE_SELECT);
}

static void Debug_Party_Faint(void)
{
	u32 hp = 0;

	for (u32 i = 0; i < PARTY_SIZE; ++i)
	{
		if (Debug_PartySlotIsMon(i))
			SetMonData(&gPlayerParty[i], MON_DATA_HP, &hp);
	}

	PlaySE(SE_SELECT);
}

static void Debug_Party_Clear(void)
{
	ZeroPlayerPartyMons();
	CalculatePlayerPartyCount();
	PlaySE(SE_SELECT);
}

static void Debug_Party_HatchEggs(void)
{
	u32 zero = 0;

	for (u32 i = 0; i < PARTY_SIZE; ++i)
	{
		if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2, NULL) == SPECIES_EGG)
			SetMonData(&gPlayerParty[i], MON_DATA_FRIENDSHIP, &zero);
	}

	PlaySE(SE_SELECT);
}

static void Debug_Give_MaxMoney(void)
{
	AddMoney(&gSaveBlock1->money, 999999);
	PlaySE(SE_SELECT);
}

static void Debug_Give_MaxCoins(void)
{
	SetCoins(9999);
	PlaySE(SE_SELECT);
}

static void Debug_Player_ToggleGender(void)
{
	gSaveBlock2->playerGender ^= 1;
	PlaySE(SE_SELECT);
}

static void Debug_Player_NewTrainerId(void)
{
	for (u32 i = 0; i < ARRAY_COUNT(gSaveBlock2->playerTrainerId); ++i)
		gSaveBlock2->playerTrainerId[i] = Random() & 0xFF;

	PlaySE(SE_SELECT);
}

void DebugMainMenu_PrepareWildBattle(void)
{
	#ifdef FLAG_DOUBLE_WILD_BATTLE
	FlagClear(FLAG_DOUBLE_WILD_BATTLE);
	#endif

	ZeroEnemyPartyMons();
	CreateWildMon(Var8000, Var8001, 0, TRUE);
}

#endif