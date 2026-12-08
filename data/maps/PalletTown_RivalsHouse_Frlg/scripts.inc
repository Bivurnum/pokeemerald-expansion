# 1 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
.equ RECEIVED_TOWN_MAP, VAR_TEMP_1
# 2 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 3 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Frlg_MapScripts::
# 4 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_RivalsHouse_OnTransition
# 5 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.byte 0
# 6 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 7 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_OnTransition::
# 8 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	call_if_lt VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 2, PalletTown_RivalsHouse_EventScript_MoveDaisyToTable
# 9 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	call_if_ge VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 2, PalletTown_RivalsHouse_EventScript_AlreadyReceivedTownMap
# 10 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 11 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 12 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_MoveDaisyToTable::
# 13 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	setobjectmovementtype LOCALID_DAISY, MOVEMENT_TYPE_FACE_RIGHT
# 14 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	setobjectxyperm LOCALID_DAISY, 5, 4
# 15 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	return
# 16 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 17 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_AlreadyReceivedTownMap::
# 18 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	setvar RECEIVED_TOWN_MAP, TRUE
# 19 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	return
# 20 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 21 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_Daisy::
# 22 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	lock
# 23 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	faceplayer
# 24 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	famechecker FAMECHECKER_DAISY, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
# 25 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_set FLAG_SYS_GAME_CLEAR, PalletTown_RivalsHouse_EventScript_GroomMon
# 26 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_eq RECEIVED_TOWN_MAP, TRUE, PalletTown_RivalsHouse_EventScript_PleaseGiveMonsRest
# 27 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_eq VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 2, PalletTown_RivalsHouse_EventScript_ExplainTownMap
# 28 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_eq VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 1, PalletTown_RivalsHouse_EventScript_GiveTownMap
# 29 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_ge VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 1, PalletTown_RivalsHouse_EventScript_HeardBattledRival
# 30 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_HiBrothersAtLab
# 31 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	closemessage
# 32 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	applymovement LOCALID_DAISY, Common_Movement_FaceOriginalDirection
# 33 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	waitmovement 0
# 34 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 35 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 36 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 37 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_HeardBattledRival::
# 38 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_HeardYouBattledRival
# 39 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 40 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 41 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 42 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_GroomMon::
# 43 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_lt VAR_MASSAGE_COOLDOWN_STEP_COUNTER, 500, PalletTown_RivalsHouse_EventScript_RateMonFriendship
# 44 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_LikeMeToGroomMon, MSGBOX_YESNO
# 45 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_eq VAR_RESULT, NO, PalletTown_RivalsHouse_EventScript_DeclineGrooming
# 46 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_GroomWhichOne
# 47 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	special ChoosePartyMon
# 48 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	lock
# 49 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	faceplayer
# 50 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_ge VAR_0x8004, PARTY_SIZE, PalletTown_RivalsHouse_EventScript_DeclineGrooming
# 51 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
# 52 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_eq VAR_RESULT, SPECIES_EGG, PalletTown_RivalsHouse_EventScript_CantGroomEgg
# 53 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_LookingNiceInNoTime
# 54 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	closemessage
# 55 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	fadescreen FADE_TO_BLACK
# 56 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	playfanfare MUS_HEAL
# 57 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	waitfanfare
# 58 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	special DaisyMassageServices
# 59 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 60 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	special BufferMonNickname
# 61 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_ThereYouGoAllDone
# 62 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 63 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 64 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 65 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_CantGroomEgg::
# 66 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_CantGroomAnEgg
# 67 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 68 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 69 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 70 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_DeclineGrooming::
# 71 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_DontNeedAnyGrooming
# 72 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 73 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 74 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 75 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_RateMonFriendship::
# 76 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_MayISeeFirstMon
# 77 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	specialvar VAR_RESULT, GetLeadMonFriendship
# 78 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	switch VAR_RESULT
# 79 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	case 0, PalletTown_RivalsHouse_EventScript_MonFriendshipLowest
# 80 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	case 1, PalletTown_RivalsHouse_EventScript_MonFriendshipLower
# 81 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	case 2, PalletTown_RivalsHouse_EventScript_MonFriendshipLow
# 82 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	case 3, PalletTown_RivalsHouse_EventScript_MonFriendshipMid
# 83 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	case 4, PalletTown_RivalsHouse_EventScript_MonFriendshipHigh
# 84 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	case 5, PalletTown_RivalsHouse_EventScript_MonFriendshipHigher
# 85 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	case 6, PalletTown_RivalsHouse_EventScript_MonFriendshipHighest
# 86 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 87 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 88 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_MonFriendshipLowest::
# 89 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_WhyWouldMonHateYouSoMuch
# 90 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 91 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 92 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 93 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_MonFriendshipLower::
# 94 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_DontLikeWayItGlaresAtYou
# 95 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 96 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 97 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 98 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_MonFriendshipLow::
# 99 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_NotFamiliarWithYouYet
# 100 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 101 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 102 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 103 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_MonFriendshipMid::
# 104 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_ItsWarmingUpToYou
# 105 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 106 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 107 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 108 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_MonFriendshipHigh::
# 109 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_ItsQuiteFriendly
# 110 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 111 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 112 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 113 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_MonFriendshipHigher::
# 114 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_ItLooksVeryHappy
# 115 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 116 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 117 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 118 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_MonFriendshipHighest::
# 119 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_CouldntLoveYouMore
# 120 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 121 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 122 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 123 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_PleaseGiveMonsRest::
# 124 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_PleaseGiveMonsRest
# 125 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 126 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 127 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 128 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_GiveTownMap::
# 129 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_ErrandForGrandpaThisWillHelp
# 130 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	closemessage
# 131 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	checkitemspace ITEM_TOWN_MAP
# 132 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, PalletTown_RivalsHouse_EventScript_NoRoomForTownMap
# 133 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	applymovement LOCALID_DAISY, Common_Movement_WalkInPlaceFasterRight
# 134 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	waitmovement 0
# 135 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	removeobject LOCALID_TOWN_MAP
# 136 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 2
# 137 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	delay 15
# 138 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	applymovement LOCALID_DAISY, Common_Movement_FacePlayer
# 139 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	waitmovement 0
# 140 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	delay 12
# 141 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	giveitem_msg PalletTown_RivalsHouse_Text_ReceivedTownMapFromDaisy, ITEM_TOWN_MAP, 1, MUS_RG_OBTAIN_KEY_ITEM
# 142 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 143 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 144 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 145 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_NoRoomForTownMap::
# 146 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_DontHaveSpaceForThis
# 147 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 148 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 149 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 150 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_ExplainTownMap::
# 151 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_ExplainTownMap
# 152 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	release
# 153 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 154 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 155 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_TownMap::
# 156 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_ItsBigMapOfKanto, MSGBOX_NPC
# 157 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 158 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 159 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_Bookshelf::
# 160 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_ShelvesCrammedFullOfBooks, MSGBOX_SIGN
# 161 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 162 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 163 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_EventScript_Picture::
# 164 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	msgbox PalletTown_RivalsHouse_Text_LovelyAndSweetClefairy, MSGBOX_SIGN
# 165 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	end
# 166 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 167 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_HiBrothersAtLab::
# 168 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "DAISY: Hi, {PLAYER}!\p"
# 169 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "My brother, {RIVAL}, is out at\n"
# 170 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Grandpa's LAB.$"
# 171 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 172 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_HeardYouBattledRival::
# 173 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "DAISY: {PLAYER}, I heard you had\n"
# 174 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "a battle against {RIVAL}.\p"
# 175 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "I wish I'd seen that!$"
# 176 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 177 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_ErrandForGrandpaThisWillHelp::
# 178 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Grandpa asked you to run an\n"
# 179 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "errand?\p"
# 180 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Gee, that's lazy of him.\n"
# 181 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Here, this will help you.$"
# 182 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 183 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_ReceivedTownMapFromDaisy::
# 184 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "{PLAYER} received a TOWN MAP\n"
# 185 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "from DAISY.$"
# 186 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 187 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_DontHaveSpaceForThis::
# 188 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "You don't have space for this in\n"
# 189 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "your BAG.$"
# 190 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 191 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_ExplainTownMap::
# 192 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "You can use the TOWN MAP to find\n"
# 193 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "out where you are, or check the\l"
# 194 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "names of places.$"
# 195 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 196 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_PleaseGiveMonsRest::
# 197 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "DAISY: Just like people, POKéMON\n"
# 198 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "are living things.\p"
# 199 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "When they get tired, please give\n"
# 200 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "them a rest.$"
# 201 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 202 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_ItsBigMapOfKanto::
# 203 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "It's a big map of the KANTO region.\n"
# 204 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Now this would be useful!$"
# 205 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 206 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_ShelvesCrammedFullOfBooks::
# 207 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "The shelves are crammed full of\n"
# 208 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "books on POKéMON.$"
# 209 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 210 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_LikeMeToGroomMon::
# 211 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "DAISY: Hi, {PLAYER}!\n"
# 212 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Good timing.\p"
# 213 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "I'm about to have some tea.\n"
# 214 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Would you like to join me?\p"
# 215 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Oh, but look.\n"
# 216 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Your POKéMON are a little dirty.\p"
# 217 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Would you like me to groom one?$"
# 218 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 219 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_DontNeedAnyGrooming::
# 220 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "You don't need any grooming done?\n"
# 221 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Okay, we'll just have tea.$"
# 222 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 223 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_GroomWhichOne::
# 224 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Which one should I groom?$"
# 225 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 226 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_LookingNiceInNoTime::
# 227 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "DAISY: Okay, I'll get it looking\n"
# 228 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "nice in no time.$"
# 229 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 230 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_ThereYouGoAllDone::
# 231 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
#ifdef BUGFIX @ The localizers missed what should be a textcolor change in the localizations.
# 232 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "{COLOR DARK_GRAY}{STR_VAR_1} looks dreamily content…\p"
# 233 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "{COLOR RED}DAISY: There you go! All done.\n"
# 234 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
#else @ In the JP games, gender-based text used a different font instead of different colors.
# 235 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "{FONT_NORMAL}{STR_VAR_1} looks dreamily content…\p"
# 236 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "{FONT_FEMALE}DAISY: There you go! All done.\n"
# 237 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
#endif
# 238 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "See? Doesn't it look nice?\p"
# 239 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Giggle…\n"
# 240 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "It's such a cute POKéMON.$"
# 241 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 242 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_CantGroomAnEgg::
# 243 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Oh, sorry. I honestly can't\n"
# 244 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "groom an EGG.$"
# 245 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 246 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_MayISeeFirstMon::
# 247 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "DAISY: Your POKéMON grow to love\n"
# 248 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "you if you raise them with love.\p"
# 249 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "For example, {PLAYER}, may I see\n"
# 250 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "your first POKéMON?$"
# 251 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 252 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_CouldntLoveYouMore::
# 253 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "It couldn't possibly love you\n"
# 254 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "any more than it does now.\p"
# 255 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Your POKéMON is happy beyond\n"
# 256 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "words.$"
# 257 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 258 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_ItLooksVeryHappy::
# 259 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "It looks very happy.\p"
# 260 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "I wish {RIVAL} could see this and\n"
# 261 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "learn something from it.$"
# 262 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 263 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_ItsQuiteFriendly::
# 264 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "It's quite friendly with you.\n"
# 265 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Keep being good to it!$"
# 266 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 267 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_ItsWarmingUpToYou::
# 268 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "It's warming up to you.\n"
# 269 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Trust must be growing between you.$"
# 270 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 271 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_NotFamiliarWithYouYet::
# 272 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "It's not quite familiar with you\n"
# 273 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "yet.\p"
# 274 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "POKéMON are all quite wary when\n"
# 275 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "you first get them.$"
# 276 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 277 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_DontLikeWayItGlaresAtYou::
# 278 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "{PLAYER}, I don't like the way it\n"
# 279 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "glares at you.\p"
# 280 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Could you try being a little nicer\n"
# 281 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "to it?$"
# 282 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 283 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_WhyWouldMonHateYouSoMuch::
# 284 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "…Um, it's not easy for me to say\n"
# 285 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "this, but…\p"
# 286 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "Is there some reason why your\n"
# 287 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "POKéMON would hate you so much?$"
# 288 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"

# 289 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
PalletTown_RivalsHouse_Text_LovelyAndSweetClefairy::
# 290 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "“The lovely and sweet\n"
# 291 "data/maps/PalletTown_RivalsHouse_Frlg/scripts.pory"
	.string "CLEFAIRY”$"
