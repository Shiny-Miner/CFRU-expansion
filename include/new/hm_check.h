#pragma once

#include "../global.h"

/**
 * \file hm_check.c
 * \brief One place that decides which party Pokemon may use which field move / HM.
 *        Used by the party menu (SetPartyMonFieldSelectionActions) and by the overworld
 *        scripts (PartyHasMonWithFieldMovePotential).
 */

//Exported Functions
u8 FindPartyMonForFieldMove(u16 move, u16 item, u8 surfingType);
bool8 CanMonUseFieldMoveWithoutKnowingIt(struct Pokemon* mon, u16 move);
bool8 DoesMonQualifyForHM(struct Pokemon* mon, u16 move, u16 item);
u16 GetFieldMoveItem(u16 move);
bool8 IsFieldMoveUsableHere(u16 move);
u8 GetFieldMoveHMCount(void);
u16 GetFieldMoveHMMove(u8 index);
