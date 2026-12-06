.text
.thumb
.align 2

.include "../xse_commands.s"
.include "../xse_defines.s"
.include "../asm_defines.s"

@ Called with ScriptCall from sp000_HealPlayerPartyAndRechargeTeraOrb (src/pokecenter_heal.c)
.global EventScript_TeraOrbRecharged
EventScript_TeraOrbRecharged:
	msgbox gText_TeraOrbRecharged MSG_NORMAL
	return
