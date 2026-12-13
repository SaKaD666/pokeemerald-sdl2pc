#include "global.h"
#include "agbplay_c.h"
#include "platform/gfx.h"
#include "dma3.h"
#include "platform/framedraw.h"
#include "option_menu.h"
#include "bg.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "gba/m4a_internal.h"
#include "constants/rgb.h"

#define tMenuSelection data[0]
#define tTextSpeed data[1]
#define tBattleSceneOff data[2]
#define tBattleStyle data[3]
#define tSound data[4]
#define tButtonMode data[5]
#define tWindowFrameType data[6]
#define tAutorun data[7]
#define tHpBarSpeed data[8]
#define tExpBarSpeed data[9]
#define tUnitSystem data[10]
#define tCurrentPage data[11]

enum
{
    OPTION_PAGE_GENERAL,
    OPTION_PAGE_EXTRA,
    OPTION_PAGE_SHADER,
    OPTION_PAGE_AUDIO,
    OPTION_PAGE_COUNT,
};

enum
{
    MENUITEM_TEXTSPEED,
    MENUITEM_BATTLESCENE,
    MENUITEM_BATTLESTYLE,
    MENUITEM_SOUND,
    MENUITEM_BUTTONMODE,
    MENUITEM_FRAMETYPE,
    MENUITEM_CANCEL,
    MENUITEM_COUNT,
};

enum
{
    MENUITEM_P2_AUTORUN,
    MENUITEM_P2_HP_BAR,
    MENUITEM_P2_EXP_BAR,
    MENUITEM_P2_UNITS,
    MENUITEM_P2_CANCEL,
    MENUITEM_P2_COUNT,
};

enum
{
    MENUITEM_P3_LCD_GRID,
    MENUITEM_P3_BRIGHTNESS,
    MENUITEM_P3_CONTRAST,
    MENUITEM_P3_SATURATION,
    MENUITEM_P3_WARMTH,
    MENUITEM_P3_RESET,
    MENUITEM_P3_CANCEL,
    MENUITEM_P3_COUNT,
};

enum
{
    MENUITEM_P4_RESAMPLER_NORMAL,
    MENUITEM_P4_RESAMPLER_FIXED,
    MENUITEM_P4_PCM_FREQ,
    MENUITEM_P4_CGB_POLYPHONY,
    MENUITEM_P4_CGB_ACCURATE,
    MENUITEM_P4_RESET,
    MENUITEM_P4_CANCEL,
    MENUITEM_P4_COUNT,
};

enum
{
    WIN_HEADER,
    WIN_OPTIONS
};

#define YPOS_TEXTSPEED    (MENUITEM_TEXTSPEED * 16)
#define YPOS_BATTLESCENE  (MENUITEM_BATTLESCENE * 16)
#define YPOS_BATTLESTYLE  (MENUITEM_BATTLESTYLE * 16)
#define YPOS_SOUND        (MENUITEM_SOUND * 16)
#define YPOS_BUTTONMODE   (MENUITEM_BUTTONMODE * 16)
#define YPOS_FRAMETYPE    (MENUITEM_FRAMETYPE * 16)
#define YPOS_AUTORUN      (MENUITEM_P2_AUTORUN * 16)
#define YPOS_HP_BAR       (MENUITEM_P2_HP_BAR * 16)
#define YPOS_EXP_BAR      (MENUITEM_P2_EXP_BAR * 16)
#define YPOS_UNITS        (MENUITEM_P2_UNITS * 16)

#define OPTION_MENU_WINDOW_WIDTH 36
#define OPTION_MENU_FRAME_RIGHT 38
#define OPTION_MENU_HEADER_EDGE_WIDTH 36
#define OPTION_MENU_LIST_EDGE_WIDTH 36
#define OPTION_MENU_LIST_HEIGHT 14
#define OPTION_MENU_LIST_BOTTOM 21
#define OPTION_MENU_LIST_EDGE_HEIGHT 16
#define OPTION_MENU_LIST_BASE_BLOCK 1
#define OPTION_MENU_BOTTOM_FILL_TILE (OPTION_MENU_LIST_BASE_BLOCK + OPTION_MENU_WINDOW_WIDTH * OPTION_MENU_LIST_HEIGHT)
#define OPTION_MENU_CHOICE_LEFT 144
#define OPTION_MENU_CHOICE_RIGHT (OPTION_MENU_WINDOW_WIDTH * 8 - 10)
#define OPTION_MENU_CHOICE_SPAN (OPTION_MENU_CHOICE_RIGHT - OPTION_MENU_CHOICE_LEFT)
#define OPTION_MENU_HIGHLIGHT_RIGHT (DISPLAY_WIDTH - 16)

static void Task_OptionMenuFadeIn(u8 taskId);
static void Task_OptionMenuProcessInput(u8 taskId);
static void Task_OptionMenuSave(u8 taskId);
static void Task_OptionMenuFadeOut(u8 taskId);
static void HighlightOptionMenuItem(u8 selection);
static u8 TextSpeed_ProcessInput(u8 selection);
static void TextSpeed_DrawChoices(u8 selection);
static u8 BattleScene_ProcessInput(u8 selection);
static void BattleScene_DrawChoices(u8 selection);
static u8 BattleStyle_ProcessInput(u8 selection);
static void BattleStyle_DrawChoices(u8 selection);
static u8 Sound_ProcessInput(u8 selection);
static void Sound_DrawChoices(u8 selection);
static u8 FrameType_ProcessInput(u8 selection);
static void FrameType_DrawChoices(u8 selection);
static u8 ButtonMode_ProcessInput(u8 selection);
static void ButtonMode_DrawChoices(u8 selection);
static u8 Autorun_ProcessInput(u8 selection);
static void Autorun_DrawChoices(u8 selection);
static u8 HpBarSpeed_ProcessInput(u8 selection);
static void HpBarSpeed_DrawChoices(u8 selection);
static u8 ExpBarSpeed_ProcessInput(u8 selection);
static void ExpBarSpeed_DrawChoices(u8 selection);
static u8 UnitSystem_ProcessInput(u8 selection);
static void UnitSystem_DrawChoices(u8 selection);
static void DrawHeaderText(u8 page);
static void DrawOptionMenuTexts(u8 page);
static void DrawPageChoices(u8 taskId);
static void DrawBgWindowFrames(void);

EWRAM_DATA static bool8 sArrowPressed = FALSE;

static const u16 sOptionMenuText_Pal[] = INCGFX_U16("graphics/interface/option_menu_text.pal", ".gbapal");
// note: this is only used in the Japanese release
static const u8 sEqualSignGfx[] = INCGFX_U8("graphics/interface/option_menu_equals_sign.png", ".4bpp");

static const u8 sText_Autorun[] = _("AUTORUN");
static const u8 sText_HpBarSpeed[] = _("HP BAR SPEED");
static const u8 sText_ExpBarSpeed[] = _("EXP BAR SPEED");
static const u8 sText_Units[] = _("UNITS");
static const u8 sText_HeaderGeneral[] = _("OPTIONS: GENERAL");
static const u8 sText_HeaderExtra[] = _("OPTIONS: EXTRA");
static const u8 sText_HeaderShader[] = _("OPTIONS: SHADER");
static const u8 sText_Page1[] = _("L/R 1/4");
static const u8 sText_Page2[] = _("L/R 2/4");
static const u8 sText_Page3[] = _("L/R 3/4");
static const u8 sText_LcdGrid[] = _("LCD GRID");
static const u8 sText_Brightness[] = _("BRIGHTNESS");
static const u8 sText_Contrast[] = _("CONTRAST");
static const u8 sText_Saturation[] = _("SATURATION");
static const u8 sText_Warmth[] = _("WARMTH");
static const u8 sText_ResetDefault[] = _("RESET DEFAULT");
static const u8 sText_Instant[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}INSTANT");
static const u8 sText_BarNormal[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}NORMAL");
static const u8 sText_BarFast[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}FAST");
static const u8 sText_Imperial[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}IMPERIAL");
static const u8 sText_Metric[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}METRIC");

static const u8 *const sOptionMenuItemsNames[MENUITEM_COUNT] =
{
    [MENUITEM_TEXTSPEED]   = gText_TextSpeed,
    [MENUITEM_BATTLESCENE] = gText_BattleScene,
    [MENUITEM_BATTLESTYLE] = gText_BattleStyle,
    [MENUITEM_SOUND]       = gText_Sound,
    [MENUITEM_BUTTONMODE]  = gText_ButtonMode,
    [MENUITEM_FRAMETYPE]   = gText_Frame,
    [MENUITEM_CANCEL]      = gText_OptionMenuCancel,
};

static const u8 *const sOptionMenuPage2ItemsNames[MENUITEM_P2_COUNT] =
{
    [MENUITEM_P2_AUTORUN] = sText_Autorun,
    [MENUITEM_P2_HP_BAR]  = sText_HpBarSpeed,
    [MENUITEM_P2_EXP_BAR] = sText_ExpBarSpeed,
    [MENUITEM_P2_UNITS]   = sText_Units,
    [MENUITEM_P2_CANCEL]  = gText_OptionMenuCancel,
};

static const u8 *const sOptionMenuPage3ItemsNames[MENUITEM_P3_COUNT] =
{
    [MENUITEM_P3_LCD_GRID]   = sText_LcdGrid,
    [MENUITEM_P3_BRIGHTNESS] = sText_Brightness,
    [MENUITEM_P3_CONTRAST]   = sText_Contrast,
    [MENUITEM_P3_SATURATION] = sText_Saturation,
    [MENUITEM_P3_WARMTH]     = sText_Warmth,
    [MENUITEM_P3_RESET]      = sText_ResetDefault,
    [MENUITEM_P3_CANCEL]     = gText_OptionMenuCancel,
};

static const u8 sText_HeaderAudio[]      = _("AUDIO");
static const u8 sText_Page4[]            = _("L/R 4/4");
static const u8 sText_ResamplerNormal[]  = _("RESAMPLER NORMAL");
static const u8 sText_ResamplerFixed[]   = _("RESAMPLER FIXED");
static const u8 sText_PcmFreq[]          = _("PCM FREQ");
static const u8 sText_CgbPolyphony[]     = _("CGB POLYPHONY");
static const u8 sText_CgbAccurate[]      = _("CGB ACCURATE");

static const u8 *const sOptionMenuPage4ItemsNames[MENUITEM_P4_COUNT] =
{
    [MENUITEM_P4_RESAMPLER_NORMAL] = sText_ResamplerNormal,
    [MENUITEM_P4_RESAMPLER_FIXED]  = sText_ResamplerFixed,
    [MENUITEM_P4_PCM_FREQ]         = sText_PcmFreq,
    [MENUITEM_P4_CGB_POLYPHONY]    = sText_CgbPolyphony,
    [MENUITEM_P4_CGB_ACCURATE]     = sText_CgbAccurate,
    [MENUITEM_P4_RESET]            = sText_ResetDefault,
    [MENUITEM_P4_CANCEL]           = gText_OptionMenuCancel,
};

EWRAM_DATA static u8 sAudioResamplerNormal = 1;
EWRAM_DATA static u8 sAudioResamplerFixed = 1;
EWRAM_DATA static u8 sAudioPcmFreq = 4;
EWRAM_DATA static u8 sAudioCgbPolyphony = 0;
EWRAM_DATA static u8 sAudioCh3Quantize = 1;
EWRAM_DATA static u8 sAudioCh3Volume = 1;
EWRAM_DATA static u8 sAudioCgbSustain = 1;

static void ApplyAudioParams(void)
{
    AgbplayConfig cfg = {0};
    cfg.pcm_freq = sAudioPcmFreq;
    cfg.resampler_type_normal = sAudioResamplerNormal;
    cfg.resampler_type_fixed = sAudioResamplerFixed;
    cfg.accurate_ch3_quantization = sAudioCh3Quantize;
    cfg.accurate_ch3_volume = sAudioCh3Volume;
    cfg.emulate_cgb_sustain_bug = sAudioCgbSustain;
    cfg.cgb_polyphony = sAudioCgbPolyphony;
    agbplay_apply_config(&cfg);
}

void OptionMenu_ApplyAudioParams(void)
{
    sAudioResamplerNormal = gSaveBlock2Ptr->optionsAudioResamplerNormal;
    if (sAudioResamplerNormal > 4)
        sAudioResamplerNormal = 1;
    sAudioResamplerFixed = gSaveBlock2Ptr->optionsAudioResamplerFixed;
    if (sAudioResamplerFixed > 4)
        sAudioResamplerFixed = 1;
    sAudioPcmFreq = gSaveBlock2Ptr->optionsAudioPcmFreq;
    if (sAudioPcmFreq < 1 || sAudioPcmFreq > 12)
        sAudioPcmFreq = 4;
    sAudioCgbPolyphony = gSaveBlock2Ptr->optionsAudioCgbPolyphony;
    if (sAudioCgbPolyphony > 2)
        sAudioCgbPolyphony = 0;
    sAudioCh3Quantize = gSaveBlock2Ptr->optionsAudioCh3QuantizeOff ? 0 : 1;
    sAudioCh3Volume = gSaveBlock2Ptr->optionsAudioCh3VolumeOff ? 0 : 1;
    sAudioCgbSustain = gSaveBlock2Ptr->optionsAudioCgbSustainOff ? 0 : 1;
    ApplyAudioParams();
}

static void Audio_DrawChoiceText(const u8 *str, u8 y)
{
    AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, str, 152, y, TEXT_SKIP_DRAW, NULL);
}

static void Audio_DrawAllChoices(void)
{
    static const u8 sResamplerNames[5][8] = {
        _("NEAREST"), _("LINEAR"), _("SINC"), _("BLEP"), _("BLAMP")
    };
    static const u8 sPolyNames[3][12] = {
        _("MONO STRICT"), _("MONO SMOOTH"), _("POLY")
    };
    static const u8 sFreqNames[12][6] = {
        _("5734"), _("7884"), _("10512"), _("13379"), _("15768"), _("18157"),
        _("21024"), _("26758"), _("31536"), _("36314"), _("40137"), _("42048")
    };
    static const u8 sOn[] = _("ON");
    static const u8 sOff[] = _("OFF");

    Audio_DrawChoiceText(sResamplerNames[sAudioResamplerNormal % 5], MENUITEM_P4_RESAMPLER_NORMAL * 16);
    Audio_DrawChoiceText(sResamplerNames[sAudioResamplerFixed % 5], MENUITEM_P4_RESAMPLER_FIXED * 16);
    Audio_DrawChoiceText(sFreqNames[(sAudioPcmFreq - 1) % 12], MENUITEM_P4_PCM_FREQ * 16);
    Audio_DrawChoiceText(sPolyNames[sAudioCgbPolyphony % 3], MENUITEM_P4_CGB_POLYPHONY * 16);
    Audio_DrawChoiceText(sAudioCh3Quantize ? sOn : sOff, MENUITEM_P4_CGB_ACCURATE * 16);
}

EWRAM_DATA static s8 sShaderLcdGrid = 10;    // 0..20 -> 0%..200%
EWRAM_DATA static s8 sShaderBrightness = 10; // 0..20 -> 0%..200%
EWRAM_DATA static s8 sShaderContrast = 10;   // 0..20 -> 0%..200%
EWRAM_DATA static s8 sShaderSaturation = 10; // 0..20 -> 0%..200%
EWRAM_DATA static s8 sShaderWarmth = 10;     // 0..20 -> 0%..200%

static void ApplyShaderParams(void)
{
    LcdShaderParams params;
    params.lcdStrength = (float)sShaderLcdGrid * 0.1f;
    params.brightness = (float)sShaderBrightness * 0.1f;
    params.contrast = (float)sShaderContrast * 0.1f;
    params.saturation = (float)sShaderSaturation * 0.1f;
    params.gamma = 1.0f;
    params.warmth = (float)(sShaderWarmth - 10) * 0.02f;
    Video_SetShaderParams(&params);
}

static s8 DecodeShaderPercent(s8 storedOff)
{
    if (storedOff >= -10 && storedOff <= 10)
        return 10 - storedOff;
    return 10;
}

void OptionMenu_ApplyShaderParams(void)
{
    sShaderLcdGrid = DecodeShaderPercent(gSaveBlock2Ptr->optionsShaderLcdGridOff);
    sShaderBrightness = DecodeShaderPercent(gSaveBlock2Ptr->optionsShaderBrightness);
    sShaderContrast = DecodeShaderPercent(gSaveBlock2Ptr->optionsShaderContrast);
    sShaderSaturation = DecodeShaderPercent(gSaveBlock2Ptr->optionsShaderSaturation);
    sShaderWarmth = DecodeShaderPercent(gSaveBlock2Ptr->optionsShaderWarmth);
    ApplyShaderParams();
}

static void Shader_DrawValue(s8 value, bool8 isPercent, u8 y)
{
    u8 buf[16];
    u8 i = 0;
    s32 v = isPercent ? (value * 10) : value;

    buf[i++] = EXT_CTRL_CODE_BEGIN;
    buf[i++] = EXT_CTRL_CODE_COLOR;
    buf[i++] = TEXT_COLOR_RED;
    buf[i++] = EXT_CTRL_CODE_BEGIN;
    buf[i++] = EXT_CTRL_CODE_SHADOW;
    buf[i++] = TEXT_COLOR_LIGHT_RED;

    if (v < 0)
    {
        buf[i++] = CHAR_HYPHEN;
        v = -v;
    }
    else if (!isPercent && v > 0)
    {
        buf[i++] = CHAR_PLUS;
    }

    if (v >= 100)
        buf[i++] = (v / 100) + CHAR_0;
    if (v >= 10)
        buf[i++] = ((v / 10) % 10) + CHAR_0;
    buf[i++] = (v % 10) + CHAR_0;

    if (isPercent)
        buf[i++] = CHAR_PERCENT;
    buf[i] = EOS;

    AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, buf, OPTION_MENU_CHOICE_LEFT, y, TEXT_SKIP_DRAW, NULL);
}

static void Shader_DrawAllChoices(void)
{
    Shader_DrawValue(sShaderLcdGrid, TRUE, MENUITEM_P3_LCD_GRID * 16);
    Shader_DrawValue(sShaderBrightness, TRUE, MENUITEM_P3_BRIGHTNESS * 16);
    Shader_DrawValue(sShaderContrast, TRUE, MENUITEM_P3_CONTRAST * 16);
    Shader_DrawValue(sShaderSaturation, TRUE, MENUITEM_P3_SATURATION * 16);
    Shader_DrawValue(sShaderWarmth, TRUE, MENUITEM_P3_WARMTH * 16);
}

static s8 Shader_ProcessRangeInput(s8 value, s8 minVal, s8 maxVal)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (value < maxVal)
            value++;
        sArrowPressed = TRUE;
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        if (value > minVal)
            value--;
        sArrowPressed = TRUE;
    }
    return value;
}

static const struct WindowTemplate sOptionMenuWinTemplates[] =
{
    [WIN_HEADER] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 1,
        .width = OPTION_MENU_WINDOW_WIDTH,
        .height = 2,
        .paletteNum = 1,
        .baseBlock = 2
    },
    [WIN_OPTIONS] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 5,
        .width = OPTION_MENU_WINDOW_WIDTH,
        .height = OPTION_MENU_LIST_HEIGHT,
        .paletteNum = 1,
        .baseBlock = OPTION_MENU_LIST_BASE_BLOCK
    },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sOptionMenuBgTemplates[] =
{
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 28,
        .screenSize = 1,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .screenSize = 1,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    }
};

static const u16 sOptionMenuBg_Pal[] = {RGB(17, 18, 31)};

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitOptionMenu(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
        SetFrameViewToGbaSize(FALSE);
        SetVBlankCallback(NULL);
        gMain.state++;
        break;
    case 1:
        Bg_ResetDynamicResources(); Gfx_ResetLayers();
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sOptionMenuBgTemplates, ARRAY_COUNT(sOptionMenuBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ChangeBgX(2, 0, BG_COORD_SET);
        ChangeBgY(2, 0, BG_COORD_SET);
        ChangeBgX(3, 0, BG_COORD_SET);
        ChangeBgY(3, 0, BG_COORD_SET);
        InitWindows(sOptionMenuWinTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 4);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        gMain.state++;
        break;
    case 3:
        LoadBgTiles(1, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, 0x1A2);
        gMain.state++;
        break;
    case 4:
        LoadPalette(sOptionMenuBg_Pal, BG_PLTT_ID(0), sizeof(sOptionMenuBg_Pal));
        LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 5:
        LoadPalette(sOptionMenuText_Pal, BG_PLTT_ID(1), sizeof(sOptionMenuText_Pal));
        gMain.state++;
        break;
    case 6:
        PutWindowTilemap(WIN_HEADER);
        DrawHeaderText(OPTION_PAGE_GENERAL);
        gMain.state++;
        break;
    case 7:
        gMain.state++;
        break;
    case 8:
        PutWindowTilemap(WIN_OPTIONS);
        DrawOptionMenuTexts(OPTION_PAGE_GENERAL);
        gMain.state++;
    case 9:
        DrawBgWindowFrames();
        gMain.state++;
        break;
    case 10:
    {
        u8 taskId = CreateTask(Task_OptionMenuFadeIn, 0);

        gTasks[taskId].tMenuSelection = 0;
        gTasks[taskId].tTextSpeed = gSaveBlock2Ptr->optionsTextSpeed;
        gTasks[taskId].tBattleSceneOff = gSaveBlock2Ptr->optionsBattleSceneOff;
        gTasks[taskId].tBattleStyle = gSaveBlock2Ptr->optionsBattleStyle;
        gTasks[taskId].tSound = gSaveBlock2Ptr->optionsSound;
        gTasks[taskId].tButtonMode = gSaveBlock2Ptr->optionsButtonMode;
        gTasks[taskId].tWindowFrameType = gSaveBlock2Ptr->optionsWindowFrameType;
        gTasks[taskId].tAutorun = gSaveBlock2Ptr->optionsAutorun;
        gTasks[taskId].tHpBarSpeed = gSaveBlock2Ptr->optionsHpBarSpeed;
        gTasks[taskId].tExpBarSpeed = gSaveBlock2Ptr->optionsExpBarSpeed;
        gTasks[taskId].tUnitSystem = gSaveBlock2Ptr->optionsUnitSystem;
        gTasks[taskId].tCurrentPage = OPTION_PAGE_GENERAL;

        OptionMenu_ApplyShaderParams();

        DrawPageChoices(taskId);
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);

        CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
        gMain.state++;
        break;
    }
    case 11:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);
        SetMainCallback2(MainCB2);
        return;
    }
}

static void Task_OptionMenuFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_OptionMenuProcessInput;
}

static void Task_OptionMenuProcessInput(u8 taskId)
{
    u8 page = gTasks[taskId].tCurrentPage;
    u8 cancelItem = (page == OPTION_PAGE_GENERAL) ? MENUITEM_CANCEL
                  : (page == OPTION_PAGE_EXTRA)   ? MENUITEM_P2_CANCEL
                  : (page == OPTION_PAGE_SHADER)  ? MENUITEM_P3_CANCEL
                                                  : MENUITEM_P4_CANCEL;

    if (JOY_NEW(L_BUTTON))
    {
        page = (page == 0) ? (OPTION_PAGE_COUNT - 1) : (page - 1);
        gTasks[taskId].tCurrentPage = page;
        gTasks[taskId].tMenuSelection = 0;
        DrawHeaderText(page);
        DrawOptionMenuTexts(page);
        DrawPageChoices(taskId);
        CopyWindowToVram(WIN_OPTIONS, COPYWIN_GFX);
        HighlightOptionMenuItem(0);
    }
    else if (JOY_NEW(R_BUTTON))
    {
        page = (page + 1) % OPTION_PAGE_COUNT;
        gTasks[taskId].tCurrentPage = page;
        gTasks[taskId].tMenuSelection = 0;
        DrawHeaderText(page);
        DrawOptionMenuTexts(page);
        DrawPageChoices(taskId);
        CopyWindowToVram(WIN_OPTIONS, COPYWIN_GFX);
        HighlightOptionMenuItem(0);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (page == OPTION_PAGE_SHADER && gTasks[taskId].tMenuSelection == MENUITEM_P3_RESET)
        {
            sShaderLcdGrid = 10;
            sShaderBrightness = 10;
            sShaderContrast = 10;
            sShaderSaturation = 10;
            sShaderWarmth = 10;
            ApplyShaderParams();
            DrawOptionMenuTexts(page);
            Shader_DrawAllChoices();
            CopyWindowToVram(WIN_OPTIONS, COPYWIN_GFX);
        }
        else if (page == OPTION_PAGE_AUDIO && gTasks[taskId].tMenuSelection == MENUITEM_P4_RESET)
        {
            sAudioResamplerNormal = 1;
            sAudioResamplerFixed = 1;
            sAudioPcmFreq = 4;
            sAudioCgbPolyphony = 0;
            sAudioCh3Quantize = 1;
            sAudioCh3Volume = 1;
            sAudioCgbSustain = 1;
            ApplyAudioParams();
            DrawOptionMenuTexts(page);
            Audio_DrawAllChoices();
            CopyWindowToVram(WIN_OPTIONS, COPYWIN_GFX);
        }
        else if (gTasks[taskId].tMenuSelection == cancelItem)
        {
            gTasks[taskId].func = Task_OptionMenuSave;
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_OptionMenuSave;
    }
    else if (JOY_NEW(DPAD_UP))
    {
        if (gTasks[taskId].tMenuSelection > 0)
            gTasks[taskId].tMenuSelection--;
        else
            gTasks[taskId].tMenuSelection = cancelItem;
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        if (gTasks[taskId].tMenuSelection < cancelItem)
            gTasks[taskId].tMenuSelection++;
        else
            gTasks[taskId].tMenuSelection = 0;
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
    }
    else
    {
        u8 previousOption;

        if (page == OPTION_PAGE_GENERAL)
        {
            switch (gTasks[taskId].tMenuSelection)
            {
            case MENUITEM_TEXTSPEED:
                previousOption = gTasks[taskId].tTextSpeed;
                gTasks[taskId].tTextSpeed = TextSpeed_ProcessInput(gTasks[taskId].tTextSpeed);

                if (previousOption != gTasks[taskId].tTextSpeed)
                    TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
                break;
            case MENUITEM_BATTLESCENE:
                previousOption = gTasks[taskId].tBattleSceneOff;
                gTasks[taskId].tBattleSceneOff = BattleScene_ProcessInput(gTasks[taskId].tBattleSceneOff);

                if (previousOption != gTasks[taskId].tBattleSceneOff)
                    BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);
                break;
            case MENUITEM_BATTLESTYLE:
                previousOption = gTasks[taskId].tBattleStyle;
                gTasks[taskId].tBattleStyle = BattleStyle_ProcessInput(gTasks[taskId].tBattleStyle);

                if (previousOption != gTasks[taskId].tBattleStyle)
                    BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);
                break;
            case MENUITEM_SOUND:
                previousOption = gTasks[taskId].tSound;
                gTasks[taskId].tSound = Sound_ProcessInput(gTasks[taskId].tSound);

                if (previousOption != gTasks[taskId].tSound)
                    Sound_DrawChoices(gTasks[taskId].tSound);
                break;
            case MENUITEM_BUTTONMODE:
                previousOption = gTasks[taskId].tButtonMode;
                gTasks[taskId].tButtonMode = ButtonMode_ProcessInput(gTasks[taskId].tButtonMode);

                if (previousOption != gTasks[taskId].tButtonMode)
                    ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
                break;
            case MENUITEM_FRAMETYPE:
                previousOption = gTasks[taskId].tWindowFrameType;
                gTasks[taskId].tWindowFrameType = FrameType_ProcessInput(gTasks[taskId].tWindowFrameType);

                if (previousOption != gTasks[taskId].tWindowFrameType)
                    FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
                break;
            default:
                return;
            }
            if (sArrowPressed)
                return;
        }
        else if (page == OPTION_PAGE_EXTRA)
        {
            switch (gTasks[taskId].tMenuSelection)
            {
            case MENUITEM_P2_AUTORUN:
                previousOption = gTasks[taskId].tAutorun;
                gTasks[taskId].tAutorun = Autorun_ProcessInput(gTasks[taskId].tAutorun);

                if (previousOption != gTasks[taskId].tAutorun)
                    Autorun_DrawChoices(gTasks[taskId].tAutorun);
                break;
            case MENUITEM_P2_HP_BAR:
                previousOption = gTasks[taskId].tHpBarSpeed;
                gTasks[taskId].tHpBarSpeed = HpBarSpeed_ProcessInput(gTasks[taskId].tHpBarSpeed);

                if (previousOption != gTasks[taskId].tHpBarSpeed)
                    HpBarSpeed_DrawChoices(gTasks[taskId].tHpBarSpeed);
                break;
            case MENUITEM_P2_EXP_BAR:
                previousOption = gTasks[taskId].tExpBarSpeed;
                gTasks[taskId].tExpBarSpeed = ExpBarSpeed_ProcessInput(gTasks[taskId].tExpBarSpeed);

                if (previousOption != gTasks[taskId].tExpBarSpeed)
                    ExpBarSpeed_DrawChoices(gTasks[taskId].tExpBarSpeed);
                break;
            case MENUITEM_P2_UNITS:
                previousOption = gTasks[taskId].tUnitSystem;
                gTasks[taskId].tUnitSystem = UnitSystem_ProcessInput(gTasks[taskId].tUnitSystem);

                if (previousOption != gTasks[taskId].tUnitSystem)
                    UnitSystem_DrawChoices(gTasks[taskId].tUnitSystem);
                break;
            default:
                return;
            }
            if (sArrowPressed)
                return;
        }
        else if (page == OPTION_PAGE_SHADER)
        {
            s8 prevVal;
            switch (gTasks[taskId].tMenuSelection)
            {
            case MENUITEM_P3_LCD_GRID:
                prevVal = sShaderLcdGrid;
                sShaderLcdGrid = Shader_ProcessRangeInput(sShaderLcdGrid, 0, 20);
                if (prevVal != sShaderLcdGrid)
                {
                    ApplyShaderParams();
                    FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), OPTION_MENU_CHOICE_LEFT, MENUITEM_P3_LCD_GRID * 16, 64, 16);
                    Shader_DrawValue(sShaderLcdGrid, TRUE, MENUITEM_P3_LCD_GRID * 16);
                }
                break;
            case MENUITEM_P3_BRIGHTNESS:
                prevVal = sShaderBrightness;
                sShaderBrightness = Shader_ProcessRangeInput(sShaderBrightness, 0, 20);
                if (prevVal != sShaderBrightness)
                {
                    ApplyShaderParams();
                    FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), OPTION_MENU_CHOICE_LEFT, MENUITEM_P3_BRIGHTNESS * 16, 64, 16);
                    Shader_DrawValue(sShaderBrightness, TRUE, MENUITEM_P3_BRIGHTNESS * 16);
                }
                break;
            case MENUITEM_P3_CONTRAST:
                prevVal = sShaderContrast;
                sShaderContrast = Shader_ProcessRangeInput(sShaderContrast, 0, 20);
                if (prevVal != sShaderContrast)
                {
                    ApplyShaderParams();
                    FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), OPTION_MENU_CHOICE_LEFT, MENUITEM_P3_CONTRAST * 16, 64, 16);
                    Shader_DrawValue(sShaderContrast, TRUE, MENUITEM_P3_CONTRAST * 16);
                }
                break;
            case MENUITEM_P3_SATURATION:
                prevVal = sShaderSaturation;
                sShaderSaturation = Shader_ProcessRangeInput(sShaderSaturation, 0, 20);
                if (prevVal != sShaderSaturation)
                {
                    ApplyShaderParams();
                    FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), OPTION_MENU_CHOICE_LEFT, MENUITEM_P3_SATURATION * 16, 64, 16);
                    Shader_DrawValue(sShaderSaturation, TRUE, MENUITEM_P3_SATURATION * 16);
                }
                break;
            case MENUITEM_P3_WARMTH:
                prevVal = sShaderWarmth;
                sShaderWarmth = Shader_ProcessRangeInput(sShaderWarmth, 0, 20);
                if (prevVal != sShaderWarmth)
                {
                    ApplyShaderParams();
                    FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), OPTION_MENU_CHOICE_LEFT, MENUITEM_P3_WARMTH * 16, 64, 16);
                    Shader_DrawValue(sShaderWarmth, TRUE, MENUITEM_P3_WARMTH * 16);
                }
                break;
            default:
                return;
            }
            if (sArrowPressed)
                return;
        }
        if (page == OPTION_PAGE_AUDIO && JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
        {
            s8 delta = JOY_NEW(DPAD_RIGHT) ? 1 : -1;
            switch (gTasks[taskId].tMenuSelection)
            {
            case MENUITEM_P4_RESAMPLER_NORMAL:
                sAudioResamplerNormal = (sAudioResamplerNormal + 5 + delta) % 5;
                break;
            case MENUITEM_P4_RESAMPLER_FIXED:
                sAudioResamplerFixed = (sAudioResamplerFixed + 5 + delta) % 5;
                break;
            case MENUITEM_P4_PCM_FREQ:
                sAudioPcmFreq = ((sAudioPcmFreq - 1 + 12 + delta) % 12) + 1;
                break;
            case MENUITEM_P4_CGB_POLYPHONY:
                sAudioCgbPolyphony = (sAudioCgbPolyphony + 3 + delta) % 3;
                break;
            case MENUITEM_P4_CGB_ACCURATE:
                sAudioCh3Quantize ^= 1;
                sAudioCh3Volume = sAudioCh3Quantize;
                sAudioCgbSustain = sAudioCh3Quantize;
                break;
            default:
                return;
            }
            sArrowPressed = TRUE;
            ApplyAudioParams();
            FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), 152, 0, 128, MENUITEM_P4_RESET * 16);
            Audio_DrawAllChoices();
        }

        if (sArrowPressed)
        {
            sArrowPressed = FALSE;
            CopyWindowToVram(WIN_OPTIONS, COPYWIN_GFX);
        }
    }
}

static void Task_OptionMenuSave(u8 taskId)
{
    gSaveBlock2Ptr->optionsTextSpeed = gTasks[taskId].tTextSpeed;
    gSaveBlock2Ptr->optionsBattleSceneOff = gTasks[taskId].tBattleSceneOff;
    gSaveBlock2Ptr->optionsBattleStyle = gTasks[taskId].tBattleStyle;
    gSaveBlock2Ptr->optionsSound = gTasks[taskId].tSound;
    gSaveBlock2Ptr->optionsButtonMode = gTasks[taskId].tButtonMode;
    gSaveBlock2Ptr->optionsWindowFrameType = gTasks[taskId].tWindowFrameType;
    gSaveBlock2Ptr->optionsAutorun = gTasks[taskId].tAutorun;
    gSaveBlock2Ptr->optionsHpBarSpeed = gTasks[taskId].tHpBarSpeed;
    gSaveBlock2Ptr->optionsExpBarSpeed = gTasks[taskId].tExpBarSpeed;
    gSaveBlock2Ptr->optionsUnitSystem = gTasks[taskId].tUnitSystem;
    gSaveBlock2Ptr->optionsShaderLcdGridOff = 10 - sShaderLcdGrid;
    gSaveBlock2Ptr->optionsAudioResamplerNormal = sAudioResamplerNormal;
    gSaveBlock2Ptr->optionsAudioResamplerFixed = sAudioResamplerFixed;
    gSaveBlock2Ptr->optionsAudioPcmFreq = sAudioPcmFreq;
    gSaveBlock2Ptr->optionsAudioCgbPolyphony = sAudioCgbPolyphony;
    gSaveBlock2Ptr->optionsAudioCh3QuantizeOff = sAudioCh3Quantize ? 0 : 1;
    gSaveBlock2Ptr->optionsAudioCh3VolumeOff = sAudioCh3Volume ? 0 : 1;
    gSaveBlock2Ptr->optionsAudioCgbSustainOff = sAudioCgbSustain ? 0 : 1;
    gSaveBlock2Ptr->optionsShaderBrightness = 10 - sShaderBrightness;
    gSaveBlock2Ptr->optionsShaderContrast = 10 - sShaderContrast;
    gSaveBlock2Ptr->optionsShaderSaturation = 10 - sShaderSaturation;
    gSaveBlock2Ptr->optionsShaderWarmth = 10 - sShaderWarmth;

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_OptionMenuFadeOut;
}

static void Task_OptionMenuFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetVBlankCallback(NULL);
        ClearDma3Requests();
        FreeAllWindowBuffers();
        SetBgTilemapBuffer(0, NULL);
        SetBgTilemapBuffer(1, NULL);
        ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetFrameViewToGbaSize(FALSE);
        SetMainCallback2(gMain.savedCallback);
    }
}

static void HighlightOptionMenuItem(u8 index)
{
    SetGpuWindowHorizontalRange(REG_OFFSET_WIN0H, 16, OPTION_MENU_HIGHLIGHT_RIGHT);
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(index * 16 + 40, index * 16 + 56));
}

static void DrawOptionMenuChoice(const u8 *text, u16 x, u8 y, u8 style)
{
    u8 dst[16];
    u16 i;

    for (i = 0; *text != EOS && i < ARRAY_COUNT(dst) - 1; i++)
        dst[i] = *(text++);

    if (style != 0)
    {
        dst[2] = TEXT_COLOR_RED;
        dst[5] = TEXT_COLOR_LIGHT_RED;
    }

    dst[i] = EOS;
    AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, dst, x, y, TEXT_SKIP_DRAW, NULL);
}

static u8 TextSpeed_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_TEXT_SPEED_INSTANT)
            selection++;
        else
            selection = 0;

        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = OPTIONS_TEXT_SPEED_INSTANT;

        sArrowPressed = TRUE;
    }
    return selection;
}

static void TextSpeed_DrawChoices(u8 selection)
{
    u8 styles[4];
    s32 widthSlow, widthMid, widthFast, widthInstant;
    s32 xMid, xFast, xInstant, spacing;

    styles[0] = 0;
    styles[1] = 0;
    styles[2] = 0;
    styles[3] = 0;
    styles[selection] = 1;

    widthSlow = GetStringWidth(FONT_NORMAL, gText_TextSpeedSlow, 0);
    widthMid = GetStringWidth(FONT_NORMAL, gText_TextSpeedMid, 0);
    widthFast = GetStringWidth(FONT_NORMAL, gText_TextSpeedFast, 0);
    widthInstant = GetStringWidth(FONT_NORMAL, sText_Instant, 0);

    spacing = (OPTION_MENU_CHOICE_SPAN - (widthSlow + widthMid + widthFast + widthInstant)) / 3;
    if (spacing < 2)
        spacing = 2;

    xMid = OPTION_MENU_CHOICE_LEFT + widthSlow + spacing;
    xFast = xMid + widthMid + spacing;
    xInstant = GetStringRightAlignXOffset(FONT_NORMAL, sText_Instant, OPTION_MENU_CHOICE_RIGHT);

    DrawOptionMenuChoice(gText_TextSpeedSlow, OPTION_MENU_CHOICE_LEFT, YPOS_TEXTSPEED, styles[0]);
    DrawOptionMenuChoice(gText_TextSpeedMid, xMid, YPOS_TEXTSPEED, styles[1]);
    DrawOptionMenuChoice(gText_TextSpeedFast, xFast, YPOS_TEXTSPEED, styles[2]);
    DrawOptionMenuChoice(sText_Instant, xInstant, YPOS_TEXTSPEED, styles[3]);
}

static u8 BattleScene_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        sArrowPressed = TRUE;
    }

    return selection;
}

static void BattleScene_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_BattleSceneOn, OPTION_MENU_CHOICE_LEFT, YPOS_BATTLESCENE, styles[0]);
    DrawOptionMenuChoice(gText_BattleSceneOff, GetStringRightAlignXOffset(FONT_NORMAL, gText_BattleSceneOff, OPTION_MENU_CHOICE_RIGHT), YPOS_BATTLESCENE, styles[1]);
}

static u8 BattleStyle_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        sArrowPressed = TRUE;
    }

    return selection;
}

static void BattleStyle_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_BattleStyleShift, OPTION_MENU_CHOICE_LEFT, YPOS_BATTLESTYLE, styles[0]);
    DrawOptionMenuChoice(gText_BattleStyleSet, GetStringRightAlignXOffset(FONT_NORMAL, gText_BattleStyleSet, OPTION_MENU_CHOICE_RIGHT), YPOS_BATTLESTYLE, styles[1]);
}

static u8 Sound_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        SetPokemonCryStereo(selection);
        sArrowPressed = TRUE;
    }

    return selection;
}

static void Sound_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_SoundMono, OPTION_MENU_CHOICE_LEFT, YPOS_SOUND, styles[0]);
    DrawOptionMenuChoice(gText_SoundStereo, GetStringRightAlignXOffset(FONT_NORMAL, gText_SoundStereo, OPTION_MENU_CHOICE_RIGHT), YPOS_SOUND, styles[1]);
}

static u8 FrameType_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < WINDOW_FRAMES_COUNT - 1)
            selection++;
        else
            selection = 0;

        LoadBgTiles(1, GetWindowFrameTilesPal(selection)->tiles, 0x120, 0x1A2);
        LoadPalette(GetWindowFrameTilesPal(selection)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = WINDOW_FRAMES_COUNT - 1;

        LoadBgTiles(1, GetWindowFrameTilesPal(selection)->tiles, 0x120, 0x1A2);
        LoadPalette(GetWindowFrameTilesPal(selection)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        sArrowPressed = TRUE;
    }
    return selection;
}

static void FrameType_DrawChoices(u8 selection)
{
    u8 text[16];
    u8 n = selection + 1;
    u16 i;

    for (i = 0; gText_FrameTypeNumber[i] != EOS && i <= 5; i++)
        text[i] = gText_FrameTypeNumber[i];

    // Convert a number to decimal string
    if (n / 10 != 0)
    {
        text[i] = n / 10 + CHAR_0;
        i++;
        text[i] = n % 10 + CHAR_0;
        i++;
    }
    else
    {
        text[i] = n % 10 + CHAR_0;
        i++;
        text[i] = CHAR_SPACER;
        i++;
    }

    text[i] = EOS;

    DrawOptionMenuChoice(gText_FrameType, OPTION_MENU_CHOICE_LEFT, YPOS_FRAMETYPE, 0);
    DrawOptionMenuChoice(text, OPTION_MENU_CHOICE_LEFT + 24, YPOS_FRAMETYPE, 1);
}

static u8 ButtonMode_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection <= 1)
            selection++;
        else
            selection = 0;

        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = 2;

        sArrowPressed = TRUE;
    }
    return selection;
}

static void ButtonMode_DrawChoices(u8 selection)
{
    s32 widthNormal, widthLR, widthLA, xLR;
    u8 styles[3];

    styles[0] = 0;
    styles[1] = 0;
    styles[2] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_ButtonTypeNormal, OPTION_MENU_CHOICE_LEFT, YPOS_BUTTONMODE, styles[0]);

    widthNormal = GetStringWidth(FONT_NORMAL, gText_ButtonTypeNormal, 0);
    widthLR = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLR, 0);
    widthLA = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLEqualsA, 0);

    widthLR -= OPTION_MENU_CHOICE_SPAN;
    xLR = (widthNormal - widthLR - widthLA) / 2 + OPTION_MENU_CHOICE_LEFT;
    DrawOptionMenuChoice(gText_ButtonTypeLR, xLR, YPOS_BUTTONMODE, styles[1]);

    DrawOptionMenuChoice(gText_ButtonTypeLEqualsA, GetStringRightAlignXOffset(FONT_NORMAL, gText_ButtonTypeLEqualsA, OPTION_MENU_CHOICE_RIGHT), YPOS_BUTTONMODE, styles[2]);
}

static u8 Autorun_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        sArrowPressed = TRUE;
    }

    return selection;
}

static void Autorun_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[0] = 0;
    styles[1] = 0;
    styles[selection != 0 ? 0 : 1] = 1;

    DrawOptionMenuChoice(gText_BattleSceneOn, OPTION_MENU_CHOICE_LEFT, YPOS_AUTORUN, styles[0]);
    DrawOptionMenuChoice(gText_BattleSceneOff, GetStringRightAlignXOffset(FONT_NORMAL, gText_BattleSceneOff, OPTION_MENU_CHOICE_RIGHT), YPOS_AUTORUN, styles[1]);
}

static void DrawPageChoices(u8 taskId)
{
    if (gTasks[taskId].tCurrentPage == OPTION_PAGE_GENERAL)
    {
        TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
        BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);
        BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);
        Sound_DrawChoices(gTasks[taskId].tSound);
        ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
        FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
    }
    else if (gTasks[taskId].tCurrentPage == OPTION_PAGE_EXTRA)
    {
        Autorun_DrawChoices(gTasks[taskId].tAutorun);
        HpBarSpeed_DrawChoices(gTasks[taskId].tHpBarSpeed);
        ExpBarSpeed_DrawChoices(gTasks[taskId].tExpBarSpeed);
        UnitSystem_DrawChoices(gTasks[taskId].tUnitSystem);
    }
    else if (gTasks[taskId].tCurrentPage == OPTION_PAGE_SHADER)
    {
        Shader_DrawAllChoices();
    }
    else
    {
        Audio_DrawAllChoices();
    }
}

static u8 ThreeChoice_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < 2)
            selection++;
        else
            selection = 0;

        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = 2;

        sArrowPressed = TRUE;
    }
    return selection;
}

static void ThreeChoice_DrawBarSpeed(u8 selection, u8 y)
{
    u8 styles[3] = {0, 0, 0};
    s32 widthNormal, widthFast, widthInstant, xFast;

    styles[selection] = 1;
    widthNormal = GetStringWidth(FONT_NORMAL, sText_BarNormal, 0);
    widthFast = GetStringWidth(FONT_NORMAL, sText_BarFast, 0);
    widthInstant = GetStringWidth(FONT_NORMAL, sText_Instant, 0);

    widthFast -= OPTION_MENU_CHOICE_SPAN;
    xFast = (widthNormal - widthFast - widthInstant) / 2 + OPTION_MENU_CHOICE_LEFT;

    DrawOptionMenuChoice(sText_BarNormal, OPTION_MENU_CHOICE_LEFT, y, styles[0]);
    DrawOptionMenuChoice(sText_BarFast, xFast, y, styles[1]);
    DrawOptionMenuChoice(sText_Instant, GetStringRightAlignXOffset(FONT_NORMAL, sText_Instant, OPTION_MENU_CHOICE_RIGHT), y, styles[2]);
}

static u8 HpBarSpeed_ProcessInput(u8 selection)
{
    return ThreeChoice_ProcessInput(selection);
}

static void HpBarSpeed_DrawChoices(u8 selection)
{
    ThreeChoice_DrawBarSpeed(selection, YPOS_HP_BAR);
}

static u8 ExpBarSpeed_ProcessInput(u8 selection)
{
    return ThreeChoice_ProcessInput(selection);
}

static void ExpBarSpeed_DrawChoices(u8 selection)
{
    ThreeChoice_DrawBarSpeed(selection, YPOS_EXP_BAR);
}

static u8 UnitSystem_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        sArrowPressed = TRUE;
    }
    return selection;
}

static void UnitSystem_DrawChoices(u8 selection)
{
    u8 styles[2] = {0, 0};

    styles[selection] = 1;
    DrawOptionMenuChoice(sText_Imperial, OPTION_MENU_CHOICE_LEFT, YPOS_UNITS, styles[0]);
    DrawOptionMenuChoice(sText_Metric, GetStringRightAlignXOffset(FONT_NORMAL, sText_Metric, OPTION_MENU_CHOICE_RIGHT), YPOS_UNITS, styles[1]);
}

static void DrawHeaderText(u8 page)
{
    const u8 *headerText = (page == OPTION_PAGE_GENERAL) ? sText_HeaderGeneral
                         : (page == OPTION_PAGE_EXTRA)   ? sText_HeaderExtra
                         : (page == OPTION_PAGE_SHADER)  ? sText_HeaderShader
                                                         : sText_HeaderAudio;
    const u8 *pageText = (page == OPTION_PAGE_GENERAL) ? sText_Page1
                       : (page == OPTION_PAGE_EXTRA)   ? sText_Page2
                       : (page == OPTION_PAGE_SHADER)  ? sText_Page3
                                                       : sText_Page4;

    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, headerText, 8, 0, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, pageText,
                                GetStringRightAlignXOffset(FONT_NORMAL, pageText, OPTION_MENU_WINDOW_WIDTH * 8 - 8),
                                0, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(WIN_HEADER, COPYWIN_FULL);
}

static void DrawOptionMenuTexts(u8 page)
{
    u8 i;

    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    // Reuse the unmodified background tile for the two rows below the window.
    LoadBgTiles(0, GetWindowTileData(WIN_OPTIONS), TILE_SIZE_4BPP, OPTION_MENU_BOTTOM_FILL_TILE);
    if (page == OPTION_PAGE_GENERAL)
    {
        for (i = 0; i < MENUITEM_COUNT; i++)
            AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, sOptionMenuItemsNames[i], 8, i * 16, TEXT_SKIP_DRAW, NULL);
    }
    else if (page == OPTION_PAGE_EXTRA)
    {
        for (i = 0; i < MENUITEM_P2_COUNT; i++)
            AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, sOptionMenuPage2ItemsNames[i], 8, i * 16, TEXT_SKIP_DRAW, NULL);
    }
    else if (page == OPTION_PAGE_SHADER)
    {
        for (i = 0; i < MENUITEM_P3_COUNT; i++)
            AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, sOptionMenuPage3ItemsNames[i], 8, i * 16, TEXT_SKIP_DRAW, NULL);
    }
    else
    {
        for (i = 0; i < MENUITEM_P4_COUNT; i++)
            AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, sOptionMenuPage4ItemsNames[i], 8, i * 16, TEXT_SKIP_DRAW, NULL);
    }
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
}

#define TILE_TOP_CORNER_L 0x1A2
#define TILE_TOP_EDGE     0x1A3
#define TILE_TOP_CORNER_R 0x1A4
#define TILE_LEFT_EDGE    0x1A5
#define TILE_RIGHT_EDGE   0x1A7
#define TILE_BOT_CORNER_L 0x1A8
#define TILE_BOT_EDGE     0x1A9
#define TILE_BOT_CORNER_R 0x1AA

static void DrawBgWindowFrames(void)
{
    //                     bg, tile,              x, y, width, height, palNum
    // Draw title window frame
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_L,  1,  0,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_EDGE,      2,  0, OPTION_MENU_HEADER_EDGE_WIDTH, 1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_R, OPTION_MENU_FRAME_RIGHT, 0, 1, 1, 7);
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1,  1,  1,  2,  7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE, OPTION_MENU_FRAME_RIGHT, 1, 1, 2, 7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_L,  1,  3,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_EDGE,      2,  3, OPTION_MENU_HEADER_EDGE_WIDTH, 1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_R, OPTION_MENU_FRAME_RIGHT, 3, 1, 1, 7);

    // Draw options list window frame
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_L,  1,  4,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_EDGE,      2, 4, OPTION_MENU_LIST_EDGE_WIDTH, 1, 7);
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_R, OPTION_MENU_FRAME_RIGHT, 4, 1, 1, 7);
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1, 5, 1, OPTION_MENU_LIST_EDGE_HEIGHT, 7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE, OPTION_MENU_FRAME_RIGHT, 5, 1, OPTION_MENU_LIST_EDGE_HEIGHT, 7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_L,  1, OPTION_MENU_LIST_BOTTOM, 1, 1, 7);
    FillBgTilemapBufferRect(1, TILE_BOT_EDGE,      2, OPTION_MENU_LIST_BOTTOM, OPTION_MENU_LIST_EDGE_WIDTH, 1, 7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_R, OPTION_MENU_FRAME_RIGHT, OPTION_MENU_LIST_BOTTOM, 1, 1, 7);

    // Keep the list background solid through the bottom frame.
    FillBgTilemapBufferRect(0, OPTION_MENU_BOTTOM_FILL_TILE, 2, 19, OPTION_MENU_WINDOW_WIDTH, 2, 1);

    CopyBgTilemapBufferToVram(1);
}
