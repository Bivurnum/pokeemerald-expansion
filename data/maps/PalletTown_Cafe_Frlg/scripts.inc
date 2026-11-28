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
	textcolor NPC_TEXT_COLOR_NEUTRAL
# 24 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	waitse
# 25 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	playmoncry SPECIES_GREEDENT, CRY_MODE_NORMAL
# 26 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	msgbox PalletTown_Cafe_Text_Greedent
# 27 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	waitmoncry
# 28 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	call EventScript_RestorePrevTextColor
# 29 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	return
# 30 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 31 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 32 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Camper::
# 33 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 34 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 35 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Rangerintraining
# 36 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_CAMPER, Common_Movement_FaceOriginalDirection
# 37 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 38 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 39 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 40 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 41 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Lass::
# 42 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 43 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 44 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Date
# 45 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_LASS, Common_Movement_FaceOriginalDirection
# 46 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 47 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 48 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 49 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 50 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Youngster::
# 51 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 52 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 53 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Countryboring
# 54 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_YOUNGSTER, Common_Movement_FaceOriginalDirection
# 55 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 56 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 57 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 58 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 59 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Oldman::
# 60 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 61 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 62 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    checkplayergender
# 63 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    call_if_eq VAR_RESULT, MALE, PalletTown_Cafe_EventScript_OldManMemoriesMale
# 64 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    call_if_eq VAR_RESULT, FEMALE, PalletTown_Cafe_EventScript_OldManMemoriesFemale
# 65 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    closemessage
# 66 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_OLD_MAN_1, Common_Movement_FaceOriginalDirection
# 67 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 68 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 69 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 70 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 71 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_OldManMemoriesMale::
# 72 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Memoriesifboy
# 73 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    return
# 74 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 75 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_OldManMemoriesFemale::
# 76 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_Memoriesifgirl
# 77 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    return
# 78 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 79 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Stoutland::
# 80 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 81 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 82 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    call PalletTown_Cafe_EventScript_DoStoutlandCry
# 83 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_STOUTLAND, Common_Movement_FaceOriginalDirection
# 84 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 85 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 86 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 87 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 88 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_DoStoutlandCry::
# 89 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	textcolor NPC_TEXT_COLOR_NEUTRAL
# 90 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	waitse
# 91 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	playmoncry SPECIES_STOUTLAND, CRY_MODE_NORMAL
# 92 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	msgbox PalletTown_Cafe_Text_Stoutland
# 93 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	waitmoncry
# 94 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	call EventScript_RestorePrevTextColor
# 95 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
	return
# 96 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 97 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 98 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Littlegirl::
# 99 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 100 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 101 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_VisitGrandpa
# 102 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_LITTLEGIRL, Common_Movement_FaceOriginalDirection
# 103 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 104 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 105 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 106 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 107 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Waiter::
# 108 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 109 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 110 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_WaiterText
# 111 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_WAITER, Common_Movement_FaceOriginalDirection
# 112 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 113 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 114 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 115 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 116 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_EventScript_Waitress::
# 117 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    lock
# 118 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    faceplayer
# 119 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    msgbox PalletTown_Cafe_Text_WaitressText
# 120 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_CAFE_WAITRESS, Common_Movement_FaceOriginalDirection
# 121 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    waitmovement 0
# 122 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    release
# 123 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    end
# 124 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 125 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_PancakeMemories::
# 126 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Why, if it isn't {PLAYER}!\p"
# 127 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "All grown up, and prepping\n"
# 128 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "for an adventure!\p"
# 129 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "I still remember when you\n"
# 130 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "would always ask for pancakes.\p"
# 131 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "I swear you would beat my\n"
# 132 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Greedent's record!$"
# 133 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 134 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Rangerintraining::
# 135 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "I'm resting here in town before I\n"
# 136 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "continue my training.\p"
# 137 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "I hope to be a ranger one day,\n"
# 138 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "protecting POKéMON from thieves.\p"
# 139 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Keep a sharp eye out for any\n"
# 140 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "suspicious people!$"
# 141 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 142 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Date::
# 143 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "My boyfriend is visiting me!\p"
# 144 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "It's a bit of a travel from\n"
# 145 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Viridian, but he's always careful!\p"
# 146 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "My sweetheart gets plenty of Repels\n"
# 147 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "just to visit me!$"
# 148 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 149 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Countryboring::
# 150 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "My girlfriend is awesome, but...\p"
# 151 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "The country is so boring!\p"
# 152 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "There's nothing to do, not like\n"
# 153 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "in Viridian City!\p"
# 154 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "At least my angel is here...$"
# 155 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 156 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Memoriesifboy::
# 157 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Ah, it's young {PLAYER}.\p"
# 158 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "On his way to becoming a\n"
# 159 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "trainer and all that.\p"
# 160 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Reminds me of my years with\n"
# 161 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Stoutland, old faithful friend.\p"
# 162 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Take care of your POKéMON, and\n"
# 163 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "never give up!$"
# 164 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 165 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Memoriesifgirl::
# 166 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Ah, it's young {PLAYER}.\p"
# 167 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "On her way to becoming a\n"
# 168 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "trainer and all that.\p"
# 169 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Reminds me of my years with\n"
# 170 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Stoutland, old faithful friend.\p"
# 171 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Take care of your POKéMON, and\n"
# 172 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "never give up!$"
# 173 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 174 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_VisitGrandpa::
# 175 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Grandpa always talks about\n"
# 176 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "how he was a great trainer.\p"
# 177 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "But I can't see it.\p"
# 178 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "He's so silly, and\n"
# 179 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "so is Stoudland!$"
# 180 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 181 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Greedent::
# 182 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Greedent: Chom-chomp!$"
# 183 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 184 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_Stoutland::
# 185 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Stoutland: Aroo...$"
# 186 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 187 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_WaiterText::
# 188 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Hey, {PLAYER}!\n"
# 189 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "You'll be leaving soon!\p"
# 190 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Be sure to stop by\n"
# 191 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "and visit!$"
# 192 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"

# 193 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
PalletTown_Cafe_Text_WaitressText::
# 194 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "...Good luck.\p"
# 195 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "What? I'm working.\p"
# 196 "data/maps/PalletTown_Cafe_Frlg/scripts.pory"
    .string "Leave me alone.$"
