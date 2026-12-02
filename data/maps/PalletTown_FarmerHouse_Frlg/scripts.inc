# 1 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
PalletTown_FarmerHouse_Frlg_MapScripts::
# 2 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .byte 0
# 3 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"

# 4 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
PalletTown_FarmerHouse_EventScript_Woman::
# 5 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    lock
# 6 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    faceplayer
# 7 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    msgbox PalletTown_FarmerHouse_Text_Woman
# 8 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_FARMER_WIFE, Common_Movement_FaceOriginalDirection
# 9 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    waitmovement 0
# 10 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    release
# 11 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    end
# 12 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"

# 13 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
PalletTown_FarmerHouse_EventScript_Boy::
# 14 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    lock
# 15 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    faceplayer
# 16 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    msgbox PalletTown_FarmerHouse_Text_Boy
# 17 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_FARMER_SON, Common_Movement_FaceOriginalDirection
# 18 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    waitmovement 0
# 19 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    release
# 20 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    end
# 21 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"

# 22 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
PalletTown_FarmerHouse_EventScript_Meowth::
# 23 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    lock
# 24 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    faceplayer
# 25 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    call PalletTown_FarmerHouse_EventScript_DoMeowthCry
# 26 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    applymovement LOCALID_PALLET_MEOWTH, Common_Movement_FaceOriginalDirection
# 27 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    waitmovement 0
# 28 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    release
# 29 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    end
# 30 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"

# 31 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
PalletTown_FarmerHouse_EventScript_DoMeowthCry::
# 32 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    waitse
# 33 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
# 34 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    msgbox PalletTown_FarmerHouse_Text_Meowth
# 35 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    waitmoncry
# 36 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    return
# 37 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"

# 38 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
PalletTown_FarmerHouse_Text_Woman::
# 39 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .string "Ah, {PLAYER}, good morning!\p"
# 40 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .string "Getting prepared for your\n"
# 41 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .string "adventure?\p"
# 42 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .string "Don't forget to rest every\n"
# 43 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .string "now and then, and don't\n"
# 44 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .string "push your Pokemon too hard.$"
# 45 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"

# 46 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
PalletTown_FarmerHouse_Text_Boy::
# 47 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .string "When I grow up, I'm gonna\n"
# 48 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .string "help raise Pokemon like my Pa!$"
# 49 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"

# 50 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
PalletTown_FarmerHouse_Text_Meowth::
# 51 "data/maps/PalletTown_FarmerHouse_Frlg/scripts.pory"
    .string "Mrrrrow?$"
