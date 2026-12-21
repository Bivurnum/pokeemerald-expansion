#include "global.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "math_util.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text_window.h"
#include "trainer_pokemon_sprites.h"
#include "text.h"
#include "window.h"
#include "constants/songs.h"
#include "constants/rgb.h"

void CB2_InitLickitungGame(void);
static void CreateGameSprites(void);
static void Task_LTGFadeIn(u8 taskId);
static void Task_LTGStart(u8 taskId);
static void Task_LTGMain(u8 taskId);
static void SpriteCB_Player(struct Sprite *sprite);
static void SpriteCB_CPU(struct Sprite *sprite);
static void SpriteCB_Plate(struct Sprite *sprite);
static void SpriteCB_Sushi(struct Sprite *sprite);
static void SpriteCB_Indicator(struct Sprite *sprite);
static void SpriteCB_Tongue(struct Sprite *sprite);
static void SpriteCB_Multiplier(struct Sprite *sprite);

static const u32 gLickitungBG_Tilemap[] = INCGFX_U32("graphics/lickitung_game/BG.bin", ".smolTM");
static const u32 gLickitungBG_Gfx[] = INCGFX_U32("graphics/lickitung_game/BG.png", ".4bpp.smol");
static const u16 gLickitungBG_Pal[] = INCGFX_U16("graphics/lickitung_game/BG.png", ".gbapal");

static const u32 gLickitungTableBG_Tilemap[] = INCGFX_U32("graphics/lickitung_game/table_BG.bin", ".smolTM");
static const u32 gLickitungTableBG_Gfx[] = INCGFX_U32("graphics/lickitung_game/table_BG.png", ".4bpp.smol");
static const u16 gLickitungTableBG_Pal[] = INCGFX_U16("graphics/lickitung_game/table_BG.png", ".gbapal");

static const u32 gInstructionsBG_Tilemap[] = INCGFX_U32("graphics/lickitung_game/instructions_BG.bin", ".smolTM");
static const u32 gInstructionsBG_Gfx[] = INCGFX_U32("graphics/lickitung_game/instructions_BG.png", ".4bpp.smol");
static const u16 gInstructionsBG_Pal[] = INCGFX_U16("graphics/lickitung_game/instructions_BG.png", ".gbapal");

static const u32 gDarkBG_Tilemap[] = INCGFX_U32("graphics/lickitung_game/dark_BG.bin", ".smolTM");
static const u32 gDarkBG_Gfx[] = INCGFX_U32("graphics/lickitung_game/dark_BG.png", ".4bpp.smol");
static const u16 gDarkBG_Pal[] = INCGFX_U16("graphics/lickitung_game/dark_BG.png", ".gbapal");

static const u32 sLickitung_Gfx[] = INCGFX_U32("graphics/lickitung_game/lickitung.png", ".4bpp");
static const u16 sLickitung_Pal[] = INCGFX_U16("graphics/lickitung_game/lickitung.png", ".gbapal");
static const u16 sGreen_Pal[] = INCGFX_U16("graphics/lickitung_game/green.pal", ".gbapal");

static const u32 sPlate_Gfx[] = INCGFX_U32("graphics/lickitung_game/plate.png", ".4bpp");

static const u32 sSushi1_Gfx[] = INCGFX_U32("graphics/lickitung_game/sushi1.png", ".4bpp");
static const u32 sSushi2_Gfx[] = INCGFX_U32("graphics/lickitung_game/sushi2.png", ".4bpp");
static const u32 sSushi3_Gfx[] = INCGFX_U32("graphics/lickitung_game/sushi3.png", ".4bpp");
static const u32 sSushi4_Gfx[] = INCGFX_U32("graphics/lickitung_game/sushi4.png", ".4bpp");
static const u32 sSushi5_Gfx[] = INCGFX_U32("graphics/lickitung_game/sushi5.png", ".4bpp");
static const u32 sSushi6_Gfx[] = INCGFX_U32("graphics/lickitung_game/sushi6.png", ".4bpp");
static const u32 sSushi7_Gfx[] = INCGFX_U32("graphics/lickitung_game/sushi7.png", ".4bpp");
static const u32 sSushi8_Gfx[] = INCGFX_U32("graphics/lickitung_game/sushi8.png", ".4bpp");
static const u16 sSushi_1_3_Pal[] = INCGFX_U16("graphics/lickitung_game/sushi1.png", ".gbapal");
static const u16 sSushi_2_4_Pal[] = INCGFX_U16("graphics/lickitung_game/sushi2.png", ".gbapal");
static const u16 sSushi_5_8_Pal[] = INCGFX_U16("graphics/lickitung_game/sushi5.png", ".gbapal");
static const u16 sSushi_6_7_Pal[] = INCGFX_U16("graphics/lickitung_game/sushi6.png", ".gbapal");

static const u32 s1P_Gfx[] = INCGFX_U32("graphics/lickitung_game/1p.png", ".4bpp");
static const u32 s2C_Gfx[] = INCGFX_U32("graphics/lickitung_game/2c.png", ".4bpp");
static const u32 s3C_Gfx[] = INCGFX_U32("graphics/lickitung_game/3c.png", ".4bpp");
static const u32 s4C_Gfx[] = INCGFX_U32("graphics/lickitung_game/4c.png", ".4bpp");
static const u16 sIndicators_Pal[] = INCGFX_U16("graphics/lickitung_game/1p.png", ".gbapal");

static const u32 sTongue_Gfx[] = INCGFX_U32("graphics/lickitung_game/tongue.png", ".4bpp");
static const u16 sTongue_Pal[] = INCGFX_U16("graphics/lickitung_game/tongue.png", ".gbapal");

static const u32 sScorePlates_Gfx[] = INCGFX_U32("graphics/lickitung_game/score_plates.png", ".4bpp");

static const u32 s1PBig_Gfx[] = INCGFX_U32("graphics/lickitung_game/1p_big.png", ".4bpp");
static const u32 s2CBig_Gfx[] = INCGFX_U32("graphics/lickitung_game/2c_big.png", ".4bpp");
static const u32 s3CBig_Gfx[] = INCGFX_U32("graphics/lickitung_game/3c_big.png", ".4bpp");
static const u32 s4CBig_Gfx[] = INCGFX_U32("graphics/lickitung_game/4c_big.png", ".4bpp");

static const u32 sMultiplier_Gfx[] = INCGFX_U32("graphics/lickitung_game/multiplier.png", ".4bpp");
static const u16 sMultiplier_Pal[] = INCGFX_U16("graphics/lickitung_game/multiplier.png", ".gbapal");

static const u32 s3_Gfx[] = INCGFX_U32("graphics/lickitung_game/3.png", ".4bpp");
static const u32 s2_Gfx[] = INCGFX_U32("graphics/lickitung_game/2.png", ".4bpp");
static const u32 s1_Gfx[] = INCGFX_U32("graphics/lickitung_game/1.png", ".4bpp");
static const u32 sGo_Gfx[] = INCGFX_U32("graphics/lickitung_game/go.png", ".4bpp");
static const u16 sGo_Pal[] = INCGFX_U16("graphics/lickitung_game/go.png", ".gbapal");

static const u32 sPaused_Gfx[] = INCGFX_U32("graphics/lickitung_game/paused.png", ".4bpp");

static const u32 sWins_Gfx[] = INCGFX_U32("graphics/lickitung_game/wins.png", ".4bpp");
static const u16 sWins_Pal[] = INCGFX_U16("graphics/lickitung_game/wins.png", ".gbapal");

static const u32 s1PBiggest_Gfx[] = INCGFX_U32("graphics/lickitung_game/1p_biggest.png", ".4bpp");
static const u32 s2CBiggest_Gfx[] = INCGFX_U32("graphics/lickitung_game/2c_biggest.png", ".4bpp");
static const u32 s3CBiggest_Gfx[] = INCGFX_U32("graphics/lickitung_game/3c_biggest.png", ".4bpp");
static const u32 s4CBiggest_Gfx[] = INCGFX_U32("graphics/lickitung_game/4c_biggest.png", ".4bpp");

static const u32 sMoney_Gfx[] = INCGFX_U32("graphics/lickitung_game/money.png", ".4bpp");

struct LickitungScore
{
    u16 total;
    u16 numPlates;
    u8 lastEatenType;
    u8 currentStreak;
};

struct LTGData
{
    struct LickitungScore scores[4];
    u8 lickitungSpriteIds[4];
    u8 plateSpriteIds[12];
    u8 scorePlateSpriteIds[4];
    u8 goPausedSpriteId;
    u8 gamePaused:1;
    u8 padding1:7;
};

EWRAM_DATA struct LTGData * sLTGData = NULL;

#define LTG_FRAME(ptr, frame, width, height) {.data = (u8 *)ptr + (width * height * frame * 64)/2, .size = (width * height * 64)/2}

#define TAG_LTG_P1          0x2000
#define TAG_LTG_P2          0x2001
#define TAG_LTG_P3          0x2002
#define TAG_LTG_P4          0x2003
#define TAG_LTG_SUSHI1      0x2004
#define TAG_LTG_SUSHI2      0x2005
#define TAG_LTG_SUSHI3      0x2006
#define TAG_LTG_SUSHI4      0x2007
#define TAG_LTG_INDICATORS  0x2008
#define TAG_LTG_TONGUE      0x2009
#define TAG_LTG_MULTIPLIER  0x200A
#define TAG_LTG_GO          0x200B
#define TAG_LTG_WINS        0x200C

#define HITBOX_RADIUS   12

#define NUM_PLATES              12
#define NUM_DIFF_SUSHI          8
#define MAX_NUM_SCORE_PLATES    40
#define SUSHI_RESPAWN_TIMER     350
#define COUNTDOWN_TIMER         60
#define GAME_TIMER              3600 // One minute

// Player movement directions
#define LTG_DIR_IDLE         0
#define LTG_DIR_DOWN         1
#define LTG_DIR_UP           2
#define LTG_DIR_LEFT         4
#define LTG_DIR_RIGHT        8
#define LTG_DIR_UP_LEFT      LTG_DIR_UP + LTG_DIR_LEFT
#define LTG_DIR_UP_RIGHT     LTG_DIR_UP + LTG_DIR_RIGHT
#define LTG_DIR_DOWN_LEFT    LTG_DIR_DOWN + LTG_DIR_LEFT
#define LTG_DIR_DOWN_RIGHT   LTG_DIR_DOWN + LTG_DIR_RIGHT

enum PlayerSpriteStates {
    IDLE,
    WALKING,
    LICKING
};

enum PlayerAnims {
    IDLE_DOWN,
    WALK_DOWN,
    IDLE_UP,
    WALK_UP,
    IDLE_LEFT,
    WALK_LEFT,
    IDLE_RIGHT,
    WALK_RIGHT,
    IDLE_DOWN_LEFT,
    WALK_DOWN_LEFT,
    IDLE_DOWN_RIGHT,
    WALK_DOWN_RIGHT,
    IDLE_UP_LEFT,
    WALK_UP_LEFT,
    IDLE_UP_RIGHT,
    WALK_UP_RIGHT,
    LICK_UP,
    LICK_DOWN,
    LICK_LEFT,
    LICK_RIGHT,
    LICK_DOWN_LEFT,
    LICK_DOWN_RIGHT,
    LICK_UP_LEFT,
    LICK_UP_RIGHT
};

enum SushiTypes {
    SUSHI_0,
    SUSHI_1,
    SUSHI_2,
    SUSHI_3,
    SUSHI_4,
    SUSHI_5,
    SUSHI_6,
    SUSHI_7,
    SUSHI_NONE
};

// Task data
#define tState      gTasks[taskId].data[0]
#define tCounter    gTasks[taskId].data[1]

// Sprite data
#define sSpriteState    sprite->data[0]
#define sDirection      sprite->data[1]
#define sCounter        sprite->data[2]
#define sLickitungId    sprite->data[3]
#define sPlateId        sprite->data[3]
#define sSushiPlateId   sprite->data[3]
#define sPlateSushiId   sprite->data[4]
#define sIndicatorId    sprite->data[4]
#define sTimer          sprite->data[5]
#define sSpriteId       sprite->data[6]
#define sSushiType      sprite->data[7]
#define sIsSpicy        sprite->data[7]

static const struct WindowTemplate sWindowTemplates[] =
{
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 11,
        .width = 5,
        .height = 2,
        .paletteNum = 14,
        .baseBlock = 0x0200
    },
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 6,
        .width = 5,
        .height = 2,
        .paletteNum = 14,
        .baseBlock = 0x0230
    },
    {
        .bg = 0,
        .tilemapLeft = 24,
        .tilemapTop = 6,
        .width = 5,
        .height = 2,
        .paletteNum = 14,
        .baseBlock = 0x0260
    },
    {
        .bg = 0,
        .tilemapLeft = 24,
        .tilemapTop = 11,
        .width = 5,
        .height = 2,
        .paletteNum = 14,
        .baseBlock = 0x0290
    },
    DUMMY_WIN_TEMPLATE,
};

static const struct BgTemplate sBgTemplates[4] =
{
    {
        .bg = 0,
        .charBaseIndex = 2,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 2,
        .mapBaseIndex = 10,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 0,
        .mapBaseIndex = 7,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 1,
        .mapBaseIndex = 6,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    },
};

static const struct SpriteFrameImage sPicTable_Lickitung[] =
{
    LTG_FRAME(sLickitung_Gfx, 0, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 1, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 2, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 3, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 4, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 5, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 6, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 7, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 8, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 9, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 10, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 11, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 12, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 13, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 14, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 15, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 16, 4, 4),
    LTG_FRAME(sLickitung_Gfx, 17, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Tongue[] =
{
    LTG_FRAME(sTongue_Gfx, 0, 4, 4),
    LTG_FRAME(sTongue_Gfx, 1, 4, 4),
    LTG_FRAME(sTongue_Gfx, 2, 4, 4),
    LTG_FRAME(sTongue_Gfx, 3, 4, 4),
    LTG_FRAME(sTongue_Gfx, 4, 4, 4),
    LTG_FRAME(sTongue_Gfx, 5, 4, 4),
    LTG_FRAME(sTongue_Gfx, 6, 4, 4),
    LTG_FRAME(sTongue_Gfx, 7, 4, 4),
    LTG_FRAME(sTongue_Gfx, 8, 4, 4),
    LTG_FRAME(sTongue_Gfx, 9, 4, 4),
};

static const struct SpriteFrameImage sPicTable_ScorePlates[] =
{
    LTG_FRAME(sScorePlates_Gfx, 0, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 1, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 2, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 3, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 4, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 5, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 6, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 7, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 8, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 9, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 10, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 11, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 12, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 13, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 14, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 15, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 16, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 17, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 18, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 19, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 20, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 21, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 22, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 23, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 24, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 25, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 26, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 27, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 28, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 29, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 30, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 31, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 32, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 33, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 34, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 35, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 36, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 37, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 38, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 39, 8, 4),
    LTG_FRAME(sScorePlates_Gfx, 40, 8, 4),
};

static const struct SpriteFrameImage sPicTable_Multiplier[] =
{
    LTG_FRAME(sMultiplier_Gfx, 0, 2, 2),
    LTG_FRAME(sMultiplier_Gfx, 1, 2, 2),
    LTG_FRAME(sMultiplier_Gfx, 2, 2, 2),
    LTG_FRAME(sMultiplier_Gfx, 3, 2, 2),
    LTG_FRAME(sMultiplier_Gfx, 4, 2, 2),
    LTG_FRAME(sMultiplier_Gfx, 5, 2, 2),
    LTG_FRAME(sMultiplier_Gfx, 6, 2, 2),
    LTG_FRAME(sMultiplier_Gfx, 7, 2, 2),
    LTG_FRAME(sMultiplier_Gfx, 8, 2, 2),
    LTG_FRAME(sMultiplier_Gfx, 9, 2, 2),
};

static const struct SpriteFrameImage sPicTable_Plate[] =
{
    LTG_FRAME(sPlate_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Sushi1[] =
{
    LTG_FRAME(sSushi1_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Sushi2[] =
{
    LTG_FRAME(sSushi2_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Sushi3[] =
{
    LTG_FRAME(sSushi3_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Sushi4[] =
{
    LTG_FRAME(sSushi4_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Sushi5[] =
{
    LTG_FRAME(sSushi5_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Sushi6[] =
{
    LTG_FRAME(sSushi6_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Sushi7[] =
{
    LTG_FRAME(sSushi7_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Sushi8[] =
{
    LTG_FRAME(sSushi8_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Indicator1P[] =
{
    LTG_FRAME(s1P_Gfx, 0, 2, 2),
};

static const struct SpriteFrameImage sPicTable_Indicator2C[] =
{
    LTG_FRAME(s2C_Gfx, 0, 2, 2),
};

static const struct SpriteFrameImage sPicTable_Indicator3C[] =
{
    LTG_FRAME(s3C_Gfx, 0, 2, 2),
};

static const struct SpriteFrameImage sPicTable_Indicator4C[] =
{
    LTG_FRAME(s4C_Gfx, 0, 2, 2),
};

static const struct SpriteFrameImage sPicTable_1PBig[] =
{
    LTG_FRAME(s1PBig_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_2CBig[] =
{
    LTG_FRAME(s2CBig_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_3CBig[] =
{
    LTG_FRAME(s3CBig_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_4CBig[] =
{
    LTG_FRAME(s4CBig_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_3[] =
{
    LTG_FRAME(s3_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_2[] =
{
    LTG_FRAME(s2_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_1[] =
{
    LTG_FRAME(s1_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Go[] =
{
    LTG_FRAME(sGo_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Paused[] =
{
    LTG_FRAME(sPaused_Gfx, 0, 8, 4),
};

static const struct SpriteFrameImage sPicTable_Wins[] =
{
    LTG_FRAME(sWins_Gfx, 0, 8, 4),
};

static const struct SpriteFrameImage sPicTable_1PBiggest[] =
{
    LTG_FRAME(s1PBiggest_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_2CBiggest[] =
{
    LTG_FRAME(s2CBiggest_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_3CBiggest[] =
{
    LTG_FRAME(s3CBiggest_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_4CBiggest[] =
{
    LTG_FRAME(s4CBiggest_Gfx, 0, 4, 4),
};

static const struct SpriteFrameImage sPicTable_Money[] =
{
    LTG_FRAME(sMoney_Gfx, 0, 2, 2),
};

static const union AnimCmd sAnim_Normal[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 16),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerIdleDown[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerWalkDown[] =
{
    ANIMCMD_FRAME(.imageValue = 5, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 0, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 5, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 0, .duration = 10),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_PlayerIdleUp[] =
{
    ANIMCMD_FRAME(.imageValue = 4, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerWalkUp[] =
{
    ANIMCMD_FRAME(.imageValue = 12, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 4, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 12, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 4, .duration = 10),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_PlayerIdleLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 2, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerWalkLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 8, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 9, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 10),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_PlayerIdleRight[] =
{
    ANIMCMD_FRAME(.imageValue = 2, .duration = 1, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerWalkRight[] =
{
    ANIMCMD_FRAME(.imageValue = 8, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 9, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 10, .hFlip = TRUE),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_PlayerIdleDownLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 1, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerWalkDownLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 6, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 7, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 10),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_PlayerIdleDownRight[] =
{
    ANIMCMD_FRAME(.imageValue = 1, .duration = 1, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerWalkDownRight[] =
{
    ANIMCMD_FRAME(.imageValue = 6, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 7, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 10, .hFlip = TRUE),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_PlayerIdleUpLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 3, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerWalkUpLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 10, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 11, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 10),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_PlayerIdleUpRight[] =
{
    ANIMCMD_FRAME(.imageValue = 3, .duration = 1, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerWalkUpRight[] =
{
    ANIMCMD_FRAME(.imageValue = 10, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 11, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 10, .hFlip = TRUE),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_PlayerLickUp[] =
{
    ANIMCMD_FRAME(.imageValue = 17, .duration = 60),
    ANIMCMD_FRAME(.imageValue = 4, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerLickDown[] =
{
    ANIMCMD_FRAME(.imageValue = 13, .duration = 60),
    ANIMCMD_FRAME(.imageValue = 0, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerLickLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 15, .duration = 60),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerLickRight[] =
{
    ANIMCMD_FRAME(.imageValue = 15, .duration = 60, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 1, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerLickDownLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 14, .duration = 60),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerLickDownRight[] =
{
    ANIMCMD_FRAME(.imageValue = 14, .duration = 60, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 1, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerLickUpLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 16, .duration = 60),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerLickUpRight[] =
{
    ANIMCMD_FRAME(.imageValue = 16, .duration = 60, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 1, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd * const sAnims_Lickitung[] =
{
    [IDLE_UP] = sAnim_PlayerIdleUp,
    [WALK_UP] = sAnim_PlayerWalkUp,
    [IDLE_DOWN] = sAnim_PlayerIdleDown,
    [WALK_DOWN] = sAnim_PlayerWalkDown,
    [IDLE_LEFT] = sAnim_PlayerIdleLeft,
    [WALK_LEFT] = sAnim_PlayerWalkLeft,
    [IDLE_RIGHT] = sAnim_PlayerIdleRight,
    [WALK_RIGHT] = sAnim_PlayerWalkRight,
    [IDLE_DOWN_LEFT] = sAnim_PlayerIdleDownLeft,
    [WALK_DOWN_LEFT] = sAnim_PlayerWalkDownLeft,
    [IDLE_DOWN_RIGHT] = sAnim_PlayerIdleDownRight,
    [WALK_DOWN_RIGHT] = sAnim_PlayerWalkDownRight,
    [IDLE_UP_LEFT] = sAnim_PlayerIdleUpLeft,
    [WALK_UP_LEFT] = sAnim_PlayerWalkUpLeft,
    [IDLE_UP_RIGHT] = sAnim_PlayerIdleUpRight,
    [WALK_UP_RIGHT] = sAnim_PlayerWalkUpRight,
    [LICK_UP] = sAnim_PlayerLickUp,
    [LICK_DOWN] = sAnim_PlayerLickDown,
    [LICK_LEFT] = sAnim_PlayerLickLeft,
    [LICK_RIGHT] = sAnim_PlayerLickRight,
    [LICK_DOWN_LEFT] = sAnim_PlayerLickDownLeft,
    [LICK_DOWN_RIGHT] = sAnim_PlayerLickDownRight,
    [LICK_UP_LEFT] = sAnim_PlayerLickUpLeft,
    [LICK_UP_RIGHT] = sAnim_PlayerLickUpRight,
};

static const union AnimCmd sAnim_TongueUp[] =
{
    ANIMCMD_FRAME(.imageValue = 2, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 30),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 10),
    ANIMCMD_END
};

static const union AnimCmd sAnim_TongueDown[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 30),
    ANIMCMD_FRAME(.imageValue = 0, .duration = 10),
    ANIMCMD_END
};

static const union AnimCmd sAnim_TongueLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 4, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 5, .duration = 30),
    ANIMCMD_FRAME(.imageValue = 4, .duration = 10),
    ANIMCMD_END
};

static const union AnimCmd sAnim_TongueRight[] =
{
    ANIMCMD_FRAME(.imageValue = 4, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 5, .duration = 30, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 4, .duration = 10, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_TongueUpLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 8, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 9, .duration = 30),
    ANIMCMD_FRAME(.imageValue = 8, .duration = 10),
    ANIMCMD_END
};

static const union AnimCmd sAnim_TongueUpRight[] =
{
    ANIMCMD_FRAME(.imageValue = 8, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 9, .duration = 30, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 8, .duration = 10, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_TongueDownLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 6, .duration = 10),
    ANIMCMD_FRAME(.imageValue = 7, .duration = 30),
    ANIMCMD_FRAME(.imageValue = 6, .duration = 10),
    ANIMCMD_END
};

static const union AnimCmd sAnim_TongueDownRight[] =
{
    ANIMCMD_FRAME(.imageValue = 6, .duration = 10, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 7, .duration = 30, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 6, .duration = 10, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd * const sAnims_Tongue[] =
{
    sAnim_TongueUp,
    sAnim_TongueDown,
    sAnim_TongueLeft,
    sAnim_TongueRight,
    sAnim_TongueDownLeft,
    sAnim_TongueDownRight,
    sAnim_TongueUpLeft,
    sAnim_TongueUpRight,
};

static const union AnimCmd * const sAnims_Plate[] =
{
    sAnim_Normal,
};

static const union AnimCmd * const sAnims_Sushi[] =
{
    sAnim_Normal,
};

static const union AnimCmd * const sAnims_Indicator[] =
{
    sAnim_Normal,
};

static const union AnimCmd * const sAnims_Go[] =
{
    sAnim_Normal,
};

static const union AnimCmd * const sAnims_Paused[] =
{
    sAnim_Normal,
};

static const union AnimCmd sAnim_ScorePlates0[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates1[] =
{
    ANIMCMD_FRAME(.imageValue = 1, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates2[] =
{
    ANIMCMD_FRAME(.imageValue = 2, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates3[] =
{
    ANIMCMD_FRAME(.imageValue = 3, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates4[] =
{
    ANIMCMD_FRAME(.imageValue = 4, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates5[] =
{
    ANIMCMD_FRAME(.imageValue = 5, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates6[] =
{
    ANIMCMD_FRAME(.imageValue = 6, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates7[] =
{
    ANIMCMD_FRAME(.imageValue = 7, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates8[] =
{
    ANIMCMD_FRAME(.imageValue = 8, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates9[] =
{
    ANIMCMD_FRAME(.imageValue = 9, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates10[] =
{
    ANIMCMD_FRAME(.imageValue = 10, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates11[] =
{
    ANIMCMD_FRAME(.imageValue = 11, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates12[] =
{
    ANIMCMD_FRAME(.imageValue = 12, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates13[] =
{
    ANIMCMD_FRAME(.imageValue = 13, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates14[] =
{
    ANIMCMD_FRAME(.imageValue = 14, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates15[] =
{
    ANIMCMD_FRAME(.imageValue = 15, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates16[] =
{
    ANIMCMD_FRAME(.imageValue = 16, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates17[] =
{
    ANIMCMD_FRAME(.imageValue = 17, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates18[] =
{
    ANIMCMD_FRAME(.imageValue = 18, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates19[] =
{
    ANIMCMD_FRAME(.imageValue = 19, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates20[] =
{
    ANIMCMD_FRAME(.imageValue = 20, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates21[] =
{
    ANIMCMD_FRAME(.imageValue = 21, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates22[] =
{
    ANIMCMD_FRAME(.imageValue = 22, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates23[] =
{
    ANIMCMD_FRAME(.imageValue = 23, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates24[] =
{
    ANIMCMD_FRAME(.imageValue = 24, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates25[] =
{
    ANIMCMD_FRAME(.imageValue = 25, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates26[] =
{
    ANIMCMD_FRAME(.imageValue = 26, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates27[] =
{
    ANIMCMD_FRAME(.imageValue = 27, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates28[] =
{
    ANIMCMD_FRAME(.imageValue = 28, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates29[] =
{
    ANIMCMD_FRAME(.imageValue = 29, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates30[] =
{
    ANIMCMD_FRAME(.imageValue = 30, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates31[] =
{
    ANIMCMD_FRAME(.imageValue = 31, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates32[] =
{
    ANIMCMD_FRAME(.imageValue = 32, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates33[] =
{
    ANIMCMD_FRAME(.imageValue = 33, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates34[] =
{
    ANIMCMD_FRAME(.imageValue = 34, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates35[] =
{
    ANIMCMD_FRAME(.imageValue = 35, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates36[] =
{
    ANIMCMD_FRAME(.imageValue = 36, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates37[] =
{
    ANIMCMD_FRAME(.imageValue = 37, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates38[] =
{
    ANIMCMD_FRAME(.imageValue = 38, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates39[] =
{
    ANIMCMD_FRAME(.imageValue = 39, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScorePlates40[] =
{
    ANIMCMD_FRAME(.imageValue = 40, .duration = 1),
    ANIMCMD_END
};

static const union AnimCmd * const sAnims_ScorePlates[] =
{
    sAnim_ScorePlates0,
    sAnim_ScorePlates1,
    sAnim_ScorePlates2,
    sAnim_ScorePlates3,
    sAnim_ScorePlates4,
    sAnim_ScorePlates5,
    sAnim_ScorePlates6,
    sAnim_ScorePlates7,
    sAnim_ScorePlates8,
    sAnim_ScorePlates9,
    sAnim_ScorePlates10,
    sAnim_ScorePlates11,
    sAnim_ScorePlates12,
    sAnim_ScorePlates13,
    sAnim_ScorePlates14,
    sAnim_ScorePlates15,
    sAnim_ScorePlates16,
    sAnim_ScorePlates17,
    sAnim_ScorePlates18,
    sAnim_ScorePlates19,
    sAnim_ScorePlates20,
    sAnim_ScorePlates21,
    sAnim_ScorePlates22,
    sAnim_ScorePlates23,
    sAnim_ScorePlates24,
    sAnim_ScorePlates25,
    sAnim_ScorePlates26,
    sAnim_ScorePlates27,
    sAnim_ScorePlates28,
    sAnim_ScorePlates29,
    sAnim_ScorePlates30,
    sAnim_ScorePlates31,
    sAnim_ScorePlates32,
    sAnim_ScorePlates33,
    sAnim_ScorePlates34,
    sAnim_ScorePlates35,
    sAnim_ScorePlates36,
    sAnim_ScorePlates37,
    sAnim_ScorePlates38,
    sAnim_ScorePlates39,
    sAnim_ScorePlates40,
};

static const union AnimCmd sAnim_Multiplier2x[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 30),
    ANIMCMD_FRAME(.imageValue = 0, .duration = 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Multiplier3x[] =
{
    ANIMCMD_FRAME(.imageValue = 1, .duration = 30),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Multiplier4x[] =
{
    ANIMCMD_FRAME(.imageValue = 2, .duration = 30),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Multiplier5x[] =
{
    ANIMCMD_FRAME(.imageValue = 3, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 4, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 5, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 6, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 7, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 8, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 9, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 4, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 5, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 6, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 7, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 8, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 9, .duration = 4),
    ANIMCMD_END
};

static const union AnimCmd * const sAnims_Multiplier[] =
{
    sAnim_Multiplier2x,
    sAnim_Multiplier3x,
    sAnim_Multiplier4x,
    sAnim_Multiplier5x,
};

static const union AffineAnimCmd sAffineAnim_SushiStart[] =
{
    AFFINEANIMCMD_FRAME(16, 16, 0, 0),
    AFFINEANIMCMD_FRAME(16, 16, 0, 15),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sAffineAnim_SushiShrink[] =
{
    AFFINEANIMCMD_FRAME(256, 256, 0, 0),
    AFFINEANIMCMD_FRAME(-10, -10, 0, 15),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sAffineAnims_Sushi[] =
{
    sAffineAnim_SushiStart,
    sAffineAnim_SushiShrink,
};

static const union AffineAnimCmd sAffineAnim_Go[] =
{
    AFFINEANIMCMD_FRAME(16, 16, 0, 0),
    AFFINEANIMCMD_FRAME(16, 16, 0, 15),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sAffineAnims_Go[] =
{
    sAffineAnim_Go,
};

static const struct OamData sOam_Lickitung =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 3,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_Tongue =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_Plate =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_Sushi =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_NORMAL,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_Indicator =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_ScorePlates =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_BigIndicators =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_Go =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_NORMAL,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_BiggestIndicators =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_Money =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_Lickitung1 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_P1,
    .oam = &sOam_Lickitung,
    .anims = sAnims_Lickitung,
    .images = sPicTable_Lickitung,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Player
};

static const struct SpriteTemplate sSpriteTemplate_Lickitung2 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_P2,
    .oam = &sOam_Lickitung,
    .anims = sAnims_Lickitung,
    .images = sPicTable_Lickitung,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_CPU
};

static const struct SpriteTemplate sSpriteTemplate_Lickitung3 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_P3,
    .oam = &sOam_Lickitung,
    .anims = sAnims_Lickitung,
    .images = sPicTable_Lickitung,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_CPU
};

static const struct SpriteTemplate sSpriteTemplate_Lickitung4 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_P4,
    .oam = &sOam_Lickitung,
    .anims = sAnims_Lickitung,
    .images = sPicTable_Lickitung,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_CPU
};

static const struct SpriteTemplate sSpriteTemplate_Tongue =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_TONGUE,
    .oam = &sOam_Tongue,
    .anims = sAnims_Tongue,
    .images = sPicTable_Tongue,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Tongue
};

static const struct SpriteTemplate sSpriteTemplate_Plate =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI4,
    .oam = &sOam_Plate,
    .anims = sAnims_Plate,
    .images = sPicTable_Plate,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Plate
};

static const struct SpriteTemplate sSpriteTemplate_Sushi1 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI1,
    .oam = &sOam_Sushi,
    .anims = sAnims_Sushi,
    .images = sPicTable_Sushi1,
    .affineAnims = sAffineAnims_Sushi,
    .callback = SpriteCB_Sushi
};

static const struct SpriteTemplate sSpriteTemplate_Sushi2 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI2,
    .oam = &sOam_Sushi,
    .anims = sAnims_Sushi,
    .images = sPicTable_Sushi2,
    .affineAnims = sAffineAnims_Sushi,
    .callback = SpriteCB_Sushi
};

static const struct SpriteTemplate sSpriteTemplate_Sushi3 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI1,
    .oam = &sOam_Sushi,
    .anims = sAnims_Sushi,
    .images = sPicTable_Sushi3,
    .affineAnims = sAffineAnims_Sushi,
    .callback = SpriteCB_Sushi
};

static const struct SpriteTemplate sSpriteTemplate_Sushi4 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI2,
    .oam = &sOam_Sushi,
    .anims = sAnims_Sushi,
    .images = sPicTable_Sushi4,
    .affineAnims = sAffineAnims_Sushi,
    .callback = SpriteCB_Sushi
};

static const struct SpriteTemplate sSpriteTemplate_Sushi5 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI3,
    .oam = &sOam_Sushi,
    .anims = sAnims_Sushi,
    .images = sPicTable_Sushi5,
    .affineAnims = sAffineAnims_Sushi,
    .callback = SpriteCB_Sushi
};

static const struct SpriteTemplate sSpriteTemplate_Sushi6 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI4,
    .oam = &sOam_Sushi,
    .anims = sAnims_Sushi,
    .images = sPicTable_Sushi6,
    .affineAnims = sAffineAnims_Sushi,
    .callback = SpriteCB_Sushi
};

static const struct SpriteTemplate sSpriteTemplate_Sushi7 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI4,
    .oam = &sOam_Sushi,
    .anims = sAnims_Sushi,
    .images = sPicTable_Sushi7,
    .affineAnims = sAffineAnims_Sushi,
    .callback = SpriteCB_Sushi
};

static const struct SpriteTemplate sSpriteTemplate_Sushi8 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI3,
    .oam = &sOam_Sushi,
    .anims = sAnims_Sushi,
    .images = sPicTable_Sushi8,
    .affineAnims = sAffineAnims_Sushi,
    .callback = SpriteCB_Sushi
};

static const struct SpriteTemplate sSpriteTemplate_Indicator1P =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_Indicator,
    .anims = sAnims_Indicator,
    .images = sPicTable_Indicator1P,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Indicator
};

static const struct SpriteTemplate sSpriteTemplate_Indicator2C =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_Indicator,
    .anims = sAnims_Indicator,
    .images = sPicTable_Indicator2C,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Indicator
};

static const struct SpriteTemplate sSpriteTemplate_Indicator3C =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_Indicator,
    .anims = sAnims_Indicator,
    .images = sPicTable_Indicator3C,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Indicator
};

static const struct SpriteTemplate sSpriteTemplate_Indicator4C =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_Indicator,
    .anims = sAnims_Indicator,
    .images = sPicTable_Indicator4C,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Indicator
};

static const struct SpriteTemplate sSpriteTemplate_ScorePlates =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_SUSHI4,
    .oam = &sOam_ScorePlates,
    .anims = sAnims_ScorePlates,
    .images = sPicTable_ScorePlates,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_1PBig =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_BigIndicators,
    .anims = sAnims_Indicator,
    .images = sPicTable_1PBig,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_2CBig =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_BigIndicators,
    .anims = sAnims_Indicator,
    .images = sPicTable_2CBig,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_3CBig =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_BigIndicators,
    .anims = sAnims_Indicator,
    .images = sPicTable_3CBig,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_4CBig =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_BigIndicators,
    .anims = sAnims_Indicator,
    .images = sPicTable_4CBig,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_Multiplier =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_MULTIPLIER,
    .oam = &sOam_Indicator,
    .anims = sAnims_Multiplier,
    .images = sPicTable_Multiplier,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Multiplier
};

static const struct SpriteTemplate sSpriteTemplate_3 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_GO,
    .oam = &sOam_Go,
    .anims = sAnims_Go,
    .images = sPicTable_3,
    .affineAnims = sAffineAnims_Go,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_2 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_GO,
    .oam = &sOam_Go,
    .anims = sAnims_Go,
    .images = sPicTable_2,
    .affineAnims = sAffineAnims_Go,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_1 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_GO,
    .oam = &sOam_Go,
    .anims = sAnims_Go,
    .images = sPicTable_1,
    .affineAnims = sAffineAnims_Go,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_Go =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_GO,
    .oam = &sOam_Go,
    .anims = sAnims_Go,
    .images = sPicTable_Go,
    .affineAnims = sAffineAnims_Go,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_Paused =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_GO,
    .oam = &sOam_ScorePlates,
    .anims = sAnims_Paused,
    .images = sPicTable_Paused,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_Wins =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_WINS,
    .oam = &sOam_ScorePlates,
    .anims = sAnims_Paused,
    .images = sPicTable_Wins,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_1PBiggest =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_BiggestIndicators,
    .anims = sAnims_Indicator,
    .images = sPicTable_1PBiggest,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_2CBiggest =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_BiggestIndicators,
    .anims = sAnims_Indicator,
    .images = sPicTable_2CBiggest,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_3CBiggest =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_BiggestIndicators,
    .anims = sAnims_Indicator,
    .images = sPicTable_3CBiggest,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_4CBiggest =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_BiggestIndicators,
    .anims = sAnims_Indicator,
    .images = sPicTable_4CBiggest,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_Money =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_LTG_INDICATORS,
    .oam = &sOam_Money,
    .anims = sAnims_Indicator,
    .images = sPicTable_Money,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpritePalette sSpritePalettes_LTG[] =
{
    {
        .data = sLickitung_Pal,
        .tag = TAG_LTG_P1
    },
    {
        .data = sLickitung_Pal,
        .tag = TAG_LTG_P2
    },
    {
        .data = sLickitung_Pal,
        .tag = TAG_LTG_P3
    },
    {
        .data = sLickitung_Pal,
        .tag = TAG_LTG_P4
    },
    {
        .data = sSushi_1_3_Pal,
        .tag = TAG_LTG_SUSHI1
    },
    {
        .data = sSushi_2_4_Pal,
        .tag = TAG_LTG_SUSHI2
    },
    {
        .data = sSushi_5_8_Pal,
        .tag = TAG_LTG_SUSHI3
    },
    {
        .data = sSushi_6_7_Pal,
        .tag = TAG_LTG_SUSHI4
    },
    {
        .data = sIndicators_Pal,
        .tag = TAG_LTG_INDICATORS
    },
    {
        .data = sLickitung_Pal,
        .tag = TAG_LTG_TONGUE
    },
    {
        .data = sMultiplier_Pal,
        .tag = TAG_LTG_MULTIPLIER
    },
    {
        .data = sGo_Pal,
        .tag = TAG_LTG_GO
    },
    {
        .data = sWins_Pal,
        .tag = TAG_LTG_WINS
    },
    {NULL},
};

static const struct SpritePalette sSpritePalettes_Green[] =
{
    {
        .data = sGreen_Pal,
        .tag = TAG_LTG_P1
    },
    {
        .data = sGreen_Pal,
        .tag = TAG_LTG_P2
    },
    {
        .data = sGreen_Pal,
        .tag = TAG_LTG_P3
    },
    {
        .data = sGreen_Pal,
        .tag = TAG_LTG_P4
    },
};

static void CB2_LTG(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_LTG(void)
{
    TransferPlttBuffer();
    LoadOam();
    ProcessSpriteCopyRequests();
}

void Script_StartLickitungGame(void)
{
    SetMainCallback2(CB2_InitLickitungGame);
}

void CB2_InitLickitungGame(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
        SetVBlankCallback(NULL);
        gMain.state++;
        break;
    case 1:
        // Reset and init BGs
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ChangeBgX(2, 0, BG_COORD_SET);
        ChangeBgY(2, 0, BG_COORD_SET);
        ChangeBgX(3, 0, BG_COORD_SET);
        ChangeBgY(3, 0, BG_COORD_SET);
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        gMain.state++;
        break;
    case 2:
        // Reset some stuff
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetAllPicSprites();
        gMain.state++;
        break;
    case 3:
        // Load BG tiles and tilemaps
        DecompressDataWithHeaderVram(gLickitungBG_Gfx, (void *)(BG_CHAR_ADDR(1)));
        DecompressDataWithHeaderVram(gLickitungBG_Tilemap, (u16*) BG_SCREEN_ADDR(6));

        DecompressDataWithHeaderVram(gLickitungTableBG_Gfx, (void *)(BG_CHAR_ADDR(0)));
        DecompressDataWithHeaderVram(gLickitungTableBG_Tilemap, (u16*) BG_SCREEN_ADDR(7));

        DecompressDataWithHeaderVram(gInstructionsBG_Gfx, (void *)(BG_CHAR_ADDR(2)));
        DecompressDataWithHeaderVram(gInstructionsBG_Tilemap, (u16*) BG_SCREEN_ADDR(10));
        gMain.state++;
        break;
    case 4:
        // Load BG palettes
        LoadPalette(gLickitungBG_Pal, BG_PLTT_ID(0), 5 * PLTT_SIZE_4BPP);
        LoadPalette(gInstructionsBG_Pal, BG_PLTT_ID(5), 8 * PLTT_SIZE_4BPP);
        LoadUserWindowBorderGfx(0, 0x2A8, BG_PLTT_ID(13));
        LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(14), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 5:
        sLTGData = AllocZeroed(sizeof(struct LTGData));
        if (sLTGData == NULL)
        {
            SetMainCallback2(CB2_ReturnToFieldContinueScript);
            return;
        }

        sLTGData->gamePaused = TRUE;
        for (u32 i = 0; i < 4; i++)
            sLTGData->scores[i].lastEatenType = SUSHI_NONE;

        ShowBg(1);
        ShowBg(2);
        ShowBg(3);
        gMain.state++;
        break;
    case 6:
        // Load sprite palettes and create sprites
        LoadSpritePalettes(sSpritePalettes_LTG);
        CreateGameSprites();
        gMain.state++;
        break;
    case 7:
        // Start fade in
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        PlayBGM(MUS_TRICK_HOUSE);
        CreateTask(Task_LTGFadeIn, 0);
            
        SetVBlankCallback(VBlankCB_LTG);
        SetMainCallback2(CB2_LTG);
        break;
    }
}

static const s16 sPlateCoords[NUM_PLATES][3] =
{
    [0] = { 120,  18, LTG_DIR_LEFT },
    [1] = {  84,  18, LTG_DIR_DOWN_LEFT },
    [2] = {  58,  44, LTG_DIR_DOWN_LEFT },
    [3] = {  44,  76, LTG_DIR_DOWN },
    [4] = {  58, 108, LTG_DIR_DOWN_RIGHT },
    [5] = {  84, 134, LTG_DIR_RIGHT },
    [6] = { 120, 134, LTG_DIR_RIGHT },
    [7] = { 156, 134, LTG_DIR_UP_RIGHT },
    [8] = { 182, 108, LTG_DIR_UP_RIGHT },
    [9] = { 196,  76, LTG_DIR_UP },
    [10]= { 182,  44, LTG_DIR_UP_LEFT },
    [11]= { 156,  18, LTG_DIR_LEFT }
};

static void CreateGameSprites(void)
{
    struct Sprite* sprite;

    sLTGData->scorePlateSpriteIds[0] = CreateSprite(&sSpriteTemplate_ScorePlates, 32, 144, 1);
    sLTGData->scorePlateSpriteIds[1] = CreateSprite(&sSpriteTemplate_ScorePlates, 32, 16, 1);
    sLTGData->scorePlateSpriteIds[2] = CreateSprite(&sSpriteTemplate_ScorePlates, 208, 16, 1);
    gSprites[sLTGData->scorePlateSpriteIds[2]].hFlip = TRUE;
    sLTGData->scorePlateSpriteIds[3] = CreateSprite(&sSpriteTemplate_ScorePlates, 208, 144, 1);
    gSprites[sLTGData->scorePlateSpriteIds[3]].hFlip = TRUE;

    sLTGData->lickitungSpriteIds[0] = CreateSprite(&sSpriteTemplate_Lickitung1, 90, 100, 1);
    sprite = &gSprites[sLTGData->lickitungSpriteIds[0]];
    sLickitungId = 0;
    sIndicatorId = CreateSprite(&sSpriteTemplate_Indicator1P, sprite->x, sprite->y - 18, 0);
    sprite = &gSprites[sIndicatorId];
    sLickitungId = sLTGData->lickitungSpriteIds[0];

    sLTGData->lickitungSpriteIds[1] = CreateSprite(&sSpriteTemplate_Lickitung2, 90, 60, 1);
    sprite = &gSprites[sLTGData->lickitungSpriteIds[1]];
    sLickitungId = 1;
    sIndicatorId = CreateSprite(&sSpriteTemplate_Indicator2C, sprite->x, sprite->y - 18, 0);
    sprite = &gSprites[sIndicatorId];
    sLickitungId = sLTGData->lickitungSpriteIds[1];

    sLTGData->lickitungSpriteIds[2] = CreateSprite(&sSpriteTemplate_Lickitung3, 150, 60, 1);
    sprite = &gSprites[sLTGData->lickitungSpriteIds[2]];
    sLickitungId = 2;
    sIndicatorId = CreateSprite(&sSpriteTemplate_Indicator3C, sprite->x, sprite->y - 18, 0);
    sprite = &gSprites[sIndicatorId];
    sLickitungId = sLTGData->lickitungSpriteIds[2];

    sLTGData->lickitungSpriteIds[3] = CreateSprite(&sSpriteTemplate_Lickitung4, 150, 100, 1);
    sprite = &gSprites[sLTGData->lickitungSpriteIds[3]];
    sLickitungId = 3;
    sIndicatorId = CreateSprite(&sSpriteTemplate_Indicator4C, sprite->x, sprite->y - 18, 0);
    sprite = &gSprites[sIndicatorId];
    sLickitungId = sLTGData->lickitungSpriteIds[3];

    for (u32 i = 0; i < NUM_PLATES; i++)
    {
        u8 *plateIdPointer = &sLTGData->plateSpriteIds[i];

        *plateIdPointer = CreateSprite(&sSpriteTemplate_Plate, sPlateCoords[i][0], sPlateCoords[i][1], 2);
        sprite = &gSprites[*plateIdPointer];
        sTimer = SUSHI_RESPAWN_TIMER;
        sPlateId = i;
        sDirection = sPlateCoords[i][2];
    }
}

static u32 GetRandomSushiType(void)
{
    u32 random = Random() % 100;
    
    if (random < 30)
        return SUSHI_0;
    else if (random < 45)
        return SUSHI_1;
    else if (random < 55)
        return SUSHI_2;
    else if (random < 65)
        return SUSHI_3;
    else if (random < 75)
        return SUSHI_4;
    else if (random < 85)
        return SUSHI_5;
    else if (random < 95)
        return SUSHI_6;
    else
        return SUSHI_7;
}

static void CreateSushiSprites(void)
{
    struct Sprite* sprite;
    static const struct SpriteTemplate* sushiTemplate;
    u32 sushiSpriteId;

    for (u32 i = 0; i < NUM_PLATES; i++)
    {
        u8 *plateIdPointer = &sLTGData->plateSpriteIds[i];
        sprite = &gSprites[*plateIdPointer];
        u32 sushiType = GetRandomSushiType();

        switch(sushiType)
        {
        case SUSHI_0:
            sushiTemplate = &sSpriteTemplate_Sushi1;
            break;
        case SUSHI_1:
            sushiTemplate = &sSpriteTemplate_Sushi2;
            break;
        case SUSHI_2:
            sushiTemplate = &sSpriteTemplate_Sushi3;
            break;
        case SUSHI_3:
            sushiTemplate = &sSpriteTemplate_Sushi4;
            break;
        case SUSHI_4:
            sushiTemplate = &sSpriteTemplate_Sushi5;
            break;
        case SUSHI_5:
            sushiTemplate = &sSpriteTemplate_Sushi6;
            break;
        case SUSHI_6:
            sushiTemplate = &sSpriteTemplate_Sushi7;
            break;
        case SUSHI_7:
            sushiTemplate = &sSpriteTemplate_Sushi8;
            break;
        }

        sSushiType = sushiType;
        sushiSpriteId = CreateSprite(sushiTemplate, sprite->x, sprite->y, 1);
        sPlateSushiId = sushiSpriteId;
        sSpriteId = *plateIdPointer;
        sprite = &gSprites[sushiSpriteId];
        sSushiPlateId = *plateIdPointer;
    }
}

static void Task_LTGFadeIn(u8 taskId)
{
    //Wait for screen to finish fading in
    if (!gPaletteFade.active)
    {
        gTasks[taskId].func = Task_LTGStart;
    }
}

static void Task_LTGStart(u8 taskId)
{
    switch (tState)
    {
    case 0:
        if (JOY_NEW(A_BUTTON) || JOY_NEW(START_BUTTON))
        {
            HideBg(1);

            CreateSprite(&sSpriteTemplate_1PBig, 16, 113, 0);
            CreateSprite(&sSpriteTemplate_2CBig, 16, 41, 0);
            CreateSprite(&sSpriteTemplate_3CBig, 224, 41, 0);
            CreateSprite(&sSpriteTemplate_4CBig, 224, 113, 0);
            tState++;
        }
        break;
    case 1:
            sLTGData->goPausedSpriteId = CreateSprite(&sSpriteTemplate_3, 120, 80, 0);
            tState++;
        break;
    case 2:
        if (tCounter == 16)
        {
            PlaySE(SE_BALL_BOUNCE_1);
        }
        if (tCounter >= COUNTDOWN_TIMER)
        {
            FreeSpriteTiles(&gSprites[sLTGData->goPausedSpriteId]);
            FreeSpriteOamMatrix(&gSprites[sLTGData->goPausedSpriteId]);
            DestroySprite(&gSprites[sLTGData->goPausedSpriteId]);
            sLTGData->goPausedSpriteId = CreateSprite(&sSpriteTemplate_2, 120, 80, 0);
            tCounter = 0;
            tState++;
            return;
        }
        tCounter++;
        break;
    case 3:
        if (tCounter == 16)
        {
            PlaySE(SE_BALL_BOUNCE_1);
        }
        if (tCounter >= COUNTDOWN_TIMER)
        {
            FreeSpriteTiles(&gSprites[sLTGData->goPausedSpriteId]);
            FreeSpriteOamMatrix(&gSprites[sLTGData->goPausedSpriteId]);
            DestroySprite(&gSprites[sLTGData->goPausedSpriteId]);
            sLTGData->goPausedSpriteId = CreateSprite(&sSpriteTemplate_1, 120, 80, 0);
            tCounter = 0;
            tState++;
            return;
        }
        tCounter++;
        break;
    case 4:
        if (tCounter == 16)
        {
            PlaySE(SE_BALL_BOUNCE_1);
        }
        if (tCounter >= COUNTDOWN_TIMER)
        {
            FreeSpriteTiles(&gSprites[sLTGData->goPausedSpriteId]);
            FreeSpriteOamMatrix(&gSprites[sLTGData->goPausedSpriteId]);
            DestroySprite(&gSprites[sLTGData->goPausedSpriteId]);
            sLTGData->goPausedSpriteId = CreateSprite(&sSpriteTemplate_Go, 120, 80, 0);
            tCounter = 0;
            tState++;
            return;
        }
        tCounter++;
        break;
    case 5:
        if (tCounter == 16)
        {
            PlaySE(SE_PIN);
        }
        if (tCounter >= COUNTDOWN_TIMER)
        {
            FreeSpriteTiles(&gSprites[sLTGData->goPausedSpriteId]);
            FreeSpriteOamMatrix(&gSprites[sLTGData->goPausedSpriteId]);
            DestroySprite(&gSprites[sLTGData->goPausedSpriteId]);
            sLTGData->goPausedSpriteId = 0;
            CreateSushiSprites();
            sLTGData->gamePaused = FALSE;
            tCounter = 0;
            tState = 0;
            gTasks[taskId].func = Task_LTGMain;
            return;
        }
        tCounter++;
        break;
    }
}

static u32 CalculateHighestScore(void)
{
    u32 highestScore1, highestScore2;
            
    if (sLTGData->scores[0].total > sLTGData->scores[1].total)
        highestScore1 = 0;
    else
        highestScore1 = 1;

    if (sLTGData->scores[2].total > sLTGData->scores[3].total)
        highestScore2 = 2;
    else
        highestScore2 = 3;

    if (sLTGData->scores[highestScore1].total > sLTGData->scores[highestScore2].total)
        return highestScore1;
    else
        return highestScore2;
}

static void Task_LTGMain(u8 taskId)
{
    switch (tState)
    {
    case 0:
        if (JOY_NEW(START_BUTTON))
        {
            if (sLTGData->gamePaused)
            {
                FreeSpriteTiles(&gSprites[sLTGData->goPausedSpriteId]);
                FreeSpriteOamMatrix(&gSprites[sLTGData->goPausedSpriteId]);
                DestroySprite(&gSprites[sLTGData->goPausedSpriteId]);
                sLTGData->goPausedSpriteId = 0;
                sLTGData->gamePaused = FALSE;
            }
            else
            {
                sLTGData->goPausedSpriteId = CreateSprite(&sSpriteTemplate_Paused, 120, 80, 0);
                sLTGData->gamePaused = TRUE;
            }
        }

        if (tCounter == GAME_TIMER - 60 || tCounter == GAME_TIMER - 120 || tCounter == GAME_TIMER - 180)
            PlaySE(SE_BALL_BOUNCE_1);

        if (tCounter >= GAME_TIMER)
        {
            ShowBg(0);

            CreateSprite(&sSpriteTemplate_Money, 53, 44, 0);
            CreateSprite(&sSpriteTemplate_Money, 53, 84, 0);
            CreateSprite(&sSpriteTemplate_Money, 188, 44, 0);
            CreateSprite(&sSpriteTemplate_Money, 188, 84, 0);
            
            ConvertIntToDecimalStringN(gStringVar1, sLTGData->scores[0].total, STR_CONV_MODE_LEFT_ALIGN, 5);
            DrawStdFrameWithCustomTileAndPalette(0, FALSE, 0x2A8, 13);
            AddTextPrinterParameterized(0, FONT_NORMAL, gStringVar1, 0, 1, 0, NULL);
            
            ConvertIntToDecimalStringN(gStringVar2, sLTGData->scores[1].total, STR_CONV_MODE_LEFT_ALIGN, 5);
            DrawStdFrameWithCustomTileAndPalette(1, FALSE, 0x2A8, 13);
            AddTextPrinterParameterized(1, FONT_NORMAL, gStringVar2, 0, 1, 0, NULL);
            
            ConvertIntToDecimalStringN(gStringVar3, sLTGData->scores[2].total, STR_CONV_MODE_LEFT_ALIGN, 5);
            DrawStdFrameWithCustomTileAndPalette(2, FALSE, 0x2A8, 13);
            AddTextPrinterParameterized(2, FONT_NORMAL, gStringVar3, 0, 1, 0, NULL);
            
            ConvertIntToDecimalStringN(gStringVar4, sLTGData->scores[3].total, STR_CONV_MODE_LEFT_ALIGN, 5);
            DrawStdFrameWithCustomTileAndPalette(3, FALSE, 0x2A8, 13);
            AddTextPrinterParameterized(3, FONT_NORMAL, gStringVar4, 0, 1, 0, NULL);

            DecompressDataWithHeaderVram(gDarkBG_Gfx, (void *)(BG_CHAR_ADDR(2)));
            DecompressDataWithHeaderVram(gDarkBG_Tilemap, (u16*) BG_SCREEN_ADDR(10));
            LoadPalette(gDarkBG_Pal, BG_PLTT_ID(5), PLTT_SIZE_4BPP);
            SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND);
            SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(8, 8));
            SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_BG2_ON | DISPCNT_BG1_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP);
            ShowBg(1);

            ScheduleBgCopyTilemapToVram(0);
            PlaySE(SE_BANG);
            sLTGData->gamePaused = TRUE;
            tCounter = 0;
            tState++;
            return;
        }

        if (!sLTGData->gamePaused)
            tCounter++;

        break;
    case 1:
        if (tCounter >= 120)
        {
            u32 highestScore = CalculateHighestScore();

            if (highestScore == 0)
                PlayFanfare(MUS_SLOTS_WIN);
            else
                PlayFanfare(MUS_TOO_BAD);

            switch (highestScore)
            {
            case 0:
                CreateSprite(&sSpriteTemplate_1PBiggest, 88, 80, 0);
                break;
            case 1:
                CreateSprite(&sSpriteTemplate_2CBiggest, 88, 80, 0);
                break;
            case 2:
                CreateSprite(&sSpriteTemplate_3CBiggest, 88, 80, 0);
                break;
            case 3:
                CreateSprite(&sSpriteTemplate_4CBiggest, 88, 80, 0);
                break;
            }

            CreateSprite(&sSpriteTemplate_Wins, 138, 80, 0);

            tState++;
            return;
        }

        tCounter++;
        break;
    case 2:
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON) || JOY_NEW(START_BUTTON))
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            tState++;
            return;
        }
        break;
    case 3:
        if (!gPaletteFade.active)
        {
            PlayBGM(GetCurrLocationDefaultMusic());
            FreeAllWindowBuffers();
            SetMainCallback2(CB2_ReturnToFieldContinueScript);
            DestroyTask(taskId);
            return;
        }
        break;
    }
}

static u8 GetLickitungDirection(void)
{
    u8 direction = LTG_DIR_IDLE;

    if (JOY_HELD(DPAD_UP) || JOY_NEW(DPAD_UP))
        direction += LTG_DIR_UP;

    if (JOY_HELD(DPAD_DOWN) || JOY_NEW(DPAD_DOWN))
        direction += LTG_DIR_DOWN;

    if (JOY_HELD(DPAD_LEFT) || JOY_NEW(DPAD_LEFT))
        direction += LTG_DIR_LEFT;

    if (JOY_HELD(DPAD_RIGHT) || JOY_NEW(DPAD_RIGHT))
        direction += LTG_DIR_RIGHT;

    return direction;
}

static u8 GetRandomDirection(void)
{
    u8 direction = LTG_DIR_UP;
    switch (Random() % 8)
    {
    case 0:
        direction = LTG_DIR_DOWN;
        break;
    case 1:
        direction = LTG_DIR_LEFT;
        break;
    case 2:
        direction = LTG_DIR_RIGHT;
        break;
    case 3:
        direction = LTG_DIR_UP_LEFT;
        break;
    case 4:
        direction = LTG_DIR_UP_RIGHT;
        break;
    case 5:
        direction = LTG_DIR_DOWN_LEFT;
        break;
    case 6:
        direction = LTG_DIR_DOWN_RIGHT;
        break;
    }

    return direction;
}

static void TryChangePlayerSpriteAnim(struct Sprite* sprite, u8 newDirection)
{
    if (newDirection == LTG_DIR_IDLE)
    {
        u8 idleDirection;
        switch (sDirection)
        {
        case LTG_DIR_UP:
            idleDirection = IDLE_UP;
            break;
        case LTG_DIR_DOWN:
            idleDirection = IDLE_DOWN;
            break;
        case LTG_DIR_LEFT:
            idleDirection = IDLE_LEFT;
            break;
        case LTG_DIR_RIGHT:
            idleDirection = IDLE_RIGHT;
            break;
        case LTG_DIR_UP_LEFT:
            idleDirection = IDLE_UP_LEFT;
            break;
        case LTG_DIR_UP_RIGHT:
            idleDirection = IDLE_UP_RIGHT;
            break;
        case LTG_DIR_DOWN_LEFT:
            idleDirection = IDLE_DOWN_LEFT;
            break;
        case LTG_DIR_DOWN_RIGHT:
            idleDirection = IDLE_DOWN_RIGHT;
            break;
        default:
            idleDirection = IDLE_RIGHT;
            sSpriteState = IDLE;
            return;
        }
        StartSpriteAnim(sprite, idleDirection);
        sSpriteState = IDLE;
    }
    else
    {
        u8 walkDirection = 1;

        switch (newDirection)
        {
        case LTG_DIR_UP:
            walkDirection = WALK_UP;
            break;
        case LTG_DIR_DOWN:
            walkDirection = WALK_DOWN;
            break;
        case LTG_DIR_LEFT:
            walkDirection = WALK_LEFT;
            break;
        case LTG_DIR_RIGHT:
            walkDirection = WALK_RIGHT;
            break;
        case LTG_DIR_UP_LEFT:
            walkDirection = WALK_UP_LEFT;
            break;
        case LTG_DIR_UP_RIGHT:
            walkDirection = WALK_UP_RIGHT;
            break;
        case LTG_DIR_DOWN_LEFT:
            walkDirection = WALK_DOWN_LEFT;
            break;
        case LTG_DIR_DOWN_RIGHT:
            walkDirection = WALK_DOWN_RIGHT;
            break;
        }

        if (sSpriteState == WALKING)
        {
            sprite->animNum = walkDirection;
        }
        else
        {
            StartSpriteAnim(sprite, walkDirection);
            sSpriteState = WALKING;
        }
    }

    sDirection = newDirection;
}

static const u8 sIdleToLickAnimConvert[][2] =
{
    { IDLE_DOWN,       17 },
    { IDLE_UP,         14 },
    { IDLE_LEFT,       14 },
    { IDLE_RIGHT,      13 },
    { IDLE_DOWN_LEFT,  12 },
    { IDLE_DOWN_RIGHT, 11 },
    { IDLE_UP_LEFT,    10 },
    { IDLE_UP_RIGHT,    9 }
};

static const s8 sTonguePosOffsets[][2] =
{
    [LICK_UP]         = {   0, -24 },
    [LICK_DOWN]       = {   0,  10 },
    [LICK_LEFT]       = { -20,  -3 },
    [LICK_RIGHT]      = {  20,  -3 },
    [LICK_UP_LEFT]    = { -18, -20 },
    [LICK_UP_RIGHT]   = {  18, -20 },
    [LICK_DOWN_LEFT]  = { -16,   7 },
    [LICK_DOWN_RIGHT] = {  16,   7 },
};

#define sPLickitungSpriteId data[3]
#define sPSushiType         data[7]

static void TryStartLickAnim(struct Sprite* sprite)
{
    if (sIsSpicy)
        return;

    u8 lickAnim, spriteId;

    switch (sDirection)
    {
    case LTG_DIR_UP:
        lickAnim = LICK_UP;
        break;
    case LTG_DIR_DOWN:
        lickAnim = LICK_DOWN;
        break;
    case LTG_DIR_LEFT:
        lickAnim = LICK_LEFT;
        break;
    case LTG_DIR_RIGHT:
        lickAnim = LICK_RIGHT;
        break;
    case LTG_DIR_UP_LEFT:
        lickAnim = LICK_UP_LEFT;
        break;
    case LTG_DIR_UP_RIGHT:
        lickAnim = LICK_UP_RIGHT;
        break;
    case LTG_DIR_DOWN_LEFT:
        lickAnim = LICK_DOWN_LEFT;
        break;
    case LTG_DIR_DOWN_RIGHT:
        lickAnim = LICK_DOWN_RIGHT;
        break;
    case LTG_DIR_IDLE:
        u32 lickGap = 0;

        for (u32 i = 0; i < 8; i++)
        {
            if (sprite->animNum == sIdleToLickAnimConvert[i][0])
                lickGap = sIdleToLickAnimConvert[i][1];
        }

        lickAnim = sprite->animNum + lickGap;
        break;
    default:
        lickAnim = sprite->animNum;
    }
    
    spriteId = CreateSprite(&sSpriteTemplate_Tongue, sprite->x + sTonguePosOffsets[lickAnim][0], sprite->y + sTonguePosOffsets[lickAnim][1], 2);
    gSprites[spriteId].sPLickitungSpriteId = sLickitungId;
    gSprites[spriteId].sPSushiType = SUSHI_NONE;
    StartSpriteAnim(&gSprites[spriteId], lickAnim - LICK_UP);
    StartSpriteAnim(sprite, lickAnim);
    sSpriteState = LICKING;
}

static const s16 sLickZoneCoords[][4] =
{
    [0] = {  -7,  7, -10, 6 },
    [1] = {  -7,  7,  0, 16 },
    [2] = { -16,  3, -6,  8 },
    [3] = {  -3, 16, -6,  8 },
    [4] = { -12,  6, -5, 12 },
    [5] = {  -6, 12, -5, 12 },
    [6] = {  -11, 8, -9,  8 },
    [7] = {  -8, 11, -9,  8 }
};

#define sPDirection     data[1]
#define sPPlateSushiId  data[4]
#define sPSushiPlateId  data[4]

static void CheckForSushi(struct Sprite *sprite)
{
    s16 leftX = sprite->x + sLickZoneCoords[sprite->animNum][0];
    s16 rightX = sprite->x + sLickZoneCoords[sprite->animNum][1];
    s16 topY = sprite->y + sLickZoneCoords[sprite->animNum][2];
    s16 bottomY = sprite->y + sLickZoneCoords[sprite->animNum][3];

    for (u32 i = 0; i < NUM_PLATES; i++)
    {
        u8 plateSpriteId = sLTGData->plateSpriteIds[i];
        struct Sprite *plateSprite = &gSprites[plateSpriteId];

        if (plateSprite->sPPlateSushiId)
        {
            if (plateSprite->x >= leftX && plateSprite->x <= rightX)
            {
                if (plateSprite->y >= topY && plateSprite->y <= bottomY)
                {
                    StartSpriteAffineAnim(&gSprites[plateSprite->sPPlateSushiId], 1);
                    gSprites[plateSprite->sPPlateSushiId].sPDirection = sprite->animNum + LICK_UP;
                    sSushiType = plateSprite->sPSushiType;
                    plateSprite->sPSushiType = SUSHI_NONE;
                    plateSprite->sPPlateSushiId = 0;
                    return;
                }
            }
        }
    }
}

static const u16 sSushiScores[NUM_DIFF_SUSHI] =
{
    [SUSHI_0] =    20,
    [SUSHI_1] =    50,
    [SUSHI_2] =   150,
    [SUSHI_3] =   200,
    [SUSHI_4] =   250,
    [SUSHI_5] =   350,
    [SUSHI_6] =   600,
    [SUSHI_7] =  1000 
};

static const s16 sMultiplierPositions[][2] =
{
    [0] = {  24, 120 },
    [1] = {  24,  40 },
    [2] = { 216,  40 },
    [3] = { 216, 120 }
};

#define sPTimer     data[5]
#define sPIsSpicy   data[7]

static void TryApplySushiEffects(struct Sprite *sprite)
{
    u32 lickitungSpriteId = sLTGData->lickitungSpriteIds[sLickitungId];;
    u8 spriteId;
    u8 multiplier = 0;

    // Turn green
    if (sSushiType == SUSHI_0)
    {
        u32 palNum;

        switch (sLickitungId)
        {
        default:
        case 0:
            palNum = IndexOfSpritePaletteTag(TAG_LTG_P1);
            break;
        case 1:
            palNum = IndexOfSpritePaletteTag(TAG_LTG_P2);
            break;
        case 2:
            palNum = IndexOfSpritePaletteTag(TAG_LTG_P3);
            break;
        case 3:
            palNum = IndexOfSpritePaletteTag(TAG_LTG_P4);
            break;
        }

        LoadSpritePaletteInSlot(&sSpritePalettes_Green[sLickitungId], palNum);
        gSprites[lickitungSpriteId].sPTimer = 120;
        gSprites[lickitungSpriteId].sPIsSpicy = TRUE;
        PlaySE(SE_A);
    }

    if (sSushiType == sLTGData->scores[sLickitungId].lastEatenType)
    {
        sLTGData->scores[sLickitungId].currentStreak += 1;
        if (sLTGData->scores[sLickitungId].currentStreak > 4)
            sLTGData->scores[sLickitungId].currentStreak = 4;

        multiplier = sLTGData->scores[sLickitungId].currentStreak;
    }
    else
    {
        sLTGData->scores[sLickitungId].currentStreak = 0;
    }

    sLTGData->scores[sLickitungId].lastEatenType = sSushiType;
    if (multiplier > 0)
    {
        spriteId = CreateSprite(&sSpriteTemplate_Multiplier, sMultiplierPositions[sLickitungId][0], sMultiplierPositions[sLickitungId][1], 0);
        StartSpriteAnim(&gSprites[spriteId], multiplier - 1);
    }

    sLTGData->scores[sLickitungId].total += sSushiScores[sSushiType] * (multiplier + 1);
    sLTGData->scores[sLickitungId].numPlates++;
    if (sLTGData->scores[sLickitungId].numPlates > MAX_NUM_SCORE_PLATES)
        sLTGData->scores[sLickitungId].numPlates = MAX_NUM_SCORE_PLATES;

    StartSpriteAnim(&gSprites[sLTGData->scorePlateSpriteIds[sLickitungId]], sLTGData->scores[sLickitungId].numPlates);
    sSushiType = SUSHI_NONE;
}

static void ReturnToRegularColor(struct Sprite *sprite)
{
    u32 palNum;

    switch (sLickitungId)
    {
    default:
    case 0:
        palNum = IndexOfSpritePaletteTag(TAG_LTG_P1);
        break;
    case 1:
        palNum = IndexOfSpritePaletteTag(TAG_LTG_P2);
        break;
    case 2:
        palNum = IndexOfSpritePaletteTag(TAG_LTG_P3);
        break;
    case 3:
        palNum = IndexOfSpritePaletteTag(TAG_LTG_P4);
        break;
    }

    LoadSpritePaletteInSlot(&sSpritePalettes_LTG[sLickitungId], palNum);
}

enum DiagonalStarts
{
    LTG_BOTTOM_LEFT,
    LTG_TOP_LEFT,
    LTG_BOTTOM_RIGHT,
    LTG_TOP_RIGHT
};

#define DIAG_X              0
#define DIAG_Y              1

// Starts closest to Y center
static const s16 sDiagonalStarts[4][2] =
{
    [LTG_BOTTOM_LEFT] = { 73, 96 },
    [LTG_TOP_LEFT] = { 73, 63 },
    [LTG_BOTTOM_RIGHT] = { 166, 96 },
    [LTG_TOP_RIGHT] = { 166, 63 }
};

#define AREA_TOP            42
#define AREA_BOTTOM         119
#define AREA_LEFT           72
#define AREA_RIGHT          167
#define PIXELS_PER_DIAGONAL 23

#define MAX_WALKING_COUNTER 200
#define MAX_SPICY_COUNTER   10

static void SpriteCB_Player(struct Sprite *sprite)
{
    if (sLTGData->gamePaused)
    {
        sprite->animPaused = TRUE;
        return;
    }
    else
    {
        sprite->animPaused = FALSE;
    }

    if (sSpriteState == LICKING)
    {
        if (sprite->animEnded)
        {
            sSpriteState = IDLE;
            sDirection = LTG_DIR_IDLE;
        }
        else
        {
            return;
        }
    }

    if (sIsSpicy)
    {
        if (sTimer <= 0)
        {
            sIsSpicy = FALSE;
            ReturnToRegularColor(sprite);
        }
        sTimer--;
    }

    u8 newDirection = 0;
    
    if (!sIsSpicy)
        newDirection = GetLickitungDirection();
    else
        newDirection = sDirection;

    if (sIsSpicy && sSpriteState == IDLE)
    {
        newDirection = GetRandomDirection();
        sSpriteState = WALKING;
        TryChangePlayerSpriteAnim(sprite, newDirection);
        sCounter = 0;
    }

    if (sDirection != newDirection)
        TryChangePlayerSpriteAnim(sprite, newDirection);

    if (JOY_NEW(A_BUTTON))
    {
        TryStartLickAnim(sprite);
        return;
    }

    sCounter++;

    if (sIsSpicy && sCounter >= MAX_SPICY_COUNTER)
    {
        sSpriteState = IDLE;
        return;
    }

    if ((!sIsSpicy && (JOY_HELD(DPAD_DOWN) || JOY_NEW(DPAD_DOWN))) || (sIsSpicy && sDirection & LTG_DIR_DOWN))
    {
        if (sCounter % 2 == 0 || sIsSpicy)
            sprite->y++;

        for (u32 i = 0; i < 4; i++)
        {
            if (i == sLickitungId)
                continue;

            struct Sprite *sprite2 = &gSprites[sLTGData->lickitungSpriteIds[i]];

            if (sprite->x < sprite2->x + HITBOX_RADIUS && sprite->x > sprite2->x - HITBOX_RADIUS)
            {
                if (sprite->y < sprite2->y + HITBOX_RADIUS && sprite->y > sprite2->y - HITBOX_RADIUS)
                    sprite->y = sprite2->y - HITBOX_RADIUS;
            }
        }

        if (sprite->x < sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_X] + PIXELS_PER_DIAGONAL)
        {
            if (sprite->y >= sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_Y] + (sprite->x - sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_X]))
                sprite->x++;
        }
        else if (sprite->x > sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_X] - PIXELS_PER_DIAGONAL)
        {
            if (sprite->y >= sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_Y] - (sprite->x - sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_X]))
                sprite->x--;
        }

        if (sprite->y > AREA_BOTTOM)
            sprite->y = AREA_BOTTOM;

        if (sprite->x < AREA_LEFT)
            sprite->x = AREA_LEFT;
        
        if (sprite->x > AREA_RIGHT)
            sprite->x = AREA_RIGHT;
    }

    if ((!sIsSpicy && (JOY_HELD(DPAD_LEFT) || JOY_NEW(DPAD_LEFT))) || (sIsSpicy && sDirection & LTG_DIR_LEFT))
    {
        if (sCounter % 2 == 0 || sIsSpicy)
            sprite->x--;

        for (u32 i = 0; i < 4; i++)
        {
            if (i == sLickitungId)
                continue;

            struct Sprite *sprite2 = &gSprites[sLTGData->lickitungSpriteIds[i]];

            if (sprite->x < sprite2->x + HITBOX_RADIUS && sprite->x > sprite2->x - HITBOX_RADIUS)
            {
                if (sprite->y < sprite2->y + HITBOX_RADIUS && sprite->y > sprite2->y - HITBOX_RADIUS)
                    sprite->x = sprite2->x + HITBOX_RADIUS;
            }
        }

        if (sprite->y < sDiagonalStarts[LTG_TOP_LEFT][DIAG_Y])
        {
            if (sprite->x <= sDiagonalStarts[LTG_TOP_LEFT][DIAG_X] - (sprite->y - sDiagonalStarts[LTG_TOP_LEFT][DIAG_Y]))
                sprite->y++;
        }
        else if (sprite->y > sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_Y])
        {
            if (sprite->x <= sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_X] + (sprite->y - sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_Y]))
                sprite->y--;
        }

        if (sprite->x < AREA_LEFT)
            sprite->x = AREA_LEFT;

        if (sprite->y > AREA_BOTTOM)
            sprite->y = AREA_BOTTOM;

        if (sprite->y < AREA_TOP)
            sprite->y = AREA_TOP;
    }

    if ((!sIsSpicy && (JOY_HELD(DPAD_RIGHT) || JOY_NEW(DPAD_RIGHT))) || (sIsSpicy && sDirection & LTG_DIR_RIGHT))
    {
        if (sCounter % 2 == 0 || sIsSpicy)
            sprite->x++;

        for (u32 i = 0; i < 4; i++)
        {
            if (i == sLickitungId)
                continue;

            struct Sprite *sprite2 = &gSprites[sLTGData->lickitungSpriteIds[i]];

            if (sprite->x < sprite2->x + HITBOX_RADIUS && sprite->x > sprite2->x - HITBOX_RADIUS)
            {
                if (sprite->y < sprite2->y + HITBOX_RADIUS && sprite->y > sprite2->y - HITBOX_RADIUS)
                    sprite->x = sprite2->x - HITBOX_RADIUS;
            }
        }

        if (sprite->y < sDiagonalStarts[LTG_TOP_RIGHT][DIAG_Y])
        {
            if (sprite->x >= sDiagonalStarts[LTG_TOP_RIGHT][DIAG_X] + (sprite->y - sDiagonalStarts[LTG_TOP_RIGHT][DIAG_Y]))
                sprite->y++;
        }
        else if (sprite->y > sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_Y])
        {
            if (sprite->x >= sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_X] - (sprite->y - sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_Y]))
                sprite->y--;
        }

        if (sprite->x > AREA_RIGHT)
            sprite->x = AREA_RIGHT;

        if (sprite->y > AREA_BOTTOM)
            sprite->y = AREA_BOTTOM;

        if (sprite->y < AREA_TOP)
            sprite->y = AREA_TOP;
    }

    if ((!sIsSpicy && (JOY_HELD(DPAD_UP) || JOY_NEW(DPAD_UP))) || (sIsSpicy && sDirection & LTG_DIR_UP))
    {
        if (sCounter % 2 == 0 || sIsSpicy)
            sprite->y--;

        for (u32 i = 0; i < 4; i++)
        {
            if (i == sLickitungId)
                continue;

            struct Sprite *sprite2 = &gSprites[sLTGData->lickitungSpriteIds[i]];

            if (sprite->x < sprite2->x + HITBOX_RADIUS && sprite->x > sprite2->x - HITBOX_RADIUS)
            {
                if (sprite->y < sprite2->y + HITBOX_RADIUS && sprite->y > sprite2->y - HITBOX_RADIUS)
                    sprite->y = sprite2->y + HITBOX_RADIUS;
            }
        }

        if (sprite->x < sDiagonalStarts[LTG_TOP_LEFT][DIAG_X] + PIXELS_PER_DIAGONAL)
        {
            if (sprite->y <= sDiagonalStarts[LTG_TOP_LEFT][DIAG_Y] - (sprite->x - sDiagonalStarts[LTG_TOP_LEFT][DIAG_X]))
                sprite->x++;
        }
        else if (sprite->x > sDiagonalStarts[LTG_TOP_RIGHT][DIAG_X] - PIXELS_PER_DIAGONAL)
        {
            if (sprite->y <= sDiagonalStarts[LTG_TOP_RIGHT][DIAG_Y] + (sprite->x - sDiagonalStarts[LTG_TOP_RIGHT][DIAG_X]))
                sprite->x--;
        }

        if (sprite->y < AREA_TOP)
            sprite->y = AREA_TOP;

        if (sprite->x < AREA_LEFT)
            sprite->x = AREA_LEFT;
        
        if (sprite->x > AREA_RIGHT)
            sprite->x = AREA_RIGHT;
    }
}

static void SpriteCB_CPU(struct Sprite *sprite)
{
    if (sLTGData->gamePaused)
    {
        sprite->animPaused = TRUE;
        return;
    }
    else
    {
        sprite->animPaused = FALSE;
    }
        
    if (sSpriteState == LICKING)
    {
        if (sprite->animEnded)
        {
            sSpriteState = IDLE;
            sDirection = LTG_DIR_IDLE;
        }
        else
        {
            return;
        }
    }

    if (sIsSpicy)
    {
        if (sTimer <= 0)
        {
            sIsSpicy = FALSE;
            ReturnToRegularColor(sprite);
        }
        sTimer--;
    }

    if (sSpriteState == IDLE)
    {
        sDirection = GetRandomDirection();
        sSpriteState = WALKING;
        TryChangePlayerSpriteAnim(sprite, sDirection);
        sCounter = 0;
    }

    if (sSpriteState == WALKING)
    {
        sCounter++;

        if (sCounter >= MAX_WALKING_COUNTER || (sIsSpicy && sCounter >= MAX_SPICY_COUNTER))
        {
            sSpriteState = IDLE;
            return;
        }

        if (sDirection & LTG_DIR_DOWN)
        {
            if (sCounter % 2 == 0 || sIsSpicy)
                sprite->y++;

            for (u32 i = 0; i < 4; i++)
            {
                if (i == sLickitungId)
                    continue;

                struct Sprite *sprite2 = &gSprites[sLTGData->lickitungSpriteIds[i]];

                if (sprite->x < sprite2->x + HITBOX_RADIUS && sprite->x > sprite2->x - HITBOX_RADIUS)
                {
                    if (sprite->y < sprite2->y + HITBOX_RADIUS && sprite->y > sprite2->y - HITBOX_RADIUS)
                        sprite->y = sprite2->y - HITBOX_RADIUS;
                }
            }

            if (sprite->x < sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_X] + PIXELS_PER_DIAGONAL)
            {
                if (sprite->y >= sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_Y] + (sprite->x - sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_X]))
                {
                    sprite->x++;
                    TryStartLickAnim(sprite);
                    return;
                }
            }
            else if (sprite->x > sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_X] - PIXELS_PER_DIAGONAL)
            {
                if (sprite->y >= sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_Y] - (sprite->x - sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_X]))
                {
                    sprite->x--;
                    TryStartLickAnim(sprite);
                    return;
                }
            }

            if (sprite->y > AREA_BOTTOM)
            {
                sprite->y = AREA_BOTTOM;
                TryStartLickAnim(sprite);
                return;
            }

            if (sprite->x < AREA_LEFT)
            {
                sprite->x = AREA_LEFT;
                TryStartLickAnim(sprite);
                return;
            }

            if (sprite->x > AREA_RIGHT)
            {
                sprite->x = AREA_RIGHT;
                TryStartLickAnim(sprite);
                return;
            }
        }

        if (sDirection & LTG_DIR_LEFT)
        {
            if (sCounter % 2 == 0 || sIsSpicy)
                sprite->x--;

            for (u32 i = 0; i < 4; i++)
            {
                if (i == sLickitungId)
                    continue;

                struct Sprite *sprite2 = &gSprites[sLTGData->lickitungSpriteIds[i]];

                if (sprite->x < sprite2->x + HITBOX_RADIUS && sprite->x > sprite2->x - HITBOX_RADIUS)
                {
                    if (sprite->y < sprite2->y + HITBOX_RADIUS && sprite->y > sprite2->y - HITBOX_RADIUS)
                        sprite->x = sprite2->x + HITBOX_RADIUS;
                }
            }

            if (sprite->y < sDiagonalStarts[LTG_TOP_LEFT][DIAG_Y])
            {
                if (sprite->x <= sDiagonalStarts[LTG_TOP_LEFT][DIAG_X] - (sprite->y - sDiagonalStarts[LTG_TOP_LEFT][DIAG_Y]))
                {
                    sprite->y++;
                    TryStartLickAnim(sprite);
                    return;
                }
            }
            else if (sprite->y > sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_Y])
            {
                if (sprite->x <= sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_X] + (sprite->y - sDiagonalStarts[LTG_BOTTOM_LEFT][DIAG_Y]))
                {
                    sprite->y--;
                    TryStartLickAnim(sprite);
                    return;
                }
            }

            if (sprite->x < AREA_LEFT)
            {
                sprite->x = AREA_LEFT;
                TryStartLickAnim(sprite);
                return;
            }

            if (sprite->y > AREA_BOTTOM)
            {
                sprite->y = AREA_BOTTOM;
                TryStartLickAnim(sprite);
                return;
            }

            if (sprite->y < AREA_TOP)
            {
                sprite->y = AREA_TOP;
                TryStartLickAnim(sprite);
                return;
            }
        }

        if (sDirection & LTG_DIR_RIGHT)
        {
            if (sCounter % 2 == 0 || sIsSpicy)
                sprite->x++;

            for (u32 i = 0; i < 4; i++)
            {
                if (i == sLickitungId)
                    continue;

                struct Sprite *sprite2 = &gSprites[sLTGData->lickitungSpriteIds[i]];

                if (sprite->x < sprite2->x + HITBOX_RADIUS && sprite->x > sprite2->x - HITBOX_RADIUS)
                {
                    if (sprite->y < sprite2->y + HITBOX_RADIUS && sprite->y > sprite2->y - HITBOX_RADIUS)
                        sprite->x = sprite2->x - HITBOX_RADIUS;
                }
            }

            if (sprite->y < sDiagonalStarts[LTG_TOP_RIGHT][DIAG_Y])
            {
                if (sprite->x >= sDiagonalStarts[LTG_TOP_RIGHT][DIAG_X] + (sprite->y - sDiagonalStarts[LTG_TOP_RIGHT][DIAG_Y]))
                {
                    sprite->y++;
                    TryStartLickAnim(sprite);
                    return;
                }
            }
            else if (sprite->y > sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_Y])
            {
                if (sprite->x >= sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_X] - (sprite->y - sDiagonalStarts[LTG_BOTTOM_RIGHT][DIAG_Y]))
                {
                    sprite->y--;
                    TryStartLickAnim(sprite);
                    return;
                }
            }

            if (sprite->x > AREA_RIGHT)
            {
                sprite->x = AREA_RIGHT;
                TryStartLickAnim(sprite);
                return;
            }

            if (sprite->y > AREA_BOTTOM)
            {
                sprite->y = AREA_BOTTOM;
                TryStartLickAnim(sprite);
                return;
            }

            if (sprite->y < AREA_TOP)
            {
                sprite->y = AREA_TOP;
                TryStartLickAnim(sprite);
                return;
            }
        }

        if (sDirection & LTG_DIR_UP)
        {
            if (sCounter % 2 == 0 || sIsSpicy)
                sprite->y--;

            for (u32 i = 0; i < 4; i++)
            {
                if (i == sLickitungId)
                    continue;

                struct Sprite *sprite2 = &gSprites[sLTGData->lickitungSpriteIds[i]];

                if (sprite->x < sprite2->x + HITBOX_RADIUS && sprite->x > sprite2->x - HITBOX_RADIUS)
                {
                    if (sprite->y < sprite2->y + HITBOX_RADIUS && sprite->y > sprite2->y - HITBOX_RADIUS)
                    {
                        sprite->y = sprite2->y + HITBOX_RADIUS;
                    }
                }
            }

            if (sprite->x < sDiagonalStarts[LTG_TOP_LEFT][DIAG_X] + PIXELS_PER_DIAGONAL)
            {
                if (sprite->y <= sDiagonalStarts[LTG_TOP_LEFT][DIAG_Y] - (sprite->x - sDiagonalStarts[LTG_TOP_LEFT][DIAG_X]))
                {
                    sprite->x++;
                    TryStartLickAnim(sprite);
                    return;
                }
            }
            else if (sprite->x > sDiagonalStarts[LTG_TOP_RIGHT][DIAG_X] - PIXELS_PER_DIAGONAL)
            {
                if (sprite->y <= sDiagonalStarts[LTG_TOP_RIGHT][DIAG_Y] + (sprite->x - sDiagonalStarts[LTG_TOP_RIGHT][DIAG_X]))
                {
                    sprite->x--;
                    TryStartLickAnim(sprite);
                    return;
                }
            }

            if (sprite->y < AREA_TOP)
            {
                sprite->y = AREA_TOP;
                TryStartLickAnim(sprite);
                return;
            }

            if (sprite->x < AREA_LEFT)
            {
                sprite->x = AREA_LEFT;
                TryStartLickAnim(sprite);
                return;
            }

            if (sprite->x > AREA_RIGHT)
            {
                sprite->x = AREA_RIGHT;
                TryStartLickAnim(sprite);
                return;
            }
        }
    }
}

#define STRAIGHT_INTERVAL   4
#define DIAGONAL_INTERVAL   6

static void SpriteCB_Plate(struct Sprite *sprite)
{
    if (sLTGData->gamePaused)
        return;
        
    if (!sPlateSushiId)
    {
        if (sTimer <= 0)
        {
            static const struct SpriteTemplate* sushiTemplate;
            struct Sprite *sushiSprite;
            u32 sushiType = GetRandomSushiType();

            switch(sushiType)
            {
            case SUSHI_0:
                sushiTemplate = &sSpriteTemplate_Sushi1;
                break;
            case SUSHI_1:
                sushiTemplate = &sSpriteTemplate_Sushi2;
                break;
            case SUSHI_2:
                sushiTemplate = &sSpriteTemplate_Sushi3;
                break;
            case SUSHI_3:
                sushiTemplate = &sSpriteTemplate_Sushi4;
                break;
            case SUSHI_4:
                sushiTemplate = &sSpriteTemplate_Sushi5;
                break;
            case SUSHI_5:
                sushiTemplate = &sSpriteTemplate_Sushi6;
                break;
            case SUSHI_6:
                sushiTemplate = &sSpriteTemplate_Sushi7;
                break;
            case SUSHI_7:
                sushiTemplate = &sSpriteTemplate_Sushi8;
                break;
            }

            sSushiType = sushiType;
            sPlateSushiId = CreateSprite(sushiTemplate, sprite->x, sprite->y, 1);
            sushiSprite = &gSprites[sPlateSushiId];
            StartSpriteAffineAnim(sushiSprite, 0);
            sushiSprite->data[3] = sSpriteId;
            sTimer = SUSHI_RESPAWN_TIMER;
        }

        sTimer--;
    }

    switch (sDirection)
    {
    case LTG_DIR_UP:
        if (sCounter % STRAIGHT_INTERVAL == 0)
            sprite->y--;

        if (sprite->y == 58)
            sDirection = LTG_DIR_UP_LEFT;
        break;
    case LTG_DIR_DOWN:
        if (sCounter % STRAIGHT_INTERVAL == 0)
            sprite->y++;

        if (sprite->y == 94)
            sDirection = LTG_DIR_DOWN_RIGHT;
        break;
    case LTG_DIR_LEFT:
        if (sCounter % STRAIGHT_INTERVAL == 0)
            sprite->x--;

        if (sprite->x == 84)
            sDirection = LTG_DIR_DOWN_LEFT;
        break;
    case LTG_DIR_RIGHT:
        if (sCounter % STRAIGHT_INTERVAL == 0)
            sprite->x++;

        if (sprite->x == 156)
            sDirection = LTG_DIR_UP_RIGHT;
        break;
    case LTG_DIR_DOWN_LEFT:
        if (sCounter % DIAGONAL_INTERVAL == 0)
        {
            sprite->y++;
            sprite->x--;
        }

        if (sprite->x == 44)
            sDirection = LTG_DIR_DOWN;
        break;
    case LTG_DIR_DOWN_RIGHT:
        if (sCounter % DIAGONAL_INTERVAL == 0)
        {
            sprite->y++;
            sprite->x++;
        }

        if (sprite->y == 134)
            sDirection = LTG_DIR_RIGHT;
        break;
    case LTG_DIR_UP_LEFT:
        if (sCounter % DIAGONAL_INTERVAL == 0)
        {
            sprite->y--;
            sprite->x--;
        }

        if (sprite->y == 18)
            sDirection = LTG_DIR_LEFT;
        break;
    case LTG_DIR_UP_RIGHT:
        if (sCounter % DIAGONAL_INTERVAL == 0)
        {
            sprite->y--;
            sprite->x++;
        }

        if (sprite->x == 196)
            sDirection = LTG_DIR_UP;
        break;
    }
    sCounter++;

    if (sCounter >= 100)
        sCounter = 0;
}

static void SpriteCB_Sushi(struct Sprite *sprite)
{
    if (sLTGData->gamePaused)
        return;
        
    if (sDirection)
    {
        switch (sDirection)
        {
        case LICK_UP:
            if (sCounter % 2 == 0)
                sprite->y++;
            break;
        case LICK_DOWN:
            if (sCounter % 2 == 0)
                sprite->y--;
            break;
        case LICK_LEFT:
            if (sCounter % 2 == 0)
                sprite->x++;
            break;
        case LICK_RIGHT:
            if (sCounter % 2 == 0)
                sprite->x--;
            break;
        case LICK_DOWN_LEFT:
            if (sCounter % 3 == 0)
            {
                sprite->y--;
                sprite->x++;
            }
            break;
        case LICK_DOWN_RIGHT:
            if (sCounter % 3 == 0)
            {
                sprite->y--;
                sprite->x--;
            }
            break;
        case LICK_UP_LEFT:
            if (sCounter % 3 == 0)
            {
                sprite->y++;
                sprite->x++;
            }
            break;
        case LICK_UP_RIGHT:
            if (sCounter % 3 == 0)
            {
                sprite->y++;
                sprite->x--;
            }
            break;
        }

        sCounter++;
        if (sprite->affineAnimEnded)
        {
            FreeSpriteTiles(sprite);
            FreeSpriteOamMatrix(sprite);
            DestroySprite(sprite);
        }

        return;
    }

    sprite->x = gSprites[sSushiPlateId].x;
    sprite->y = gSprites[sSushiPlateId].y;
}

static void SpriteCB_Indicator(struct Sprite *sprite)
{
    sprite->x = gSprites[sLickitungId].x;
    sprite->y = gSprites[sLickitungId].y - 18;
}

static void SpriteCB_Tongue(struct Sprite *sprite)
{
    if (sLTGData->gamePaused)
    {
        sprite->animPaused = TRUE;
        return;
    }
    else
    {
        sprite->animPaused = FALSE;
    }
        
    if (sCounter == 20)
    {
        CheckForSushi(sprite);
    }

    sCounter++;
    if (sprite->animEnded)
    {
        if (sSushiType < SUSHI_NONE)
            TryApplySushiEffects(sprite);

        FreeSpriteTiles(sprite);
        FreeSpriteOamMatrix(sprite);
        DestroySprite(sprite);
    }
}

static void SpriteCB_Multiplier(struct Sprite *sprite)
{
    if (sprite->animEnded)
    {
        FreeSpriteTiles(sprite);
        FreeSpriteOamMatrix(sprite);
        DestroySprite(sprite);
    }
}
