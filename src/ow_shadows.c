#include "defines.h"
#include "../include/event_object_movement.h"
#include "../include/field_effect.h"
#include "../include/field_weather.h"
#include "../include/gpu_regs.h"
#include "../include/sprite.h"
#include "../include/constants/rgb.h"
#include "../include/metatile_behavior.h"
#include "../include/constants/event_objects.h"
#include "../include/constants/field_effects.h"
#include "../include/constants/field_weather.h"

#include "../include/new/character_customization.h"
#include "../include/new/follow_me.h"
#include "../include/new/follower_mon_extras.h"
#include "../include/new/dynamic_ow_pals.h"

#ifdef OW_SHADOWS

/*
ow_shadows.c
	Semi-transparent overworld shadows for every event object.
	Ported from Fire-Red-OW-shadows (pokefirered decomp) to CFRU naming:
	ObjectEvent -> EventObject, gObjectEvents -> gEventObjects,
	GetObjectEventGraphicsInfo -> GetEventObjectGraphicsInfo (16-bit id).

	Hooked through "functionrewrites":
		GetAllGroundEffectFlags_OnSpawn / OnBeginStep / OnFinishStep
		DoFlaggedGroundEffects
		Task_WeatherMain
*/



#define SS_ANNE_GFX_ID 151

#define gFieldEffectObjectTemplatePointers ((const struct SpriteTemplate* const *) 0x83A0010)

typedef void (*GroundEffectFunc)(struct EventObject *, struct Sprite *);
typedef void (*GroundFlagFunc)(struct EventObject *, u32 *);
#define ROMFUNC(addr, type) ((type) ((addr) | 1))

#define EventObjectUpdateMetatileBehaviors(obj)           ((void (*)(struct EventObject *)) (0x8067C24 | 1))(obj)
#define GetGroundEffectFlags_Reflection                   ROMFUNC(0x8067C4C, GroundFlagFunc)
#define GetGroundEffectFlags_TallGrassOnSpawn             ROMFUNC(0x8067CA8, GroundFlagFunc)
#define GetGroundEffectFlags_TallGrassOnBeginStep         ROMFUNC(0x8067CC8, GroundFlagFunc)
#define GetGroundEffectFlags_LongGrassOnSpawn             ROMFUNC(0x8067CE8, GroundFlagFunc)
#define GetGroundEffectFlags_LongGrassOnBeginStep         ROMFUNC(0x8067D08, GroundFlagFunc)
#define GetGroundEffectFlags_Tracks                       ROMFUNC(0x8067D28, GroundFlagFunc)
#define GetGroundEffectFlags_SandHeap                     ROMFUNC(0x8067D68, GroundFlagFunc)
#define GetGroundEffectFlags_ShallowFlowingWater          ROMFUNC(0x8067DB8, GroundFlagFunc)
#define GetGroundEffectFlags_Puddle                       ROMFUNC(0x8067E1C, GroundFlagFunc)
#define GetGroundEffectFlags_Ripple                       ROMFUNC(0x8067E4C, GroundFlagFunc)
#define GetGroundEffectFlags_ShortGrass                   ROMFUNC(0x8067E6C, GroundFlagFunc)
#define GetGroundEffectFlags_HotSprings                   ROMFUNC(0x8067EBC, GroundFlagFunc)
#define GetGroundEffectFlags_Seaweed                      ROMFUNC(0x8067F0C, GroundFlagFunc)
#define GetGroundEffectFlags_JumpLanding                  ROMFUNC(0x8067F2C, GroundFlagFunc)

static void GetGroundEffectFlags_Shadow(struct EventObject *eventObject, u32 *flags);
void GroundEffect_Shadow(struct EventObject *eventObject, struct Sprite *sprite);

//Order must match the GROUND_EFFECT_FLAG_* bits
static const GroundEffectFunc sGroundEffectFuncs[] =
{
	ROMFUNC(0x806837C, GroundEffectFunc),
	ROMFUNC(0x80683C8, GroundEffectFunc),
	ROMFUNC(0x8068414, GroundEffectFunc),
	ROMFUNC(0x8068460, GroundEffectFunc),
	ROMFUNC(0x80684AC, GroundEffectFunc),
	ROMFUNC(0x80684B8, GroundEffectFunc),
	ROMFUNC(0x80684C4, GroundEffectFunc),
	ROMFUNC(0x80684D4, GroundEffectFunc),
	ROMFUNC(0x8068500, GroundEffectFunc),
	ROMFUNC(0x80685D0, GroundEffectFunc),
	ROMFUNC(0x80685DC, GroundEffectFunc),
	ROMFUNC(0x80685EC, GroundEffectFunc),
	ROMFUNC(0x80685FC, GroundEffectFunc),
	ROMFUNC(0x8068654, GroundEffectFunc),
	ROMFUNC(0x806867C, GroundEffectFunc),
	ROMFUNC(0x80686AC, GroundEffectFunc),
	ROMFUNC(0x80686DC, GroundEffectFunc),
	ROMFUNC(0x806870C, GroundEffectFunc),
	ROMFUNC(0x806871C, GroundEffectFunc),
	ROMFUNC(0x806872C, GroundEffectFunc),
	GroundEffect_Shadow,
};

//Hook: replaces the three ROM "GetAllGroundEffectFlags" functions
void GetAllGroundEffectFlags_OnSpawn(struct EventObject *eventObject, u32 *flags)
{
	EventObjectUpdateMetatileBehaviors(eventObject);
	GetGroundEffectFlags_Reflection(eventObject, flags);
	GetGroundEffectFlags_TallGrassOnSpawn(eventObject, flags);
	GetGroundEffectFlags_LongGrassOnSpawn(eventObject, flags);
	GetGroundEffectFlags_SandHeap(eventObject, flags);
	GetGroundEffectFlags_ShallowFlowingWater(eventObject, flags);
	GetGroundEffectFlags_ShortGrass(eventObject, flags);
	GetGroundEffectFlags_HotSprings(eventObject, flags);
	GetGroundEffectFlags_Shadow(eventObject, flags);
}

void GetAllGroundEffectFlags_OnBeginStep(struct EventObject *eventObject, u32 *flags)
{
	EventObjectUpdateMetatileBehaviors(eventObject);
	GetGroundEffectFlags_Reflection(eventObject, flags);
	GetGroundEffectFlags_TallGrassOnBeginStep(eventObject, flags);
	GetGroundEffectFlags_LongGrassOnBeginStep(eventObject, flags);
	GetGroundEffectFlags_Tracks(eventObject, flags);
	GetGroundEffectFlags_SandHeap(eventObject, flags);
	GetGroundEffectFlags_ShallowFlowingWater(eventObject, flags);
	GetGroundEffectFlags_Puddle(eventObject, flags);
	GetGroundEffectFlags_ShortGrass(eventObject, flags);
	GetGroundEffectFlags_HotSprings(eventObject, flags);
	GetGroundEffectFlags_Shadow(eventObject, flags);
}

void GetAllGroundEffectFlags_OnFinishStep(struct EventObject *eventObject, u32 *flags)
{
	EventObjectUpdateMetatileBehaviors(eventObject);
	GetGroundEffectFlags_ShallowFlowingWater(eventObject, flags);
	GetGroundEffectFlags_SandHeap(eventObject, flags);
	GetGroundEffectFlags_Puddle(eventObject, flags);
	GetGroundEffectFlags_Ripple(eventObject, flags);
	GetGroundEffectFlags_ShortGrass(eventObject, flags);
	GetGroundEffectFlags_HotSprings(eventObject, flags);
	GetGroundEffectFlags_Seaweed(eventObject, flags);
	GetGroundEffectFlags_JumpLanding(eventObject, flags);
	GetGroundEffectFlags_Shadow(eventObject, flags);
}

//Hook: replaces ROM DoFlaggedGroundEffects so the extra shadow entry is reachable
void DoFlaggedGroundEffects(struct EventObject *eventObject, struct Sprite *sprite, u32 flags)
{
	u8 i;

	if (eventObject->localId == EVENT_OBJ_ID_CAMERA && eventObject->invisible)
		return;

	for (i = 0; i < NELEMS(sGroundEffectFuncs); i++, flags >>= 1)
	{
		if (flags & 1)
			sGroundEffectFuncs[i](eventObject, sprite);
	}
}

static bool8 IsShadowAllowedForGfx(struct EventObject *eventObject)
{
	return GetEventObjectGraphicsId(eventObject) != SS_ANNE_GFX_ID;
}

static bool8 IsShadowAllowedInWeather(void)
{
	u8 curr = gWeatherPtr->currWeather;
	u8 next = gWeatherPtr->nextWeather;
	bool8 currBad = curr == WEATHER_RAIN_LIGHT || curr == WEATHER_FOG_1;
	bool8 nextBad = next == WEATHER_RAIN_LIGHT || next == WEATHER_FOG_1;

	if (currBad && !gWeatherPtr->weatherChangeComplete)
		nextBad = TRUE;

	return !(currBad && nextBad);
}

static bool8 IsShadowAllowedOnMetatile(struct EventObject *eventObject)
{
	return !MetatileBehavior_IsTallGrass(eventObject->currentMetatileBehavior)
		&& !MetatileBehavior_IsLongGrass(eventObject->currentMetatileBehavior);
}

static struct Sprite *GetEventObjectShadowSprite(struct EventObject *eventObject)
{
	u8 i, j;

	for (i = MAX_SPRITES; i > 0; --i)
	{
		struct Sprite *sprite = &gSprites[i - 1];

		if (!sprite->inUse
		|| sprite->data[0] != eventObject->localId
		|| sprite->data[1] != eventObject->mapNum
		|| sprite->data[2] != eventObject->mapGroup)
			continue;

		for (j = FLDEFFOBJ_SHADOW_S; j <= FLDEFFOBJ_SHADOW_XL; ++j)
		{
			if (sprite->template == gFieldEffectObjectTemplatePointers[j])
				return sprite;
		}
	}

	return NULL;
}

void SetEventObjectShadowVisibility(struct EventObject *eventObject, bool8 invisible)
{
	struct Sprite *shadow = GetEventObjectShadowSprite(eventObject);

	if (shadow != NULL)
		shadow->invisible = invisible;
}

void EnsureEventObjectShadow(struct EventObject *eventObject)
{
	u32 flags = 0;

	if (!eventObject->active)
		return;

	struct Sprite *shadow = GetEventObjectShadowSprite(eventObject);

	if (shadow != NULL)
	{
		eventObject->hasShadow = TRUE;
		if (!eventObject->invisible)
			shadow->invisible = FALSE;
		return;
	}

	eventObject->hasShadow = FALSE; //Stale flag with no sprite behind it
	EventObjectUpdateMetatileBehaviors(eventObject);
	GetGroundEffectFlags_Shadow(eventObject, &flags);

	if (flags & GROUND_EFFECT_FLAG_SHADOW)
		GroundEffect_Shadow(eventObject, &gSprites[eventObject->spriteId]);
}

static void GetGroundEffectFlags_Shadow(struct EventObject *eventObject, u32 *flags)
{
	if (eventObject->invisible || !eventObject->active
	|| !IsShadowAllowedForGfx(eventObject) || !IsShadowAllowedInWeather() || !IsShadowAllowedOnMetatile(eventObject))
	{
		eventObject->hasShadow = FALSE;
		return;
	}

	if (eventObject->hasShadow)
		return;

	*flags |= GROUND_EFFECT_FLAG_SHADOW;
}

/*
Shadow colour
	Change OW_SHADOW_COLOR to recolour every overworld shadow, e.g. RGB(0, 0, 0) black,
	RGB(8, 8, 12) dark blue-grey, RGB(20, 20, 20) light grey. Each channel is 0-31.
	Every opaque colour index of the shadow palette is set to this colour, so it works no matter
	which index the shadow tiles use.
*/
#define OW_SHADOW_COLOR RGB(4, 4, 8)
#define OW_SHADOW_PAL_TAG 0x2D00

#define SHADOW_PAL_ENTRY OW_SHADOW_COLOR
static const u16 sShadowPalette[16] =
{
	0,
	SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY,
	SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY,
	SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY,
	SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY, SHADOW_PAL_ENTRY,
};

static const struct SpritePalette sShadowSpritePalette = {sShadowPalette, OW_SHADOW_PAL_TAG};

//The field move banner (black strips with the Pokemon) sets up its own window / blend registers. A shadow created while it is
//up used to overwrite BLDCNT / BLDALPHA with the shadow alpha blend, which also alpha blended the Pokemon sprite on the banner
//(it looked translucent). So the shadow blend is only written when no banner is running, and put back once it is over.
static bool8 IsFieldMoveBannerActive(void)
{
	return FieldEffectActiveListContains(FLDEFF_FIELD_MOVE_SHOW_MON)
		|| FieldEffectActiveListContains(FLDEFF_FIELD_MOVE_SHOW_MON_INIT);
}

static void ApplyShadowBlendRegs(void)
{
	SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND);
	SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(OW_SHADOW_OPACITY, 16 - OW_SHADOW_OPACITY));
}

static void ApplyShadowColor(struct EventObject *eventObject)
{
	u8 i, j, palSlot;

	for (i = MAX_SPRITES; i > 0; --i)
	{
		struct Sprite *sprite = &gSprites[i - 1];

		if (!sprite->inUse
		|| sprite->data[0] != eventObject->localId
		|| sprite->data[1] != eventObject->mapNum
		|| sprite->data[2] != eventObject->mapGroup)
			continue;

		for (j = FLDEFFOBJ_SHADOW_S; j <= FLDEFFOBJ_SHADOW_XL; ++j)
		{
			if (sprite->template == gFieldEffectObjectTemplatePointers[j])
			{
				palSlot = LoadSpritePalette(&sShadowSpritePalette);
				if (palSlot != 0xFF)
				{
					PalRefDecreaseCount(sprite->oam.paletteNum);
					PalRefIncreaseCount(palSlot);
					sprite->oam.paletteNum = palSlot;
					sprite->oam.objMode = ST_OAM_OBJ_BLEND;
					if (!IsFieldMoveBannerActive())
						ApplyShadowBlendRegs();
				}
				return;
			}
		}
	}
}

void GroundEffect_Shadow(struct EventObject *eventObject, struct Sprite *sprite)
{
	u32 savedArgs[8];
	(void) sprite;

	//gFieldEffectArguments is shared with every field effect. Scripts do `setfieldeffectarg 0 <party slot>` and a few
	//frames later `dofieldeffect` (Cut, Rock Smash, Strength...). A shadow created in between (this runs every frame
	//from the weather task) used to overwrite the party slot, so the field move read a garbage Pokemon
	//-> glitchy nickname / wrong mon. Save and restore the arguments around the shadow effect.
	CpuCopy32(gFieldEffectArguments, savedArgs, sizeof(savedArgs));

	eventObject->hasShadow = TRUE;
	gFieldEffectArguments[0] = eventObject->localId;
	gFieldEffectArguments[1] = eventObject->mapNum;
	gFieldEffectArguments[2] = eventObject->mapGroup;
	FieldEffectStart(FLDEFF_SHADOW);
	ApplyShadowColor(eventObject);

	CpuCopy32(savedArgs, gFieldEffectArguments, sizeof(savedArgs));
}

//Hook: replaces ROM Task_WeatherMain (renamed: the original symbol lives in BPRE.ld)
struct WeatherCallbacks
{
	void (*initVars)(void);
	void (*main)(void);
	void (*initAll)(void);
	bool8 (*finish)(void);
};

#define sWeatherFuncs ((const struct WeatherCallbacks*) 0x83C2BC0)
#define gWeatherPalStateFuncs ((void (* const *)(void)) 0x83C2CB0)

static void HealStaleShadows(void)
{
	bool8 anyShadow = FALSE;

	//A `static u8` round-robin counter can't be used here: CFRU's .bss is in ROM, so it never changed and only object 0 was
	//ever checked. Check every object instead; the sprite search only runs for objects that claim to have a shadow.
	for (u8 i = 0; i < EVENT_OBJECTS_COUNT; ++i)
	{
		struct EventObject *eventObject = &gEventObjects[i];
		struct Sprite *shadow;

		if (!eventObject->active || !eventObject->hasShadow)
			continue;

		shadow = GetEventObjectShadowSprite(eventObject);
		if (shadow == NULL)
		{
			eventObject->hasShadow = FALSE; //Stale flag with no sprite behind it
			continue;
		}

		anyShadow = TRUE;

		//A shadow follows its object's visibility. The player is made invisible while it walks into a door and the
		//screen fades out, but its shadow stayed on screen. The shadow comes back by itself when the object does
		//(shadow->data[7] remembers that it was hidden here, so shadows hidden by other code are left alone).
		if (eventObject->invisible || gSprites[eventObject->spriteId].invisible)
		{
			if (!shadow->invisible)
			{
				shadow->invisible = TRUE;
				shadow->data[7] = 1;
			}
		}
		else if (shadow->data[7])
		{
			shadow->invisible = FALSE;
			shadow->data[7] = 0;
		}
	}

	//The shadow blend has the OBJ layer as first target, which also alpha blends NORMAL sprites with whatever is below them. The field
	//move banner forces its Pokemon sprite to normal object mode and never touches BLDCNT, so with the shadow blend still set the
	//Pokemon on the black strips was see-through. Switch the blend off while the banner is up and put it back afterwards.
	if (IsFieldMoveBannerActive())
	{
		if (GetGpuReg(REG_OFFSET_BLDCNT) != 0)
			SetGpuReg(REG_OFFSET_BLDCNT, 0);
	}
	else if (anyShadow && GetGpuReg(REG_OFFSET_BLDCNT) == 0)
		ApplyShadowBlendRegs();

	if (IsFollowerPokemon()
	&& gFollowerState.objId < EVENT_OBJECTS_COUNT
	&& !gEventObjects[gFollowerState.objId].invisible)
		EnsureEventObjectShadow(&gEventObjects[gFollowerState.objId]);
}

void Task_WeatherMainHook(u8 taskId)
{
	u8 i;
	(void) taskId;

	//The weather task is re-created after every map resume (ResumeMap calls ResetTasks, which also destroys the follower effects task).
	//Tasks created earlier, e.g. in RestoreFollowerAfterBattle, are gone by then, so make sure it exists every frame.
	if (gFollowerState.inProgress)
		FollowerMon_EnsureEffectsTask();

	if (gWeatherPtr->currWeather != gWeatherPtr->nextWeather)
	{
		if (!sWeatherFuncs[gWeatherPtr->currWeather].finish()
		&& gWeatherPtr->palProcessingState != WEATHER_PAL_STATE_SCREEN_FADING_OUT)
		{
			sWeatherFuncs[gWeatherPtr->nextWeather].initVars();
			gWeatherPtr->gammaStepFrameCounter = 0;
			gWeatherPtr->palProcessingState = WEATHER_PAL_STATE_CHANGING_WEATHER;
			gWeatherPtr->currWeather = gWeatherPtr->nextWeather;
			gWeatherPtr->weatherChangeComplete = TRUE;

			for (i = 0; i < EVENT_OBJECTS_COUNT; i++)
				gEventObjects[i].triggerGroundEffectsOnMove = TRUE;
		}
	}
	else
	{
		sWeatherFuncs[gWeatherPtr->currWeather].main();
	}

	gWeatherPalStateFuncs[gWeatherPtr->palProcessingState]();
	HealStaleShadows();
}

#endif
