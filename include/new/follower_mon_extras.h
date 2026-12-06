#pragma once

#include "../global.h"

/**
 * \file follower_mon_extras.c
 * \brief Follower features ported from pokeemerald-expansion:
 *        - eligibility (disable flag / allowed species / met level / met location)
 *        - weather forms (Cherrim, Castform) and Transform/Imposter/Illusion copying a wild mon
 *        - 1px walking / idle bobbing
 *        - Poke Ball emerge / return effect
 */

//Exported Functions
bool8 FollowerMon_IsMonEligible(struct Pokemon* mon);
u16 FollowerMon_GetDisplaySpecies(struct Pokemon* mon, u16 baseSpecies);
void FollowerMon_EnsureEffectsTask(void);
void FollowerMon_PlayEmergeEffect(void);
void FollowerMon_PlayReturnEffect(void);
void RefreshFollowerMon(void); //callasm-able: re-evaluates the follower right now (e.g. after setflag FLAG_FOLLOWER_DISABLED)
struct Pokemon* FollowerMon_GetFieldMoveMon(void); //The party mon currently out to use a field move (NULL = none)
void FollowerMon_ShowAfterFade(void); //Hides the follower quietly and shows it (with the emerge effect) once the screen fade is over
void ShowFollower_Now(void); //ShowFollower without any deferral
bool8 FollowerMon_StartSwap(void); //Player and follower trade tiles + facing (field move QoL)
bool8 FollowerMon_BeginSwapBack(void); //TRUE if a swap is active and is now being undone
bool8 FollowerMon_IsSwapDone(void);
