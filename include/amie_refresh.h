#ifndef GUARD_AMIE_REFRESH_H
#define GUARD_AMIE_REFRESH_H

#define AMIE_PET_SCORE_TARGET       600
#define AMIE_BAD_PET_SCORE_TARGET   -600

#define INTERACT_BUTTON A_BUTTON
#define EXIT_BUTTON     B_BUTTON
#define PKBLK_BUTTON    L_BUTTON

#define AMIE_MOVE_SPEED 1

#define BACK_TAP_COUNTER_RESET_FRAMES   32

#define TAG_MON         0x3000

#define TAG_HAND        0x2000
#define TAG_PKBL_ICON   0x2001
#define TAG_SWITCH_ICON 0x2002
#define TAG_EMOTE       0x2003
#define TAG_HAND_BURNED 0x2004
#define TAG_HAND_GOOP   0x2005
#define TAG_HAND_FROZEN 0x2006
#define TAG_HAND_SHOCK  0x2007
#define TAG_HAND_CUT    0x2008
#define TAG_EXIT_ICON   0x2009

#define TAG_PKBL_0      0x2120
#define TAG_PKBL_1      0x2121
#define TAG_PKBL_2      0x2122
#define TAG_PKBL_3      0x2123
#define TAG_PKBL_4      0x2124
#define TAG_PKBL_5      0x2125

#define HAND_ANIM_PETTING   1

#define NUM_DISPLAYED_PKBL  6

#define TAG_PARTY_AMIE      0x2032
#define TAG_SURPRISED       0x2033
#define TAG_MUSIC           0x2034

#define TAG_SELECTOR        0x2036
#define TAG_ARROW           0x2037

#define HAND_START_X    35
#define HAND_START_Y    55
#define HAND_OFFSET     16

#define PET_SE_DELAY    30

#define NUM_AMIE_PET_AREAS  5

#define AMIE_SLOT_NONE      6

struct AmieData
{
    u8 pokeblockSpriteIds[NUM_DISPLAYED_PKBL];
    u8 pokeblockListStart;
    u8 partySlot:3;
    u8 controlsPaused:1;
    u8 selectorPos:3;
    u8 padding1:1;
    u8 taskId;
    u8 monSpriteId;
    u8 monBackSpriteId;
    u8 handSpriteId;
    u8 pokeblockIconSpriteId;
    u8 exitIconSpriteId;
    u8 emoteBubbleSpriteId;
    u8 emoteSpriteId;
    u8 selectorSpriteId;
    u8 arrowLeftSpriteId;
    u8 arrowRightSpriteId;
    u8 injuredHandSpriteId;
    u8 isBiting:1;
    u8 isBiteFinished:1;
    u8 padding2:6;
};

enum AmieTaskStates
{
    AMIE_TASK_NORMAL,
    AMIE_TASK_BACK,
    AMIE_TASK_POKEBLOCK,
    AMIE_TASK_FEED
};

enum AmiePetZoneTypes
{
    PET_TYPE_NONE,
    PET_TYPE_BAD, 
    PET_TYPE_GOOD,
    PET_TYPE_BURN,
    PET_TYPE_GOOP,
    PET_TYPE_FREEZE,
    PET_TYPE_SHOCK,
    PET_TYPE_CUT
};

enum AmiePetZones
{
    PET_ZONES_BASIC,
    PET_ZONES_CHARMELEON,
    PET_ZONES_COUNT
};

enum AmieFeedZones
{
    FEED_ZONE_BASIC,
    FEED_ZONE_CHARMELEON,
    FEED_ZONES_COUNT
};

enum AmieMonAnimStates
{
    AMIE_STATE_NORMAL,
    AMIE_STATE_HAPPY,
    AMIE_STATE_ANGRY,
    AMIE_STATE_BITE
};

struct AmieZone
{
    enum AmiePetZoneTypes type;
    s16 leftX;
    s16 rightX;
    s16 topY;
    s16 bottomY;
};

extern EWRAM_DATA struct AmieData *gAmieData;

extern const struct AmieZone AmieRefreshPetZones[][NUM_AMIE_PET_AREAS];
extern const struct AmieZone AmieRefreshFeedZones[FEED_ZONES_COUNT];

void LoadAmiePartyMenuSprite(void);
void CB2_InitAmie(void);

#define amie_frame(ptr, frame, width, height) {.data = (u8 *)ptr + (width * height * frame * 64)/2, .size = (width * height * 64)/2}

#endif // GUARD_AMIE_REFRESH_H
