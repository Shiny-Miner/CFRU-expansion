.thumb
.align 2

.include "../xse_commands.s"
.include "../xse_defines.s"
.include "../asm_defines.s"


.equ BERRY_STAGE_SPARKLING, 0xFF

.global EventScript_BerryTreeSoil
EventScript_BerryTreeSoil:
    lockall
    callasm BerryTreeGetData
    compare 0x8004 BERRY_STAGE_SPARKLING
    if equal _goto EventScript_BerryTree_Sparkling
    compare 0x8004 0
    if equal _goto EventScript_BerryTree_EmptySoil
    compare 0x8004 5
    if equal _goto EventScript_BerryTree_FullyGrown
    compare 0x8004 1
    if equal _goto EventScript_BerryTree_Stage1
    compare 0x8004 2
    if equal _goto EventScript_BerryTree_Stage2
    compare 0x8004 4
    if equal _goto EventScript_BerryTree_Stage4
    goto EventScript_BerryTree_Stage3 //Taller, and the extra trunk and budding stages

EventScript_BerryTree_Sparkling:
    msgbox gText_BerryTree_Sparkling MSG_NORMAL
    releaseall
    end

//---------------------------------------- Empty soil ----------------------------------------
EventScript_BerryTree_EmptySoil:
    compare 0x8003 0 //Mulch already on the soil
    if notequal _goto EventScript_BerryTree_EmptySoilPlant
    callasm BerryTreeHasMulch
    compare LASTRESULT TRUE
    if notequal _goto EventScript_BerryTree_EmptySoilPlant
    msgbox gText_BerryTree_WantToMulch MSG_YESNO
    compare LASTRESULT YES
    if notequal _goto EventScript_BerryTree_EmptySoilPlant
    fadescreen 0x1
    callasm BerryTreeChooseMulch
    waitstate
    compare 0x800E 0x0
    if equal _goto EventScript_BerryTree_EmptySoilPlant
    callasm BerryTreeCheckChosenMulch
    compare LASTRESULT FALSE
    if equal _goto EventScript_BerryTree_WrongMulch
    callasm BerryTreeApplyMulch
    compare LASTRESULT FALSE
    if equal _goto EventScript_BerryTree_NoMorePlots
    removeitem 0x800E 0x1
    msgbox gText_BerryTree_MulchApplied MSG_NORMAL
    callasm BerryTreeGetData //Refresh Var8003 (mulch)

EventScript_BerryTree_EmptySoilPlant:
    callasm BerryTreeHasBerries
    compare LASTRESULT TRUE
    if equal _goto EventScript_BerryTree_WantToPlant
    msgbox gText_BerryTree_SoftSoil MSG_NORMAL
    releaseall
    end

EventScript_BerryTree_WrongMulch:
    msgbox gText_BerryTree_WrongMulch MSG_NORMAL
    releaseall
    end

EventScript_BerryTree_NoMorePlots:
    msgbox gText_BerryTree_NoMorePlots MSG_NORMAL
    releaseall
    end

EventScript_BerryTree_WantToPlant:
    msgbox gText_BerryTree_WantToPlant MSG_YESNO
    compare LASTRESULT YES
    if equal _goto EventScript_BerryTree_ChooseBerry
    releaseall
    end

EventScript_BerryTree_ChooseBerry:
    fadescreen 0x1
    callasm BerryTreeChooseBerry
    waitstate
    compare 0x800E 0x0
    if equal _goto EventScript_BerryTree_Cancel
    callasm BerryTreeCheckChosen
    compare LASTRESULT FALSE
    if equal _goto EventScript_BerryTree_WrongItem
    removeitem 0x800E 0x1
    callasm BerryTreePlant
    compare LASTRESULT FALSE
    if equal _goto EventScript_BerryTree_NoRoomRefund
    callasm BerryTreeIncrementStats
    msgbox gText_BerryTree_PlantedOneBerry MSG_NORMAL
    releaseall
    end

//Can't happen with the berry already removed unless every plot slot is in use: give the berry back
EventScript_BerryTree_NoRoomRefund:
    additem 0x800E 0x1
    goto EventScript_BerryTree_NoMorePlots

EventScript_BerryTree_WrongItem:
    msgbox gText_Berry_WrongItem MSG_NORMAL
    releaseall
    end

EventScript_BerryTree_Cancel:
    releaseall
    end

//---------------------------------------- Growing ----------------------------------------
EventScript_BerryTree_Stage1:
    msgbox gText_BerryTree_Stage1 MSG_NORMAL
    goto EventScript_BerryTree_CheckCare

EventScript_BerryTree_Stage2:
    msgbox gText_BerryTree_Stage2 MSG_NORMAL
    goto EventScript_BerryTree_CheckCare

EventScript_BerryTree_Stage3:
    msgbox gText_BerryTree_Stage3 MSG_NORMAL
    goto EventScript_BerryTree_CheckCare

EventScript_BerryTree_Stage4:
    callasm BerryTreeGetCareAdverb
    msgbox gText_BerryTree_Stage4 MSG_NORMAL
    goto EventScript_BerryTree_CheckCare

EventScript_BerryTree_CheckCare:
    callasm BerryTreeHasWeeds
    compare LASTRESULT TRUE
    if equal _goto EventScript_BerryTree_Weeds
EventScript_BerryTree_CheckPests:
    callasm BerryTreeHasPests
    compare LASTRESULT TRUE
    if equal _goto EventScript_BerryTree_Pests
EventScript_BerryTree_WantToWater:
    checkitem ITEM_WAILMER_PAIL 0x1
    compare LASTRESULT TRUE
    if notequal _goto EventScript_BerryTree_DontWater
    callasm BerryTreeCanWater
    compare LASTRESULT TRUE
    if notequal _goto EventScript_BerryTree_AlreadyWatered
    callasm BerryTreeGetBerryName
    msgbox gText_BerryTree_WantToWater MSG_YESNO
    compare LASTRESULT YES
    if equal _goto EventScript_BerryTree_WaterBerry
EventScript_BerryTree_DontWater:
    releaseall
    end

EventScript_BerryTree_AlreadyWatered:
    msgbox gText_BerryTree_AlreadyWatered MSG_NORMAL
    releaseall
    end

EventScript_BerryTree_WaterBerry:
    callasm BerryTreeGetBerryName
    callasm BerryTreeWaterAnim
    waitstate
    callasm BerryTreeWater
    msgbox gText_BerryTree_WateredTheBerry MSG_NORMAL
    msgbox gText_BerryTree_PlantIsDelighted MSG_NORMAL
    releaseall
    end

//Used when the Wailmer Pail is used from the bag while facing a plot
.global EventScript_BerryTree_ItemUseWailmerPail
EventScript_BerryTree_ItemUseWailmerPail:
    lockall
    callasm BerryTreeGetData
    compare 0x8004 0
    if equal _goto EventScript_BerryTree_ItemUseNothingPlanted
    callasm BerryTreeCanWater
    compare LASTRESULT TRUE
    if notequal _goto EventScript_BerryTree_AlreadyWatered
    goto EventScript_BerryTree_WaterBerry

EventScript_BerryTree_ItemUseNothingPlanted:
    msgbox gText_BerryTree_WailmerPailNoTree MSG_NORMAL
    releaseall
    end

//---------------------------------------- Weeds and pests ----------------------------------------
EventScript_BerryTree_Weeds:
    msgbox gText_BerryTree_WantToPullWeeds MSG_YESNO
    compare LASTRESULT YES
    if notequal _goto EventScript_BerryTree_CheckPests
    callasm BerryTreePullWeeds
    msgbox gText_BerryTree_PulledWeeds MSG_NORMAL
    goto EventScript_BerryTree_CheckPests

EventScript_BerryTree_Pests:
    msgbox gText_BerryTree_WantToChasePests MSG_YESNO
    compare LASTRESULT YES
    if notequal _goto EventScript_BerryTree_WantToWater
    callasm BerryTreePrepPestBattle
    setwildbattle 0x8008 15 0
    dowildbattle
    callasm BerryTreeClearPests
    goto EventScript_BerryTree_WantToWater

//---------------------------------------- Ripe ----------------------------------------
EventScript_BerryTree_FullyGrown:
    callasm BerryTreeGetCountString
    compare LASTRESULT TRUE
    if equal _goto EventScript_BerryTree_FullyGrownMutation
    msgbox gText_BerryTree_WantToPick MSG_YESNO
    compare LASTRESULT YES
    if equal _goto EventScript_BerryTree_PickBerry
    msgbox gText_BerryTree_BerryLeftUnpicked MSG_NORMAL
    releaseall
    end

EventScript_BerryTree_FullyGrownMutation:
    msgbox gText_BerryTree_WantToPickMutation MSG_YESNO
    compare LASTRESULT YES
    if equal _goto EventScript_BerryTree_PickBerry
    msgbox gText_BerryTree_BerryLeftUnpicked MSG_NORMAL
    releaseall
    end

EventScript_BerryTree_PickBerry:
    callasm BerryTreePick
    compare LASTRESULT 0
    if equal _goto EventScript_BerryTree_PocketFull
    compare LASTRESULT 2
    if equal _goto EventScript_BerryTree_PocketFull
    callasm BerryTreeRemove
    compare LASTRESULT 3
    if equal _goto EventScript_BerryTree_PickedMutation
    msgbox gText_BerryTree_PickedTheBerry MSG_NORMAL
    msgbox gText_BerryTree_PutAwayBerry MSG_NORMAL
    releaseall
    end

EventScript_BerryTree_PickedMutation:
    msgbox gText_BerryTree_PickedTheBerryMutation MSG_NORMAL
    msgbox gText_BerryTree_PutAwayBerry MSG_NORMAL
    releaseall
    end

EventScript_BerryTree_PocketFull:
    msgbox gText_BerryTree_PocketFull MSG_NORMAL
    releaseall
    end
