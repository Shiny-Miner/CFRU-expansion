.text
.thumb
.align 2

.include "../xse_commands.s"
.include "../xse_defines.s"
.include "../asm_defines.s"

.global SystemScript_DebugMainMenu_WildBattle
SystemScript_DebugMainMenu_WildBattle:
	callasm DebugMainMenu_PrepareWildBattle
	dowildbattle
	releaseall
	end

.global SystemScript_DebugMainMenu_Fly
SystemScript_DebugMainMenu_Fly:
	lockall
	callasm DebugMenu_Fly
	releaseall
	end

.global SystemScript_DebugMainMenu_TrainerBattle
SystemScript_DebugMainMenu_TrainerBattle:
	lockall
	setvar 0x8000 0xFEFE
	setvar 0x503A 0x2
	setvar 0x503B 0x0
	trainerbattle3 0x3 LASTRESULT 0x100 DebugMenu_LossMessage
	releaseall
	end
