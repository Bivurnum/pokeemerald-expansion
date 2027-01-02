#include "global.h"
#include "jigglypuff_game.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "text.h"
//#include "trig.h"
#include "window.h"
#include "constants/songs.h"
#include "constants/rgb.h"

static void CreateGameSprites(void);
static void Task_JPGFadeIn(u8 taskId);
static void SpriteCB_Player(struct Sprite *sprite);
static void SpriteCB_Music(struct Sprite *sprite);
static void Task_JPGMain(u8 taskId);

static const u32 gJigglypuffBG_Tilemap[] = INCGFX_U32("graphics/jigglypuff_game/BG.bin", ".smolTM");
static const u32 gJigglypuffBG_Gfx[] = INCGFX_U32("graphics/jigglypuff_game/BG.png", ".4bpp.smol");
static const u16 gJigglypuffBG_Pal[] = INCGFX_U16("graphics/jigglypuff_game/BG.png", ".gbapal");

static const u32 sJigglypuff_Gfx[] = INCGFX_U32("graphics/jigglypuff_game/jigglypuff.png", ".4bpp");
static const u16 sJigglypuff_Pal[] = INCGFX_U16("graphics/jigglypuff_game/jigglypuff.png", ".gbapal");

static const u32 sMay_Gfx[] = INCGFX_U32("graphics/jigglypuff_game/may.png", ".4bpp");
static const u16 sMay_Pal[] = INCGFX_U16("graphics/jigglypuff_game/may.png", ".gbapal");

static const u32 sBrendan_Gfx[] = INCGFX_U32("graphics/jigglypuff_game/brendan.png", ".4bpp");
static const u16 sBrendan_Pal[] = INCGFX_U16("graphics/jigglypuff_game/brendan.png", ".gbapal");

static const u32 sMusic1_Gfx[] = INCGFX_U32("graphics/jigglypuff_game/music1.png", ".4bpp");
static const u16 sMusic_Pal[] = INCGFX_U16("graphics/jigglypuff_game/music1.png", ".gbapal");

#define TAG_JIGGLYPUFF  0x2000
#define TAG_P_FEMALE    0x2001
#define TAG_P_MALE      0x2002
#define TAG_MUSIC       0x2003

struct JPGData
{
    u8 jigglypuffSpriteId;
    u8 playerSpriteId;
};

EWRAM_DATA struct JPGData * sJPGData = NULL;

#define JPG_FRAME(ptr, frame, width, height) {.data = (u8 *)ptr + (width * height * frame * 64)/2, .size = (width * height * 64)/2}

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

static const struct SpriteFrameImage sPicTable_Jigglypuff[] =
{
    JPG_FRAME(sJigglypuff_Gfx, 0, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 1, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 2, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 3, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 4, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 5, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 6, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 7, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 8, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 9, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 10, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 11, 4, 8),
    JPG_FRAME(sJigglypuff_Gfx, 12, 4, 8),
};

static const struct SpriteFrameImage sPicTable_PlayerFemale[] =
{
    JPG_FRAME(sMay_Gfx, 0, 2, 4),
    JPG_FRAME(sMay_Gfx, 1, 2, 4),
    JPG_FRAME(sMay_Gfx, 2, 2, 4),
    JPG_FRAME(sMay_Gfx, 3, 2, 4),
    JPG_FRAME(sMay_Gfx, 4, 2, 4),
    JPG_FRAME(sMay_Gfx, 5, 2, 4),
    JPG_FRAME(sMay_Gfx, 6, 2, 4),
    JPG_FRAME(sMay_Gfx, 7, 2, 4),
    JPG_FRAME(sMay_Gfx, 8, 2, 4),
};

static const struct SpriteFrameImage sPicTable_PlayerMale[] =
{
    JPG_FRAME(sBrendan_Gfx, 0, 2, 4),
    JPG_FRAME(sBrendan_Gfx, 1, 2, 4),
    JPG_FRAME(sBrendan_Gfx, 2, 2, 4),
    JPG_FRAME(sBrendan_Gfx, 3, 2, 4),
    JPG_FRAME(sBrendan_Gfx, 4, 2, 4),
    JPG_FRAME(sBrendan_Gfx, 5, 2, 4),
    JPG_FRAME(sBrendan_Gfx, 6, 2, 4),
    JPG_FRAME(sBrendan_Gfx, 7, 2, 4),
    JPG_FRAME(sBrendan_Gfx, 8, 2, 4),
};

static const struct SpriteFrameImage sPicTable_Music1[] =
{
    JPG_FRAME(sMusic1_Gfx, 0, 4, 4),
    JPG_FRAME(sMusic1_Gfx, 1, 4, 4),
    JPG_FRAME(sMusic1_Gfx, 2, 4, 4),
};

static const union AnimCmd sAnim_Normal[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 16),
    ANIMCMD_END
};

static const union AnimCmd sAnim_JigglypuffIdle[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 40),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 16),
    ANIMCMD_FRAME(.imageValue = 0, .duration = 16),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 16),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_JigglypuffSinging[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 16),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_JigglypuffHop[] =
{
    ANIMCMD_FRAME(.imageValue = 4, .duration = 16),
    ANIMCMD_FRAME(.imageValue = 5, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 6, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 7, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 8, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 9, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 10, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 11, .duration = 4),
    ANIMCMD_FRAME(.imageValue = 12, .duration = 4),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd * const sAnims_Jigglypuff[] =
{
    sAnim_JigglypuffIdle,
    sAnim_JigglypuffSinging,
    sAnim_JigglypuffHop,
};

static const union AnimCmd sAnim_WalkUp[] =
{
    ANIMCMD_FRAME(.imageValue = 6, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 5, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_WalkDown[] =
{
    ANIMCMD_FRAME(.imageValue = 4, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 0, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 3, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 0, .duration = 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_WalkLeft[] =
{
    ANIMCMD_FRAME(.imageValue = 8, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 7, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_WalkRight[] =
{
    ANIMCMD_FRAME(.imageValue = 8, .duration = 8, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 8, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 7, .duration = 8, .hFlip = TRUE),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 8, .hFlip = TRUE),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd * const sAnims_Player[] =
{
    sAnim_Normal,
    sAnim_WalkUp,
    sAnim_WalkDown,
    sAnim_WalkLeft,
    sAnim_WalkRight,
};

static const union AnimCmd sAnim_MusicSway[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 1, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 0, .duration = 8),
    ANIMCMD_FRAME(.imageValue = 2, .duration = 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd * const sAnims_Music[] =
{
    sAnim_MusicSway,
};

static const union AffineAnimCmd sAffineAnim_MusicGrow[] =
{
    AFFINEANIMCMD_FRAME(4, 4, 0, 0),
    AFFINEANIMCMD_FRAME(4, 4, 0, 63),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sAffineAnims_Music[] =
{
    sAffineAnim_MusicGrow,
};

static const struct OamData sOam_Jigglypuff =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x64),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_Player =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x32),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_Music =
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
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_Jigglypuff =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_JIGGLYPUFF,
    .oam = &sOam_Jigglypuff,
    .anims = sAnims_Jigglypuff,
    .images = sPicTable_Jigglypuff,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_PlayerFemale =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_P_FEMALE,
    .oam = &sOam_Player,
    .anims = sAnims_Player,
    .images = sPicTable_PlayerFemale,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Player
};

static const struct SpriteTemplate sSpriteTemplate_PlayerMale =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_P_MALE,
    .oam = &sOam_Player,
    .anims = sAnims_Player,
    .images = sPicTable_PlayerMale,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Player
};

static const struct SpriteTemplate sSpriteTemplate_Music1 =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_MUSIC,
    .oam = &sOam_Music,
    .anims = sAnims_Music,
    .images = sPicTable_Music1,
    .affineAnims = sAffineAnims_Music,
    .callback = SpriteCB_Music
};

static const struct SpritePalette sSpritePalettes_JPG[] =
{
    {
        .data = sJigglypuff_Pal,
        .tag = TAG_JIGGLYPUFF
    },
    {
        .data = sMay_Pal,
        .tag = TAG_P_FEMALE
    },
    {
        .data = sBrendan_Pal,
        .tag = TAG_P_MALE
    },
    {
        .data = sMusic_Pal,
        .tag = TAG_MUSIC
    },
};

static void CB2_JPG(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_JPG(void)
{
    TransferPlttBuffer();
    LoadOam();
    ProcessSpriteCopyRequests();
}

void CB2_InitJigglypuffGame(void)
{
    switch (gMain.state)
    {
    case 0:
        DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetVBlankHBlankCallbacksToNull();
        ClearScheduledBgCopiesToVram();
        ResetVramOamAndBgCntRegs();
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        ResetSpriteData();
        ResetTasks();
        gMain.state++;
        break;
    case 2:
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
        gMain.state++;
        break;
    case 3:
        DecompressDataWithHeaderVram(gJigglypuffBG_Gfx, (void *)(BG_CHAR_ADDR(1)));
        DecompressDataWithHeaderVram(gJigglypuffBG_Tilemap, (u16*) BG_SCREEN_ADDR(6));
        LoadPalette(gJigglypuffBG_Pal, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
        ShowBg(3);

        gMain.state++;
        break;
    case 4:
        sJPGData = AllocZeroed(sizeof(struct JPGData));
        if (sJPGData == NULL)
        {
            SetMainCallback2(CB2_ReturnToFieldContinueScript);
            return;
        }
        gMain.state++;
        break;
    case 5:
        LoadSpritePalettes(sSpritePalettes_JPG);
        CreateGameSprites();
        gMain.state++;
        break;
    case 6:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        PlayBGM(MUS_TRICK_HOUSE);
        CreateTask(Task_JPGFadeIn, 0);
            
        SetVBlankCallback(VBlankCB_JPG);
        SetMainCallback2(CB2_JPG);
        break;
    }
}

static void CreateGameSprites(void)
{
    sJPGData->jigglypuffSpriteId = CreateSprite(&sSpriteTemplate_Jigglypuff, 24, 70, 1);

    if (gSaveBlock2Ptr->playerGender == FEMALE)
        sJPGData->playerSpriteId = CreateSprite(&sSpriteTemplate_PlayerFemale, 200, 80, 1);
    else
        sJPGData->playerSpriteId = CreateSprite(&sSpriteTemplate_PlayerMale, 200, 80, 1);
}

#define sYInterval      data[1]
#define sYDirection     data[2]

#define MUSIC_START_X   28
#define MUSIC_START_Y   85
#define MUSIC_X_DEST    184

static void CreateMusicSprite(void)
{
    struct Sprite *sprite;
    u8 spriteId, yDestination;

    spriteId = CreateSprite(&sSpriteTemplate_Music1, MUSIC_START_X, MUSIC_START_Y, 0);
    sprite = &gSprites[spriteId];

    if (Random() % 3 == 0)
        yDestination = gSprites[sJPGData->playerSpriteId].y;
    else
        yDestination = Random() % 160;

    sprite->sYInterval = abs((MUSIC_X_DEST - MUSIC_START_X) / (yDestination - MUSIC_START_Y));

    sprite->sYDirection = 0;
    if (yDestination > MUSIC_START_Y)
        sprite->sYDirection = 1;
    else if (yDestination < MUSIC_START_Y)
        sprite->sYDirection = -1;
}

#define tState          gTasks[taskId].data[0]
#define tCounter        gTasks[taskId].data[1]
#define tMusicInterval  gTasks[taskId].data[2]

#define START_MUSIC_INTERVAL    80

static void Task_JPGFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gTasks[taskId].func = Task_JPGMain;
        tMusicInterval = START_MUSIC_INTERVAL;
    }
}

static void Task_JPGMain(u8 taskId)
{
    if (tCounter >= tMusicInterval)
    {
        CreateMusicSprite();
        tCounter = 0;
        tMusicInterval--;
        if (tMusicInterval < 12)
            tMusicInterval = 12;
    }

    tCounter++;
}

static void TryChangePLayerAnim(struct Sprite *sprite)
{
    if (JOY_NEW(DPAD_LEFT) || JOY_HELD(DPAD_LEFT))
    {
        StartSpriteAnimIfDifferent(sprite, 3);
        return;
    }
    else if (JOY_NEW(DPAD_RIGHT) || JOY_HELD(DPAD_RIGHT))
    {
        StartSpriteAnimIfDifferent(sprite, 4);
        return;
    }

    if (JOY_NEW(DPAD_UP) || JOY_HELD(DPAD_UP))
    {
        StartSpriteAnimIfDifferent(sprite, 1);
        return;
    }
    else if (JOY_NEW(DPAD_DOWN) || JOY_HELD(DPAD_DOWN))
    {
        StartSpriteAnimIfDifferent(sprite, 2);
        return;
    }

    StartSpriteAnimIfDifferent(sprite, 0);
}

#define sCounter    data[0]

#define LEFT_BOUNDARY   136
#define RIGHT_BOUNDARY  232
#define TOP_BOUNDARY    6
#define BOTTOM_BOUNDARY 144

static void SpriteCB_Player(struct Sprite *sprite)
{
    sprite->sCounter++;

    if (sprite->sCounter > 99)
        sprite->sCounter = 0;

    if (sprite->sCounter % 2 == 0)
    {
        if (JOY_NEW(DPAD_UP) || JOY_HELD(DPAD_UP))
        {
            sprite->y--;
        }

        if (JOY_NEW(DPAD_DOWN) || JOY_HELD(DPAD_DOWN))
        {
            sprite->y++;
        }

        if (JOY_NEW(DPAD_LEFT) || JOY_HELD(DPAD_LEFT))
        {
            sprite->x--;
        }

        if (JOY_NEW(DPAD_RIGHT) || JOY_HELD(DPAD_RIGHT))
        {
            sprite->x++;
        }
    }

    if (sprite->x < LEFT_BOUNDARY)
    {
        sprite->x = LEFT_BOUNDARY;
    }

    if (sprite->x > RIGHT_BOUNDARY)
    {
        sprite->x = RIGHT_BOUNDARY;
    }

    if (sprite->y < TOP_BOUNDARY)
    {
        sprite->y = TOP_BOUNDARY;
    }

    if (sprite->y > BOTTOM_BOUNDARY)
    {
        sprite->y = BOTTOM_BOUNDARY;
    }

    TryChangePLayerAnim(sprite);
}

static void SpriteCB_Music(struct Sprite *sprite)
{
    sprite->x++;

    if (sprite->sCounter >= sprite->sYInterval)
    {
        sprite->y += sprite->sYDirection;
        sprite->sCounter = 0;
    }

    sprite->sCounter++;

    if (sprite->x >= 256 || sprite->y < -32 || sprite->y > 192)
    {
        FreeSpriteTiles(sprite);
        FreeSpriteOamMatrix(sprite);
        DestroySprite(sprite);
    }
}