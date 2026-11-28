# 1 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_Frlg_MapScripts::
# 2 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.byte 0
# 3 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 4 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_EventScript_Mom::
# 5 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	lock
# 6 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	faceplayer
# 7 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	goto_if_set FLAG_BEAT_RIVAL_IN_OAKS_LAB, PalletTown_PlayersHouse_1F_EventScript_MomHeal
# 8 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	checkplayergender
# 9 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	call_if_eq VAR_RESULT, MALE, PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouMale
# 10 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	call_if_eq VAR_RESULT, FEMALE, PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouFemale
# 11 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	closemessage
# 12 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, Common_Movement_FaceOriginalDirection
# 13 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	waitmovement 0
# 14 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	release
# 15 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	end
# 16 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 17 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouMale::
# 18 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	msgbox PalletTown_PlayersHouse_1F_Text_AllBoysLeaveOakLookingForYou
# 19 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	return
# 20 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 21 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_EventScript_MomOakLookingForYouFemale::
# 22 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	msgbox PalletTown_PlayersHouse_1F_Text_AllGirlsLeaveOakLookingForYou
# 23 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	return
# 24 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 25 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_EventScript_MomHeal::
# 26 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	msgbox PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest
# 27 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	closemessage
# 28 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	call Common_EventScript_OutOfCenterPartyHeal
# 29 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	msgbox PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare
# 30 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	release
# 31 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	end
# 32 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 33 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
@ Displays special text if interacted with from side or back (which are normally inaccessible)
# 34 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_EventScript_TV::
# 35 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	lockall
# 36 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	goto_if_eq VAR_FACING, DIR_NORTH, PalletTown_PlayersHouse_1F_EventScript_TVScreen
# 37 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	msgbox PalletTown_PlayersHouse_1F_Text_OopsWrongSide
# 38 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	releaseall
# 39 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	end
# 40 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 41 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_EventScript_TVScreen::
# 42 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	checkplayergender
# 43 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	call_if_eq VAR_RESULT, MALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenMale
# 44 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	call_if_eq VAR_RESULT, FEMALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale
# 45 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	releaseall
# 46 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	end
# 47 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 48 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_EventScript_TVScreenMale::
# 49 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVFourBoysOnRailroad
# 50 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	return
# 51 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 52 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale::
# 53 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVGirlOnBrickRoad
# 54 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	return
# 55 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 56 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_Text_AllBoysLeaveOakLookingForYou::
# 57 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "MOM: …Right.\n"
# 58 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "All boys leave home someday.\l"
# 59 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "It said so on TV.\p"
# 60 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "Oh, yes. PROF. OAK, next door, was\n"
# 61 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "looking for you.$"
# 62 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 63 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_Text_AllGirlsLeaveOakLookingForYou::
# 64 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "MOM: …Right.\n"
# 65 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "All girls dream of traveling.\l"
# 66 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "It said so on TV.\p"
# 67 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "Oh, yes. PROF. OAK, next door, was\n"
# 68 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "looking for you.$"
# 69 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 70 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest::
# 71 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "MOM: {PLAYER}!\n"
# 72 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "You should take a quick rest.$"
# 73 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 74 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare::
# 75 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "MOM: Oh, good! You and your\n"
# 76 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "POKéMON are looking great.\l"
# 77 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "Take care now!$"
# 78 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 79 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_Text_MovieOnTVFourBoysOnRailroad::
# 80 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "There's a movie on TV.\n"
# 81 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "Four boys are walking on railroad\l"
# 82 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "tracks.\p"
# 83 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "…I better go, too.$"
# 84 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 85 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_Text_MovieOnTVGirlOnBrickRoad::
# 86 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "There's a movie on TV.\n"
# 87 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "A girl with her hair in pigtails is\l"
# 88 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "walking up a brick road.\p"
# 89 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "…I better go, too.$"
# 90 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"

# 91 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
PalletTown_PlayersHouse_1F_Text_OopsWrongSide::
# 92 "data/maps/PalletTown_PlayersHouse_1F_Frlg/scripts.pory"
	.string "Oops, wrong side…$"
