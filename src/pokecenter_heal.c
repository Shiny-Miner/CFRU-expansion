#include "defines.h"
#include "../include/event_data.h"
#include "../include/pokemon.h"
#include "../include/script.h"
#include "../include/new/terastallization.h"

/*
pokecenter_heal.c
	Replaces special 0 (HealPlayerParty). The Pokemon Center nurse script in the ROM and the portable PC "Heal your Pokemon" script
	both run `special 0x0`, so every heal also recharges the Tera Orb:
	  - if a Tera Orb is in the bag, FLAG_TERA_BATTLE is set (end_battle.c clears it after every battle) and
	  - the "Tera Orb recharged" message is shown. It is run with ScriptCall, i.e. as a subroutine of the script that called the special.
*/

extern const u8 EventScript_TeraOrbRecharged[];

void sp000_HealPlayerPartyAndRechargeTeraOrb(void)
{
	HealPlayerParty();

	#ifdef FLAG_TERA_BATTLE
	if (PlayerHasTeraOrbInBag())
	{
		FlagSet(FLAG_TERA_BATTLE); //Uses the config define, so it follows when the flag is moved
		ScriptCall(&gScriptEnv1, EventScript_TeraOrbRecharged);
	}
	#endif
}
