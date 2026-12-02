# 1 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Frlg_MapScripts::
# 2 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .byte 0
# 3 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 4 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Fatman::
# 5 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 6 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 7 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_PancakeMemories
# 8 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_OWNER, Common_Movement_FaceOriginalDirection
# 9 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 10 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 11 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 12 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 13 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Greedent::
# 14 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 15 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 16 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    call PalletTown_Cafe_EventScript_DoGreedentCry
# 17 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_GREEDENT, Common_Movement_FaceOriginalDirection
# 18 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 19 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 20 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 21 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 22 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_DoGreedentCry::
# 23 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	waitse
# 24 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	playmoncry SPECIES_GREEDENT, CRY_MODE_NORMAL
# 25 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	msgbox PalletTown_Cafe_Text_Greedent
# 26 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	waitmoncry
# 27 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	return
# 28 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 29 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Camper::
# 30 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 31 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 32 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Rangerintraining
# 33 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_CAMPER, Common_Movement_FaceOriginalDirection
# 34 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 35 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 36 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 37 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 38 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Lass::
# 39 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 40 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 41 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Date
# 42 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_LASS, Common_Movement_FaceOriginalDirection
# 43 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 44 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 45 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 46 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 47 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Youngster::
# 48 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 49 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 50 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Countryboring
# 51 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_YOUNGSTER, Common_Movement_FaceOriginalDirection
# 52 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 53 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 54 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 55 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 56 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Oldman::
# 57 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 58 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 59 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    checkplayergender
# 60 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    call_if_eq VAR_RESULT, MALE, PalletTown_Cafe_EventScript_OldManMemoriesMale
# 61 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    call_if_eq VAR_RESULT, FEMALE, PalletTown_Cafe_EventScript_OldManMemoriesFemale
# 62 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    closemessage
# 63 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_OLD_MAN_1, Common_Movement_FaceOriginalDirection
# 64 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 65 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 66 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 67 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 68 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_OldManMemoriesMale::
# 69 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Memoriesifboy
# 70 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    return
# 71 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 72 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_OldManMemoriesFemale::
# 73 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Memoriesifgirl
# 74 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    return
# 75 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 76 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Stoutland::
# 77 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 78 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 79 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    call PalletTown_Cafe_EventScript_DoStoutlandCry
# 80 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_STOUTLAND, Common_Movement_FaceOriginalDirection
# 81 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 82 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 83 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 84 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 85 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_DoStoutlandCry::
# 86 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	waitse
# 87 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	playmoncry SPECIES_STOUTLAND, CRY_MODE_NORMAL
# 88 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	msgbox PalletTown_Cafe_Text_Stoutland
# 89 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	waitmoncry
# 90 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	return
# 91 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 92 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Littlegirl::
# 93 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 94 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 95 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_VisitGrandpa
# 96 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_LITTLEGIRL, Common_Movement_FaceOriginalDirection
# 97 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 98 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 99 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 100 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 101 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Waiter::
# 102 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 103 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 104 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_WaiterText
# 105 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_WAITER, Common_Movement_FaceOriginalDirection
# 106 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 107 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 108 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 109 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 110 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Waitress::
# 111 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 112 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 113 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_WaitressText
# 114 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_WAITRESS, Common_Movement_FaceOriginalDirection
# 115 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 116 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 117 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 118 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 119 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_PancakeMemories::
# 120 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Why, if it isn't {PLAYER}!\p"
# 121 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "All grown up, and prepping\n"
# 122 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "for an adventure!\p"
# 123 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "I still remember when you\n"
# 124 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "would always ask for pancakes.\p"
# 125 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "I swear you would beat my\n"
# 126 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Greedent's record!$"
# 127 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 128 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Rangerintraining::
# 129 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "I'm resting here in town before I\n"
# 130 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "continue my training.\p"
# 131 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "I hope to be a ranger one day,\n"
# 132 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "protecting POKéMON from thieves.\p"
# 133 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Keep a sharp eye out for any\n"
# 134 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "suspicious people!$"
# 135 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 136 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Date::
# 137 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "My boyfriend is visiting me!\p"
# 138 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "It's a bit of a travel from\n"
# 139 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Viridian, but he's always careful!\p"
# 140 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "My sweetheart gets plenty of Repels\n"
# 141 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "just to visit me!$"
# 142 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 143 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Countryboring::
# 144 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "My girlfriend is awesome, but...\p"
# 145 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "The country is so boring!\p"
# 146 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "There's nothing to do, not like\n"
# 147 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "in Viridian City!\p"
# 148 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "At least my angel is here...$"
# 149 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 150 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Memoriesifboy::
# 151 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Ah, it's young {PLAYER}.\p"
# 152 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "On his way to becoming a\n"
# 153 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "trainer and all that.\p"
# 154 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Reminds me of my years with\n"
# 155 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Stoutland, old faithful friend.\p"
# 156 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Take care of your POKéMON, and\n"
# 157 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "never give up!$"
# 158 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 159 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Memoriesifgirl::
# 160 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Ah, it's young {PLAYER}.\p"
# 161 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "On her way to becoming a\n"
# 162 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "trainer and all that.\p"
# 163 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Reminds me of my years with\n"
# 164 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Stoutland, old faithful friend.\p"
# 165 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Take care of your POKéMON, and\n"
# 166 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "never give up!$"
# 167 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 168 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_VisitGrandpa::
# 169 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Grandpa always talks about\n"
# 170 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "how he was a great trainer.\p"
# 171 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "But I can't see it.\p"
# 172 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "He's so silly, and\n"
# 173 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "so is Stoudland!$"
# 174 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 175 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Greedent::
# 176 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Greedent: Chom-chomp!$"
# 177 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 178 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Stoutland::
# 179 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Stoutland: Aroo...$"
# 180 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 181 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_WaiterText::
# 182 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Hey, {PLAYER}!\n"
# 183 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "You'll be leaving soon!\p"
# 184 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Be sure to stop by\n"
# 185 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "and visit!$"
# 186 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 187 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_WaitressText::
# 188 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "...Good luck.\p"
# 189 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "What? I'm working.\p"
# 190 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Leave me alone.$"
