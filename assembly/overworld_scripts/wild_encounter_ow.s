.align 2
.thumb

.include "../xse_commands.s"
.include "../xse_defines.s"

.global gOWEInteractionScript
gOWEInteractionScript:
	lock
	callasm RequestOWEBattleFromTalk
	release
	end
