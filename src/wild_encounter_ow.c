#include "defines.h"
#include "../include/event_data.h"
#include "../include/event_object_movement.h"
#include "../include/fieldmap.h"
#include "../include/field_player_avatar.h"
#include "../include/main.h"
#include "../include/overworld.h"
#include "../include/pokemon.h"
#include "../include/random.h"
#include "../include/script.h"
#include "../include/sound.h"
#include "../include/sprite.h"
#include "../include/task.h"
#include "../include/wild_encounter.h"
#include "../include/constants/event_object_movement_constants.h"
#include "../include/constants/flags.h"
#include "../include/constants/songs.h"
#include "../include/constants/vars.h"
#include "../include/new/dexnav.h"
#include "../include/follower_mon_sprites.h"
#include "../include/new/follow_me.h"
#include "../include/new/roamer.h"
#include "../include/field_effect.h"
#include "../include/constants/field_effects.h"
#include "../include/constants/metatile_behaviors.h"
#include "../include/new/wild_encounter.h"
#include "../include/new/wild_encounter_ow.h"

#ifdef OW_WILD_ENCOUNTERS

extern void __attribute__((long_call)) BattleSetup_StartWildBattle(void);

#ifndef WE_OWE_FLAG_DISABLED
#define WE_OWE_FLAG_DISABLED                    0
#endif
#ifndef WE_FLAG_NO_ENCOUNTER
#define WE_FLAG_NO_ENCOUNTER                    0
#endif
#ifndef WE_OWE_SPECIAL_ONLY
#define WE_OWE_SPECIAL_ONLY                     FALSE
#endif
#ifndef WE_OWE_RESTRICT_METATILE
#define WE_OWE_RESTRICT_METATILE                TRUE
#endif
#ifndef WE_OWE_RESTRICT_MAP
#define WE_OWE_RESTRICT_MAP                     TRUE
#endif
#ifndef WE_OWE_UNRESTRICT_SIGHT
#define WE_OWE_UNRESTRICT_SIGHT                 FALSE
#endif
#ifndef WE_OWE_SPAWN_REPLACEMENT
#define WE_OWE_SPAWN_REPLACEMENT                FALSE
#endif
#ifndef WE_OWE_FLEE_DESPAWN
#define WE_OWE_FLEE_DESPAWN                     TRUE
#endif
#ifndef WE_OWE_SHINY_SPARKLE
#define WE_OWE_SHINY_SPARKLE                    FALSE
#endif
#ifndef WE_OWE_DESPAWN_SOUND
#define WE_OWE_DESPAWN_SOUND                    FALSE
#endif
#ifndef WE_OWE_APPROACH_FOR_BATTLE
#define WE_OWE_APPROACH_FOR_BATTLE              TRUE
#endif
#ifndef WE_OWE_PREVENT_SHINY_DESPAWN
#define WE_OWE_PREVENT_SHINY_DESPAWN            FALSE
#endif
#ifndef WE_OWE_PREVENT_SPECIAL_MOVEMENT_DESPAWN
#define WE_OWE_PREVENT_SPECIAL_MOVEMENT_DESPAWN TRUE
#endif
#ifndef WE_OWE_DESPAWN_ON_ENTER_TOWN
#define WE_OWE_DESPAWN_ON_ENTER_TOWN            TRUE
#endif
#ifndef WE_OWE_NO_REPEL_DEXNAV_COLLISION
#define WE_OWE_NO_REPEL_DEXNAV_COLLISION        FALSE
#endif

#define OWE_NO_DESPAWN_FLAG             (1 << 7)

#define OWE_CATEGORY_MASK               0x0F
#define OWE_CATEGORY_WILD               0x0F
#define OWE_FLAG_SHINY                  0x10
#define OWE_FLAG_DESPAWN                0x20
#define OWE_FLAG_INIT                   0x40

#if MAX_NUM_ROAMERS >= OWE_CATEGORY_WILD
#error "MAX_NUM_ROAMERS needs to be less than 15 due to it being stored in the warpArrowSpriteId field"
#endif

#define OWE_SPAWN_DISTANCE_LAND         1   //A spawn cannot happen within this many tiles of the player position.
#define OWE_SPAWN_DISTANCE_WATER        3   //A spawn cannot happen within this many tiles of the player position (while surfing).
#define OWE_SPAWN_WIDTH_TOTAL           15  //Width of the on-screen spawn area in tiles.
#define OWE_SPAWN_HEIGHT_TOTAL          9   //Height of the on-screen spawn area in tiles.
#define OWE_SPAWN_WIDTH_RADIUS          ((OWE_SPAWN_WIDTH_TOTAL - 1) / 2)   //Distance from center to left/right edge (not including center).
#define OWE_SPAWN_HEIGHT_RADIUS         ((OWE_SPAWN_HEIGHT_TOTAL - 1) / 2)  //Distance from center to top/bottom edge (not including center).

#define OWE_SPAWN_TIME_REPLACEMENT      240 //The number of frames before an existing spawn will be replaced with a new one (requires WE_OWE_SPAWN_REPLACEMENT).
#define OWE_SPAWN_TIME_MINIMUM          30  //The minimum value the spawn wait time can be reset to. Prevents spawn attempts every frame.
#define OWE_SPAWN_TIME_PER_ACTIVE       30  //The number of frames that will be added to the countdown per currently active spawn.

#define OWE_DEFAULT_CHASE_RANGE         5
#define OWE_NO_ENCOUNTER_SET            -1
#define OWE_INVALID_SPAWN_SLOT          0xFF
#define OWE_FREE_OBJECTS_RESERVED       3

#define OWE_AREA_LAND                   0
#define OWE_AREA_WATER                  1

#define ELEVATION_TRANSITION            0
#define ELEVATION_MULTI_LEVEL           15

#define TD_COUNTDOWN                    0
#define TD_MAP_GROUP                    1
#define TD_MAP_NUM                      2
#define TD_INITIALISED                  3
#define TD_SEQ_STATE                    4
#define TD_FRAME_COUNTER                5
#define TD_PENDING_BATTLE               6
#define TD_SEQ_LOCALID                  7
#define TD_DEXNAV_SEARCHING             8
#define TD_PLAYER_X                     9
#define TD_PLAYER_Y                     10
#define TD_SEQ_TIMER                    11

#define OWE_SEQ_TIMEOUT_APPROACH        300
#define OWE_SEQ_TIMEOUT_EMOTE           90
#define OWE_SEQ_TIMEOUT_CRY             240

enum
{
    SEQ_NONE,
    SEQ_APPROACH,
    SEQ_EXCLAMATION,
    SEQ_WAIT_EXCLAMATION,
    SEQ_FACE_AND_CRY,
    SEQ_WAIT_CRY,
    SEQ_BATTLE,
};

static void Task_OWEUpdate(u8 taskId);
static void SetSeqState(s16* data, u8 state);
static s16* GetUpdateTaskData(void);
static void UpdateOverworldWildEncounterWithData(s16* data);
static struct EventObject* GetOWEBySlot(u8 slot);
static struct EventObject* GetPlayerObject(void);
static struct EventObject* GetFollowerMonObject(void);
static bool8 IsPlayerOrFollower(struct EventObject* obj);
static u8 CountFreeEventObjects(void);
static bool8 CheckCurrentWildMonHeaderForOWE(bool8 shouldSpawnWaterMons);
static u32 GetOldestActiveOWESlot(bool8 forceRemove);
static u32 GetNextOWESpawnSlot(void);
static bool8 TrySelectTileForOWE(s16* outX, s16* outY);
static bool8 TrySpawnOverworldWildEncounter(s16* data);
static void SortOWEAges(void);
static bool8 ShouldDespawnGeneratedForNewOWE(struct EventObject* owe);
static void SetNewOWESpawnCountdown(s16* data);
static void OnOverworldWildEncounterSpawn(struct EventObject* owe);
static void DoOWESpawnAnim(struct EventObject* owe);
static void DoOWEDespawnAnim(struct EventObject* owe);
static enum SpawnDespawnTypeOWE GetOWESpawnDespawnAnimType(s16 x, s16 y);
static void StartOWEFieldEffect(enum SpawnDespawnTypeOWE type, s16 x, s16 y, u8 elevation);
static void PlayOWECry(struct EventObject* owe);
static bool8 OWE_ShouldPlayOWEFleeSound(struct EventObject* owe);
static bool8 CheckRestrictedOWEMovementAtCoords(struct EventObject* owe, s16 xNew, s16 yNew, u8 collisionDirection);
static bool8 CheckRestrictedOWEMovementMetatile(s16 xCurrent, s16 yCurrent, s16 xNew, s16 yNew);
static bool8 CheckRestrictedOWEMovementMap(struct EventObject* owe, s16 xNew, s16 yNew);
static bool8 CanOWEReachPlayer(struct EventObject* owe);
static bool8 IsOWENextToObject(struct EventObject* owe, struct EventObject* object);
static u8 CheckOWEPathToPlayerFromCollision(struct EventObject* owe, u8 newDirection);
static bool8 TryTriggerOWECollision(struct EventObject* owe, struct EventObject* other);
static void CheckPlayerBumpIntoOWE(void);
static void ProcessOWEs(s16* data);
static bool8 IsNPCWalkingIntoOWE(struct EventObject* owe);
static void RunOWEBattleSequence(s16* data);
static void RunOWEApproach(s16* data, struct EventObject* owe);
static bool8 PrepareWildMonFromOWE(struct EventObject* owe, bool8* isRoamer);
static void ClearOWEObject(struct EventObject* owe);
static struct EventObject* GetObjectOccupyingTile(s16 x, s16 y, struct EventObject* ignore);
static bool8 CheckValidOWESpecies(u16 species);
static bool8 AreCoordsInsidePlayerMap(s16 x, s16 y);

static u32 GetSpawnSlotByOWELocalId(u32 localId);

u8 GetOWEBehaviorIdFor(u16 species, u32 localId)
{
    u8 id = (species < NUM_SPECIES) ? gOWESpeciesBehaviorId[species] : OWE_IGNORE_PLAYER;

    #ifdef OWE_TEST_CYCLE_BEHAVIORS
    if (IS_LOCALID_GENERATED_OWE(localId))
        id = (GetSpawnSlotByOWELocalId(localId) + (species & 1) * 3) % OWE_SPECIES_BEHAVIOR_COUNT;
    #else
    (void) localId;
    #endif

    if (id >= OWE_SPECIES_BEHAVIOR_COUNT)
        id = OWE_IGNORE_PLAYER;
    return id;
}

const struct BehaviorOWE* GetOWEBehavior(struct EventObject* owe)
{
    return &gOWESpeciesBehavior[GetOWEBehaviorIdFor(GetOWESpecies(owe), owe->localId)];
}

const struct BehaviorOWE* GetOWEBehaviorForSpecies(u16 species)
{
    u8 id = (species < NUM_SPECIES) ? gOWESpeciesBehaviorId[species] : OWE_IGNORE_PLAYER;

    if (id >= OWE_SPECIES_BEHAVIOR_COUNT)
        id = OWE_IGNORE_PLAYER;
    return &gOWESpeciesBehavior[id];
}

static bool8 IsObjectActiveOWE(struct EventObject* owe)
{
    return owe->active
        && IS_OWE_TRAINER_TYPE(owe->trainerType)
        && (owe->warpArrowSpriteId & OWE_FLAG_INIT);
}

bool8 IsOverworldWildEncounterOfType(struct EventObject* owe, enum TypeOWE oweType)
{
    if (!IsObjectActiveOWE(owe))
        return FALSE;

    switch (oweType)
    {
        case OWE_GENERATED:
            return IS_LOCALID_GENERATED_OWE(owe->localId);
        case OWE_MANUAL:
            return !IS_LOCALID_GENERATED_OWE(owe->localId);
        case OWE_ANY:
        default:
            return TRUE;
    }
}

bool8 IsOverworldWildEncounter(struct EventObject* owe)
{
    return IsOverworldWildEncounterOfType(owe, OWE_ANY);
}

static enum TypeOWE GetOverworldWildEncounterType(struct EventObject* owe)
{
    if (!IsObjectActiveOWE(owe))
        return OWE_NONE;
    if (IS_LOCALID_GENERATED_OWE(owe->localId))
        return OWE_GENERATED;
    return OWE_MANUAL;
}

u16 GetOWESpecies(struct EventObject* owe)
{
    if (!IsObjectActiveOWE(owe))
        return SPECIES_NONE;
    return owe->directionSequenceIndex | ((owe->trainerType & 7) << 8);
}

static u8 GetOWECategory(struct EventObject* owe)
{
    return owe->warpArrowSpriteId & OWE_CATEGORY_MASK;
}

static void SetOWECategory(struct EventObject* owe, u8 category)
{
    owe->warpArrowSpriteId = (owe->warpArrowSpriteId & ~OWE_CATEGORY_MASK) | (category & OWE_CATEGORY_MASK);
}

static u8 GetOWELevel(struct EventObject* owe)
{
    return owe->trainerRange_berryTreeId & ~OWE_NO_DESPAWN_FLAG;
}

static bool8 HasOWENoDespawnFlag(struct EventObject* owe)
{
    return (owe->trainerRange_berryTreeId & OWE_NO_DESPAWN_FLAG) != 0;
}

static bool8 OWEHasFlag(struct EventObject* owe, u8 flag)
{
    return (owe->warpArrowSpriteId & flag) != 0;
}

static void OWESetFlag(struct EventObject* owe, u8 flag)
{
    owe->warpArrowSpriteId |= flag;
}

static bool8 IsOWEShiny(struct EventObject* owe)
{
    return OWEHasFlag(owe, OWE_FLAG_SHINY);
}

static u32 GetLocalIdByOWESpawnSlot(u32 spawnSlot)
{
    return OWE_LOCALID_END - spawnSlot;
}

static u32 GetSpawnSlotByOWELocalId(u32 localId)
{
    return OWE_LOCALID_END - localId;
}

static struct EventObject* GetOWEBySlot(u8 slot)
{
    u8 objId = GetEventObjectIdByLocalId(GetLocalIdByOWESpawnSlot(slot));

    if (objId >= MAP_OBJECTS_COUNT || !IsOverworldWildEncounter(&gEventObjects[objId]))
        return NULL;
    return &gEventObjects[objId];
}

bool8 IsOWEDespawnExempt(struct EventObject* owe)
{
    if (!IsOverworldWildEncounter(owe))
        return FALSE;

    if (HasOWENoDespawnFlag(owe) && AreCoordsInsidePlayerMap(owe->currentCoords.x, owe->currentCoords.y))
        return TRUE;

    return FALSE;
}

const u8* GetOWEInteractionScript(struct EventObject* owe)
{
    const u8* script;

    if (GetOverworldWildEncounterType(owe) == OWE_MANUAL
    && (script = GetEventObjectScriptPointerByEventObjectId(owe - gEventObjects)) != NULL)
        return script;

    return gOWEInteractionScript;
}

bool8 CanRemoveObjectForOWEMovement(struct EventObject* owe)
{
    if (WE_OWE_PREVENT_SPECIAL_MOVEMENT_DESPAWN && IsObjectActiveOWE(owe) && HasOWENoDespawnFlag(owe))
        return FALSE;

    return TRUE;
}

void RequestOWEDespawn(struct EventObject* owe)
{
    if (IsOverworldWildEncounter(owe))
        OWESetFlag(owe, OWE_FLAG_DESPAWN);
}

static s16* GetUpdateTaskData(void)
{
    u8 taskId = FindTaskIdByFunc(Task_OWEUpdate);
    return (taskId == 0xFF) ? NULL : gTasks[taskId].data;
}

static struct EventObject* GetPlayerObject(void)
{
    return &gEventObjects[gPlayerAvatar->eventObjectId];
}

static struct EventObject* GetFollowerMonObject(void)
{
    u8 id;

    if (!gFollowerState.inProgress)
        return NULL;

    id = GetFollowerObjectId();
    if (id >= MAP_OBJECTS_COUNT || !gEventObjects[id].active)
        return NULL;
    return &gEventObjects[id];
}

static bool8 IsPlayerOrFollower(struct EventObject* obj)
{
    return obj == GetPlayerObject() || (GetFollowerMonObject() != NULL && obj == GetFollowerMonObject());
}

static s16 AbsS16(s16 v)
{
    return (v < 0) ? -v : v;
}

static u8 DirectionFromObjectToObject(struct EventObject* from, struct EventObject* to)
{
    s16 dx = to->currentCoords.x - from->currentCoords.x;
    s16 dy = to->currentCoords.y - from->currentCoords.y;

    if (AbsS16(dx) > AbsS16(dy))
        return (dx > 0) ? DIR_EAST : DIR_WEST;
    return (dy > 0) ? DIR_SOUTH : DIR_NORTH;
}

u8 GetOWEDirectionToPlayer(struct EventObject* owe)
{
    return DirectionFromObjectToObject(owe, GetPlayerObject());
}

static void EventObjectsTurnToEachOther(struct EventObject* a, struct EventObject* b)
{
    EventObjectTurn(a, DirectionFromObjectToObject(a, b));
    EventObjectTurn(b, DirectionFromObjectToObject(b, a));
}

static const u8 sRotate90Direction[][2] =
{
    [DIR_NONE]  = {DIR_NONE,  DIR_NONE},
    [DIR_SOUTH] = {DIR_EAST,  DIR_WEST},
    [DIR_NORTH] = {DIR_WEST,  DIR_EAST},
    [DIR_WEST]  = {DIR_SOUTH, DIR_NORTH},
    [DIR_EAST]  = {DIR_NORTH, DIR_SOUTH},
};

u8 GetNinetyDegreeDirection(u8 direction, bool8 clockwise)
{
    if (direction >= NELEMS(sRotate90Direction))
        return DIR_NONE;
    return sRotate90Direction[direction][clockwise];
}

static bool8 IsLandEncounterTile(s16 x, s16 y)
{
    u32 raw = MapGridGetMetatileField(x, y, 0xFF);
    return (GetMetatileAttributeFromRawMetatileBehavior(raw, METATILE_ATTRIBUTE_ENCOUNTER_TYPE) & TILE_FLAG_ENCOUNTER_TILE) != 0;
}

static bool8 IsWaterEncounterTile(s16 x, s16 y)
{
    u32 raw = MapGridGetMetatileField(x, y, 0xFF);
    u8 flags = GetMetatileAttributeFromRawMetatileBehavior(raw, METATILE_ATTRIBUTE_ENCOUNTER_TYPE);
    return (flags & TILE_FLAG_SURFABLE) != 0 && !(flags & TILE_FLAG_ENCOUNTER_TILE);
}

static bool8 AreCoordsInsidePlayerMap(s16 x, s16 y)
{
    return x >= 7 && y >= 7
        && x < gMapHeader.mapLayout->width + 7
        && y < gMapHeader.mapLayout->height + 7;
}

static struct EventObject* GetObjectOccupyingTile(s16 x, s16 y, struct EventObject* ignore)
{
    u8 i;

    for (i = 0; i < MAP_OBJECTS_COUNT; ++i)
    {
        struct EventObject* other = &gEventObjects[i];

        if (!other->active || other == ignore)
            continue;
        if ((other->currentCoords.x == x && other->currentCoords.y == y)
        || (other->previousCoords.x == x && other->previousCoords.y == y))
            return other;
    }
    return NULL;
}

static bool8 TryTriggerOWECollision(struct EventObject* owe, struct EventObject* other)
{
    s16* data;

    if (!IsOverworldWildEncounter(owe) || !IsPlayerOrFollower(other))
        return FALSE;
    if (WE_OWE_NO_REPEL_DEXNAV_COLLISION && (IsDexNavHudActive() || VarGet(VAR_REPEL_STEP_COUNT) != 0))
        return FALSE;

    data = GetUpdateTaskData();
    if (data == NULL || data[TD_SEQ_STATE] != SEQ_NONE)
        return FALSE;

    data[TD_PENDING_BATTLE] = owe->localId;
    return TRUE;
}

bool8 CheckRestrictedOWEMovement(struct EventObject* owe, u8 direction)
{
    s16 xCurrent = owe->currentCoords.x;
    s16 yCurrent = owe->currentCoords.y;
    s16 xNew = xCurrent + gDirectionToVectors[direction].x;
    s16 yNew = yCurrent + gDirectionToVectors[direction].y;
    struct EventObject* occupant = GetObjectOccupyingTile(xNew, yNew, owe);

    if (occupant != NULL)
    {
        TryTriggerOWECollision(owe, occupant);
        return TRUE;
    }

    if (GetCollisionInDirection(owe, direction) != 0)
        return TRUE;

    if (WE_OWE_UNRESTRICT_SIGHT
    && owe->movementType != MOVEMENT_TYPE_WANDER_AROUND_OWE
    && CanAwareOWESeePlayer(owe))
        return FALSE;

    if (CheckRestrictedOWEMovementMetatile(xCurrent, yCurrent, xNew, yNew))
        return TRUE;

    if (CheckRestrictedOWEMovementMap(owe, xNew, yNew))
        return TRUE;

    return FALSE;
}

static bool8 CheckRestrictedOWEMovementAtCoords(struct EventObject* owe, s16 xNew, s16 yNew, u8 collisionDirection)
{
    if (CheckRestrictedOWEMovementMetatile(owe->currentCoords.x, owe->currentCoords.y, xNew, yNew))
        return FALSE;

    if (CheckRestrictedOWEMovementMap(owe, xNew, yNew))
        return FALSE;

    if (GetObjectOccupyingTile(xNew, yNew, owe) != NULL || GetCollisionAtCoords(owe, xNew, yNew, collisionDirection) != 0)
        return FALSE;

    return TRUE;
}

static bool8 CheckRestrictedOWEMovementMetatile(s16 xCurrent, s16 yCurrent, s16 xNew, s16 yNew)
{
    if (!WE_OWE_RESTRICT_METATILE)
        return FALSE;

    if (IsLandEncounterTile(xCurrent, yCurrent) && IsLandEncounterTile(xNew, yNew))
        return FALSE;

    if (IsWaterEncounterTile(xCurrent, yCurrent) && IsWaterEncounterTile(xNew, yNew))
        return FALSE;

    if (!IsLandEncounterTile(xCurrent, yCurrent) && !IsWaterEncounterTile(xCurrent, yCurrent))
        return FALSE;

    return TRUE;
}

static bool8 CheckRestrictedOWEMovementMap(struct EventObject* owe, s16 xNew, s16 yNew)
{
    if (!WE_OWE_RESTRICT_MAP)
        return FALSE;

    if (owe->mapGroup == gSaveBlock1->location.mapGroup
    && owe->mapNum == gSaveBlock1->location.mapNum)
        return !AreCoordsInsidePlayerMap(xNew, yNew);
    else
        return AreCoordsInsidePlayerMap(xNew, yNew);
}

bool8 CanAwareOWESeePlayer(struct EventObject* owe)
{
    struct EventObject* player = GetPlayerObject();
    const struct BehaviorOWE* behavior;
    s16 viewDistance, viewWidth, halfWidth;

    if (owe->movementType == MOVEMENT_TYPE_WANDER_AROUND_OWE)
        return FALSE;

    if (gPlayerAvatar->runningState == MOVING
    && (gPlayerAvatar->flags & (PLAYER_AVATAR_FLAG_DASH | PLAYER_AVATAR_FLAG_BIKE))
    && IsPlayerInsideOWEActiveDistance(owe))
        return TRUE;

    behavior = GetOWEBehavior(owe);
    viewDistance = behavior->viewDistance;
    viewWidth = behavior->viewWidth;
    halfWidth = (viewWidth - 1) / 2;

    switch (owe->facingDirection)
    {
        case DIR_NORTH:
            if (!(player->currentCoords.y <= owe->currentCoords.y
             && owe->currentCoords.y - player->currentCoords.y <= viewDistance
             && player->currentCoords.x >= owe->currentCoords.x - halfWidth
             && player->currentCoords.x <= owe->currentCoords.x + halfWidth))
                return FALSE;
            break;

        case DIR_SOUTH:
            if (!(player->currentCoords.y >= owe->currentCoords.y
             && player->currentCoords.y - owe->currentCoords.y <= viewDistance
             && player->currentCoords.x >= owe->currentCoords.x - halfWidth
             && player->currentCoords.x <= owe->currentCoords.x + halfWidth))
                return FALSE;
            break;

        case DIR_EAST:
            if (!(player->currentCoords.x >= owe->currentCoords.x
             && player->currentCoords.x - owe->currentCoords.x <= viewDistance
             && player->currentCoords.y >= owe->currentCoords.y - halfWidth
             && player->currentCoords.y <= owe->currentCoords.y + halfWidth))
                return FALSE;
            break;

        case DIR_WEST:
            if (!(player->currentCoords.x <= owe->currentCoords.x
             && owe->currentCoords.x - player->currentCoords.x <= viewDistance
             && player->currentCoords.y >= owe->currentCoords.y - halfWidth
             && player->currentCoords.y <= owe->currentCoords.y + halfWidth))
                return FALSE;
            break;

        default:
            return FALSE;
    }

    return CanOWEReachPlayer(owe);
}

static bool8 CanOWEReachPlayer(struct EventObject* owe)
{
    struct EventObject* player = GetPlayerObject();
    u8 playerElevation = MapGridGetZCoordAt(player->currentCoords.x, player->currentCoords.y);
    u8 oweElevation = owe->currentElevation;

    if (playerElevation == ELEVATION_TRANSITION || oweElevation == ELEVATION_TRANSITION
    || playerElevation == ELEVATION_MULTI_LEVEL || oweElevation == ELEVATION_MULTI_LEVEL)
        return TRUE;
    return playerElevation == oweElevation;
}

bool8 IsPlayerInsideOWEActiveDistance(struct EventObject* owe)
{
    struct EventObject* player = GetPlayerObject();
    u16 speciesId = GetOWESpecies(owe);
    s16 distance = OWE_DEFAULT_CHASE_RANGE;
    s16 absX, absY, diagonalDistance;

    if (speciesId != SPECIES_NONE)
        distance = GetOWEBehavior(owe)->activeDistance;

    absX = AbsS16(player->currentCoords.x - owe->currentCoords.x);
    absY = AbsS16(player->currentCoords.y - owe->currentCoords.y);

    if (absX > distance || absY > distance)
        return FALSE;

    diagonalDistance = (distance * 362) >> 8;
    if ((absX + absY) > diagonalDistance)
        return FALSE;

    return TRUE;
}

bool8 IsOWENextToPlayer(struct EventObject* owe)
{
    return IsOWENextToObject(owe, GetPlayerObject());
}

static bool8 IsOWENextToObject(struct EventObject* owe, struct EventObject* object)
{
    if (object == NULL)
        return FALSE;

    if ((owe->currentCoords.x != object->currentCoords.x && owe->currentCoords.y != object->currentCoords.y)
    || (owe->currentCoords.x < object->currentCoords.x - 1 || owe->currentCoords.x > object->currentCoords.x + 1
     || owe->currentCoords.y < object->currentCoords.y - 1 || owe->currentCoords.y > object->currentCoords.y + 1))
        return FALSE;

    return TRUE;
}

u8 DirectionOfOWEToPlayerFromCollision(struct EventObject* owe)
{
    struct EventObject* player = GetPlayerObject();

    switch (owe->movementDirection)
    {
        case DIR_NORTH:
        case DIR_SOUTH:
            if (player->currentCoords.x < owe->currentCoords.x)
                return DIR_WEST;
            else if (player->currentCoords.x == owe->currentCoords.x)
                return CheckOWEPathToPlayerFromCollision(owe, (Random() & 1) ? DIR_EAST : DIR_WEST);
            else
                return DIR_EAST;
        case DIR_EAST:
        case DIR_WEST:
            if (player->currentCoords.y < owe->currentCoords.y)
                return DIR_NORTH;
            else if (player->currentCoords.y == owe->currentCoords.y)
                return CheckOWEPathToPlayerFromCollision(owe, (Random() & 1) ? DIR_NORTH : DIR_SOUTH);
            else
                return DIR_SOUTH;
    }

    return owe->movementDirection;
}

u32 GetApproachingOWEDistanceToPlayer(struct EventObject* owe, bool8* equalDistances)
{
    struct EventObject* player = GetPlayerObject();
    s16 absX = AbsS16(player->currentCoords.x - owe->currentCoords.x);
    s16 absY = AbsS16(player->currentCoords.y - owe->currentCoords.y);

    if (absY == absX)
        *equalDistances = TRUE;

    return (absY > absX) ? absY : absX;
}

static const u8 sWalkSlowActions[4] =
{
    MOVEMENT_ACTION_WALK_SLOW_DOWN, MOVEMENT_ACTION_WALK_SLOW_UP,
    MOVEMENT_ACTION_WALK_SLOW_LEFT, MOVEMENT_ACTION_WALK_SLOW_RIGHT,
};

u8 GetOWEWalkMovementActionInDirectionWithSpeed(u8 direction, u8 speed)
{
    switch (speed)
    {
        case OWE_SPEED_SLOW:
            return sWalkSlowActions[(direction >= DIR_SOUTH && direction <= DIR_EAST) ? direction - 1 : 0];
        case OWE_SPEED_FAST:
            return GetWalkFastMovementAction(direction);
        case OWE_SPEED_FASTER:
            return GetWalkFastestMovementAction(direction);
        case OWE_SPEED_NORMAL:
        default:
            return GetWalkNormalMovementAction(direction);
    }
}

static u8 CheckOWEPathToPlayerFromCollision(struct EventObject* owe, u8 newDirection)
{
    s16 x = owe->currentCoords.x;
    s16 y = owe->currentCoords.y;

    MoveCoords(newDirection, &x, &y);
    if (CheckRestrictedOWEMovementAtCoords(owe, x, y, newDirection))
    {
        if (owe->movementType == MOVEMENT_TYPE_FLEE_PLAYER_OWE)
            return GetOppositeDirection(newDirection);

        MoveCoords(owe->movementDirection, &x, &y);
        if (CheckRestrictedOWEMovementAtCoords(owe, x, y, owe->movementDirection))
            return newDirection;
    }

    x = owe->currentCoords.x;
    y = owe->currentCoords.y;
    MoveCoords(GetOppositeDirection(newDirection), &x, &y);
    if (CheckRestrictedOWEMovementAtCoords(owe, x, y, newDirection))
    {
        if (owe->movementType == MOVEMENT_TYPE_FLEE_PLAYER_OWE)
            return newDirection;

        MoveCoords(owe->movementDirection, &x, &y);
        if (CheckRestrictedOWEMovementAtCoords(owe, x, y, owe->movementDirection))
            return GetOppositeDirection(newDirection);
    }

    return owe->movementDirection;
}

static void CheckPlayerBumpIntoOWE(void)
{
    struct EventObject* player = GetPlayerObject();
    u8 dir = player->facingDirection;
    u16 keyForDir;
    u8 objId;
    struct EventObject* other;

    if (player->currentCoords.x != player->previousCoords.x || player->currentCoords.y != player->previousCoords.y)
        return;

    switch (dir)
    {
        case DIR_SOUTH: keyForDir = DPAD_DOWN; break;
        case DIR_NORTH: keyForDir = DPAD_UP; break;
        case DIR_WEST:  keyForDir = DPAD_LEFT; break;
        case DIR_EAST:  keyForDir = DPAD_RIGHT; break;
        default: return;
    }

    if (!(gMain.heldKeys & keyForDir))
        return;

    objId = GetEventObjectIdByXY(player->currentCoords.x + gDirectionToVectors[dir].x,
                                 player->currentCoords.y + gDirectionToVectors[dir].y);
    if (objId >= MAP_OBJECTS_COUNT)
        return;

    other = &gEventObjects[objId];
    if (IsOverworldWildEncounter(other))
        TryTriggerOWECollision(other, player);
}

u32 GetNumberOfActiveOWEs(enum TypeOWE oweType)
{
    u32 i, numActive = 0;

    for (i = 0; i < MAP_OBJECTS_COUNT; i++)
    {
        if (IsOverworldWildEncounterOfType(&gEventObjects[i], oweType))
            numActive++;
    }
    return numActive;
}

static u8 CountFreeEventObjects(void)
{
    u8 i, count = 0;

    for (i = 0; i < MAP_OBJECTS_COUNT; ++i)
    {
        if (!gEventObjects[i].active)
            ++count;
    }
    return count;
}

static bool8 ShouldSpawnWaterOWE(void)
{
    return (gPlayerAvatar->flags & PLAYER_AVATAR_FLAG_SURFING) != 0;
}

static bool8 CheckValidOWESpecies(u16 species)
{
    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return FALSE;

    return gFollowerMonSpriteIdTable[species] != 0;
}

static bool8 CheckCurrentWildMonHeaderForOWE(bool8 shouldSpawnWaterMons)
{
    return LoadProperMonsData(shouldSpawnWaterMons ? WATER_MONS_HEADER : LAND_MONS_HEADER) != NULL;
}

static u32 GetOldestActiveOWESlot(bool8 forceRemove)
{
    struct EventObject* oldest = NULL;
    u32 oldestSlot = OWE_INVALID_SPAWN_SLOT;
    u32 spawnSlot;

    for (spawnSlot = 0; spawnSlot < OWE_SPAWNS_MAX; spawnSlot++)
    {
        struct EventObject* slotMon = GetOWEBySlot(spawnSlot);

        if (slotMon != NULL && (!HasOWENoDespawnFlag(slotMon) || forceRemove == TRUE))
        {
            if (oldest == NULL || slotMon->playerCopyableMovement > oldest->playerCopyableMovement)
            {
                oldest = slotMon;
                oldestSlot = spawnSlot;
            }
        }
    }

    return oldestSlot;
}

static u32 GetNextOWESpawnSlot(void)
{
    u32 spawnSlot;

    if (GetNumberOfActiveOWEs(OWE_GENERATED) >= OWE_SPAWNS_MAX)
    {
        if (WE_OWE_SPAWN_REPLACEMENT)
        {
            return GetOldestActiveOWESlot(FALSE);
        }
        return OWE_INVALID_SPAWN_SLOT;
    }

    for (spawnSlot = 0; spawnSlot < OWE_SPAWNS_MAX; spawnSlot++)
    {
        if (GetEventObjectIdByLocalId(GetLocalIdByOWESpawnSlot(spawnSlot)) >= MAP_OBJECTS_COUNT)
            return spawnSlot;
    }

    return OWE_INVALID_SPAWN_SLOT;
}

static bool8 TrySelectTileForOWE(s16* outX, s16* outY)
{
    u8 elevation;
    s16 playerX, playerY;
    s16 x, y;
    s16 closeDistance;
    bool8 water = ShouldSpawnWaterOWE();
    bool8 isEncounterTile;

    closeDistance = water ? OWE_SPAWN_DISTANCE_WATER : OWE_SPAWN_DISTANCE_LAND;

    x = (s16) (Random() % (OWE_SPAWN_WIDTH_TOTAL - 2 * closeDistance)) - (OWE_SPAWN_WIDTH_RADIUS - closeDistance);
    if (x < 0)
        x -= closeDistance;
    else
        x += closeDistance;

    y = (s16) (Random() % (OWE_SPAWN_HEIGHT_TOTAL - 2 * closeDistance)) - (OWE_SPAWN_HEIGHT_RADIUS - closeDistance);
    if (y < 0)
        y -= closeDistance;
    else
        y += closeDistance;

    PlayerGetDestCoords(&playerX, &playerY);
    x += playerX;
    y += playerY;

    if (!AreCoordsInsidePlayerMap(x, y))
        return FALSE;

    elevation = MapGridGetZCoordAt(x, y);
    if (elevation == ELEVATION_TRANSITION || elevation == ELEVATION_MULTI_LEVEL)
        return FALSE;

    isEncounterTile = water ? IsWaterEncounterTile(x, y) : IsLandEncounterTile(x, y);

    if (isEncounterTile && !MapGridIsImpassableAt(x, y))
    {
        *outX = x;
        *outY = y;

        if (GetObjectOccupyingTile(x, y, NULL) == NULL)
            return TRUE;
    }

    return FALSE;
}

static bool8 DoesRoamerOWEExist(u8 roamerIndex)
{
    u8 i;

    for (i = 0; i < MAP_OBJECTS_COUNT; ++i)
    {
        if (IsOverworldWildEncounter(&gEventObjects[i]) && GetOWECategory(&gEventObjects[i]) == roamerIndex)
            return TRUE;
    }
    return FALSE;
}

static void SetNewOWESpawnCountdown(s16* data)
{
    u32 numActive = GetNumberOfActiveOWEs(OWE_GENERATED);

    if (WE_OWE_SPAWN_REPLACEMENT && numActive >= OWE_SPAWNS_MAX)
        data[TD_COUNTDOWN] = OWE_SPAWN_TIME_REPLACEMENT;
    else
        data[TD_COUNTDOWN] = OWE_SPAWN_TIME_MINIMUM + (OWE_SPAWN_TIME_PER_ACTIVE * numActive);
}

void SetMinimumOWESpawnTimer(void)
{
    s16* data = GetUpdateTaskData();

    if (data != NULL)
        data[TD_COUNTDOWN] = OWE_SPAWN_TIME_MINIMUM;
}

static bool8 ShouldDespawnGeneratedForNewOWE(struct EventObject* owe)
{
    if (!IsOverworldWildEncounterOfType(owe, OWE_GENERATED))
        return FALSE;

    return WE_OWE_SPAWN_REPLACEMENT && GetNumberOfActiveOWEs(OWE_GENERATED) >= OWE_SPAWNS_MAX;
}

static bool8 TrySpawnOverworldWildEncounter(s16* data)
{
    struct EventObjectTemplate template;
    struct EventObject* owe;
    u16 species;
    u8 level, objId, area;
    u8 category = OWE_CATEGORY_WILD;
    bool8 shiny;
    s16 x, y;
    u32 spawnSlot = GetNextOWESpawnSlot();
    bool8 water = ShouldSpawnWaterOWE();

    if (spawnSlot == OWE_INVALID_SPAWN_SLOT || !TrySelectTileForOWE(&x, &y))
        return FALSE;

    if (CountFreeEventObjects() < OWE_FREE_OBJECTS_RESERVED && !(WE_OWE_SPAWN_REPLACEMENT && GetNumberOfActiveOWEs(OWE_GENERATED) >= OWE_SPAWNS_MAX))
        return FALSE;

    area = water ? OWE_AREA_WATER : OWE_AREA_LAND;

    if (TryStartRoamerEncounter(water ? ENCOUNTER_TYPE_WATER : ENCOUNTER_TYPE_LAND)
    && !DoesRoamerOWEExist(gLastSelectedRoamer))
    {
        category = gLastSelectedRoamer;
        species = gRoamers[category].species;
        level = gRoamers[category].level;
        CreateRoamerMonInstance(category);
        shiny = IsMonShiny(&gEnemyParty[0]);
        ZeroEnemyPartyMons();
        if (!IsWildLevelAllowedByRepel(level))
            return FALSE;
    }
    else
    {
        if (!GetWildMonForOWE(area, &species, &level))
            return FALSE;

        CreateWildMon(species, level, 0, TRUE);
        shiny = IsMonShiny(&gEnemyParty[0]);
        ZeroEnemyPartyMons();
    }

    if (!CheckValidOWESpecies(species) || (WE_OWE_SPECIAL_ONLY && category == OWE_CATEGORY_WILD))
        return FALSE;

    {
        u8 i;
        for (i = 0; i < MAP_OBJECTS_COUNT; ++i)
        {
            struct EventObject* other = &gEventObjects[i];
            if (IsOverworldWildEncounter(other) && GetOWESpecies(other) == species && IsOWEShiny(other) != shiny)
                return FALSE;
        }
    }

    Memset(&template, 0, sizeof(template));
    template.localId = GetLocalIdByOWESpawnSlot(spawnSlot);
    template.graphicsIdLowerByte = (gFollowerMonSpriteIdTable[species] + 256) & 0xFF;
    template.graphicsIdUpperByte = (gFollowerMonSpriteIdTable[species] + 256) >> 8;
    template.x = x - 7;
    template.y = y - 7;
    template.elevation = MapGridGetZCoordAt(x, y);
    template.movementType = gOWESpeciesBehavior[GetOWEBehaviorIdFor(species, template.localId)].movementType;
    template.trainerType = TRAINER_TYPE_OW_WILD_ENCOUNTER;

    objId = GetEventObjectIdByLocalId(template.localId);
    if (objId < MAP_OBJECTS_COUNT && ShouldDespawnGeneratedForNewOWE(&gEventObjects[objId]))
        RemoveOWE(&gEventObjects[objId]);

    objId = SpawnSpecialEventObject(&template);
    if (objId >= MAP_OBJECTS_COUNT)
        return FALSE;

    owe = &gEventObjects[objId];
    owe->disableCoveringGroundEffects = TRUE;
    owe->trainerType = TRAINER_TYPE_OW_WILD_ENCOUNTER | (species >> 8);
    owe->directionSequenceIndex = species & 0xFF;
    owe->trainerRange_berryTreeId = level;
    if (WE_OWE_PREVENT_SHINY_DESPAWN && shiny)
        owe->trainerRange_berryTreeId |= OWE_NO_DESPAWN_FLAG;
    owe->playerCopyableMovement = 0;
    owe->warpArrowSpriteId = OWE_FLAG_INIT;
    SetOWECategory(owe, category);

    if (shiny)
    {
        if (IsEventObjectPaletteShared(owe))
        {
            RemoveOWE(owe);
            return FALSE;
        }
        OWESetFlag(owe, OWE_FLAG_SHINY);
        ApplyShinyPaletteToEventObject(owe, species);
    }

    EventObjectTurn(owe, 1 + (Random() & 3));
    OnOverworldWildEncounterSpawn(owe);
    (void) data;
    return TRUE;
}

void InitMapPlacedOWE(struct EventObject* owe)
{
    struct EventObjectTemplate* template;
    u16 species, wildSpecies;
    u8 level, wildLevel, area;
    bool8 shiny;

    if (!owe->active
    || !IS_OWE_TRAINER_TYPE(owe->trainerType)
    || (owe->warpArrowSpriteId & OWE_FLAG_INIT)
    || IS_LOCALID_GENERATED_OWE(owe->localId))
        return;

    template = GetEventObjectTemplateByLocalIdAndMap(owe->localId, owe->mapNum, owe->mapGroup);
    if (template == NULL)
    {
        owe->trainerType = 0;
        return;
    }

    species = template->trainerRange_berryTreeId & 0x7FFF;
    shiny = (template->trainerRange_berryTreeId & 0x8000) != 0;
    level = template->trainerType >> 8;
    area = IsWaterEncounterTile(owe->currentCoords.x, owe->currentCoords.y) ? OWE_AREA_WATER : OWE_AREA_LAND;

    if ((species == 0 || level == 0) && GetWildMonForOWE(area, &wildSpecies, &wildLevel))
    {
        if (species == 0)
            species = wildSpecies;
        if (level == 0)
            level = wildLevel;
    }

    if (!CheckValidOWESpecies(species))
    {
        owe->trainerType = 0;
        return;
    }
    if (level == 0)
        level = 5;

    owe->trainerType = TRAINER_TYPE_OW_WILD_ENCOUNTER | (species >> 8);
    owe->directionSequenceIndex = species & 0xFF;
    owe->trainerRange_berryTreeId = level;
    owe->playerCopyableMovement = 0;
    owe->warpArrowSpriteId = OWE_FLAG_INIT;
    SetOWECategory(owe, OWE_CATEGORY_WILD);

    EventObjectSetGraphicsId(owe, gFollowerMonSpriteIdTable[species] + 256);

    if (shiny && !IsEventObjectPaletteShared(owe))
    {
        OWESetFlag(owe, OWE_FLAG_SHINY);
        ApplyShinyPaletteToEventObject(owe, species);
        if (WE_OWE_PREVENT_SHINY_DESPAWN)
            owe->trainerRange_berryTreeId |= OWE_NO_DESPAWN_FLAG;
    }
}

static void SortOWEAges(void)
{
    struct AgeSort { u8 slot; u8 age; };
    struct AgeSort array[OWE_SPAWNS_MAX];
    struct AgeSort current;
    s32 numActive = GetNumberOfActiveOWEs(OWE_GENERATED);
    s32 count = 0;
    s32 i, j;

    if (OWE_SPAWNS_MAX <= 1)
        return;

    for (i = 0; i < OWE_SPAWNS_MAX; i++)
    {
        struct EventObject* slotMon = GetOWEBySlot(i);

        if (slotMon != NULL)
        {
            array[count].slot = i;
            array[count].age = slotMon->playerCopyableMovement;
            count++;
        }
        if (count == numActive)
            break;
    }

    for (i = 1; i < numActive; i++)
    {
        current = array[i];
        j = i - 1;

        while (j >= 0 && array[j].age < current.age)
        {
            array[j + 1] = array[j];
            j--;
        }

        array[j + 1] = current;
    }

    for (i = 0; i < numActive; i++)
    {
        struct EventObject* slotMon = GetOWEBySlot(array[i].slot);
        slotMon->playerCopyableMovement = numActive - i;
    }
}

static void OnOverworldWildEncounterSpawn(struct EventObject* owe)
{
    if (GetOverworldWildEncounterType(owe) == OWE_NONE)
        return;

    if (GetOverworldWildEncounterType(owe) == OWE_GENERATED)
        SortOWEAges();

    DoOWESpawnAnim(owe);
}

static void DoOWESpawnAnim(struct EventObject* owe)
{
    enum SpawnDespawnTypeOWE spawnAnimType;

    if (WE_OWE_SHINY_SPARKLE && IsOWEShiny(owe))
    {
        PlaySE(SE_SHINY);
        spawnAnimType = OWE_SPAWN_ANIM_SHINY;
    }
    else
    {
        PlayOWECry(owe);
        spawnAnimType = GetOWESpawnDespawnAnimType(owe->currentCoords.x, owe->currentCoords.y);
    }

    StartOWEFieldEffect(spawnAnimType, owe->currentCoords.x, owe->currentCoords.y, owe->currentElevation);
}

static void DoOWEDespawnAnim(struct EventObject* owe)
{
    enum SpawnDespawnTypeOWE spawnAnimType = GetOWESpawnDespawnAnimType(owe->currentCoords.x, owe->currentCoords.y);

    StartOWEFieldEffect(spawnAnimType, owe->currentCoords.x, owe->currentCoords.y, owe->currentElevation);
    if (OWE_ShouldPlayOWEFleeSound(owe))
        PlaySE(SE_FLEE);
}

static enum SpawnDespawnTypeOWE GetOWESpawnDespawnAnimType(s16 x, s16 y)
{
    u32 raw = MapGridGetMetatileField(x, y, 0xFF);
    u8 behavior = GetMetatileAttributeFromRawMetatileBehavior(raw, METATILE_ATTRIBUTE_BEHAVIOR);

    if (behavior == MB_TALL_GRASS)
        return OWE_SPAWN_ANIM_GRASS;
    else if (IsWaterEncounterTile(x, y))
        return OWE_SPAWN_ANIM_WATER;
    else
        return OWE_SPAWN_ANIM_CAVE;
}

static void StartOWEFieldEffect(enum SpawnDespawnTypeOWE type, s16 x, s16 y, u8 elevation)
{
    u8 effect;

    if (type == OWE_SPAWN_ANIM_SHINY)
        type = GetOWESpawnDespawnAnimType(x, y);

    switch (type)
    {
        case OWE_SPAWN_ANIM_GRASS:
            effect = FLDEFF_JUMP_TALL_GRASS;
            break;
        case OWE_SPAWN_ANIM_LONG_GRASS:
            effect = FLDEFF_JUMP_LONG_GRASS;
            break;
        case OWE_SPAWN_ANIM_WATER:
            effect = FLDEFF_JUMP_BIG_SPLASH;
            break;
        case OWE_SPAWN_ANIM_CAVE:
        default:
            effect = FLDEFF_DUST;
            break;
    }

    gFieldEffectArguments[0] = x;
    gFieldEffectArguments[1] = y;
    gFieldEffectArguments[2] = elevation;
    gFieldEffectArguments[3] = 2;
    FieldEffectStart(effect);
}

static void PlayOWECry(struct EventObject* owe)
{
    struct EventObject* player = GetPlayerObject();
    u16 speciesId = GetOWESpecies(owe);
    s16 distanceX = owe->currentCoords.x - player->currentCoords.x;
    s16 pan;

    if (speciesId == SPECIES_NONE)
        return;

    if (distanceX > OWE_SPAWN_WIDTH_RADIUS)
        distanceX = OWE_SPAWN_WIDTH_RADIUS;
    else if (distanceX < -OWE_SPAWN_WIDTH_RADIUS)
        distanceX = -OWE_SPAWN_WIDTH_RADIUS;

    pan = -44 + ((distanceX + OWE_SPAWN_WIDTH_RADIUS) * 88) / (2 * OWE_SPAWN_WIDTH_RADIUS);
    PlayCry3(speciesId, pan, 0);
}

static bool8 OWE_ShouldPlayOWEFleeSound(struct EventObject* owe)
{
    if (!IsOverworldWildEncounter(owe) || GetOWESpecies(owe) == SPECIES_NONE)
        return FALSE;

    if (!AreCoordsInsidePlayerMap(owe->currentCoords.x, owe->currentCoords.y))
        return FALSE;

    if (ShouldDespawnGeneratedForNewOWE(owe))
        return FALSE;

    if (owe->offScreen)
        return FALSE;

    return WE_OWE_DESPAWN_SOUND;
}

static void ClearOWEObject(struct EventObject* owe)
{
    owe->warpArrowSpriteId = 0;
    owe->trainerType = 0;
    owe->trainerRange_berryTreeId = 0;
    owe->playerCopyableMovement = 0;
    RemoveEventObject(owe);
}

void RemoveOWE(struct EventObject* owe)
{
    if (IsOverworldWildEncounter(owe))
        DoOWEDespawnAnim(owe);

    ClearOWEObject(owe);
}

void DespawnAllOverworldWildEncounters(enum TypeOWE oweType, bool8 repelOnly)
{
    u32 i;

    for (i = 0; i < MAP_OBJECTS_COUNT; ++i)
    {
        struct EventObject* owe = &gEventObjects[i];

        if (!owe->active)
            continue;

        if (!IsOverworldWildEncounterOfType(owe, oweType))
            continue;

        if (repelOnly)
        {
            if (HasOWENoDespawnFlag(owe))
                continue;

            if (IsWildLevelAllowedByRepel(GetOWELevel(owe)))
                continue;
        }

        RemoveOWE(owe);
    }
}

void TryDespawnOWEsCrossingMapConnection(void)
{
    if (!WE_OWE_DESPAWN_ON_ENTER_TOWN)
        return;

    if (gMapHeader.mapType != MAP_TYPE_CITY && gMapHeader.mapType != MAP_TYPE_TOWN)
        return;

    DespawnAllOverworldWildEncounters(OWE_GENERATED, FALSE);
}

static bool8 IsNPCWalkingIntoOWE(struct EventObject* owe)
{
    u8 i;
    struct EventObject* follower = GetFollowerMonObject();

    for (i = 0; i < MAP_OBJECTS_COUNT; ++i)
    {
        struct EventObject* npc = &gEventObjects[i];
        u8 type = npc->movementType;

        if (!npc->active || npc == owe || npc->isPlayer || npc == follower || npc->localId == 0xFE || IsOverworldWildEncounter(npc))
            continue;
        if (!((type >= MOVEMENT_TYPE_WANDER_AROUND && type <= MOVEMENT_TYPE_WANDER_RIGHT_AND_LEFT)
           || (type >= MOVEMENT_TYPE_WALK_UP_AND_DOWN && type <= MOVEMENT_TYPE_WALK_SEQUENCE_DOWN_LEFT_RIGHT_UP)))
            continue;
        if (npc->currentCoords.x != npc->previousCoords.x || npc->currentCoords.y != npc->previousCoords.y)
            continue;
        if (npc->movementDirection < DIR_SOUTH || npc->movementDirection > DIR_EAST)
            continue;

        if (npc->currentCoords.x + gDirectionToVectors[npc->movementDirection].x == owe->currentCoords.x
        && npc->currentCoords.y + gDirectionToVectors[npc->movementDirection].y == owe->currentCoords.y)
            return TRUE;
    }
    return FALSE;
}

static void ProcessOWEs(s16* data)
{
    u8 i;

    for (i = 0; i < MAP_OBJECTS_COUNT; ++i)
    {
        struct EventObject* owe = &gEventObjects[i];

        if (!IsOverworldWildEncounter(owe))
            continue;

        if (OWEHasFlag(owe, OWE_FLAG_DESPAWN))
            RemoveOWE(owe);
        else if (IS_LOCALID_GENERATED_OWE(owe->localId) && IsNPCWalkingIntoOWE(owe))
            RemoveOWE(owe);
        else if (IsOWEShiny(owe) && (data[TD_FRAME_COUNTER] & 0x3F) == 0)
            ApplyShinyPaletteToEventObject(owe, GetOWESpecies(owe));
    }
}

static void UpdateOverworldWildEncounterWithData(s16* data)
{
    struct EventObject* player = GetPlayerObject();
    bool8 shouldSpawnWaterMons;

    ++data[TD_FRAME_COUNTER];

    if (!data[TD_INITIALISED]
    || data[TD_MAP_GROUP] != gSaveBlock1->location.mapGroup
    || data[TD_MAP_NUM] != gSaveBlock1->location.mapNum)
    {
        data[TD_INITIALISED] = TRUE;
        data[TD_MAP_GROUP] = gSaveBlock1->location.mapGroup;
        data[TD_MAP_NUM] = gSaveBlock1->location.mapNum;
        data[TD_PLAYER_X] = player->currentCoords.x;
        data[TD_PLAYER_Y] = player->currentCoords.y;
        data[TD_SEQ_STATE] = SEQ_NONE;
        data[TD_PENDING_BATTLE] = 0;
        data[TD_COUNTDOWN] = OWE_SPAWN_TIME_MINIMUM;
        TryDespawnOWEsCrossingMapConnection();
        return;
    }

    if (data[TD_SEQ_STATE] != SEQ_NONE)
    {
        RunOWEBattleSequence(data);
        return;
    }

    if (data[TD_PENDING_BATTLE] != 0)
    {
        u8 objId = GetEventObjectIdByLocalId(data[TD_PENDING_BATTLE]);

        if (objId >= MAP_OBJECTS_COUNT || !IsOverworldWildEncounter(&gEventObjects[objId]))
        {
            data[TD_PENDING_BATTLE] = 0;
        }
        else if (!ScriptContext2_IsEnabled())
        {
            data[TD_SEQ_LOCALID] = data[TD_PENDING_BATTLE];
            data[TD_PENDING_BATTLE] = 0;
            ScriptContext2_Enable();
            SetSeqState(data, WE_OWE_APPROACH_FOR_BATTLE ? SEQ_APPROACH : SEQ_EXCLAMATION);
            if (!WE_OWE_APPROACH_FOR_BATTLE)
                FreezeEventObject(&gEventObjects[objId]);
        }
        return;
    }

    shouldSpawnWaterMons = ShouldSpawnWaterOWE();

    if (IsDexNavHudActive())
    {
        if (!data[TD_DEXNAV_SEARCHING])
        {
            data[TD_DEXNAV_SEARCHING] = TRUE;
            DespawnAllOverworldWildEncounters(OWE_GENERATED, FALSE);
        }
        return;
    }
    data[TD_DEXNAV_SEARCHING] = FALSE;

    if (ScriptContext2_IsEnabled() || !CheckCurrentWildMonHeaderForOWE(shouldSpawnWaterMons))
        return;

    ProcessOWEs(data);
    CheckPlayerBumpIntoOWE();

    if (player->currentCoords.x != data[TD_PLAYER_X] || player->currentCoords.y != data[TD_PLAYER_Y])
    {
        data[TD_PLAYER_X] = player->currentCoords.x;
        data[TD_PLAYER_Y] = player->currentCoords.y;
        DespawnAllOverworldWildEncounters(OWE_GENERATED, TRUE);
    }

    if (0
    #if WE_OWE_FLAG_DISABLED != 0
     || FlagGet(WE_OWE_FLAG_DISABLED)
    #endif
    #if WE_FLAG_NO_ENCOUNTER != 0
     || FlagGet(WE_FLAG_NO_ENCOUNTER)
    #endif
    #ifdef FLAG_NO_RANDOM_WILD_ENCOUNTERS
     || FlagGet(FLAG_NO_RANDOM_WILD_ENCOUNTERS)
    #endif
     )
    {
        if (data[TD_COUNTDOWN] != OWE_NO_ENCOUNTER_SET)
        {
            DespawnAllOverworldWildEncounters(OWE_GENERATED, FALSE);
            data[TD_COUNTDOWN] = OWE_NO_ENCOUNTER_SET;
        }
        return;
    }
    else if (data[TD_COUNTDOWN] == OWE_NO_ENCOUNTER_SET)
    {
        data[TD_COUNTDOWN] = OWE_SPAWN_TIME_MINIMUM;
    }

    if (data[TD_COUNTDOWN] > 0)
    {
        --data[TD_COUNTDOWN];
        return;
    }

    if (player->currentCoords.x != player->previousCoords.x || player->currentCoords.y != player->previousCoords.y)
        return;

    if (TrySpawnOverworldWildEncounter(data))
        SetNewOWESpawnCountdown(data);
    else
        data[TD_COUNTDOWN] = OWE_SPAWN_TIME_MINIMUM;
}

void UpdateOverworldWildEncounter(void)
{
    s16* data = GetUpdateTaskData();

    if (data != NULL)
        UpdateOverworldWildEncounterWithData(data);
}

static void Task_OWEUpdate(u8 taskId)
{
    if (gMain.callback2 != CB2_Overworld)
        return;
    UpdateOverworldWildEncounterWithData(gTasks[taskId].data);
}

void EnsureOWEUpdateTask(void)
{
    if (FindTaskIdByFunc(Task_OWEUpdate) == 0xFF)
        CreateTask(Task_OWEUpdate, 80);
}

void RequestOWEBattleFromTalk(void)
{
    s16* data = GetUpdateTaskData();

    if (data != NULL && data[TD_SEQ_STATE] == SEQ_NONE)
        data[TD_PENDING_BATTLE] = gSpecialVar_LastTalked;
}

static void RunOWEApproach(s16* data, struct EventObject* owe)
{
    struct EventObject* player = GetPlayerObject();
    struct EventObject* followerMon = GetFollowerMonObject();
    bool8 oweNextToPlayer, oweNextToFollowerMon;
    const struct BehaviorOWE* behavior;
    u8 direction;
    u8 movementActionId;

    if (!EventObjectClearHeldMovementIfFinished(owe))
        return;

    oweNextToPlayer = IsOWENextToPlayer(owe);
    oweNextToFollowerMon = IsOWENextToObject(owe, followerMon);

    if (oweNextToPlayer || oweNextToFollowerMon)
    {
        if (oweNextToPlayer)
        {
            EventObjectsTurnToEachOther(player, owe);
        }
        else
        {
            EventObjectTurn(player, DirectionFromObjectToObject(player, followerMon));
            EventObjectsTurnToEachOther(followerMon, owe);
        }
        SetSeqState(data, SEQ_EXCLAMATION);
        return;
    }

    behavior = GetOWEBehavior(owe);
    direction = DirectionFromObjectToObject(owe, player);

    SetObjectEventDirection(owe, direction);
    movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(owe->movementDirection, behavior->activeSpeed);

    if (CheckRestrictedOWEMovement(owe, owe->movementDirection))
    {
        s16 x = owe->currentCoords.x;
        s16 y = owe->currentCoords.y;
        struct EventObject* colliding;

        MoveCoords(owe->movementDirection, &x, &y);
        colliding = GetObjectOccupyingTile(x, y, owe);

        if (colliding == player || (followerMon != NULL && colliding == followerMon))
        {
            movementActionId = GetFaceDirectionMovementAction(owe->facingDirection);
        }
        else
        {
            direction = DirectionOfOWEToPlayerFromCollision(owe);
            SetObjectEventDirection(owe, direction);
            movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(owe->movementDirection, behavior->activeSpeed);
        }
    }

    EventObjectSetHeldMovement(owe, movementActionId);
}

static void SetSeqState(s16* data, u8 state)
{
    data[TD_SEQ_STATE] = state;
    data[TD_SEQ_TIMER] = 0;
}

static void ReleaseOWEForHeldMovement(struct EventObject* owe)
{
    if (owe->spriteId < MAX_SPRITES)
        ClearEventObjectMovement(owe, &gSprites[owe->spriteId]);
    owe->singleMovementActive = FALSE;
    owe->heldMovementActive = FALSE;
    owe->heldMovementFinished = FALSE;
    owe->frozen = FALSE;
}

static void FreeIdleOWE(struct EventObject* owe)
{
    if (owe->singleMovementActive && owe->movementActionId == 0xFF && owe->spriteId < MAX_SPRITES)
        ClearEventObjectMovement(owe, &gSprites[owe->spriteId]);
}

static void RunOWEBattleSequence(s16* data)
{
    struct EventObject* player = GetPlayerObject();
    u8 objId = GetEventObjectIdByLocalId(data[TD_SEQ_LOCALID]);
    struct EventObject* owe;

    if (objId >= MAP_OBJECTS_COUNT || !IsOverworldWildEncounter(&gEventObjects[objId]))
    {
        SetSeqState(data, SEQ_NONE);
        ScriptContext2_Disable();
        UnfreezeEventObjects();
        return;
    }
    owe = &gEventObjects[objId];
    ++data[TD_SEQ_TIMER];

    if (data[TD_SEQ_STATE] == SEQ_APPROACH || data[TD_SEQ_STATE] == SEQ_EXCLAMATION)
        FreeIdleOWE(owe);

    switch (data[TD_SEQ_STATE])
    {
        case SEQ_APPROACH:
            if (data[TD_SEQ_TIMER] > OWE_SEQ_TIMEOUT_APPROACH)
            {
                ReleaseOWEForHeldMovement(owe);
                EventObjectsTurnToEachOther(player, owe);
                SetSeqState(data, SEQ_EXCLAMATION);
                break;
            }
            RunOWEApproach(data, owe);
            if (data[TD_SEQ_STATE] != SEQ_APPROACH)
                data[TD_SEQ_TIMER] = 0;
            break;

        case SEQ_EXCLAMATION:
            if (data[TD_SEQ_TIMER] == 30)
                ReleaseOWEForHeldMovement(owe);
            if (data[TD_SEQ_TIMER] > 60)
                SetSeqState(data, SEQ_FACE_AND_CRY);
            else if (!EventObjectSetHeldMovement(owe, MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK))
                SetSeqState(data, SEQ_WAIT_EXCLAMATION);
            break;

        case SEQ_WAIT_EXCLAMATION:
            if (EventObjectClearHeldMovementIfFinished(owe) || data[TD_SEQ_TIMER] > OWE_SEQ_TIMEOUT_EMOTE)
            {
                if (data[TD_SEQ_TIMER] > OWE_SEQ_TIMEOUT_EMOTE)
                    ReleaseOWEForHeldMovement(owe);
                SetSeqState(data, SEQ_FACE_AND_CRY);
            }
            break;

        case SEQ_FACE_AND_CRY:
            EventObjectsTurnToEachOther(player, owe);
            PlayCry3(GetOWESpecies(owe), 0, 1);
            SetSeqState(data, SEQ_WAIT_CRY);
            break;

        case SEQ_WAIT_CRY:
            if (IsCryFinished() || data[TD_SEQ_TIMER] > OWE_SEQ_TIMEOUT_CRY)
                SetSeqState(data, SEQ_BATTLE);
            break;

        case SEQ_BATTLE:
        {
            bool8 isRoamer;

            SetSeqState(data, SEQ_NONE);
            if (PrepareWildMonFromOWE(owe, &isRoamer))
            {
                if (isRoamer)
                    BattleSetup_StartRoamerBattle();
                else
                    BattleSetup_StartWildBattle();
            }
            else
            {
                ScriptContext2_Disable();
                UnfreezeEventObjects();
            }
            break;
        }
    }
}

static bool8 PrepareWildMonFromOWE(struct EventObject* owe, bool8* isRoamer)
{
    u16 species;
    u8 level, category;
    bool8 shiny;
    s16 x = owe->currentCoords.x;
    s16 y = owe->currentCoords.y;

    *isRoamer = FALSE;
    if (!IsOverworldWildEncounter(owe))
        return FALSE;

    category = GetOWECategory(owe);
    if (category < MAX_NUM_ROAMERS)
    {
        if (!IsRoamerAt(gSaveBlock1->location.mapGroup, gSaveBlock1->location.mapNum, category))
        {
            RemoveOWE(owe);
            return FALSE;
        }

        CreateRoamerMonInstance(category);
        gLastSelectedRoamer = category;
        *isRoamer = TRUE;
    }
    else
    {
        species = GetOWESpecies(owe);
        level = GetOWELevel(owe);
        shiny = IsOWEShiny(owe);
        if (species == SPECIES_PYROAR_FEMALE)
            species = SPECIES_PYROAR;

        #ifdef FLAG_SHINY_CREATION
        if (shiny)
            FlagSet(FLAG_SHINY_CREATION);
        #endif
        CreateWildMon(species, level, 0, TRUE);
        #ifdef FLAG_SHINY_CREATION
        FlagClear(FLAG_SHINY_CREATION);
        #endif
        (void) shiny;

        TrySetOWEDoubleBattle(x, y);
    }

    if (!IS_LOCALID_GENERATED_OWE(owe->localId))
    {
        struct EventObjectTemplate* template = GetEventObjectTemplateByLocalIdAndMap(owe->localId, owe->mapNum, owe->mapGroup);
        if (template != NULL && template->flagId != 0)
            FlagSet(template->flagId);
    }

    ClearOWEObject(owe);
    {
        s16* data = GetUpdateTaskData();
        if (data != NULL)
            SetNewOWESpawnCountdown(data);
    }
    return TRUE;
}

#endif

#ifndef OW_WILD_ENCOUNTERS
void RequestOWEBattleFromTalk(void) {} // stub for wild_encounter_ow.s
#endif
