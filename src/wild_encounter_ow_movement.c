#include "defines.h"
#include "../include/event_object_movement.h"
#include "../include/overworld.h"
#include "../include/random.h"
#include "../include/sound.h"
#include "../include/sprite.h"
#include "../include/constants/event_object_movement_constants.h"
#include "../include/constants/songs.h"
#include "../include/new/wild_encounter_ow.h"

#ifdef OW_WILD_ENCOUNTERS

#define owe_movement_type_def(setup, table) \
static u8 setup##_callback(struct EventObject *, struct Sprite *);\
void setup(struct Sprite *sprite)\
{\
    UpdateObjectEventCurrentMovement(&gEventObjects[sprite->data[0]], sprite, setup##_callback);\
}\
static u8 setup##_callback(struct EventObject *objectEvent, struct Sprite *sprite)\
{\
    return table[sprite->data[1]](objectEvent, sprite);\
}

#define sTypeFuncId     data[1]
#define sCollisionTimer data[6]
#define sDespawnTimer   data[6]
#define sJumpTimer      data[7]

static const s16 sMovementDelaysOWE[] = {64, 80, 96, 128};

static bool8 WaitForMovementDelay(struct Sprite* sprite)
{
    return --sprite->data[3] == 0;
}

static u16 RandomInRange(u16 min, u16 max)
{
    return min + (Random() % (max - min + 1));
}

static const struct BehaviorOWE* GetBehavior(struct EventObject* owe)
{
    return GetOWEBehavior(owe);
}

static u8 OppositeDirectionToPlayer(struct EventObject* owe)
{
    return GetOppositeDirection(GetOWEDirectionToPlayer(owe));
}

static bool8 MovementType_WanderAround_Step0(struct EventObject* objectEvent, struct Sprite* sprite)
{
    InitMapPlacedOWE(objectEvent);
    ClearEventObjectMovement(objectEvent, sprite);
    sprite->sTypeFuncId = 1;
    return TRUE;
}

static bool8 MovementType_WanderAround_Step1(struct EventObject* objectEvent, struct Sprite* sprite)
{
    EventObjectSetSingleMovement(objectEvent, sprite, GetFaceDirectionMovementAction(objectEvent->facingDirection));
    objectEvent->singleMovementActive = TRUE;
    sprite->sTypeFuncId = 2;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_WanderAround_Step2(struct EventObject* objectEvent, struct Sprite* sprite)
{
    if (!EventObjectExecSingleMovementAction(objectEvent, sprite))
        return FALSE;

    SetMovementDelay(sprite, sMovementDelaysOWE[Random() % NELEMS(sMovementDelaysOWE)]);
    sprite->sTypeFuncId = 3;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_WanderAround_Step3(struct EventObject* objectEvent, struct Sprite* sprite)
{
    if (WaitForMovementDelay(sprite))
    {
        ClearEventObjectMovement(objectEvent, sprite);
        sprite->sTypeFuncId = 4;
        return TRUE;
    }

    if (CanAwareOWESeePlayer(objectEvent))
        sprite->sTypeFuncId = 7;

    return FALSE;
}

static bool8 MovementType_OverworldWildEncounter_WanderAround_Step4(struct EventObject* objectEvent, struct Sprite* sprite)
{
    u8 chosenDirection = objectEvent->movementDirection;

    if ((Random() & 3) != 0)
        chosenDirection = GetNinetyDegreeDirection(chosenDirection, Random() % 2);

    SetObjectEventDirection(objectEvent, chosenDirection);
    sprite->sTypeFuncId = 5;
    if (CheckRestrictedOWEMovement(objectEvent, chosenDirection))
        sprite->sTypeFuncId = 1;

    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_WanderAround_Step5(struct EventObject* objectEvent, struct Sprite* sprite)
{
    EventObjectSetSingleMovement(objectEvent, sprite, GetOWEWalkMovementActionInDirectionWithSpeed(objectEvent->movementDirection, GetBehavior(objectEvent)->idleSpeed));
    objectEvent->singleMovementActive = TRUE;
    sprite->sTypeFuncId = 6;
    return TRUE;
}

static bool8 MovementType_WanderAround_Step6(struct EventObject* objectEvent, struct Sprite* sprite)
{
    if (EventObjectExecSingleMovementAction(objectEvent, sprite))
    {
        objectEvent->singleMovementActive = FALSE;
        sprite->sTypeFuncId = 1;
    }
    return FALSE;
}

static bool8 MovementType_OverworldWildEncounter_Common_Step7(struct EventObject* objectEvent, struct Sprite* sprite)
{
    ClearEventObjectMovement(objectEvent, sprite);
    sprite->sTypeFuncId = 8;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_Common_Step9(struct EventObject* objectEvent, struct Sprite* sprite)
{
    if (EventObjectExecSingleMovementAction(objectEvent, sprite))
        sprite->sTypeFuncId = 10;

    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_Common_Step12(struct EventObject* objectEvent, struct Sprite* sprite)
{
    if (EventObjectExecSingleMovementAction(objectEvent, sprite))
    {
        bool8 returnToIdle;

        objectEvent->singleMovementActive = FALSE;
        sprite->sTypeFuncId = 10;

        switch (GetBehavior(objectEvent)->returnToIdle)
        {
            case NEVER_RETURN:
                returnToIdle = FALSE;
                break;
            case PLAYER_CANT_BE_SEEN:
                returnToIdle = !CanAwareOWESeePlayer(objectEvent);
                break;
            case PLAYER_OUTSIDE_ACTIVE_RANGE:
            default:
                returnToIdle = !IsPlayerInsideOWEActiveDistance(objectEvent);
                break;
        }

        if (returnToIdle)
            sprite->sTypeFuncId = 0;
    }
    return FALSE;
}

static bool8 IsPlayerInFrontOfOWE(struct EventObject* objectEvent)
{
    s16 x = objectEvent->currentCoords.x;
    s16 y = objectEvent->currentCoords.y;
    struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];

    MoveCoords(objectEvent->movementDirection, &x, &y);
    return (player->currentCoords.x == x && player->currentCoords.y == y)
        || (player->previousCoords.x == x && player->previousCoords.y == y);
}

static bool8 MovementType_OverworldWildEncounter_ChasePlayer_Step8(struct EventObject* objectEvent, struct Sprite* sprite)
{
    SetObjectEventDirection(objectEvent, GetOWEDirectionToPlayer(objectEvent));
    if (IsOWENextToPlayer(objectEvent))
    {
        sprite->sTypeFuncId = 10;
        return TRUE;
    }

    EventObjectSetSingleMovement(objectEvent, sprite, MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK);
    PlaySE(SE_EXCLAIM);
    sprite->sTypeFuncId = 9;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_ChasePlayer_Step10(struct EventObject* objectEvent, struct Sprite* sprite)
{
    SetObjectEventDirection(objectEvent, GetOWEDirectionToPlayer(objectEvent));
    sprite->sTypeFuncId = 11;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_ChasePlayer_Step11(struct EventObject* objectEvent, struct Sprite* sprite)
{
    u8 activeSpeed = GetBehavior(objectEvent)->activeSpeed;
    u8 movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(objectEvent->movementDirection, activeSpeed);

    sprite->sTypeFuncId = 12;

    if (CheckRestrictedOWEMovement(objectEvent, objectEvent->movementDirection))
    {
        u8 newDirection;

        if (IsPlayerInFrontOfOWE(objectEvent))
        {
            EventObjectSetSingleMovement(objectEvent, sprite, GetFaceDirectionMovementAction(objectEvent->facingDirection));
            objectEvent->singleMovementActive = TRUE;
            return FALSE;
        }

        newDirection = DirectionOfOWEToPlayerFromCollision(objectEvent);
        movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(newDirection, activeSpeed);
        if (CheckRestrictedOWEMovement(objectEvent, newDirection))
            movementActionId = GetWalkInPlaceNormalMovementAction(objectEvent->facingDirection);
    }

    EventObjectSetSingleMovement(objectEvent, sprite, movementActionId);
    objectEvent->singleMovementActive = TRUE;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_FleePlayer_Step8(struct EventObject* objectEvent, struct Sprite* sprite)
{
    SetObjectEventDirection(objectEvent, OppositeDirectionToPlayer(objectEvent));
    EventObjectSetSingleMovement(objectEvent, sprite, MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK);
    PlaySE(SE_EXCLAIM);
    sprite->sTypeFuncId = 9;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_FleePlayer_Step10(struct EventObject* objectEvent, struct Sprite* sprite)
{
    if (WE_OWE_FLEE_DESPAWN && sprite->sCollisionTimer >= OWE_FLEE_COLLISION_TIME && CanRemoveObjectForOWEMovement(objectEvent))
    {
        RequestOWEDespawn(objectEvent);
        return FALSE;
    }

    SetObjectEventDirection(objectEvent, OppositeDirectionToPlayer(objectEvent));
    sprite->sTypeFuncId = 11;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_FleePlayer_Step11(struct EventObject* objectEvent, struct Sprite* sprite)
{
    u8 activeSpeed = GetBehavior(objectEvent)->activeSpeed;
    u8 movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(objectEvent->movementDirection, activeSpeed);

    if (CheckRestrictedOWEMovement(objectEvent, objectEvent->movementDirection))
    {
        u8 newDirection = DirectionOfOWEToPlayerFromCollision(objectEvent);

        if (newDirection != objectEvent->movementDirection)
            newDirection = GetOppositeDirection(newDirection);

        movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(newDirection, activeSpeed);
        if (CheckRestrictedOWEMovement(objectEvent, newDirection))
        {
            sprite->sCollisionTimer++;
            movementActionId = GetWalkInPlaceNormalMovementAction(objectEvent->facingDirection);
        }
        else
        {
            sprite->sCollisionTimer = 0;
        }
    }
    else
    {
        sprite->sCollisionTimer = 0;
    }

    EventObjectSetSingleMovement(objectEvent, sprite, movementActionId);
    objectEvent->singleMovementActive = TRUE;
    sprite->sTypeFuncId = 12;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_WatchPlayer_Step8(struct EventObject* objectEvent, struct Sprite* sprite)
{
    SetObjectEventDirection(objectEvent, GetOWEDirectionToPlayer(objectEvent));
    sprite->sTypeFuncId = 10;
    if (!IsOWENextToPlayer(objectEvent))
    {
        EventObjectSetSingleMovement(objectEvent, sprite, MOVEMENT_ACTION_EMOTE_QUESTION_MARK);
        sprite->sTypeFuncId = 9;
    }
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_WatchPlayer_Step10(struct EventObject* objectEvent, struct Sprite* sprite)
{
    SetObjectEventDirection(objectEvent, GetOWEDirectionToPlayer(objectEvent));
    sprite->sTypeFuncId = 11;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_WatchPlayer_Step11(struct EventObject* objectEvent, struct Sprite* sprite)
{
    EventObjectSetSingleMovement(objectEvent, sprite, GetWalkInPlaceNormalMovementAction(objectEvent->facingDirection));
    objectEvent->singleMovementActive = TRUE;
    sprite->sTypeFuncId = 12;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_ApproachPlayer_Step8(struct EventObject* objectEvent, struct Sprite* sprite)
{
    SetObjectEventDirection(objectEvent, GetOWEDirectionToPlayer(objectEvent));
    sprite->sJumpTimer = RandomInRange(OWE_APPROACH_JUMP_TIMER_MIN, OWE_APPROACH_JUMP_TIMER_MAX);
    sprite->sTypeFuncId = 10;
    if (!IsOWENextToPlayer(objectEvent))
    {
        EventObjectSetSingleMovement(objectEvent, sprite, MOVEMENT_ACTION_EMOTE_QUESTION_MARK);
        sprite->sTypeFuncId = 9;
    }
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_ApproachPlayer_Step10(struct EventObject* objectEvent, struct Sprite* sprite)
{
    SetObjectEventDirection(objectEvent, GetOWEDirectionToPlayer(objectEvent));
    sprite->sTypeFuncId = 11;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_ApproachPlayer_Step11(struct EventObject* objectEvent, struct Sprite* sprite)
{
    bool8 equalDistances = FALSE;
    u32 distance = GetApproachingOWEDistanceToPlayer(objectEvent, &equalDistances);
    u8 activeSpeed = GetBehavior(objectEvent)->activeSpeed;
    u8 movementActionId;

    if (distance <= 1)
    {
        SetObjectEventDirection(objectEvent, GetOppositeDirection(objectEvent->movementDirection));
        movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(objectEvent->movementDirection, activeSpeed);
        if (CheckRestrictedOWEMovement(objectEvent, objectEvent->movementDirection))
        {
            struct EventObject* player = &gEventObjects[gPlayerAvatar->eventObjectId];
            u8 newDirection = DirectionOfOWEToPlayerFromCollision(objectEvent);

            if (objectEvent->currentCoords.x != player->currentCoords.x && objectEvent->currentCoords.y != player->currentCoords.y)
                newDirection = GetOppositeDirection(newDirection);

            movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(newDirection, activeSpeed);
            if (CheckRestrictedOWEMovement(objectEvent, newDirection))
                movementActionId = GetWalkInPlaceNormalMovementAction(objectEvent->facingDirection);
        }
    }
    else if (distance == OWE_APPROACH_DISTANCE && !equalDistances)
    {
        if (sprite->sJumpTimer <= 0)
        {
            sprite->sJumpTimer = RandomInRange(OWE_APPROACH_JUMP_TIMER_MIN, OWE_APPROACH_JUMP_TIMER_MAX);
            movementActionId = GetJumpInPlaceMovementAction(objectEvent->facingDirection);
            PlaySE(SE_HOP);
        }
        else
        {
            sprite->sJumpTimer--;
            movementActionId = GetWalkInPlaceNormalMovementAction(objectEvent->facingDirection);
        }
    }
    else
    {
        movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(objectEvent->movementDirection, activeSpeed);

        if (CheckRestrictedOWEMovement(objectEvent, objectEvent->movementDirection))
        {
            u8 newDirection;

            if (IsPlayerInFrontOfOWE(objectEvent))
            {
                EventObjectSetSingleMovement(objectEvent, sprite, GetFaceDirectionMovementAction(objectEvent->facingDirection));
                objectEvent->singleMovementActive = TRUE;
                return FALSE;
            }

            newDirection = DirectionOfOWEToPlayerFromCollision(objectEvent);
            movementActionId = GetOWEWalkMovementActionInDirectionWithSpeed(newDirection, activeSpeed);

            if (CheckRestrictedOWEMovement(objectEvent, newDirection))
                movementActionId = GetWalkInPlaceNormalMovementAction(objectEvent->facingDirection);
        }

        sprite->sJumpTimer = RandomInRange(OWE_APPROACH_JUMP_TIMER_MIN, OWE_APPROACH_JUMP_TIMER_MAX);
    }

    EventObjectSetSingleMovement(objectEvent, sprite, movementActionId);
    objectEvent->singleMovementActive = TRUE;
    sprite->sTypeFuncId = 12;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_Despawn_Step8(struct EventObject* objectEvent, struct Sprite* sprite)
{
    SetObjectEventDirection(objectEvent, GetOWEDirectionToPlayer(objectEvent));
    EventObjectSetSingleMovement(objectEvent, sprite, MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK);
    PlaySE(SE_EXCLAIM);
    sprite->sDespawnTimer = 0;
    sprite->sTypeFuncId = 9;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_Despawn_Step10(struct EventObject* objectEvent, struct Sprite* sprite)
{
    SetObjectEventDirection(objectEvent, GetOWEDirectionToPlayer(objectEvent));
    sprite->sTypeFuncId = 11;
    return TRUE;
}

static bool8 MovementType_OverworldWildEncounter_Despawn_Step11(struct EventObject* objectEvent, struct Sprite* sprite)
{
    if (sprite->sDespawnTimer == OWE_DESPAWN_FRAMES && CanRemoveObjectForOWEMovement(objectEvent))
    {
        RequestOWEDespawn(objectEvent);
        return FALSE;
    }

    EventObjectSetSingleMovement(objectEvent, sprite, GetFaceDirectionMovementAction(objectEvent->facingDirection));
    objectEvent->singleMovementActive = TRUE;
    sprite->sDespawnTimer++;
    sprite->sTypeFuncId = 12;
    return TRUE;
}

typedef bool8 (*OWEStepFunc)(struct EventObject *, struct Sprite *);

#define OWE_WANDER_AROUND_COMMON_STEPS                      \
    MovementType_WanderAround_Step0,                        \
    MovementType_WanderAround_Step1,                        \
    MovementType_OverworldWildEncounter_WanderAround_Step2, \
    MovementType_OverworldWildEncounter_WanderAround_Step3, \
    MovementType_OverworldWildEncounter_WanderAround_Step4, \
    MovementType_OverworldWildEncounter_WanderAround_Step5, \
    MovementType_WanderAround_Step6

static const OWEStepFunc gMovementTypeFuncs_WanderAround_OverworldWildEncounter[] =
{
    OWE_WANDER_AROUND_COMMON_STEPS,
};

static const OWEStepFunc gMovementTypeFuncs_ChasePlayer_OverworldWildEncounter[] =
{
    OWE_WANDER_AROUND_COMMON_STEPS,
    MovementType_OverworldWildEncounter_Common_Step7,
    MovementType_OverworldWildEncounter_ChasePlayer_Step8,
    MovementType_OverworldWildEncounter_Common_Step9,
    MovementType_OverworldWildEncounter_ChasePlayer_Step10,
    MovementType_OverworldWildEncounter_ChasePlayer_Step11,
    MovementType_OverworldWildEncounter_Common_Step12,
};

static const OWEStepFunc gMovementTypeFuncs_FleePlayer_OverworldWildEncounter[] =
{
    OWE_WANDER_AROUND_COMMON_STEPS,
    MovementType_OverworldWildEncounter_Common_Step7,
    MovementType_OverworldWildEncounter_FleePlayer_Step8,
    MovementType_OverworldWildEncounter_Common_Step9,
    MovementType_OverworldWildEncounter_FleePlayer_Step10,
    MovementType_OverworldWildEncounter_FleePlayer_Step11,
    MovementType_OverworldWildEncounter_Common_Step12,
};

static const OWEStepFunc gMovementTypeFuncs_WatchPlayer_OverworldWildEncounter[] =
{
    OWE_WANDER_AROUND_COMMON_STEPS,
    MovementType_OverworldWildEncounter_Common_Step7,
    MovementType_OverworldWildEncounter_WatchPlayer_Step8,
    MovementType_OverworldWildEncounter_Common_Step9,
    MovementType_OverworldWildEncounter_WatchPlayer_Step10,
    MovementType_OverworldWildEncounter_WatchPlayer_Step11,
    MovementType_OverworldWildEncounter_Common_Step12,
};

static const OWEStepFunc gMovementTypeFuncs_ApproachPlayer_OverworldWildEncounter[] =
{
    OWE_WANDER_AROUND_COMMON_STEPS,
    MovementType_OverworldWildEncounter_Common_Step7,
    MovementType_OverworldWildEncounter_ApproachPlayer_Step8,
    MovementType_OverworldWildEncounter_Common_Step9,
    MovementType_OverworldWildEncounter_ApproachPlayer_Step10,
    MovementType_OverworldWildEncounter_ApproachPlayer_Step11,
    MovementType_OverworldWildEncounter_Common_Step12,
};

static const OWEStepFunc gMovementTypeFuncs_Despawn_OverworldWildEncounter[] =
{
    OWE_WANDER_AROUND_COMMON_STEPS,
    MovementType_OverworldWildEncounter_Common_Step7,
    MovementType_OverworldWildEncounter_Despawn_Step8,
    MovementType_OverworldWildEncounter_Common_Step9,
    MovementType_OverworldWildEncounter_Despawn_Step10,
    MovementType_OverworldWildEncounter_Despawn_Step11,
    MovementType_OverworldWildEncounter_Common_Step12,
};

owe_movement_type_def(MovementType_OWE_WanderAround, gMovementTypeFuncs_WanderAround_OverworldWildEncounter)
owe_movement_type_def(MovementType_OWE_ChasePlayer, gMovementTypeFuncs_ChasePlayer_OverworldWildEncounter)
owe_movement_type_def(MovementType_OWE_FleePlayer, gMovementTypeFuncs_FleePlayer_OverworldWildEncounter)
owe_movement_type_def(MovementType_OWE_WatchPlayer, gMovementTypeFuncs_WatchPlayer_OverworldWildEncounter)
owe_movement_type_def(MovementType_OWE_ApproachPlayer, gMovementTypeFuncs_ApproachPlayer_OverworldWildEncounter)
owe_movement_type_def(MovementType_OWE_Despawn, gMovementTypeFuncs_Despawn_OverworldWildEncounter)

#endif
