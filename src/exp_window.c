#include "defines.h"
#include "defines_battle.h"
#include "../include/gpu_regs.h"
#include "../include/m4a.h"
#include "../include/malloc.h"
#include "../include/menu.h"
#include "../include/palette.h"
#include "../include/pokemon_icon.h"
#include "../include/sprite.h"
#include "../include/string_util.h"
#include "../include/text.h"
#include "../include/window.h"
#include "../include/constants/songs.h"

#include "../include/new/exp_window.h"
#include "../include/new/util.h"

/*
exp_window.c
	draws the team Exp. window in battle and animates the Exp. bars

	Screen resources (all backed up and restored when the window closes):
	 - BG1, with its tiles in char block 1 and its map in screen block 28
	 - BG palette 9
	 - BG0 priority (lowered so the window covers the text box)

	Memory: the battle leaves very little free heap and Alloc() doesn't fail
	gracefully, so the window is drawn straight into VRAM (only a two tile high
	scratch window is used for text), the VRAM backup is run length encoded and
	the free space is checked before anything is allocated.
*/

#ifdef EXP_GAIN_WINDOW

#define EW_TILE_LEFT	1
#define EW_TILE_TOP		0
#define EW_TILES_W		27
#define EW_TILES_H		18
#define EW_NUM_TILES	(EW_TILES_W * EW_TILES_H)
#define EW_PALETTE		9

#define EW_VRAM_TILES	((u8*) 0x6004000)	//Char block 1
#define EW_VRAM_MAP		((u16*) 0x600E000)	//Screen block 28
#define EW_TILES_SIZE	((EW_NUM_TILES + 1) * TILE_SIZE_4BPP) //Tile 0 is kept blank
#define EW_MAP_SIZE		0x800

#define EW_SCRATCH_TILES_W	26 //Text is printed here and then copied into the window
#define EW_SCRATCH_TILES_H	2
#define EW_SCRATCH_SIZE		(EW_SCRATCH_TILES_W * EW_SCRATCH_TILES_H * TILE_SIZE_4BPP)

#define EW_HEAP_START		0x2000000
#define EW_HEAP_MAGIC		0xA3A3
#define EW_HEAP_MARGIN		0x100

#define EW_BG1CNT		((1 << 2) | (28 << 8)) //Priority 0, char block 1, screen block 28, 256x256

//Layout (pixels, relative to the window)
#define EW_PANEL_X		2
#define EW_PANEL_W		212
#define EW_TEXT_X		48
#define EW_RIGHT_X		198
#define EW_BAR_W		(EW_RIGHT_X - EW_TEXT_X)
#define EW_BAR_H		4
#define EW_ROW_TEXT_W	152 //Must be a multiple of 4, like EW_TEXT_X must be of 8
#define EW_ROW_TEXT_H	15
#define EW_ROW_TEXT_Y(i)	(17 + 20 * (i))
#define EW_ROW_BAR_Y(i)		(32 + 20 * (i))
#define EW_ICON_X		32	//Screen coordinates (sprite centre)
#define EW_ICON_Y(i)	(26 + 20 * (i))

//Timing (frames)
#define EW_INTRO_FRAMES		20
#define EW_HOLD_FRAMES		50
#define EW_MAX_FILL_FRAMES	150 //Large gains are sped up to take about this long
#define EW_FRAMES_PER_LEVEL	64

enum
{
	EWC_TRANSPARENT,
	EWC_WHITE,
	EWC_BORDER_DARK,
	EWC_BORDER_LIGHT,
	EWC_TEXT,
	EWC_SHADOW,
	EWC_BAR,
	EWC_BAR_BG,
};

enum
{
	EWS_SETUP,
	EWS_SHOW,
	EWS_INTRO,
	EWS_FILL,
	EWS_HOLD,
	EWS_HIDE_ICONS,
	EWS_HIDE,
	EWS_RESTORE,
};

struct ExpWindow
{
	struct ExpWindowMon mons[PARTY_SIZE];
	u32 remaining[PARTY_SIZE];
	u8 barPixels[PARTY_SIZE];
	u8 iconSpriteIds[PARTY_SIZE];
	u8 count;
	u8 levelCap;
	u8 state;
	u8 timer;
	u8 windowId;
	u8 loadedIconPals;
	u32 hiddenSprites[2];
	u16 savedBg0Cnt;
	u16 savedBg1Cnt;
	u16 savedBldCnt;
	u16 savedBg1X;
	u16 savedBg1Y;
	u16 savedPalUnfaded[16];
	u16 savedPalFaded[16];
	u16* backup; //Tiles followed by map, run length encoded
};

extern const u8 gText_ExpWindowTitle[];
extern const u8 gText_ExpWindowLevel[];
extern const u8 gText_ExpWindowPlus[];

static const u16 sExpWindowPalette[16] =
{
	[EWC_TRANSPARENT]	= RGB(0, 0, 0),
	[EWC_WHITE]			= RGB(31, 31, 31),
	[EWC_BORDER_DARK]	= RGB(11, 11, 15),
	[EWC_BORDER_LIGHT]	= RGB(21, 21, 25),
	[EWC_TEXT]			= RGB(10, 10, 10),
	[EWC_SHADOW]		= RGB(24, 24, 23),
	[EWC_BAR]			= RGB(6, 10, 25),
	[EWC_BAR_BG]		= RGB(26, 26, 24),
};

static const u8 sTextColour[3] = {EWC_TRANSPARENT, EWC_TEXT, EWC_SHADOW};

struct HeapBlock //Same layout as the game's malloc.c
{
	u16 allocated;
	u16 magic;
	u32 size;
	struct HeapBlock* prev;
	struct HeapBlock* next;
};

static u32 LargestFreeHeapBlock(void)
{
	u32 largest = 0;
	struct HeapBlock* head = (struct HeapBlock*) EW_HEAP_START;
	struct HeapBlock* block = head;

	do
	{
		if (block->magic != EW_HEAP_MAGIC)
			return 0;
		if (!block->allocated && block->size > largest)
			largest = block->size;
		block = block->next;
	} while (block != head);

	return largest;
}

/*
 Run length encoding of 16 bit words:
 0x8000 | n, value	= value repeated n times
 n, v1 ... vn		= n literal values
 With dest = NULL only the size (in words) is calculated.
*/
static u32 RleEncode(u16* dest, const u16* src, u32 count, u32 out)
{
	u32 i = 0;

	while (i < count)
	{
		u32 run = 1;
		while (i + run < count && run < 0x7FFF && src[i + run] == src[i])
			++run;

		if (run >= 3)
		{
			if (dest != NULL)
			{
				dest[out] = 0x8000 | run;
				dest[out + 1] = src[i];
			}
			out += 2;
			i += run;
		}
		else
		{
			u32 j, length = 0;
			while (i + length < count && length < 0x7FFF
			&& !(i + length + 2 < count && src[i + length] == src[i + length + 1] && src[i + length] == src[i + length + 2]))
				++length;

			if (dest != NULL)
			{
				dest[out] = length;
				for (j = 0; j < length; ++j)
					dest[out + 1 + j] = src[i + j];
			}
			out += 1 + length;
			i += length;
		}
	}

	return out;
}

static const u16* RleDecode(u16* dest, const u16* src, u32 count)
{
	u32 i = 0;

	while (i < count)
	{
		u32 header = *src++;
		u32 length = header & 0x7FFF;

		if (header & 0x8000)
		{
			u16 value = *src++;
			while (length-- > 0)
				dest[i++] = value;
		}
		else
		{
			while (length-- > 0)
				dest[i++] = *src++;
		}
	}

	return src;
}

static u32 EncodeVramBackup(u16* dest)
{
	u32 words = RleEncode(dest, (const u16*) EW_VRAM_TILES, EW_TILES_SIZE / 2, 0);
	return RleEncode(dest, EW_VRAM_MAP, EW_MAP_SIZE / 2, words);
}

bool8 ExpWindow_Init(const struct ExpWindowMon* mons, u8 count, u8 levelCap)
{
	u32 i;
	struct ExpWindow* ew;
	struct WindowTemplate template =
	{
		.bg = 0, //Only the pixel buffer is used. BG0 always has windows, so removing this one never frees its tilemap
		.tilemapLeft = 0,
		.tilemapTop = 0,
		.width = EW_SCRATCH_TILES_W,
		.height = EW_SCRATCH_TILES_H,
		.paletteNum = EW_PALETTE,
		.baseBlock = 0,
	};

	u32 backupSize = EncodeVramBackup(NULL) * 2;

	if (LargestFreeHeapBlock() < sizeof(struct ExpWindow) + backupSize + EW_SCRATCH_SIZE + EW_HEAP_MARGIN)
		return FALSE; //The normal Exp. messages are used instead

	ew = Calloc(sizeof(struct ExpWindow)); //Calloc on purpose: Alloc is not declared as long_call
	ew->backup = Calloc(backupSize);
	ew->windowId = AddWindow(&template);

	if (ew->windowId == 0xFF)
	{
		Free(ew->backup);
		Free(ew);
		return FALSE;
	}

	ew->count = MathMin(count, PARTY_SIZE);
	ew->levelCap = levelCap;
	for (i = 0; i < ew->count; ++i)
	{
		ew->mons[i] = mons[i];
		ew->remaining[i] = mons[i].gain;
		ew->iconSpriteIds[i] = MAX_SPRITES;
	}

	gNewBS->expWindow = ew;
	return TRUE;
}

//Address of the 4 pixels starting at x & ~3 in the window's tiles (x and y in window pixels)
static vu16* CanvasWord(u32 x, u32 y)
{
	u32 tile = 1 + (y / 8) * EW_TILES_W + x / 8;
	return (vu16*) (EW_VRAM_TILES + tile * TILE_SIZE_4BPP + (y & 7) * 4 + ((x & 4) >> 1));
}

static void SetPixel(u32 x, u32 y, u8 colour)
{
	vu16* word = CanvasWord(x, y); //VRAM can't be written one byte at a time
	u32 shift = (x & 3) * 4;
	*word = (*word & ~(0xF << shift)) | (colour << shift);
}

static void FillRect(u8 colour, u32 x, u32 y, u32 width, u32 height)
{
	u32 row;

	for (row = y; row < y + height; ++row)
	{
		u32 col = x;

		while (col < x + width)
		{
			if ((col & 3) == 0 && col + 4 <= x + width)
			{
				*CanvasWord(col, row) = colour * 0x1111;
				col += 4;
			}
			else
				SetPixel(col++, row, colour);
		}
	}
}

//A rectangle with its corner pixels cut off
static void FillRoundRect(u8 colour, u32 x, u32 y, u32 width, u32 height)
{
	FillRect(colour, x + 1, y, width - 2, height);
	FillRect(colour, x, y + 1, 1, height - 2);
	FillRect(colour, x + width - 1, y + 1, 1, height - 2);
}

static void PrintToScratch(struct ExpWindow* ew, u8 font, u32 x, const u8* string)
{
	AddTextPrinterParameterized3(ew->windowId, font, x, 0, sTextColour, -1, string); //-1 = draw now, don't copy to VRAM
}

//Used for the title, which is drawn while the window isn't visible yet
static void PrintTitle(struct ExpWindow* ew)
{
	u32 col, row;
	const u8* pixels;
	u32 x = EW_PANEL_X + (EW_PANEL_W - GetStringWidth(1, gText_ExpWindowTitle, 0)) / 2;

	FillWindowPixelBuffer(ew->windowId, PIXEL_FILL(EWC_TRANSPARENT));
	PrintToScratch(ew, 1, 0, gText_ExpWindowTitle);
	pixels = gWindows[ew->windowId].tileData;

	for (row = 0; row < EW_SCRATCH_TILES_H * 8; ++row)
	{
		for (col = 0; col < EW_SCRATCH_TILES_W * 8 && x + col < EW_PANEL_X + EW_PANEL_W - 4; ++col)
		{
			u32 offset = ((row / 8) * EW_SCRATCH_TILES_W + col / 8) * TILE_SIZE_4BPP + (row & 7) * 4 + (col & 7) / 2;
			u8 colour = (col & 1) ? pixels[offset] >> 4 : pixels[offset] & 0xF;

			if (colour != EWC_TRANSPARENT)
				SetPixel(x + col, 3 + row, colour);
		}
	}
}

//Replaces a whole text line in one pass (no clearing first), so it never flickers
static void CopyScratchToRow(struct ExpWindow* ew, u32 y)
{
	u32 col, row, i;
	const u8* pixels = gWindows[ew->windowId].tileData;

	for (row = 0; row < EW_ROW_TEXT_H; ++row)
	{
		for (col = 0; col < EW_ROW_TEXT_W; col += 4)
		{
			u32 offset = ((row / 8) * EW_SCRATCH_TILES_W + col / 8) * TILE_SIZE_4BPP + (row & 7) * 4 + (col & 4) / 2;
			u32 word = *((const u16*) (pixels + offset));

			for (i = 0; i < 16; i += 4)
			{
				if ((word & (0xF << i)) == 0)
					word |= EWC_WHITE << i;
			}

			*CanvasWord(EW_TEXT_X + col, y + row) = word;
		}
	}
}

static bool8 IsMaxLevel(const struct ExpWindowMon* mon)
{
	return mon->level >= MAX_LEVEL;
}

static u32 BarPixels(const struct ExpWindowMon* mon)
{
	u32 start, end;

	if (IsMaxLevel(mon))
		return 0;

	start = gExperienceTables[mon->growthRate][mon->level];
	end = gExperienceTables[mon->growthRate][mon->level + 1];

	if (mon->exp <= start || end <= start)
		return 0;
	if (mon->exp >= end)
		return EW_BAR_W;

	return udivsi((mon->exp - start) * EW_BAR_W, end - start);
}

static void DrawBar(struct ExpWindow* ew, u32 i)
{
	u32 y = EW_ROW_BAR_Y(i);
	u32 pixels = BarPixels(&ew->mons[i]);

	if (pixels > 0)
		FillRect(EWC_BAR, EW_TEXT_X, y, pixels, EW_BAR_H);
	if (pixels < EW_BAR_W)
		FillRect(EWC_BAR_BG, EW_TEXT_X + pixels, y, EW_BAR_W - pixels, EW_BAR_H);

	ew->barPixels[i] = pixels;
}

static void DrawRowText(struct ExpWindow* ew, u32 i, bool8 showGain)
{
	u8 text[40];
	struct ExpWindowMon* mon = &ew->mons[i];

	FillWindowPixelBuffer(ew->windowId, PIXEL_FILL(EWC_TRANSPARENT));

	StringCopy(text, mon->nickname);
	if (!mon->isEgg)
	{
		StringAppend(text, gText_ExpWindowLevel);
		ConvertIntToDecimalStringN(text + StringLength(text), mon->level, STR_CONV_MODE_LEFT_ALIGN, 3);
	}
	PrintToScratch(ew, 0, 0, text);

	if (showGain && mon->gain > 0)
	{
		StringCopy(text, gText_ExpWindowPlus);
		ConvertIntToDecimalStringN(text + StringLength(text), mon->gain, STR_CONV_MODE_LEFT_ALIGN, 7);
		PrintToScratch(ew, 0, EW_BAR_W - GetStringWidth(0, text, 0), text);
	}

	CopyScratchToRow(ew, EW_ROW_TEXT_Y(i));
}

static void DrawWindow(struct ExpWindow* ew)
{
	u32 i;
	u32 height = EW_TILES_H * 8;

	CpuFill16(0, EW_VRAM_TILES, EW_TILES_SIZE);
	FillRoundRect(EWC_BORDER_DARK, EW_PANEL_X, 0, EW_PANEL_W, height);
	FillRoundRect(EWC_BORDER_LIGHT, EW_PANEL_X + 2, 2, EW_PANEL_W - 4, height - 4);
	FillRoundRect(EWC_WHITE, EW_PANEL_X + 4, 4, EW_PANEL_W - 8, height - 8);

	PrintTitle(ew);

	for (i = 0; i < ew->count; ++i)
	{
		DrawRowText(ew, i, FALSE);
		if (!ew->mons[i].isEgg)
			DrawBar(ew, i);
	}
}

//Hides the sprites that would be drawn on top of the window (the others are behind it already)
static void HideFrontSprites(struct ExpWindow* ew)
{
	u32 i;

	for (i = 0; i < MAX_SPRITES; ++i)
	{
		if (gSprites[i].inUse && !gSprites[i].invisible && gSprites[i].oam.priority == 0)
		{
			gSprites[i].invisible = TRUE;
			ew->hiddenSprites[i / 32] |= 1u << (i % 32);
		}
	}
}

static void KeepSpritesHidden(struct ExpWindow* ew, bool8 hide)
{
	u32 i;

	for (i = 0; i < MAX_SPRITES; ++i)
	{
		if (ew->hiddenSprites[i / 32] & (1u << (i % 32)) && gSprites[i].inUse)
			gSprites[i].invisible = hide;
	}
}

static void CreateIcons(struct ExpWindow* ew)
{
	u32 i;

	for (i = 0; i < ew->count; ++i)
	{
		struct ExpWindowMon* mon = &ew->mons[i];
		u8 palIndex = GetValidMonIconPalIndex(mon->iconSpecies);
		u16 tag = POKE_ICON_BASE_PAL_TAG + palIndex;

		if (IndexOfSpritePaletteTag(tag) == 0xFF)
		{
			LoadMonIconPalette(mon->iconSpecies);
			if (IndexOfSpritePaletteTag(tag) == 0xFF)
				continue; //No free palette slot, so skip this icon instead of showing wrong colours
			ew->loadedIconPals |= 1 << palIndex;
		}

		u8 spriteId = CreateMonIcon(mon->iconSpecies, mon->fainted ? SpriteCallbackDummy : SpriteCB_PokeIcon,
									EW_ICON_X, EW_ICON_Y(i), i, mon->personality, FALSE);
		if (spriteId < MAX_SPRITES)
		{
			gSprites[spriteId].oam.priority = 0;
			ew->iconSpriteIds[i] = spriteId;
		}
	}
}

static void DestroyIcons(struct ExpWindow* ew)
{
	u32 i;

	for (i = 0; i < ew->count; ++i)
	{
		if (ew->iconSpriteIds[i] < MAX_SPRITES)
			DestroyMonIcon(&gSprites[ew->iconSpriteIds[i]]);
	}

	for (i = 0; i < 8; ++i)
	{
		if (ew->loadedIconPals & (1 << i))
			FreeSpritePaletteByTag(POKE_ICON_BASE_PAL_TAG + i);
	}
}

//Returns TRUE while there's still Exp. left to animate
static bool8 StepExpBars(struct ExpWindow* ew)
{
	u32 i;
	bool8 busy = FALSE;

	for (i = 0; i < ew->count; ++i)
	{
		struct ExpWindowMon* mon = &ew->mons[i];

		if (ew->remaining[i] == 0)
			continue;

		if (IsMaxLevel(mon))
		{
			ew->remaining[i] = 0;
			continue;
		}

		u32 start = gExperienceTables[mon->growthRate][mon->level];
		u32 next = gExperienceTables[mon->growthRate][mon->level + 1];
		u32 room = (next > mon->exp) ? next - mon->exp : 0;
		u32 step = MathMax(1, udivsi(next - start, EW_FRAMES_PER_LEVEL));
		step = MathMax(step, udivsi(mon->gain, EW_MAX_FILL_FRAMES));
		step = MathMin(step, MathMin(room, ew->remaining[i]));

		mon->exp += step;
		ew->remaining[i] -= step;

		if (mon->exp >= next) //Level up
		{
			++mon->level;
			if (IsMaxLevel(mon) || (ew->levelCap != 0 && mon->level >= ew->levelCap))
				ew->remaining[i] = 0;

			DrawRowText(ew, i, TRUE);
			DrawBar(ew, i);
		}
		else if (BarPixels(mon) != ew->barPixels[i])
			DrawBar(ew, i);

		if (ew->remaining[i] != 0)
			busy = TRUE;
	}

	return busy;
}

static void FinishFilling(struct ExpWindow* ew)
{
	m4aSongNumStop(SE_EXP);
	ew->state = EWS_HOLD;
	ew->timer = 0;
}

#define EW_BATTLE_MSG_WINDOW 0
static const u8 sEmptyText[] = {EOS};

bool8 ExpWindow_Run(void)
{
	u32 i;
	struct ExpWindow* ew = gNewBS->expWindow;

	if (ew == NULL)
		return TRUE;

	switch (ew->state)
	{
		case EWS_SETUP: //Load everything while BG1 still shows nothing
			BattlePutTextOnWindow(sEmptyText, EW_BATTLE_MSG_WINDOW); //Or the last message would peek out under the window
			ew->savedBg0Cnt = GetGpuReg(REG_OFFSET_BG0CNT);
			ew->savedBg1Cnt = GetGpuReg(REG_OFFSET_BG1CNT);
			ew->savedBldCnt = GetGpuReg(REG_OFFSET_BLDCNT);
			ew->savedBg1X = gBattle_BG1_X;
			ew->savedBg1Y = gBattle_BG1_Y;
			EncodeVramBackup(ew->backup);
			CpuCopy16(&gPlttBufferUnfaded[EW_PALETTE * 16], ew->savedPalUnfaded, 32);
			CpuCopy16(&gPlttBufferFaded[EW_PALETTE * 16], ew->savedPalFaded, 32);

			CpuFill16(0, EW_VRAM_MAP, EW_MAP_SIZE);
			DrawWindow(ew);
			LoadPalette(sExpWindowPalette, EW_PALETTE * 16, 32);

			gBattle_BG1_X = 0;
			gBattle_BG1_Y = 0;
			SetGpuReg(REG_OFFSET_BG1HOFS, 0);
			SetGpuReg(REG_OFFSET_BG1VOFS, 0);
			SetGpuReg(REG_OFFSET_BLDCNT, 0);
			SetGpuReg(REG_OFFSET_BG1CNT, EW_BG1CNT);
			ew->state++;
			break;

		case EWS_SHOW:
			for (i = 0; i < EW_TILES_H; ++i)
			{
				u32 col;
				u16* map = EW_VRAM_MAP + (EW_TILE_TOP + i) * 32 + EW_TILE_LEFT;

				for (col = 0; col < EW_TILES_W; ++col)
					map[col] = (1 + i * EW_TILES_W + col) | (EW_PALETTE << 12);
			}
			SetGpuReg(REG_OFFSET_BG0CNT, (ew->savedBg0Cnt & ~3) | 1);
			HideFrontSprites(ew);
			CreateIcons(ew);
			ew->state++;
			break;

		case EWS_INTRO:
			KeepSpritesHidden(ew, TRUE);
			if (++ew->timer >= EW_INTRO_FRAMES)
			{
				for (i = 0; i < ew->count; ++i)
					DrawRowText(ew, i, TRUE);
				PlaySE(SE_EXP);
				ew->state++;
				ew->timer = 0;
			}
			break;

		case EWS_FILL:
			KeepSpritesHidden(ew, TRUE);
			if (!StepExpBars(ew))
				FinishFilling(ew);
			break;

		case EWS_HOLD:
			KeepSpritesHidden(ew, TRUE);
			if (++ew->timer >= EW_HOLD_FRAMES)
				ew->state++;
			break;

		case EWS_HIDE_ICONS: //Sprites change one frame after the background, so they leave first
			for (i = 0; i < ew->count; ++i)
			{
				if (ew->iconSpriteIds[i] < MAX_SPRITES)
					gSprites[ew->iconSpriteIds[i]].invisible = TRUE;
			}
			ew->state++;
			break;

		case EWS_HIDE:
			CpuFill16(0, EW_VRAM_MAP, EW_MAP_SIZE);
			DestroyIcons(ew);
			ew->state++;
			break;

		case EWS_RESTORE: //Put back everything that was borrowed
			SetGpuReg(REG_OFFSET_BG0CNT, ew->savedBg0Cnt);
			SetGpuReg(REG_OFFSET_BG1CNT, ew->savedBg1Cnt);
			SetGpuReg(REG_OFFSET_BLDCNT, ew->savedBldCnt);
			gBattle_BG1_X = ew->savedBg1X;
			gBattle_BG1_Y = ew->savedBg1Y;
			RleDecode(EW_VRAM_MAP, RleDecode((u16*) EW_VRAM_TILES, ew->backup, EW_TILES_SIZE / 2), EW_MAP_SIZE / 2);
			CpuCopy16(ew->savedPalUnfaded, &gPlttBufferUnfaded[EW_PALETTE * 16], 32);
			CpuCopy16(ew->savedPalFaded, &gPlttBufferFaded[EW_PALETTE * 16], 32);
			KeepSpritesHidden(ew, FALSE);

			RemoveWindow(ew->windowId);
			Free(ew->backup);
			Free(ew);
			gNewBS->expWindow = NULL;
			return TRUE;
	}

	return FALSE;
}

#endif
