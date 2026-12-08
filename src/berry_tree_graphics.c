#include "defines.h"
#include "../include/event_object_movement.h"
#include "../include/field_effect.h"
#include "../include/field_weather.h"
#include "../include/field_player_avatar.h"
#include "../include/task.h"
#include "../include/sprite.h"
#include "../include/constants/field_effects.h"
#include "../include/constants/event_object_movement_constants.h"
#include "../include/follower_mon_sprites.h"
#include "../include/new/berry_tree.h"
#include "../include/new/dynamic_ow_pals.h"

/*
	Overworld sprites, movement type and growth sparkle for berry trees.
	Port of SetBerryTreeGraphics / MovementType_BerryTreeGrowth / FldEff_BerryTreeGrowthSparkle from pokeemerald.
*/

#define gFieldEffectObjectTemplatePointers ((const struct SpriteTemplate* const *) 0x83A0010)

#define sTypeFuncId data[1]
#define sTimer data[2]
#define sLastStage data[3]
#define sBerryTreeFlags data[7]

extern const u16 BerryTree_Pal1Pal[];
extern const u16 BerryTree_Pal2Pal[];
extern const u16 BerryTree_Pal3Pal[];
extern const u16 BerryTree_Pal4Pal[];
extern const u8 BerryTree_SparkleTiles[];
extern const u8 BerryTree_WaterRedTiles[];
extern const u16 BerryTree_WaterRedPal[];
extern const u8 BerryTree_WaterLeafTiles[];
extern const u16 BerryTree_WaterLeafPal[];

#define BERRY_WATER_PAL_TAG (BERRY_TREE_PAL_TAG_BASE + 6) //+6 = Red, +7 = Leaf
#define BERRY_WATER_STEPS 10 //Number of times the walking in place animation repeats after the first

enum
{
	BERRYTREEFUNC_NORMAL,
	BERRYTREEFUNC_MOVE,
	BERRYTREEFUNC_SPARKLE_START,
	BERRYTREEFUNC_SPARKLE,
	BERRYTREEFUNC_SPARKLE_END,
};

//Tree stage animations (indexed by stage - 1)
static const union AnimCmd sAnim_BerryTreeStage0[] = {ANIMCMD_FRAME(0, 32), ANIMCMD_END};
static const union AnimCmd sAnim_BerryTreeStage1[] = {ANIMCMD_FRAME(1, 32), ANIMCMD_FRAME(2, 32), ANIMCMD_END};
static const union AnimCmd sAnim_BerryTreeStage2[] = {ANIMCMD_FRAME(3, 48), ANIMCMD_FRAME(4, 48), ANIMCMD_END};
static const union AnimCmd sAnim_BerryTreeStage3[] = {ANIMCMD_FRAME(5, 32), ANIMCMD_FRAME(5, 32), ANIMCMD_FRAME(6, 32), ANIMCMD_FRAME(6, 32), ANIMCMD_END};
static const union AnimCmd sAnim_BerryTreeStage4[] = {ANIMCMD_FRAME(7, 48), ANIMCMD_FRAME(7, 48), ANIMCMD_FRAME(8, 48), ANIMCMD_FRAME(8, 48), ANIMCMD_END};

static const union AnimCmd* const sAnimTable_BerryTree[] =
{
	[BERRY_STAGE_PLANTED - 1] = sAnim_BerryTreeStage0,
	[BERRY_STAGE_SPROUTED - 1] = sAnim_BerryTreeStage1,
	[BERRY_STAGE_TALLER - 1] = sAnim_BerryTreeStage2,
	[BERRY_STAGE_FLOWERING - 1] = sAnim_BerryTreeStage3,
	[BERRY_STAGE_BERRIES - 1] = sAnim_BerryTreeStage4,
	[BERRY_STAGE_TRUNK - 1] = sAnim_BerryTreeStage2, //Six stage plants: trunk looks like "taller", budding like "flowering"
	[BERRY_STAGE_BUDDING - 1] = sAnim_BerryTreeStage3,
};

/*********************************************************************************************
                              Sparkle and Watering Effect Sprites
*********************************************************************************************/
static const struct SpriteFrameImage sPicTable_Sparkle[] =
{
	overworld_frame(BerryTree_SparkleTiles, 2, 2, 0),
	overworld_frame(BerryTree_SparkleTiles, 2, 2, 1),
	overworld_frame(BerryTree_SparkleTiles, 2, 2, 2),
	overworld_frame(BerryTree_SparkleTiles, 2, 2, 3),
	overworld_frame(BerryTree_SparkleTiles, 2, 2, 4),
	overworld_frame(BerryTree_SparkleTiles, 2, 2, 5),
};

static const union AnimCmd sAnim_Sparkle[] =
{
	ANIMCMD_FRAME(0, 8), ANIMCMD_FRAME(1, 8), ANIMCMD_FRAME(2, 8), ANIMCMD_FRAME(3, 8), ANIMCMD_FRAME(4, 8), ANIMCMD_FRAME(5, 8),
	ANIMCMD_FRAME(0, 4), ANIMCMD_FRAME(1, 4), ANIMCMD_FRAME(2, 4), ANIMCMD_FRAME(3, 4), ANIMCMD_FRAME(4, 4), ANIMCMD_FRAME(5, 4),
	ANIMCMD_LOOP(3),
	ANIMCMD_FRAME(0, 8), ANIMCMD_FRAME(1, 8), ANIMCMD_FRAME(2, 8), ANIMCMD_FRAME(3, 8), ANIMCMD_FRAME(4, 8), ANIMCMD_FRAME(5, 8),
	ANIMCMD_END,
};

static const union AnimCmd* const sAnimTable_Sparkle[] = {sAnim_Sparkle};

//Watering sprites (the player holding a pail): Red for a male player, Leaf for a female one. Same image layout as Emerald's watering sheets.
#define WATERING_PIC_TABLE(sheet) \
{ \
	overworld_frame(sheet, 4, 4, 0), \
	overworld_frame(sheet, 4, 4, 2), \
	overworld_frame(sheet, 4, 4, 4), \
	overworld_frame(sheet, 4, 4, 1), \
	overworld_frame(sheet, 4, 4, 1), \
	overworld_frame(sheet, 4, 4, 3), \
	overworld_frame(sheet, 4, 4, 3), \
	overworld_frame(sheet, 4, 4, 5), \
	overworld_frame(sheet, 4, 4, 5), \
}

static const struct SpriteFrameImage sPicTable_RedWatering[] = WATERING_PIC_TABLE(BerryTree_WaterRedTiles);
static const struct SpriteFrameImage sPicTable_LeafWatering[] = WATERING_PIC_TABLE(BerryTree_WaterLeafTiles);

static void SpriteCB_BerrySparkle(struct Sprite* sprite);

static const struct SpriteTemplate sSpriteTemplate_Sparkle =
{
	.tileTag = 0xFFFF,
	.paletteTag = 0xFFFF,
	.oam = gEventObjectBaseOam_16x16,
	.anims = sAnimTable_Sparkle,
	.images = sPicTable_Sparkle,
	.affineAnims = gDummySpriteAffineAnimTable,
	.callback = SpriteCB_BerrySparkle,
};

static const u16* const sBerryTreePalettes[] =
{
	[1] = BerryTree_Pal1Pal,
	[2] = BerryTree_Pal2Pal,
	[3] = BerryTree_Pal3Pal,
	[4] = BerryTree_Pal4Pal,
};

//Palette slot (2 - 5) -> shared berry palette. Slot 3 is used by the dirt pile, slot 4 by the sprout.
static u8 GetBerryPaletteSlotForStage(u8 berryId, u8 stage)
{
	switch (stage) {
		case BERRY_STAGE_PLANTED:
			return 3;
		case BERRY_STAGE_SPROUTED:
			return 4;
		default:
			return gBerryTreeInfo[berryId].treePal;
	}
}

//Finds or loads a berry palette straight from its data (self-contained, uses only the public palette reference functions)
static u8 FindOrLoadBerryTreePalette(u16 palTag, const u16* palette)
{
	u8 palSlot = FindPalRef(PalTypeNPC, palTag);
	if (palSlot != 0xFF)
		return PalRefIncreaseCount(palSlot);

	palSlot = AddPalRef(PalTypeNPC, palTag);
	if (palSlot == 0xFF)
		return PalRefIncreaseCount(0);

	LoadPalette(palette, 16 * palSlot + 0x100, 0x20);
	ApplyGlobalFieldPaletteTint(palSlot);
	FogBrightenPalettes(12);

	//Prevent the palette from flashing briefly before a fade-in starts
	if (gWeatherPtr->palProcessingState == 1 && gWeatherPtr->fadeInFirstFrame)
	{
		u16 fadeColor = gWeatherPtr->fadeDestColor;
		CpuSet(&fadeColor, &gPlttBufferFaded[palSlot * 16 + 16 * 16], 16 | (1 << 24)); //(1 << 24) = fill mode
	}

	return PalRefIncreaseCount(palSlot);
}

static void UpdateBerryTreePalette(struct Sprite* sprite, u8 npcPalSlot)
{
	u8 index = npcPalSlot - 1; //slot 2 = palette 1
	u8 oldSlot = sprite->oam.paletteNum;
	u8 newSlot;

	if (index < 1 || index > 4)
		index = 1;

	newSlot = FindOrLoadBerryTreePalette(BERRY_TREE_PAL_TAG_BASE + index, sBerryTreePalettes[index]);
	PalRefDecreaseCount(oldSlot); //Release the palette the sprite was using before (keeps the reference counts balanced)
	sprite->oam.paletteNum = newSlot;
}

static void SetBerryTreeGraphicsById(struct EventObject* eventObject, u8 berryId, u8 stage)
{
	struct Sprite* sprite = &gSprites[eventObject->spriteId];
	bool8 early = stage <= BERRY_STAGE_SPROUTED;
	u8 height = early ? 16 : 32;

	UpdateBerryTreePalette(sprite, GetBerryPaletteSlotForStage(berryId, stage));

	if (early)
	{
		sprite->oam.shape = gEventObjectBaseOam_16x16->shape;
		sprite->oam.size = gEventObjectBaseOam_16x16->size;
		sprite->subspriteTables = gEventObjectSpriteOamTables_16x16;
	}
	else
	{
		sprite->oam.shape = gEventObjectBaseOam_16x32->shape;
		sprite->oam.size = gEventObjectBaseOam_16x32->size;
		sprite->subspriteTables = gEventObjectSpriteOamTables_16x32;
	}

	sprite->images = gBerryTreePicTables[gBerryTreeInfo[berryId].sheet];
	sprite->anims = sAnimTable_BerryTree;
	eventObject->inanimate = TRUE;
	eventObject->graphicsId = MAP_OBJ_GFX_BERRY_TREE; //Keeps the object recognisable by the engine

	SetSpritePosToMapCoords(eventObject->currentCoords.x, eventObject->currentCoords.y, &sprite->pos1.x, &sprite->pos1.y);
	sprite->centerToCornerVecX = -(16 >> 1);
	sprite->centerToCornerVecY = -(height >> 1);
	sprite->pos1.x += 8;
	sprite->pos1.y += 16 + sprite->centerToCornerVecY;

	if (eventObject->trackedByCamera)
		CameraObjectReset1();
}

//eventObject->trainerRange_berryTreeId holds the plot slot (BERRY_PLOT_NONE if there's no plant)
static void SetBerryTreeGraphics(struct EventObject* eventObject, struct Sprite* sprite)
{
	u8 stage;

	eventObject->invisible = TRUE;
	sprite->invisible = TRUE;
	stage = GetStageByBerryTreeId(eventObject->trainerRange_berryTreeId);
	sprite->sLastStage = stage;

	if (stage != BERRY_STAGE_NO_BERRY)
	{
		u8 berryId = GetBerryTypeByBerryTreeId(eventObject->trainerRange_berryTreeId);

		eventObject->invisible = FALSE;
		sprite->invisible = FALSE;
		if (berryId >= NUM_BERRY_IDS)
			berryId = BERRY_ID_NONE;

		SetBerryTreeGraphicsById(eventObject, berryId, stage);
		StartSpriteAnim(sprite, stage - 1);
	}
}

//Stages that share the same frames look identical, so there's nothing to show a sparkle for
static u8 GetStageLook(u8 stage)
{
	return (stage == BERRY_STAGE_TRUNK) ? BERRY_STAGE_TALLER : stage;
}

static void StartBerryTreeSparkle(struct EventObject* eventObject, struct Sprite* sprite)
{
	gFieldEffectArguments[0] = eventObject->currentCoords.x;
	gFieldEffectArguments[1] = eventObject->currentCoords.y;
	gFieldEffectArguments[2] = sprite->subpriority - 1;
	gFieldEffectArguments[3] = sprite->oam.priority;
	FieldEffectStart(FLDEFF_BERRY_TREE_GROWTH_SPARKLE);
}

bool8 IsBerryObjectSparkling(u8 objectId)
{
	return (gSprites[gEventObjects[objectId].spriteId].sBerryTreeFlags & BERRY_FLAG_SPARKLING) != 0;
}

void MarkBerryObjectPicked(u8 objectId)
{
	gSprites[gEventObjects[objectId].spriteId].sBerryTreeFlags |= BERRY_FLAG_JUST_PICKED;
}

//An object whose plant is gone can be removed once it's finished any sparkle effect
bool8 IsBerryObjectRemovable(u8 objectId)
{
	struct Sprite* sprite = &gSprites[gEventObjects[objectId].spriteId];

	if (sprite->sTypeFuncId != BERRYTREEFUNC_NORMAL || (sprite->sBerryTreeFlags & BERRY_FLAG_SPARKLING))
		return FALSE;

	//A ripe plant that withered still has to play its sparkle
	return (sprite->sBerryTreeFlags & BERRY_FLAG_JUST_PICKED) || sprite->sLastStage != BERRY_STAGE_BERRIES;
}

/*********************************************************************************************
                                     Movement Type 0xC
*********************************************************************************************/
//BERRYTREEFUNC_NORMAL
static bool8 BerryTree_Normal(struct EventObject* eventObject, struct Sprite* sprite)
{
	u8 stage;

	ClearEventObjectMovement(eventObject, sprite);
	eventObject->invisible = TRUE;
	sprite->invisible = TRUE;
	stage = GetStageByBerryTreeId(eventObject->trainerRange_berryTreeId);

	if (stage == BERRY_STAGE_NO_BERRY)
	{
		//A ripe tree that vanished without being picked withered away
		if (!(sprite->sBerryTreeFlags & BERRY_FLAG_JUST_PICKED) && sprite->sLastStage == BERRY_STAGE_BERRIES)
			StartBerryTreeSparkle(eventObject, sprite);

		sprite->sLastStage = stage;
		return FALSE;
	}

	eventObject->invisible = FALSE;
	sprite->invisible = FALSE;

	if (sprite->sLastStage != stage)
	{
		if (GetStageLook(sprite->sLastStage) != GetStageLook(stage))
		{
			sprite->sTypeFuncId = BERRYTREEFUNC_SPARKLE_START;
			return TRUE;
		}

		sprite->sLastStage = stage; //Looks the same as before: just carry on
	}

	SetBerryTreeGraphics(eventObject, sprite);
	EventObjectSetSingleMovement(eventObject, sprite, MOVEMENT_ACTION_START_ANIM_IN_DIRECTION);
	sprite->sTypeFuncId = BERRYTREEFUNC_MOVE;
	return TRUE;
}

//BERRYTREEFUNC_MOVE
static bool8 BerryTree_Move(struct EventObject* eventObject, struct Sprite* sprite)
{
	if (EventObjectExecSingleMovementAction(eventObject, sprite))
	{
		sprite->sTypeFuncId = BERRYTREEFUNC_NORMAL;
		return TRUE;
	}

	return FALSE;
}

//BERRYTREEFUNC_SPARKLE_START
static bool8 BerryTree_SparkleStart(struct EventObject* eventObject, struct Sprite* sprite)
{
	eventObject->singleMovementActive = TRUE;
	sprite->sTypeFuncId = BERRYTREEFUNC_SPARKLE;
	sprite->sTimer = 0;
	sprite->sBerryTreeFlags |= BERRY_FLAG_SPARKLING;
	StartBerryTreeSparkle(eventObject, sprite);
	return TRUE;
}

//BERRYTREEFUNC_SPARKLE
static bool8 BerryTree_Sparkle(struct EventObject* eventObject, struct Sprite* sprite)
{
	sprite->sTimer++;
	eventObject->invisible = (sprite->sTimer & 2) >> 1;
	sprite->animPaused = TRUE;

	if (sprite->sTimer > 64)
	{
		SetBerryTreeGraphics(eventObject, sprite);
		sprite->sTypeFuncId = BERRYTREEFUNC_SPARKLE_END;
		sprite->sTimer = 0;
		return TRUE;
	}

	return FALSE;
}

//BERRYTREEFUNC_SPARKLE_END
static bool8 BerryTree_SparkleEnd(struct EventObject* eventObject, struct Sprite* sprite)
{
	sprite->sTimer++;
	eventObject->invisible = (sprite->sTimer & 2) >> 1;
	sprite->animPaused = TRUE;

	if (sprite->sTimer > 64)
	{
		sprite->sTypeFuncId = BERRYTREEFUNC_NORMAL;
		sprite->sBerryTreeFlags &= ~BERRY_FLAG_SPARKLING;
		return TRUE;
	}

	return FALSE;
}

static bool8 (*const sBerryTreeFuncs[])(struct EventObject*, struct Sprite*) =
{
	[BERRYTREEFUNC_NORMAL] = BerryTree_Normal,
	[BERRYTREEFUNC_MOVE] = BerryTree_Move,
	[BERRYTREEFUNC_SPARKLE_START] = BerryTree_SparkleStart,
	[BERRYTREEFUNC_SPARKLE] = BerryTree_Sparkle,
	[BERRYTREEFUNC_SPARKLE_END] = BerryTree_SparkleEnd,
};

static u8 BerryTreeCallback(struct EventObject* eventObject, struct Sprite* sprite)
{
	return sBerryTreeFuncs[sprite->sTypeFuncId](eventObject, sprite);
}

//Entry in sMovementTypeCallbacks[MOVEMENT_TYPE_BERRY_TREE_GROWTH]
void MovementType_BerryTreeGrowth(struct Sprite* sprite)
{
	struct EventObject* eventObject = &gEventObjects[sprite->data[0]];

	if (!(sprite->sBerryTreeFlags & BERRY_FLAG_SET_GFX))
	{
		SetBerryTreeGraphics(eventObject, sprite);
		sprite->sBerryTreeFlags |= BERRY_FLAG_SET_GFX;
	}

	UpdateObjectEventCurrentMovement(eventObject, sprite, (bool8 (*)(struct EventObject*, struct Sprite*)) BerryTreeCallback);
}

/*********************************************************************************************
                                      Growth Sparkle Effect
*********************************************************************************************/
//FireRed's field effect object table has no sparkle template, so the berry sparkle has its own sprite.
//Replaces the empty ROM routine FldEff_BerryTreeGrowthSparkle (pointer patched in routinepointers).
u32 FldEff_BerryTreeGrowthSparkle(void)
{
	u8 spriteId;
	struct Sprite* sprite;

	SetSpritePosToOffsetMapCoords((s32*) &gFieldEffectArguments[0], (s32*) &gFieldEffectArguments[1], 8, 4);
	spriteId = CreateSpriteAtEnd(&sSpriteTemplate_Sparkle, gFieldEffectArguments[0], gFieldEffectArguments[1], gFieldEffectArguments[2]);

	if (spriteId == MAX_SPRITES)
	{
		FieldEffectActiveListRemove(FLDEFF_BERRY_TREE_GROWTH_SPARKLE);
		return 0;
	}

	sprite = &gSprites[spriteId];
	sprite->coordOffsetEnabled = TRUE;
	sprite->oam.priority = gFieldEffectArguments[3];
	sprite->oam.paletteNum = FindOrLoadBerryTreePalette(BERRY_TREE_PAL_TAG_BASE + 2, BerryTree_Pal2Pal); //Sparkle uses the same palette as the dirt pile
	return 0;
}

static void SpriteCB_BerrySparkle(struct Sprite* sprite)
{
	if (sprite->animEnded)
	{
		PalRefDecreaseCount(sprite->oam.paletteNum);
		FieldEffectStop(sprite, FLDEFF_BERRY_TREE_GROWTH_SPARKLE);
	}
}

/*********************************************************************************************
                                      Watering Animation
*********************************************************************************************/
/*
	Port of DoWateringBerryTreeAnim from pokeemerald: the player turns into the "watering" sprite (holding a pail) and
	walks in place for a while. Emerald does this by switching to dedicated Brendan/May graphics; here the player sprite
	is swapped directly (and put back afterwards), so it works with any custom player graphics.
	The script has to wait for it: callasm BerryTreeWaterAnim; waitstate
*/
enum
{
	WATERING_START,
	WATERING_CONTINUE,
	WATERING_END,
};

//Task data: the sprite's original values so they can be put back
#define tState data[0]
#define tCounter data[1]
#define tImagesLo data[2]
#define tImagesHi data[3]
#define tAnimsLo data[4]
#define tAnimsHi data[5]
#define tSubspritesLo data[6]
#define tSubspritesHi data[7]
#define tPalNum data[8]
#define tShape data[9]
#define tSize data[10]
#define tCenterX data[11]
#define tCenterY data[12]
#define tPosX data[13]
#define tPosY data[14]
#define tWateringPalNum data[15]

static void StorePointer(s16* data, const void* ptr)
{
	data[0] = (u32) ptr & 0xFFFF;
	data[1] = (u32) ptr >> 16;
}

static const void* LoadPointer(const s16* data)
{
	return (const void*) (((u32) (u16) data[1] << 16) | (u16) data[0]);
}

static void StartWateringSprite(u8 taskId, struct EventObject* player, struct Sprite* sprite)
{
	s16* data = gTasks[taskId].data;
	bool8 female = gPlayerAvatar->gender != 0;
	u8 newSlot;

	//Remember how the sprite looked
	StorePointer(&tImagesLo, sprite->images);
	StorePointer(&tAnimsLo, sprite->anims);
	StorePointer(&tSubspritesLo, sprite->subspriteTables);
	tPalNum = sprite->oam.paletteNum;
	tShape = sprite->oam.shape;
	tSize = sprite->oam.size;
	tCenterX = sprite->centerToCornerVecX;
	tCenterY = sprite->centerToCornerVecY;
	tPosX = sprite->pos1.x;
	tPosY = sprite->pos1.y;

	//Becomes a 32x32 sprite
	newSlot = FindOrLoadBerryTreePalette(BERRY_WATER_PAL_TAG + female, female ? BerryTree_WaterLeafPal : BerryTree_WaterRedPal);
	tWateringPalNum = newSlot;
	sprite->oam.paletteNum = newSlot;
	sprite->oam.shape = gEventObjectBaseOam_32x32->shape;
	sprite->oam.size = gEventObjectBaseOam_32x32->size;
	sprite->subspriteTables = gEventObjectSpriteOamTables_32x32;
	sprite->images = female ? sPicTable_LeafWatering : sPicTable_RedWatering;
	sprite->anims = gEventObjectImageAnimTable_Standard;

	//Keep the sprite's feet on the same spot (the same maths as when graphics are set on an object)
	sprite->pos1.y = tPosY - 16 - tCenterY;
	sprite->centerToCornerVecX = -(32 >> 1);
	sprite->centerToCornerVecY = -(32 >> 1);

	if (player->trackedByCamera)
		CameraObjectReset1();
}

static void RestorePlayerSprite(u8 taskId, struct EventObject* player, struct Sprite* sprite)
{
	s16* data = gTasks[taskId].data;

	PalRefDecreaseCount(tWateringPalNum);
	sprite->images = LoadPointer(&tImagesLo);
	sprite->anims = LoadPointer(&tAnimsLo);
	sprite->subspriteTables = LoadPointer(&tSubspritesLo);
	sprite->oam.paletteNum = tPalNum;
	sprite->oam.shape = tShape;
	sprite->oam.size = tSize;
	sprite->centerToCornerVecX = tCenterX;
	sprite->centerToCornerVecY = tCenterY;
	sprite->pos1.x = tPosX;
	sprite->pos1.y = tPosY;
	StartSpriteAnim(sprite, GetFaceDirectionAnimNum(GetPlayerFacingDirection()));

	if (player->trackedByCamera)
		CameraObjectReset1();
}

static void Task_BerryWateringAnim(u8 taskId)
{
	s16* data = gTasks[taskId].data;
	struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
	struct Sprite* sprite = &gSprites[gPlayerAvatar->spriteId];

	switch (tState) {
		case WATERING_START:
			if (!EventObjectIsMovementOverridden(player) || EventObjectClearHeldMovementIfFinished(player))
			{
				StartWateringSprite(taskId, player, sprite);
				StartSpriteAnim(sprite, GetFaceDirectionAnimNum(GetPlayerFacingDirection()));
				EventObjectSetHeldMovement(player, GetWalkInPlaceNormalMovementAction(GetPlayerFacingDirection()));
				tState = WATERING_CONTINUE;
			}
			break;

		case WATERING_CONTINUE:
			if (EventObjectClearHeldMovementIfFinished(player))
			{
				//Keep repeating the action a few times, then end
				if (tCounter++ < BERRY_WATER_STEPS)
					EventObjectSetHeldMovement(player, GetWalkInPlaceNormalMovementAction(GetPlayerFacingDirection()));
				else
					tState = WATERING_END;
			}
			break;

		case WATERING_END:
			RestorePlayerSprite(taskId, player, sprite);
			DestroyTask(taskId);
			EnableBothScriptContexts();
			break;
	}
}

//Plays the watering animation on the player (callasm). Follow it with waitstate.
void BerryTreeWaterAnim(void)
{
	u8 taskId = CreateTask(Task_BerryWateringAnim, 80);
	gTasks[taskId].data[0] = WATERING_START;
}
