#include "global.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "math_util.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trainer_pokemon_sprites.h"
#include "text.h"
#include "window.h"
#include "constants/songs.h"
#include "constants/rgb.h"

void CB2_InitLickitungGame(void);
static void CreateGameSprites(void);
static void Task_LTGFadeIn(u8 taskId);
static void Task_LTGMain(u8 taskId);
static void SpriteCB_Player(struct Sprite *sprite);

static const u32 gLickitungBG_Tilemap[] = INCGFX_U32("graphics/lickitung_game/BG.bin", ".smolTM");
static const u32 gLickitungBG_Gfx[] = INCGFX_U32("graphics/lickitung_game/BG.png", ".4bpp.smol");
static const u16 gLickitungBG_Pal[] = INCGFX_U16("graphics/lickitung_game/BG.png", ".gbapal");

static const u32 sLickitung_Gfx[] = INCGFX_U32("graphics/lickitung_game/lickitung.png", ".4bpp");
static const u16 sLickitung_Pal[] = INCGFX_U16("graphics/lickitung_game/lickitung.png", ".gbapal");

struct LTGData
{
    u8 lickitungSpriteId1;
};

EWRAM_DATA struct LTGData * sLTGData = NULL;

#define LTG_FRAME(ptr, frame, width, height) {.data = (u8 *)ptr + (width * height * frame * 64)/2, .size = (width * height * 64)/2}

#define TAG_LTG_P1  0x2000

static const struct WindowTemplate sWindowTemplates[] =
{
    {
        .bg = 0,
        .tilemapLeft = 5,
        .tilemapTop = 17,
        .width = 24,
        .height = 2,
        .paletteNum = 14,
        .baseBlock = 0x0200
    },
    DUMMY_WIN_TEMPLATE,
};

static const struct BgTemplate sBgTemplates[3] =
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
        .bg = 2,
        .charBaseIndex = 0,
        .mapBaseIndex = 7,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 1,
        .mapBaseIndex = 6,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
};

static const struct SpriteFrameImage sPicTable_Lickitung[] =
{
    LTG_FRAME(sLickitung_Gfx, 0, 8, 8),
};

static const union AnimCmd sAnim_Normal[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 16),
    ANIMCMD_END
};

static const union AnimCmd * const sAnims_Lickitung[] =
{
    sAnim_Normal,
};

static const struct OamData sOam_Lickitung =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 1,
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

static const struct SpritePalette sSpritePalettes_LTG[] =
{
    {
        .data = sLickitung_Pal,
        .tag = TAG_LTG_P1
    },
    {NULL},
};

static void CB2_LTG(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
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

        //DecompressDataWithHeaderVram(gPokeblockBarBG_Gfx, (void *)(BG_CHAR_ADDR(0)));
        //DecompressDataWithHeaderVram(gPokeblockBarBG_Tilemap, (u16*) BG_SCREEN_ADDR(7));
        gMain.state++;
        break;
    case 4:
        // Load BG palettes
        LoadPalette(gLickitungBG_Pal, BG_PLTT_ID(0), 5 * PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 5:
        // Allocate data for Amie
        sLTGData = AllocZeroed(sizeof(struct LTGData));
        if (sLTGData == NULL)
        {
            // TODO: Exit gracefully
            return;
        }
        ShowBg(0);
        ShowBg(3);
        gMain.state++;
        break;
    case 6:
        // Load sprite palettes and create Amie sprites
        LoadSpritePalettes(sSpritePalettes_LTG);
        CreateGameSprites();
        gMain.state++;
        break;
    case 7:
        // Start fade in
        u32 taskId;

        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        taskId = CreateTask(Task_LTGFadeIn, 0);
            
        SetVBlankCallback(VBlankCB_LTG);
        SetMainCallback2(CB2_LTG);
        break;
    }
}

static void CreateGameSprites(void)
{
    sLTGData->lickitungSpriteId1 = CreateSprite(&sSpriteTemplate_Lickitung1, 120, 80, 1);
}

static void Task_LTGFadeIn(u8 taskId)
{
    //Wait for screen to finish fading in
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_LTGMain;
}

static void Task_LTGMain(u8 taskId)
{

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
    [LTG_BOTTOM_LEFT] = { 57, 96 },
    [LTG_TOP_LEFT] = { 57, 63 },
    [LTG_BOTTOM_RIGHT] = { 182, 96 },
    [LTG_TOP_RIGHT] = { 182, 63 }
};

#define AREA_TOP            40
#define AREA_BOTTOM         119
#define AREA_LEFT           56
#define AREA_RIGHT          183
#define PIXELS_PER_DIAGONAL 23

static void SpriteCB_Player(struct Sprite *sprite)
{
    if (JOY_HELD(DPAD_DOWN))
    {
        sprite->y++;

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

    if (JOY_HELD(DPAD_LEFT))
    {
        sprite->x--;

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

    if (JOY_HELD(DPAD_RIGHT))
    {
        sprite->x++;

        // HERE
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

    if (JOY_HELD(DPAD_UP))
    {
        sprite->y--;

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