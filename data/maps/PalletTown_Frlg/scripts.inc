# 1 "data/maps/PalletTown_Frlg/scripts.pory"
.equ SIGN_LADY_READY, VAR_TEMP_2
# 2 "data/maps/PalletTown_Frlg/scripts.pory"

# 3 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Frlg_MapScripts::
# 4 "data/maps/PalletTown_Frlg/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_OnTransition
# 5 "data/maps/PalletTown_Frlg/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PalletTown_OnFrame
# 6 "data/maps/PalletTown_Frlg/scripts.pory"
	.byte 0
# 7 "data/maps/PalletTown_Frlg/scripts.pory"

# 8 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_OnTransition::
# 9 "data/maps/PalletTown_Frlg/scripts.pory"
	setworldmapflag FLAG_WORLD_MAP_PALLET_TOWN
# 10 "data/maps/PalletTown_Frlg/scripts.pory"
	call_if_set FLAG_PALLET_LADY_NOT_BLOCKING_SIGN, PalletTown_EventScript_TryReadySignLady
# 11 "data/maps/PalletTown_Frlg/scripts.pory"
	call_if_eq VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 0, PalletTown_EventScript_SetSignLadyPos
# 12 "data/maps/PalletTown_Frlg/scripts.pory"
	call_if_eq VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 1, PalletTown_EventScript_SetSignLadyDone
# 13 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 14 "data/maps/PalletTown_Frlg/scripts.pory"

# 15 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_TryReadySignLady::
# 16 "data/maps/PalletTown_Frlg/scripts.pory"
	goto_if_unset FLAG_OPENED_START_MENU, Common_EventScript_NopReturn
# 17 "data/maps/PalletTown_Frlg/scripts.pory"
	goto_if_ge VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 1, Common_EventScript_NopReturn
# 18 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 1
# 19 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 20 "data/maps/PalletTown_Frlg/scripts.pory"

# 21 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SetSignLadyDone::
# 22 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 2
# 23 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 24 "data/maps/PalletTown_Frlg/scripts.pory"

# 25 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SetSignLadyPos::
# 26 "data/maps/PalletTown_Frlg/scripts.pory"
	goto_if_set FLAG_PALLET_LADY_NOT_BLOCKING_SIGN, PalletTown_EventScript_MoveSignLadyToRouteEntrance
# 27 "data/maps/PalletTown_Frlg/scripts.pory"
	setobjectxyperm LOCALID_PALLET_SIGN_LADY, 5, 15
# 28 "data/maps/PalletTown_Frlg/scripts.pory"
	setobjectmovementtype LOCALID_PALLET_SIGN_LADY, MOVEMENT_TYPE_FACE_UP
# 29 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 30 "data/maps/PalletTown_Frlg/scripts.pory"

# 31 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_MoveSignLadyToRouteEntrance::
# 32 "data/maps/PalletTown_Frlg/scripts.pory"
	setobjectxyperm LOCALID_PALLET_SIGN_LADY, 12, 2
# 33 "data/maps/PalletTown_Frlg/scripts.pory"
	setobjectmovementtype LOCALID_PALLET_SIGN_LADY, MOVEMENT_TYPE_FACE_DOWN
# 34 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar SIGN_LADY_READY, TRUE
# 35 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 36 "data/maps/PalletTown_Frlg/scripts.pory"

# 37 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_OnFrame::
# 38 "data/maps/PalletTown_Frlg/scripts.pory"
	map_script_2 VAR_MAP_SCENE_PALLET_TOWN_OAK, 2, PalletTown_EventScript_OakRatingScene
# 39 "data/maps/PalletTown_Frlg/scripts.pory"
	.2byte 0
# 40 "data/maps/PalletTown_Frlg/scripts.pory"

# 41 "data/maps/PalletTown_Frlg/scripts.pory"
@ Oak approaches player after exiting their house post Elite Four to check if they should receieve the National Dex
# 42 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_OakRatingScene::
# 43 "data/maps/PalletTown_Frlg/scripts.pory"
	lockall
# 44 "data/maps/PalletTown_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_MALE
# 45 "data/maps/PalletTown_Frlg/scripts.pory"
	setobjectxyperm LOCALID_PALLET_PROF_OAK, 14, 14
# 46 "data/maps/PalletTown_Frlg/scripts.pory"
	setobjectmovementtype LOCALID_PALLET_PROF_OAK, MOVEMENT_TYPE_FACE_LEFT
# 47 "data/maps/PalletTown_Frlg/scripts.pory"
	addobject LOCALID_PALLET_PROF_OAK
# 48 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_PROF_OAK, PalletTown_Movement_OakWalkToPlayersDoor
# 49 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 50 "data/maps/PalletTown_Frlg/scripts.pory"
	goto_if_unset FLAG_WORLD_MAP_ONE_ISLAND, PalletTown_EventScript_NotBeenToOneIslandYet
# 51 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_OakLetMeSeePokedex
# 52 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_0x8004, 0
# 53 "data/maps/PalletTown_Frlg/scripts.pory"
	specialvar VAR_RESULT, GetFrlgPokedexCount
# 54 "data/maps/PalletTown_Frlg/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8005
# 55 "data/maps/PalletTown_Frlg/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8006
# 56 "data/maps/PalletTown_Frlg/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8008
# 57 "data/maps/PalletTown_Frlg/scripts.pory"
	buffernumberstring STR_VAR_2, VAR_0x8009
# 58 "data/maps/PalletTown_Frlg/scripts.pory"
	goto_if_lt VAR_0x8009, 60, PalletTown_EventScript_NotEnoughMonsForNationalDex
# 59 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_CaughtXImpressiveFollowMe
# 60 "data/maps/PalletTown_Frlg/scripts.pory"
	closemessage
# 61 "data/maps/PalletTown_Frlg/scripts.pory"
	playbgm MUS_FOLLOW_ME, 0
# 62 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, PalletTown_Movement_PlayerWalkToLabFromHouse
# 63 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_PROF_OAK, PalletTown_Movement_OakWalkToLabFromHouse
# 64 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 65 "data/maps/PalletTown_Frlg/scripts.pory"
	opendoor 16, 13
# 66 "data/maps/PalletTown_Frlg/scripts.pory"
	waitdooranim
# 67 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_PROF_OAK, PalletTown_Movement_OakEnterLab
# 68 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, PalletTown_Movement_PlayerEnterLab
# 69 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 70 "data/maps/PalletTown_Frlg/scripts.pory"
	closedoor 16, 13
# 71 "data/maps/PalletTown_Frlg/scripts.pory"
	waitdooranim
# 72 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 7
# 73 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 3
# 74 "data/maps/PalletTown_Frlg/scripts.pory"
	setflag FLAG_HIDE_OAK_IN_PALLET_TOWN
# 75 "data/maps/PalletTown_Frlg/scripts.pory"
	warp MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6, 12
# 76 "data/maps/PalletTown_Frlg/scripts.pory"
	waitstate
# 77 "data/maps/PalletTown_Frlg/scripts.pory"
	releaseall
# 78 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 79 "data/maps/PalletTown_Frlg/scripts.pory"

# 80 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_EndOakRatingScene::
# 81 "data/maps/PalletTown_Frlg/scripts.pory"
	closemessage
# 82 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_PROF_OAK, PalletTown_Movement_OakExit
# 83 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 84 "data/maps/PalletTown_Frlg/scripts.pory"
	removeobject LOCALID_PALLET_PROF_OAK
# 85 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 3
# 86 "data/maps/PalletTown_Frlg/scripts.pory"
	releaseall
# 87 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 88 "data/maps/PalletTown_Frlg/scripts.pory"

# 89 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_NotEnoughMonsForNationalDex::
# 90 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_CaughtXPuttingInHonestEffort
# 91 "data/maps/PalletTown_Frlg/scripts.pory"
	goto PalletTown_EventScript_EndOakRatingScene
# 92 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 93 "data/maps/PalletTown_Frlg/scripts.pory"

# 94 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_NotBeenToOneIslandYet::
# 95 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_OakYouEnjoyingTraveling
# 96 "data/maps/PalletTown_Frlg/scripts.pory"
	goto PalletTown_EventScript_EndOakRatingScene
# 97 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 98 "data/maps/PalletTown_Frlg/scripts.pory"

# 99 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_OakWalkToPlayersDoor::
# 100 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 101 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 102 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 103 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 104 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 105 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 106 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 107 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 108 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 109 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 110 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 111 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 112 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 113 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_in_place_faster_up
# 114 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 115 "data/maps/PalletTown_Frlg/scripts.pory"

# 116 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_OakExit::
# 117 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 118 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 119 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 120 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 121 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 122 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 123 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 124 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 125 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 126 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 127 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 128 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 129 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 130 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 131 "data/maps/PalletTown_Frlg/scripts.pory"

# 132 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_OakWalkToLabFromHouse::
# 133 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 134 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 135 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 136 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 137 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 138 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 139 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 140 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 141 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 142 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 143 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 144 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 145 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 146 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 147 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 148 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_in_place_faster_up
# 149 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 150 "data/maps/PalletTown_Frlg/scripts.pory"

# 151 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_PlayerWalkToLabFromHouse::
# 152 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 153 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 154 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 155 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 156 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 157 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 158 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 159 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 160 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 161 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 162 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 163 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 164 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 165 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 166 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 167 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 168 "data/maps/PalletTown_Frlg/scripts.pory"

# 169 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_OakTriggerLeft::
# 170 "data/maps/PalletTown_Frlg/scripts.pory"
	lockall
# 171 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_TEMP_1, 0
# 172 "data/maps/PalletTown_Frlg/scripts.pory"
	goto PalletTown_EventScript_OakTrigger
# 173 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 174 "data/maps/PalletTown_Frlg/scripts.pory"

# 175 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_OakTriggerRight::
# 176 "data/maps/PalletTown_Frlg/scripts.pory"
	lockall
# 177 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_TEMP_1, 1
# 178 "data/maps/PalletTown_Frlg/scripts.pory"
	goto PalletTown_EventScript_OakTrigger
# 179 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 180 "data/maps/PalletTown_Frlg/scripts.pory"

# 181 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_OakTrigger::
# 182 "data/maps/PalletTown_Frlg/scripts.pory"
	famechecker FAMECHECKER_OAK, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
# 183 "data/maps/PalletTown_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_MALE
# 184 "data/maps/PalletTown_Frlg/scripts.pory"
	delay 30
# 185 "data/maps/PalletTown_Frlg/scripts.pory"
	playbgm MUS_RG_OAK, 0
# 186 "data/maps/PalletTown_Frlg/scripts.pory"
	message PalletTown_Text_OakDontGoOut
# 187 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmessage
# 188 "data/maps/PalletTown_Frlg/scripts.pory"
	delay 85
# 189 "data/maps/PalletTown_Frlg/scripts.pory"
	closemessage
# 190 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 191 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 192 "data/maps/PalletTown_Frlg/scripts.pory"
	playse SE_PIN
# 193 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
# 194 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 195 "data/maps/PalletTown_Frlg/scripts.pory"
	delay 30
# 196 "data/maps/PalletTown_Frlg/scripts.pory"
	addobject LOCALID_PALLET_PROF_OAK
# 197 "data/maps/PalletTown_Frlg/scripts.pory"
	call_if_eq VAR_TEMP_1, 0, PalletTown_EventScript_OakEnterLeft
# 198 "data/maps/PalletTown_Frlg/scripts.pory"
	call_if_eq VAR_TEMP_1, 1, PalletTown_EventScript_OakEnterRight
# 199 "data/maps/PalletTown_Frlg/scripts.pory"
	delay 30
# 200 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_OakGrassUnsafeNeedMon
# 201 "data/maps/PalletTown_Frlg/scripts.pory"
	closemessage
# 202 "data/maps/PalletTown_Frlg/scripts.pory"
	delay 30
# 203 "data/maps/PalletTown_Frlg/scripts.pory"
	call_if_eq VAR_TEMP_1, 0, PalletTown_EventScript_OakLeadPlayerToLabLeft
# 204 "data/maps/PalletTown_Frlg/scripts.pory"
	call_if_eq VAR_TEMP_1, 1, PalletTown_EventScript_OakLeadPlayerToLabRight
# 205 "data/maps/PalletTown_Frlg/scripts.pory"
	opendoor 16, 13
# 206 "data/maps/PalletTown_Frlg/scripts.pory"
	waitdooranim
# 207 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_PROF_OAK, PalletTown_Movement_OakEnterLab
# 208 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, PalletTown_Movement_PlayerEnterLab
# 209 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 210 "data/maps/PalletTown_Frlg/scripts.pory"
	closedoor 16, 13
# 211 "data/maps/PalletTown_Frlg/scripts.pory"
	waitdooranim
# 212 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 1
# 213 "data/maps/PalletTown_Frlg/scripts.pory"
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
# 214 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 1
# 215 "data/maps/PalletTown_Frlg/scripts.pory"
	setflag FLAG_HIDE_OAK_IN_PALLET_TOWN
# 216 "data/maps/PalletTown_Frlg/scripts.pory"
	setflag FLAG_DONT_TRANSITION_MUSIC
# 217 "data/maps/PalletTown_Frlg/scripts.pory"
	warp MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6, 12
# 218 "data/maps/PalletTown_Frlg/scripts.pory"
	waitstate
# 219 "data/maps/PalletTown_Frlg/scripts.pory"
	releaseall
# 220 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 221 "data/maps/PalletTown_Frlg/scripts.pory"

# 222 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_OakEnterLeft::
# 223 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_PROF_OAK, PalletTown_Movement_OakEnterLeft
# 224 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 225 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 226 "data/maps/PalletTown_Frlg/scripts.pory"

# 227 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_OakEnterRight::
# 228 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_PROF_OAK, PalletTown_Movement_OakEnterRight
# 229 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 230 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 231 "data/maps/PalletTown_Frlg/scripts.pory"

# 232 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_OakLeadPlayerToLabLeft::
# 233 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_PROF_OAK, PalletTown_Movement_OakWalkToLabLeft
# 234 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, PalletTown_Movement_PlayerWalkToLabLeft
# 235 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 236 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 237 "data/maps/PalletTown_Frlg/scripts.pory"

# 238 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_OakLeadPlayerToLabRight::
# 239 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_PROF_OAK, PalletTown_Movement_OakWalkToLabRight
# 240 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, PalletTown_Movement_PlayerWalkToLabRight
# 241 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 242 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 243 "data/maps/PalletTown_Frlg/scripts.pory"

# 244 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_OakEnterLeft::
# 245 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 246 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 247 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 248 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 249 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 250 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 251 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 252 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 253 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 254 "data/maps/PalletTown_Frlg/scripts.pory"

# 255 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_OakEnterRight::
# 256 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 257 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 258 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 259 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 260 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 261 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 262 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 263 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 264 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 265 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 266 "data/maps/PalletTown_Frlg/scripts.pory"

# 267 "data/maps/PalletTown_Frlg/scripts.pory"
	.macro walk_to_lab
# 268 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 269 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 270 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 271 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 272 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 273 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 274 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 275 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 276 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 277 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 278 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 279 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 280 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 281 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 282 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 283 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 284 "data/maps/PalletTown_Frlg/scripts.pory"
	.endm
# 285 "data/maps/PalletTown_Frlg/scripts.pory"

# 286 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_OakWalkToLabLeft::
# 287 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 288 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_to_lab
# 289 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 290 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_in_place_faster_up
# 291 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 292 "data/maps/PalletTown_Frlg/scripts.pory"

# 293 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_OakWalkToLabRight::
# 294 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 295 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 296 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_to_lab
# 297 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 298 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_in_place_faster_up
# 299 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 300 "data/maps/PalletTown_Frlg/scripts.pory"

# 301 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_OakEnterLab::
# 302 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 303 "data/maps/PalletTown_Frlg/scripts.pory"
	set_invisible
# 304 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 305 "data/maps/PalletTown_Frlg/scripts.pory"

# 306 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_PlayerWalkToLabLeft::
# 307 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 308 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 309 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_to_lab
# 310 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 311 "data/maps/PalletTown_Frlg/scripts.pory"

# 312 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_PlayerWalkToLabRight::
# 313 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 314 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_down
# 315 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 316 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_to_lab
# 317 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 318 "data/maps/PalletTown_Frlg/scripts.pory"

# 319 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_PlayerEnterLab::
# 320 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 321 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_up
# 322 "data/maps/PalletTown_Frlg/scripts.pory"
	set_invisible
# 323 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 324 "data/maps/PalletTown_Frlg/scripts.pory"

# 325 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SignLady::
# 326 "data/maps/PalletTown_Frlg/scripts.pory"
	lock
# 327 "data/maps/PalletTown_Frlg/scripts.pory"
	goto_if_eq VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 2, PalletTown_EventScript_SignLadyDone
# 328 "data/maps/PalletTown_Frlg/scripts.pory"
	goto_if_eq VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 1, PalletTown_EventScript_SignLadyJustShowedSign
# 329 "data/maps/PalletTown_Frlg/scripts.pory"
	goto_if_eq SIGN_LADY_READY, TRUE, PalletTown_EventScript_SignLadyStartShowSign
# 330 "data/maps/PalletTown_Frlg/scripts.pory"
	goto_if_set FLAG_TEMP_2, PalletTown_EventScript_SignLadyGoReadSign
# 331 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_HmmIsThatRight
# 332 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, Common_Movement_FacePlayer
# 333 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 334 "data/maps/PalletTown_Frlg/scripts.pory"
	playse SE_PIN
# 335 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, Common_Movement_ExclamationMark
# 336 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 337 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, Common_Movement_Delay48
# 338 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 339 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_OhLookLook
# 340 "data/maps/PalletTown_Frlg/scripts.pory"
	closemessage
# 341 "data/maps/PalletTown_Frlg/scripts.pory"
	call_if_eq VAR_FACING, DIR_EAST, PalletTown_EventScript_SignLadyMoveOutOfWayRight
# 342 "data/maps/PalletTown_Frlg/scripts.pory"
	call_if_ne VAR_FACING, DIR_EAST, PalletTown_EventScript_SignLadyMoveOutOfWayLeft
# 343 "data/maps/PalletTown_Frlg/scripts.pory"
	copyobjectxytoperm LOCALID_PALLET_SIGN_LADY
# 344 "data/maps/PalletTown_Frlg/scripts.pory"
	setflag FLAG_TEMP_2
# 345 "data/maps/PalletTown_Frlg/scripts.pory"
	release
# 346 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 347 "data/maps/PalletTown_Frlg/scripts.pory"

# 348 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SignLadyMoveOutOfWayRight::
# 349 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, PalletTown_Movement_SignLadyMoveOutOfWayRight
# 350 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 351 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 352 "data/maps/PalletTown_Frlg/scripts.pory"

# 353 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SignLadyMoveOutOfWayLeft::
# 354 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, PalletTown_Movement_SignLadyMoveOutOfWayLeft
# 355 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 356 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 357 "data/maps/PalletTown_Frlg/scripts.pory"

# 358 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SignLadyDone::
# 359 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, Common_Movement_FacePlayer
# 360 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 361 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_RaisingMonsToo
# 362 "data/maps/PalletTown_Frlg/scripts.pory"
	release
# 363 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 364 "data/maps/PalletTown_Frlg/scripts.pory"

# 365 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SignLadyGoReadSign::
# 366 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, Common_Movement_FacePlayer
# 367 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 368 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_ReadItReadIt
# 369 "data/maps/PalletTown_Frlg/scripts.pory"
	release
# 370 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 371 "data/maps/PalletTown_Frlg/scripts.pory"

# 372 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SignLadyJustShowedSign::
# 373 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, Common_Movement_FacePlayer
# 374 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 375 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_SignsAreUsefulArentThey
# 376 "data/maps/PalletTown_Frlg/scripts.pory"
	release
# 377 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 378 "data/maps/PalletTown_Frlg/scripts.pory"

# 379 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_SignLadyMoveOutOfWayRight::
# 380 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_right
# 381 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_in_place_faster_left
# 382 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 383 "data/maps/PalletTown_Frlg/scripts.pory"

# 384 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Movement_SignLadyMoveOutOfWayLeft::
# 385 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_left
# 386 "data/maps/PalletTown_Frlg/scripts.pory"
	walk_in_place_faster_right
# 387 "data/maps/PalletTown_Frlg/scripts.pory"
	step_end
# 388 "data/maps/PalletTown_Frlg/scripts.pory"

# 389 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_FatMan::
# 390 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_CanStoreItemsAndMonsInPC, MSGBOX_NPC
# 391 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 392 "data/maps/PalletTown_Frlg/scripts.pory"

# 393 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_OaksLabSign::
# 394 "data/maps/PalletTown_Frlg/scripts.pory"
	lockall
# 395 "data/maps/PalletTown_Frlg/scripts.pory"
	famechecker FAMECHECKER_OAK, 0
# 396 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_OakPokemonResearchLab
# 397 "data/maps/PalletTown_Frlg/scripts.pory"
	releaseall
# 398 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 399 "data/maps/PalletTown_Frlg/scripts.pory"

# 400 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_PlayersHouseSign::
# 401 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_PlayersHouse, MSGBOX_SIGN
# 402 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 403 "data/maps/PalletTown_Frlg/scripts.pory"

# 404 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_RivalsHouseSign::
# 405 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_RivalsHouse, MSGBOX_SIGN
# 406 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 407 "data/maps/PalletTown_Frlg/scripts.pory"

# 408 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_TownSign::
# 409 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_TownSign, MSGBOX_SIGN
# 410 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 411 "data/maps/PalletTown_Frlg/scripts.pory"

# 412 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_TrainerTips::
# 413 "data/maps/PalletTown_Frlg/scripts.pory"
	lockall
# 414 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_PressStartToOpenMenu
# 415 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 1
# 416 "data/maps/PalletTown_Frlg/scripts.pory"
	releaseall
# 417 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 418 "data/maps/PalletTown_Frlg/scripts.pory"

# 419 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SignLadyTrigger::
# 420 "data/maps/PalletTown_Frlg/scripts.pory"
	lockall
# 421 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, Common_Movement_WalkInPlaceFasterRight
# 422 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
# 423 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 424 "data/maps/PalletTown_Frlg/scripts.pory"
	call PalletTown_EventScript_SignLadyShowSign
# 425 "data/maps/PalletTown_Frlg/scripts.pory"
	releaseall
# 426 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 427 "data/maps/PalletTown_Frlg/scripts.pory"

# 428 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SignLadyShowSign::
# 429 "data/maps/PalletTown_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_FEMALE
# 430 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_LookCopiedTrainerTipsSign
# 431 "data/maps/PalletTown_Frlg/scripts.pory"
	closemessage
# 432 "data/maps/PalletTown_Frlg/scripts.pory"
	delay 20
# 433 "data/maps/PalletTown_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_NEUTRAL
# 434 "data/maps/PalletTown_Frlg/scripts.pory"
	setflag FLAG_OPENED_START_MENU
# 435 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar VAR_MAP_SCENE_PALLET_TOWN_SIGN_LADY, 1
# 436 "data/maps/PalletTown_Frlg/scripts.pory"
	setvar SIGN_LADY_READY, FALSE
# 437 "data/maps/PalletTown_Frlg/scripts.pory"
	special SetWalkingIntoSignVars
# 438 "data/maps/PalletTown_Frlg/scripts.pory"
	special DisableMsgBoxWalkaway
# 439 "data/maps/PalletTown_Frlg/scripts.pory"
	signmsg
# 440 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_PressStartToOpenMenuCopy
# 441 "data/maps/PalletTown_Frlg/scripts.pory"
	normalmsg
# 442 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 443 "data/maps/PalletTown_Frlg/scripts.pory"

# 444 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_SignLadyStartShowSign::
# 445 "data/maps/PalletTown_Frlg/scripts.pory"
	applymovement LOCALID_PALLET_SIGN_LADY, Common_Movement_FacePlayer
# 446 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmovement 0
# 447 "data/maps/PalletTown_Frlg/scripts.pory"
	call PalletTown_EventScript_SignLadyShowSign
# 448 "data/maps/PalletTown_Frlg/scripts.pory"
	release
# 449 "data/maps/PalletTown_Frlg/scripts.pory"
	end
# 450 "data/maps/PalletTown_Frlg/scripts.pory"

# 451 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_Farmer::
# 452 "data/maps/PalletTown_Frlg/scripts.pory"
    lock
# 453 "data/maps/PalletTown_Frlg/scripts.pory"
    faceplayer
# 454 "data/maps/PalletTown_Frlg/scripts.pory"
    msgbox PalletTown_Text_Farmer
# 455 "data/maps/PalletTown_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_FARMER, Common_Movement_FaceOriginalDirection
# 456 "data/maps/PalletTown_Frlg/scripts.pory"
    waitmovement 0
# 457 "data/maps/PalletTown_Frlg/scripts.pory"
    release
# 458 "data/maps/PalletTown_Frlg/scripts.pory"
    end
# 459 "data/maps/PalletTown_Frlg/scripts.pory"

# 460 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_Houndour::
# 461 "data/maps/PalletTown_Frlg/scripts.pory"
    lock
# 462 "data/maps/PalletTown_Frlg/scripts.pory"
    faceplayer
# 463 "data/maps/PalletTown_Frlg/scripts.pory"
    call PalletTown_EventScript_DoHoundourCry
# 464 "data/maps/PalletTown_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_HOUNDOUR, Common_Movement_FaceOriginalDirection
# 465 "data/maps/PalletTown_Frlg/scripts.pory"
    waitmovement 0
# 466 "data/maps/PalletTown_Frlg/scripts.pory"
    release
# 467 "data/maps/PalletTown_Frlg/scripts.pory"
    end
# 468 "data/maps/PalletTown_Frlg/scripts.pory"

# 469 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_EventScript_DoHoundourCry::
# 470 "data/maps/PalletTown_Frlg/scripts.pory"
	waitse
# 471 "data/maps/PalletTown_Frlg/scripts.pory"
	playmoncry SPECIES_HOUNDOUR, CRY_MODE_NORMAL
# 472 "data/maps/PalletTown_Frlg/scripts.pory"
	msgbox PalletTown_Text_Houndour
# 473 "data/maps/PalletTown_Frlg/scripts.pory"
	waitmoncry
# 474 "data/maps/PalletTown_Frlg/scripts.pory"
	return
# 475 "data/maps/PalletTown_Frlg/scripts.pory"

# 476 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_OakDontGoOut::
# 477 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "OAK: Hey! Wait!\n"
# 478 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Don't go out!$"
# 479 "data/maps/PalletTown_Frlg/scripts.pory"

# 480 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_OakGrassUnsafeNeedMon::
# 481 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "OAK: It's unsafe!\n"
# 482 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Wild POKéMON live in tall grass!\p"
# 483 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "You need your own POKéMON for\n"
# 484 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "your protection.\p"
# 485 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "I know!\n"
# 486 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Here, come with me!$"
# 487 "data/maps/PalletTown_Frlg/scripts.pory"

# 488 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_RaisingMonsToo::
# 489 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "I'm raising POKéMON, too.\p"
# 490 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "When they get strong, they can\n"
# 491 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "protect me.$"
# 492 "data/maps/PalletTown_Frlg/scripts.pory"

# 493 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_CanStoreItemsAndMonsInPC::
# 494 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Technology is incredible!\p"
# 495 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "You can now store and recall items\n"
# 496 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "and POKéMON as data via PC.$"
# 497 "data/maps/PalletTown_Frlg/scripts.pory"

# 498 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_OakPokemonResearchLab::
# 499 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "OAK POKéMON RESEARCH LAB$"
# 500 "data/maps/PalletTown_Frlg/scripts.pory"

# 501 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_PlayersHouse::
# 502 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "{PLAYER}'s house$"
# 503 "data/maps/PalletTown_Frlg/scripts.pory"

# 504 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_RivalsHouse::
# 505 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "{RIVAL}'s house$"
# 506 "data/maps/PalletTown_Frlg/scripts.pory"

# 507 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_TownSign::
# 508 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "PALLET TOWN\n"
# 509 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Shades of your journey await!$"
# 510 "data/maps/PalletTown_Frlg/scripts.pory"

# 511 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_OakLetMeSeePokedex::
# 512 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "OAK: Ah, {PLAYER}!\n"
# 513 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "You're back, are you?\p"
# 514 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "How much have you filled in your\n"
# 515 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "POKéDEX?\p"
# 516 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "May I see it?\p"
# 517 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Let's see…$"
# 518 "data/maps/PalletTown_Frlg/scripts.pory"

# 519 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_CaughtXPuttingInHonestEffort::
# 520 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "You've caught {STR_VAR_2}…\p"
# 521 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Hm, it looks as if you're putting\n"
# 522 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "in an honest effort.\p"
# 523 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "When you manage to fill it some\n"
# 524 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "more, come show me, please.$"
# 525 "data/maps/PalletTown_Frlg/scripts.pory"

# 526 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_CaughtXImpressiveFollowMe::
# 527 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "You've caught… {STR_VAR_2}!?\n"
# 528 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Now, this is impressive!\p"
# 529 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "There's something I wanted to ask\n"
# 530 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "of you, {PLAYER}.\p"
# 531 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Come.\n"
# 532 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Follow me.$"
# 533 "data/maps/PalletTown_Frlg/scripts.pory"

# 534 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_OakYouEnjoyingTraveling::
# 535 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "OAK: Ah, {PLAYER}!\n"
# 536 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "You seem to be enjoying traveling.\p"
# 537 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Knowing you, {PLAYER}, I can easily\n"
# 538 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "imagine you going out to even more\l"
# 539 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "exotic locales.\p"
# 540 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Good for you, good for you.\n"
# 541 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Hohoho.$"
# 542 "data/maps/PalletTown_Frlg/scripts.pory"

# 543 "data/maps/PalletTown_Frlg/scripts.pory"
@ For the NPC in Pallet Town that talks about the Trainer Tips sign
# 544 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_HmmIsThatRight::
# 545 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Hmm…\n"
# 546 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Is that right…$"
# 547 "data/maps/PalletTown_Frlg/scripts.pory"

# 548 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_OhLookLook::
# 549 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Oh!\n"
# 550 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Look, look!$"
# 551 "data/maps/PalletTown_Frlg/scripts.pory"

# 552 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_ReadItReadIt::
# 553 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Read it, read it!$"
# 554 "data/maps/PalletTown_Frlg/scripts.pory"

# 555 "data/maps/PalletTown_Frlg/scripts.pory"
@ Used by sign
# 556 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_PressStartToOpenMenu::
# 557 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "TRAINER TIPS\p"
# 558 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Press START to open the MENU!$"
# 559 "data/maps/PalletTown_Frlg/scripts.pory"

# 560 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_SignsAreUsefulArentThey::
# 561 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Signs are useful, aren't they?$"
# 562 "data/maps/PalletTown_Frlg/scripts.pory"

# 563 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_LookCopiedTrainerTipsSign::
# 564 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Look, look!\p"
# 565 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "I copied what it said on one of\n"
# 566 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "those TRAINER TIPS signs!$"
# 567 "data/maps/PalletTown_Frlg/scripts.pory"

# 568 "data/maps/PalletTown_Frlg/scripts.pory"
@ Used by NPC
# 569 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_PressStartToOpenMenuCopy::
# 570 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "TRAINER TIPS!\p"
# 571 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Press START to open the MENU!$"
# 572 "data/maps/PalletTown_Frlg/scripts.pory"

# 573 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_Farmer::
# 574 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Mornin'.\p"
# 575 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "What am I doin'?\p"
# 576 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "I help out the Professor with\n"
# 577 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "raisin' the Tauros here.\p"
# 578 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "And in turn, he helps with\n"
# 579 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "what I need for my family.\p"
# 580 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Help out others, and they will\n"
# 581 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "help you out in return.$"
# 582 "data/maps/PalletTown_Frlg/scripts.pory"

# 583 "data/maps/PalletTown_Frlg/scripts.pory"
PalletTown_Text_Houndour::
# 584 "data/maps/PalletTown_Frlg/scripts.pory"
	.string "Rowf!$"
