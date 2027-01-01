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
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/songs.h"
#include "constants/rgb.h"

void CreateGameSprites(void);
void Task_JPGFadeIn(u8 taskId);

static const u32 gJigglypuffBG_Tilemap[] = INCGFX_U32("graphics/jigglypuff_game/BG.bin", ".smolTM");
static const u32 gJigglypuffBG_Gfx[] = INCGFX_U32("graphics/jigglypuff_game/BG.png", ".4bpp.smol");
static const u16 gJigglypuffBG_Pal[] = INCGFX_U16("graphics/jigglypuff_game/BG.png", ".gbapal");

static const u32 sJigglypuff_Gfx[] = INCGFX_U32("graphics/jigglypuff_game/jigglypuff.png", ".4bpp");
static const u16 sJigglypuff_Pal[] = INCGFX_U16("graphics/jigglypuff_game/jigglypuff.png", ".gbapal");

#define TAG_JIGGLYPUFF  0x2000

struct JPGData
{
    u8 jigglypuffSpriteId;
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

static const struct SpritePalette sSpritePalettes_JPG[] =
{
    {
        .data = sJigglypuff_Pal,
        .tag = TAG_JIGGLYPUFF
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

void CreateGameSprites(void)
{
    sJPGData->jigglypuffSpriteId = CreateSprite(&sSpriteTemplate_Jigglypuff, 24, 70, 1);
}

void Task_JPGFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
    {

    }
}