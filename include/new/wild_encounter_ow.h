#pragma once

#include "../global.h"

#define OWE_SPAWNS_MAX                  4
#define OWE_APPROACH_DISTANCE           2
#define OWE_APPROACH_JUMP_TIMER_MIN     16
#define OWE_APPROACH_JUMP_TIMER_MAX     64
#define OWE_FLEE_COLLISION_TIME         6   //If a fleeing mon is unable to take a step for this many tries it will despawn. (Multiply this value by 16 to get number of frames.)
#define OWE_DESPAWN_FRAMES              30  //Number of frames before a mon despawns after noticing the player (OWE_DESPAWN_ON_NOTICE)

#define TRAINER_TYPE_OW_WILD_ENCOUNTER  0xE0
#define IS_OWE_TRAINER_TYPE(t)          (((t) & 0xF8) == TRAINER_TYPE_OW_WILD_ENCOUNTER)

#define OWE_LOCALID_END                 0xFD
#define IS_LOCALID_GENERATED_OWE(id)    ((id) <= OWE_LOCALID_END && (id) > OWE_LOCALID_END - OWE_SPAWNS_MAX)

enum SpawnDespawnTypeOWE
{
    OWE_SPAWN_ANIM_GRASS,
    OWE_SPAWN_ANIM_LONG_GRASS,
    OWE_SPAWN_ANIM_WATER,
    OWE_SPAWN_ANIM_CAVE,
    OWE_SPAWN_ANIM_SHINY,
};

enum TypeOWE
{
    OWE_ANY,
    OWE_GENERATED,
    OWE_MANUAL,
    OWE_NONE,
};

enum SpeedOWE
{
    OWE_SPEED_NORMAL,
    OWE_SPEED_SLOW,
    OWE_SPEED_FAST,
    OWE_SPEED_FASTER,
};

enum ReturnToIdleOWE
{
    NEVER_RETURN,
    PLAYER_OUTSIDE_ACTIVE_RANGE,
    PLAYER_CANT_BE_SEEN,
};

struct BehaviorOWE
{
    u8 movementType;
    u8 viewDistance;
    u8 viewWidth;
    u8 activeDistance;
    u8 idleSpeed;
    u8 activeSpeed;
    u8 returnToIdle;
};

enum OverworldWildEncounterBehaviors
{
    OWE_IGNORE_PLAYER,
    OWE_CHASE_PLAYER_SLOW,
    OWE_FLEE_PLAYER_NORMAL,
    OWE_WATCH_PLAYER_NORMAL,
    OWE_APPROACH_PLAYER_SLOW,
    OWE_DESPAWN_ON_NOTICE,
    OWE_SPECIES_BEHAVIOR_COUNT,
};

extern const struct BehaviorOWE gOWESpeciesBehavior[OWE_SPECIES_BEHAVIOR_COUNT];
extern const u8 gOWESpeciesBehaviorId[];
extern const u8 gOWEInteractionScript[];

void UpdateOverworldWildEncounter(void);
void EnsureOWEUpdateTask(void);
void SetMinimumOWESpawnTimer(void);
bool8 IsOverworldWildEncounter(struct EventObject* owe);
bool8 IsOverworldWildEncounterOfType(struct EventObject* owe, enum TypeOWE oweType);
bool8 IsOWEDespawnExempt(struct EventObject* owe);
const u8* GetOWEInteractionScript(struct EventObject* owe);
void RemoveOWE(struct EventObject* owe);
void DespawnAllOverworldWildEncounters(enum TypeOWE oweType, bool8 repelOnly);
void TryDespawnOWEsCrossingMapConnection(void);
u32 GetNumberOfActiveOWEs(enum TypeOWE oweType);

void InitMapPlacedOWE(struct EventObject* owe);
void RequestOWEBattleFromTalk(void);

bool8 CheckRestrictedOWEMovement(struct EventObject* owe, u8 direction);
bool8 CanAwareOWESeePlayer(struct EventObject* owe);
bool8 IsPlayerInsideOWEActiveDistance(struct EventObject* owe);
bool8 IsOWENextToPlayer(struct EventObject* owe);
u8 DirectionOfOWEToPlayerFromCollision(struct EventObject* owe);
u8 GetOWEDirectionToPlayer(struct EventObject* owe);
u32 GetApproachingOWEDistanceToPlayer(struct EventObject* owe, bool8* equalDistances);
u8 GetOWEWalkMovementActionInDirectionWithSpeed(u8 direction, u8 speed);
u16 GetOWESpecies(struct EventObject* owe);
const struct BehaviorOWE* GetOWEBehaviorForSpecies(u16 species);
const struct BehaviorOWE* GetOWEBehavior(struct EventObject* owe);
u8 GetOWEBehaviorIdFor(u16 species, u32 localId);
bool8 CanRemoveObjectForOWEMovement(struct EventObject* owe);
void RequestOWEDespawn(struct EventObject* owe);
u8 GetNinetyDegreeDirection(u8 direction, bool8 clockwise);

bool8 IsEventObjectPaletteShared(struct EventObject* eventObject);
void ApplyShinyPaletteToEventObject(struct EventObject* eventObject, u16 species);
bool8 GetWildMonForOWE(u8 area, u16* speciesOut, u8* levelOut);
bool8 TrySetOWEDoubleBattle(s16 x, s16 y);
