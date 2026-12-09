#pragma once

#include "../global.h"
#include "../pokemon.h"

/**
 * \file exp_window.h
 * \brief Team-wide "Your Pokemon gained EXP points!" window shown in battle.
 *		  The window is only a presentation: it never modifies the party.
 *		  The real Exp. is still given by atk23_getexp.
 */

struct ExpWindowMon
{
	u32 exp;			//Current total Exp.
	u32 gain;			//Exp. this Pokemon is about to receive (0 = none)
	u32 personality;
	u16 species;
	u16 iconSpecies;	//SPECIES_EGG for eggs
	u8 level;
	u8 growthRate;
	bool8 isEgg;
	bool8 fainted;
	u8 nickname[POKEMON_NAME_LENGTH + 1];
};

//Returns FALSE if the window couldn't be created (the caller then uses the normal messages)
bool8 ExpWindow_Init(const struct ExpWindowMon* mons, u8 count, u8 levelCap);

//Call once per frame. Returns TRUE after the window has been closed and freed.
bool8 ExpWindow_Run(void);
