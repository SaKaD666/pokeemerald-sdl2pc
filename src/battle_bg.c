#include "global.h"
#include "battle.h"
#ifdef PLATFORM_SDL2
#include "platform/rom_assets_bpee.h"
#include "platform/ppu_palette.h"
#endif
#include "battle_bg.h"
#include "battle_main.h"
#include "battle_message.h"
#include "battle_setup.h"
#include "bg.h"
#include "data.h"
#include "day_night.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "link.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "text_window.h"
#include "trig.h"
#include "window.h"
#include "constants/map_types.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/trainers.h"

struct BattleBackground
{
    const void *tileset;
    const void *tilemap;
    const void *entryTileset;
    const void *entryTilemap;
    const void *palette;
};

// .rodata
static const u16 sUnrefArray[] = {0x0300, 0x0000}; //OamData?

static u16 sBattleActionMenuTopRows[3][40];
static bool8 sBattleActionMenuTopRowHidden;
static u16 sBattleMoveMenuTopRows[6][40];
static bool8 sBattleMoveMenuTopRowHidden;

static const struct OamData sVsLetter_V_OamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sVsLetter_S_OamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 64,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AffineAnimCmd sVsLetterAffineAnimCmds0[] =
{
    AFFINEANIMCMD_FRAME(0x0080, 0x0080, 0x00, 0x00),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sVsLetterAffineAnimCmds1[] =
{
    AFFINEANIMCMD_FRAME(0x0080, 0x0080, 0x00, 0x00),
    AFFINEANIMCMD_FRAME(0x0018, 0x0018, 0x00, 0x80),
    AFFINEANIMCMD_FRAME(0x0018, 0x0018, 0x00, 0x80),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sVsLetterAffineAnimTable[] =
{
    sVsLetterAffineAnimCmds0,
    sVsLetterAffineAnimCmds1,
};

#define TAG_VS_LETTERS 10000

static const struct SpriteTemplate sVsLetter_V_SpriteTemplate =
{
    .tileTag = TAG_VS_LETTERS,
    .paletteTag = TAG_VS_LETTERS,
    .oam = &sVsLetter_V_OamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sVsLetterAffineAnimTable,
    .callback = SpriteCB_VsLetterDummy
};

static const struct SpriteTemplate sVsLetter_S_SpriteTemplate =
{
    .tileTag = TAG_VS_LETTERS,
    .paletteTag = TAG_VS_LETTERS,
    .oam = &sVsLetter_S_OamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sVsLetterAffineAnimTable,
    .callback = SpriteCB_VsLetterDummy
};

static const struct CompressedSpriteSheet sVsLettersSpriteSheet =
{
    gVsLettersGfx, 0x1000, TAG_VS_LETTERS
};

const struct BgTemplate gBattleBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 24,
        .screenSize = 3,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 28,
        // 64x32 is wide enough for SDL2 while keeping BG2's map at block 30 separate.
        .screenSize = 1,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .screenSize = 1,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
   {
        .bg = 3,
        .charBaseIndex = 2,
        .mapBaseIndex = BATTLE_TERRAIN_MAP_BASE,
        .screenSize = 1,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    },
};

static const struct WindowTemplate sStandardBattleWindowTemplates[] =
{
    [B_WIN_MSG] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MESSAGE_WINDOW_LEFT,
        .tilemapTop = BATTLE_MESSAGE_WINDOW_TOP,
        .width = BATTLE_MESSAGE_WINDOW_WIDTH,
        .height = 4,
        .paletteNum = 0,
        .baseBlock = BATTLE_MESSAGE_WINDOW_BASE_BLOCK,
    },
    [B_WIN_ACTION_PROMPT] = {
        .bg = 0,
        .tilemapLeft = BATTLE_ACTION_PROMPT_LEFT,
        .tilemapTop = BATTLE_ACTION_WINDOW_TOP,
        .width = BATTLE_ACTION_PROMPT_WIDTH,
        .height = 4,
        .paletteNum = 0,
        .baseBlock = BATTLE_ACTION_PROMPT_BASE_BLOCK,
    },
    [B_WIN_ACTION_MENU] = {
        .bg = 0,
        .tilemapLeft = BATTLE_ACTION_MENU_LEFT,
        .tilemapTop = BATTLE_ACTION_WINDOW_TOP,
        .width = BATTLE_ACTION_MENU_WIDTH,
        .height = 4,
        .paletteNum = 5,
        .baseBlock = BATTLE_ACTION_MENU_BASE_BLOCK,
    },
    [B_WIN_MOVE_NAME_1] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_WINDOW_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP,
        .width = BATTLE_MOVE_WINDOW_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_NAME_1_BASE_BLOCK,
    },
    [B_WIN_MOVE_NAME_2] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_WINDOW_SECOND_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP,
        .width = BATTLE_MOVE_WINDOW_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_NAME_2_BASE_BLOCK,
    },
    [B_WIN_MOVE_NAME_3] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_WINDOW_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP + 2,
        .width = BATTLE_MOVE_WINDOW_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_NAME_3_BASE_BLOCK,
    },
    [B_WIN_MOVE_NAME_4] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_WINDOW_SECOND_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP + 2,
        .width = BATTLE_MOVE_WINDOW_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_NAME_4_BASE_BLOCK,
    },
    [B_WIN_PP] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP,
        .width = 4,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0290,
    },
    [B_WIN_DUMMY] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP + 2,
        .width = 0,
        .height = 0,
        .paletteNum = 5,
        .baseBlock = 0x0298,
    },
    [B_WIN_PP_REMAINING] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_VALUE_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP,
        .width = 4,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0298,
    },
    [B_WIN_MOVE_TYPE] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP + 2,
        .width = BATTLE_MOVE_INFO_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_TYPE_BASE_BLOCK,
    },
    [B_WIN_SWITCH_PROMPT] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_LEFT,
        .tilemapTop = 55,
        .width = 8,
        .height = 4,
        .paletteNum = 5,
        .baseBlock = 0x02b0,
    },
    [B_WIN_YESNO] = {
        .bg = 0,
        .tilemapLeft = BATTLE_YESNO_BOX_LEFT,
        .tilemapTop = BATTLE_YESNO_BOX_TOP,
        .width = 3,
        .height = 4,
        .paletteNum = 5,
        .baseBlock = 0x0100,
    },
    [B_WIN_LEVEL_UP_BOX] = {
        .bg = 1,
        .tilemapLeft = BATTLE_LEVEL_UP_BOX_LEFT,
        .tilemapTop = BATTLE_LEVEL_UP_BOX_TOP,
        .width = 10,
        .height = 11,
        .paletteNum = 5,
        .baseBlock = 0x0100,
    },
    [B_WIN_LEVEL_UP_BANNER] = {
        .bg = 2,
        .tilemapLeft = BATTLE_LEVEL_UP_FRAME_LEFT,
        .tilemapTop = 0,
        .width = 12,
        .height = 3,
        .paletteNum = 6,
        .baseBlock = 0x016e,
    },
    [B_WIN_VS_PLAYER] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 3,
        .width = 6,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0020,
    },
    [B_WIN_VS_OPPONENT] = {
        .bg = 2,
        .tilemapLeft = 2,
        .tilemapTop = 3,
        .width = 6,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0040,
    },
    [B_WIN_VS_MULTI_PLAYER_1] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 2,
        .width = 6,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0020,
    },
    [B_WIN_VS_MULTI_PLAYER_2] = {
        .bg = 2,
        .tilemapLeft = 2,
        .tilemapTop = 2,
        .width = 6,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0040,
    },
    [B_WIN_VS_MULTI_PLAYER_3] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 6,
        .width = 6,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0060,
    },
    [B_WIN_VS_MULTI_PLAYER_4] = {
        .bg = 2,
        .tilemapLeft = 2,
        .tilemapTop = 6,
        .width = 6,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0080,
    },
    [B_WIN_VS_OUTCOME_DRAW] = {
        .bg = 0,
        .tilemapLeft = 12,
        .tilemapTop = 2,
        .width = 6,
        .height = 2,
        .paletteNum = 0,
        .baseBlock = 0x00a0,
    },
    [B_WIN_VS_OUTCOME_LEFT] = {
        .bg = 0,
        .tilemapLeft = 4,
        .tilemapTop = 2,
        .width = 7,
        .height = 2,
        .paletteNum = 0,
        .baseBlock = 0x00a0,
    },
    [B_WIN_VS_OUTCOME_RIGHT] = {
        .bg = 0,
        .tilemapLeft = 19,
        .tilemapTop = 2,
        .width = 7,
        .height = 2,
        .paletteNum = 0,
        .baseBlock = 0x00b0,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct WindowTemplate sBattleArenaWindowTemplates[] =
{
    [B_WIN_MSG] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MESSAGE_WINDOW_LEFT,
        .tilemapTop = BATTLE_MESSAGE_WINDOW_TOP,
        .width = BATTLE_MESSAGE_WINDOW_WIDTH,
        .height = 4,
        .paletteNum = 0,
        .baseBlock = BATTLE_MESSAGE_WINDOW_BASE_BLOCK,
    },
    [B_WIN_ACTION_PROMPT] = {
        .bg = 0,
        .tilemapLeft = BATTLE_ACTION_PROMPT_LEFT,
        .tilemapTop = BATTLE_ACTION_WINDOW_TOP,
        .width = BATTLE_ACTION_PROMPT_WIDTH,
        .height = 4,
        .paletteNum = 0,
        .baseBlock = BATTLE_ACTION_PROMPT_BASE_BLOCK,
    },
    [B_WIN_ACTION_MENU] = {
        .bg = 0,
        .tilemapLeft = BATTLE_ACTION_MENU_LEFT,
        .tilemapTop = BATTLE_ACTION_WINDOW_TOP,
        .width = BATTLE_ACTION_MENU_WIDTH,
        .height = 4,
        .paletteNum = 5,
        .baseBlock = BATTLE_ACTION_MENU_BASE_BLOCK,
    },
    [B_WIN_MOVE_NAME_1] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_WINDOW_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP,
        .width = BATTLE_MOVE_WINDOW_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_NAME_1_BASE_BLOCK,
    },
    [B_WIN_MOVE_NAME_2] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_WINDOW_SECOND_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP,
        .width = BATTLE_MOVE_WINDOW_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_NAME_2_BASE_BLOCK,
    },
    [B_WIN_MOVE_NAME_3] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_WINDOW_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP + 2,
        .width = BATTLE_MOVE_WINDOW_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_NAME_3_BASE_BLOCK,
    },
    [B_WIN_MOVE_NAME_4] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_WINDOW_SECOND_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP + 2,
        .width = BATTLE_MOVE_WINDOW_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_NAME_4_BASE_BLOCK,
    },
    [B_WIN_PP] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP,
        .width = 4,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0290,
    },
    [B_WIN_DUMMY] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP + 2,
        .width = 0,
        .height = 0,
        .paletteNum = 5,
        .baseBlock = 0x0298,
    },
    [B_WIN_PP_REMAINING] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_VALUE_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP,
        .width = 4,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0298,
    },
    [B_WIN_MOVE_TYPE] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_LEFT,
        .tilemapTop = BATTLE_MOVE_WINDOW_TOP + 2,
        .width = BATTLE_MOVE_INFO_WIDTH,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = BATTLE_MOVE_TYPE_BASE_BLOCK,
    },
    [B_WIN_SWITCH_PROMPT] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MOVE_INFO_LEFT,
        .tilemapTop = 55,
        .width = 8,
        .height = 4,
        .paletteNum = 5,
        .baseBlock = 0x02b0,
    },
    [B_WIN_YESNO] = {
        .bg = 0,
        .tilemapLeft = BATTLE_YESNO_BOX_LEFT,
        .tilemapTop = BATTLE_YESNO_BOX_TOP,
        .width = 3,
        .height = 4,
        .paletteNum = 5,
        .baseBlock = 0x0100,
    },
    [B_WIN_LEVEL_UP_BOX] = {
        .bg = 1,
        .tilemapLeft = BATTLE_LEVEL_UP_BOX_LEFT,
        .tilemapTop = BATTLE_LEVEL_UP_BOX_TOP,
        .width = 10,
        .height = 11,
        .paletteNum = 5,
        .baseBlock = 0x0100,
    },
    [B_WIN_LEVEL_UP_BANNER] = {
        .bg = 2,
        .tilemapLeft = BATTLE_LEVEL_UP_FRAME_LEFT,
        .tilemapTop = 0,
        .width = 12,
        .height = 3,
        .paletteNum = 6,
        .baseBlock = 0x016e,
    },
    [ARENA_WIN_PLAYER_NAME] = {
        .bg = 0,
        .tilemapLeft = 6,
        .tilemapTop = 1,
        .width = 8,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0100,
    },
    [ARENA_WIN_VS] = {
        .bg = 0,
        .tilemapLeft = 14,
        .tilemapTop = 1,
        .width = 2,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0110,
    },
    [ARENA_WIN_OPPONENT_NAME] = {
        .bg = 0,
        .tilemapLeft = 16,
        .tilemapTop = 1,
        .width = 8,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0114,
    },
    [ARENA_WIN_MIND] = {
        .bg = 0,
        .tilemapLeft = 12,
        .tilemapTop = 4,
        .width = 6,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0124,
    },
    [ARENA_WIN_SKILL] = {
        .bg = 0,
        .tilemapLeft = 12,
        .tilemapTop = 6,
        .width = 6,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0130,
    },
    [ARENA_WIN_BODY] = {
        .bg = 0,
        .tilemapLeft = 12,
        .tilemapTop = 8,
        .width = 6,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x013c,
    },
    [ARENA_WIN_JUDGMENT_TITLE] = {
        .bg = 0,
        .tilemapLeft = 8,
        .tilemapTop = 11,
        .width = 14,
        .height = 2,
        .paletteNum = 5,
        .baseBlock = 0x0148,
    },
    [ARENA_WIN_JUDGMENT_TEXT] = {
        .bg = 0,
        .tilemapLeft = BATTLE_MESSAGE_WINDOW_LEFT,
        .tilemapTop = BATTLE_MESSAGE_WINDOW_TOP,
        .width = BATTLE_MESSAGE_WINDOW_WIDTH,
        .height = 4,
        .paletteNum = 7,
        .baseBlock = BATTLE_MESSAGE_WINDOW_BASE_BLOCK,
    },
    DUMMY_WIN_TEMPLATE
};

const struct WindowTemplate *const gBattleWindowTemplates[] =
{
    [B_WIN_TYPE_NORMAL] = sStandardBattleWindowTemplates,
    [B_WIN_TYPE_ARENA]  = sBattleArenaWindowTemplates,
};

#ifdef PLATFORM_SDL2
#include "platform/rom_assets_bpee.h"

struct BattleEnvBpeeEntry {
    u16 tilesIdx;
    u16 palIdx;
};

static const struct BattleEnvBpeeEntry sBattleEnvBpeeMap[10] =
{
    [BATTLE_ENVIRONMENT_GRASS]      = { 60, 59 },
    [BATTLE_ENVIRONMENT_LONG_GRASS] = { 35, 34 },
    [BATTLE_ENVIRONMENT_SAND]       = { 45, 44 },
    [BATTLE_ENVIRONMENT_UNDERWATER] = { 63, 62 },
    [BATTLE_ENVIRONMENT_WATER]      = { 67, 66 },
    [BATTLE_ENVIRONMENT_POND]       = { 39, 38 },
    [BATTLE_ENVIRONMENT_MOUNTAIN]   = { 42, 41 },
    [BATTLE_ENVIRONMENT_CAVE]       = { 32, 31 },
    [BATTLE_ENVIRONMENT_BUILDING]   = { 28, 27 },
    [BATTLE_ENVIRONMENT_PLAIN]      = { 0xFFFF, 36 },
};

static void LoadBattleEnvTiles(u8 env, const u32 *fallbackSrc, void *dest)
{
    if (env < ARRAY_COUNT(sBattleEnvBpeeMap) && sBattleEnvBpeeMap[env].tilesIdx != 0xFFFF)
    {
        PpuAssetHandle handle = RomAssets_GetStaticHandle(ROM_CAT_BATTLE, sBattleEnvBpeeMap[env].tilesIdx);
        const struct PpuStaticAsset *asset = PpuStatic_Get(handle);
        const u8 *bpeeTiles = PpuStatic_GetData(handle);
        if (asset != NULL && bpeeTiles != NULL)
        {
            CpuCopy16(bpeeTiles, dest, asset->sizeBytes);
            return;
        }
    }
    LZDecompressVram(fallbackSrc, dest);
}

static void LoadBattleEnvPalette(u8 env, const u32 *fallbackSrc, u16 offset, u16 size)
{
    if (env < ARRAY_COUNT(sBattleEnvBpeeMap) && sBattleEnvBpeeMap[env].palIdx != 0xFFFF)
    {
        const struct PpuPaletteSlot *bpeePal = PpuPalette_GetSlot(RomAssets_GetPaletteHandle(ROM_CAT_BATTLE, sBattleEnvBpeeMap[env].palIdx));
        if (bpeePal != NULL)
        {
            LoadPalette(bpeePal->unfaded, offset, size);
            return;
        }
    }
    LoadCompressedPalette(fallbackSrc, offset, size);
}
#endif

#ifdef REQUIRE_BPEE_ROM
#define BATTLE_ENV_DATA(sym) NULL
#else
#define BATTLE_ENV_DATA(sym) (sym)
#endif

#ifdef REQUIRE_BPEE_ROM
static void LoadBattleEnvTilesIdx(u16 bpeeIdx, void *dst)
{
    const struct PpuStaticAsset *asset = PpuStatic_Get(RomAssets_GetStaticHandle(ROM_CAT_BATTLE, bpeeIdx));
    if (asset != NULL)
        CpuCopy16(PpuStatic_GetData(RomAssets_GetStaticHandle(ROM_CAT_BATTLE, bpeeIdx)), dst, asset->sizeBytes);
}

static void LoadBattleEnvPalIdx(u16 bpeeIdx)
{
    const struct PpuPaletteSlot *bpeePal = PpuPalette_GetSlot(RomAssets_GetPaletteHandle(ROM_CAT_BATTLE, bpeeIdx));
    if (bpeePal != NULL)
        LoadPalette(bpeePal->unfaded, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
}
#endif

static const struct BattleBackground sBattleEnvironmentTable[] =
{
    [BATTLE_ENVIRONMENT_GRASS] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_TallGrass),
        .tilemap = gBattleEnvironmentTilemap_TallGrass,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_TallGrass),
        .entryTilemap = gBattleEnvironmentAnimTilemap_TallGrass,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_TallGrass),
    },

    [BATTLE_ENVIRONMENT_LONG_GRASS] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_LongGrass),
        .tilemap = gBattleEnvironmentTilemap_LongGrass,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_LongGrass),
        .entryTilemap = gBattleEnvironmentAnimTilemap_LongGrass,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_LongGrass),
    },

    [BATTLE_ENVIRONMENT_SAND] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_Sand),
        .tilemap = gBattleEnvironmentTilemap_Sand,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_Sand),
        .entryTilemap = gBattleEnvironmentAnimTilemap_Sand,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_Sand),
    },

    [BATTLE_ENVIRONMENT_UNDERWATER] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_Underwater),
        .tilemap = gBattleEnvironmentTilemap_Underwater,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_Underwater),
        .entryTilemap = gBattleEnvironmentAnimTilemap_Underwater,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_Underwater),
    },

    [BATTLE_ENVIRONMENT_WATER] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_Water),
        .tilemap = gBattleEnvironmentTilemap_Water,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_Water),
        .entryTilemap = gBattleEnvironmentAnimTilemap_Water,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_Water),
    },

    [BATTLE_ENVIRONMENT_POND] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_PondWater),
        .tilemap = gBattleEnvironmentTilemap_PondWater,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_PondWater),
        .entryTilemap = gBattleEnvironmentAnimTilemap_PondWater,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_PondWater),
    },

    [BATTLE_ENVIRONMENT_MOUNTAIN] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_Rock),
        .tilemap = gBattleEnvironmentTilemap_Rock,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_Rock),
        .entryTilemap = gBattleEnvironmentAnimTilemap_Rock,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_Rock),
    },

    [BATTLE_ENVIRONMENT_CAVE] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_Cave),
        .tilemap = gBattleEnvironmentTilemap_Cave,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_Cave),
        .entryTilemap = gBattleEnvironmentAnimTilemap_Cave,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_Cave),
    },

    [BATTLE_ENVIRONMENT_BUILDING] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_Building),
        .tilemap = gBattleEnvironmentTilemap_Building,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_Building),
        .entryTilemap = gBattleEnvironmentAnimTilemap_Building,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_Building),
    },

    [BATTLE_ENVIRONMENT_PLAIN] =
    {
        .tileset = BATTLE_ENV_DATA(gBattleEnvironmentTiles_Building),
        .tilemap = gBattleEnvironmentTilemap_Building,
        .entryTileset = BATTLE_ENV_DATA(gBattleEnvironmentAnimTiles_Building),
        .entryTilemap = gBattleEnvironmentAnimTilemap_Building,
        .palette = BATTLE_ENV_DATA(gBattleEnvironmentPalette_Plain),
    },
};

static void UNUSED CB2_UnusedBattleInit(void);

static void UNUSED UnusedBattleInit(void)
{
    u8 spriteId;

    ResetSpriteData();
    spriteId = CreateSprite(&gUnusedBattleInitSprite, 0, 0, 0);
    gSprites[spriteId].invisible = TRUE;
    SetMainCallback2(CB2_UnusedBattleInit);
}

static void UNUSED CB2_UnusedBattleInit(void)
{
    AnimateSprites();
    BuildOamBuffer();
}

void BattleInitBgsAndWindows(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, gBattleBgTemplates, ARRAY_COUNT(gBattleBgTemplates));

    if (gBattleTypeFlags & BATTLE_TYPE_ARENA)
    {
        gBattleScripting.windowsType = B_WIN_TYPE_ARENA;
        SetBgTilemapBuffer(1, gBattleAnimBgTilemapBuffer);
        SetBgTilemapBuffer(2, gBattleAnimBgTilemapBuffer);
    }
    else
    {
        gBattleScripting.windowsType = B_WIN_TYPE_NORMAL;
    }

    InitWindows(gBattleWindowTemplates[gBattleScripting.windowsType]);
    DeactivateAllTextPrinters();
}

void InitBattleBgsVideo(void)
{
    DisableInterrupts(INTR_FLAG_HBLANK);
    EnableInterrupts(INTR_FLAG_VBLANK | INTR_FLAG_VCOUNT | INTR_FLAG_TIMER3 | INTR_FLAG_SERIAL);
    BattleInitBgsAndWindows();
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJWIN_ON | DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
}

void LoadBattleMenuWindowGfx(void)
{
    LoadUserWindowBorderGfx(2, 0x12, BG_PLTT_ID(1));
    LoadUserWindowBorderGfx(2, 0x22, BG_PLTT_ID(1));
    LoadCompressedPalette(gBattleWindowTextPalette, BG_PLTT_ID(5), PLTT_SIZE_4BPP);

    if (gBattleTypeFlags & BATTLE_TYPE_ARENA)
    {
        // Load graphics for the Battle Arena referee's mid-battle messages.
        Menu_LoadStdPalAt(BG_PLTT_ID(7));
        LoadMessageBoxGfx(0, 0x30, BG_PLTT_ID(7));
        gPlttBufferUnfaded[BG_PLTT_ID(7) + 6] = 0;
        CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(7) + 6], &gPlttBufferFaded[BG_PLTT_ID(7) + 6], PLTT_SIZEOF(1));
    }
}

static void LoadBattleTerrainTilemap(const void *source)
{
    u16 *tilemap = (u16 *)BG_SCREEN_ADDR(BATTLE_TERRAIN_MAP_BASE);

    LZDecompressVram(source, tilemap);
    // Block 27 contains the same neutral terrain without either platform.
    // Read each platform row before writing a destination that overlaps it.
    u16 playerPlatform[2][16];
    u8 playerPlatformTileRowShift = BATTLE_PLAYER_PLATFORM_Y_TILE_SHIFT;
    u16 y;

    CpuCopy16(tilemap + 12 * 32, playerPlatform[0], sizeof(playerPlatform[0]));
    CpuCopy16(tilemap + 13 * 32, playerPlatform[1], sizeof(playerPlatform[1]));

    for (y = 0; y < 32; y++)
    {
        u16 row[32];
        u16 x;
        u16 neutral = tilemap[1024 + (y >= 14 && y < 30 ? 11 : y) * 32];

        CpuCopy16(tilemap + y * 32, row, sizeof(row));
        CpuFill16(neutral, tilemap + y * 32, sizeof(row));
        CpuFill16(neutral, tilemap + 1024 + y * 32, sizeof(row));

        if (y >= 6 && y <= 9)
        {
            u16 shift = (BATTLE_OPPONENT_PLATFORM_SHIFT + BATTLE_OPPONENT_PLATFORM_X_FINE_SHIFT) / 8;
            u16 destY = y - BATTLE_OPPONENT_PLATFORM_Y_TILE_SHIFT;

            for (x = 14; x < 30; x++)
            {
                u16 column = x + shift;
                tilemap[column / 32 * 1024 + destY * 32 + column % 32] = row[x];
            }
        }
    }

    CpuCopy16(playerPlatform[0], tilemap + (12 + playerPlatformTileRowShift) * 32 + BATTLE_PLAYER_PLATFORM_SHIFT / 8, sizeof(playerPlatform[0]));
    CpuCopy16(playerPlatform[1], tilemap + (13 + playerPlatformTileRowShift) * 32 + BATTLE_PLAYER_PLATFORM_SHIFT / 8, sizeof(playerPlatform[1]));
}

void DrawCaughtMonBattleBackground(void)
{
    u16 *tilemap = (u16 *)BG_SCREEN_ADDR(BATTLE_TERRAIN_MAP_BASE);
    u16 y;

    // Column 63 is outside both platforms and holds each row's neutral tile.
    for (y = 0; y < 32; y++)
    {
        u16 neutral = tilemap[1024 + y * 32 + 31];

        CpuFill16(neutral, tilemap + y * 32, 32 * sizeof(*tilemap));
        CpuFill16(neutral, tilemap + 1024 + y * 32, 32 * sizeof(*tilemap));
    }
}

void DrawMainBattleBackground(void)
{
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_RECORDED_LINK))
    {
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvTilesIdx(28, (void *)(BG_CHAR_ADDR(2)));
#else
        LZDecompressVram(gBattleEnvironmentTiles_Building, (void *)(BG_CHAR_ADDR(2)));
#endif
        LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Building);
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvPalIdx(50);
#else
        LoadCompressedPalette(gBattleEnvironmentPalette_Frontier, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_GROUDON)
    {
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvTilesIdx(32, (void *)(BG_CHAR_ADDR(2)));
#else
        LZDecompressVram(gBattleEnvironmentTiles_Cave, (void *)(BG_CHAR_ADDR(2)));
#endif
        LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Cave);
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvPalIdx(30);
#else
        LoadCompressedPalette(gBattleEnvironmentPalette_Groudon, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_KYOGRE)
    {
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvTilesIdx(67, (void *)(BG_CHAR_ADDR(2)));
#else
        LZDecompressVram(gBattleEnvironmentTiles_Water, (void *)(BG_CHAR_ADDR(2)));
#endif
        LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Water);
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvPalIdx(65);
#else
        LoadCompressedPalette(gBattleEnvironmentPalette_Kyogre, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_RAYQUAZA)
    {
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvTilesIdx(48, (void *)(BG_CHAR_ADDR(2)));
#else
        LZDecompressVram(gBattleEnvironmentTiles_Rayquaza, (void *)(BG_CHAR_ADDR(2)));
#endif
        LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Rayquaza);
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvPalIdx(47);
#else
        LoadCompressedPalette(gBattleEnvironmentPalette_Rayquaza, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
    }
    else
    {
        if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        {
            u8 trainerClass = gTrainers[gTrainerBattleOpponent_A].trainerClass;
            if (trainerClass == TRAINER_CLASS_LEADER)
            {
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(28, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Building, (void *)(BG_CHAR_ADDR(2)));
#endif
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Building);
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(26);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_BuildingLeader, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                return;
            }
            else if (trainerClass == TRAINER_CLASS_CHAMPION)
            {
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(57);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_StadiumWallace, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                return;
            }
        }

        switch (GetCurrentMapBattleScene())
        {
        default:
        case MAP_BATTLE_SCENE_NORMAL:
#ifdef PLATFORM_SDL2
            LoadBattleEnvTiles(gBattleEnvironment, sBattleEnvironmentTable[gBattleEnvironment].tileset, (void *)(BG_CHAR_ADDR(2)));
            LoadBattleTerrainTilemap(sBattleEnvironmentTable[gBattleEnvironment].tilemap);
            LoadBattleEnvPalette(gBattleEnvironment, sBattleEnvironmentTable[gBattleEnvironment].palette, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#else
            LZDecompressVram(sBattleEnvironmentTable[gBattleEnvironment].tileset, (void *)(BG_CHAR_ADDR(2)));
            LoadBattleTerrainTilemap(sBattleEnvironmentTable[gBattleEnvironment].tilemap);
            LoadCompressedPalette(sBattleEnvironmentTable[gBattleEnvironment].palette, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            DayNight_RefreshTime();
            DayNight_ApplyTintToPaletteRange(BG_PLTT_ID(2), 3 * 16, 0);
            break;
        case MAP_BATTLE_SCENE_GYM:
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(28, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Building, (void *)(BG_CHAR_ADDR(2)));
#endif
            LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Building);
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvPalIdx(25);
#else
            LoadCompressedPalette(gBattleEnvironmentPalette_BuildingGym, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            break;
        case MAP_BATTLE_SCENE_MAGMA:
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
            LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvPalIdx(53);
#else
            LoadCompressedPalette(gBattleEnvironmentPalette_StadiumMagma, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            break;
        case MAP_BATTLE_SCENE_AQUA:
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
            LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvPalIdx(49);
#else
            LoadCompressedPalette(gBattleEnvironmentPalette_StadiumAqua, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            break;
        case MAP_BATTLE_SCENE_SIDNEY:
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
            LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvPalIdx(55);
#else
            LoadCompressedPalette(gBattleEnvironmentPalette_StadiumSidney, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            break;
        case MAP_BATTLE_SCENE_PHOEBE:
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
            LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvPalIdx(54);
#else
            LoadCompressedPalette(gBattleEnvironmentPalette_StadiumPhoebe, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            break;
        case MAP_BATTLE_SCENE_GLACIA:
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
            LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvPalIdx(52);
#else
            LoadCompressedPalette(gBattleEnvironmentPalette_StadiumGlacia, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            break;
        case MAP_BATTLE_SCENE_DRAKE:
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
            LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvPalIdx(51);
#else
            LoadCompressedPalette(gBattleEnvironmentPalette_StadiumDrake, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            break;
        case MAP_BATTLE_SCENE_FRONTIER:
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(28, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Building, (void *)(BG_CHAR_ADDR(2)));
#endif
            LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Building);
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvPalIdx(50);
#else
            LoadCompressedPalette(gBattleEnvironmentPalette_Frontier, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            break;
        }
    }
}

static void LoadBattleTextboxTilemap(void)
{
    u16 *tilemap = GetBgTilemapBuffer(0);

    if (tilemap == NULL)
        return;

    sBattleActionMenuTopRowHidden = FALSE;
    sBattleMoveMenuTopRowHidden = FALSE;

    // The native 32×64 map goes in the left column of a 64×64 map.
    // Tiles 30 and 31 sit outside the native 240px panel.
    LZDecompressWram(gBattleTextboxTilemap, tilemap);
    CpuCopy16(tilemap + 1024, tilemap + 2048, BG_SCREEN_SIZE);
    CpuFill16(0, tilemap + 1024, BG_SCREEN_SIZE);
    CpuFill16(0, tilemap + 3072, BG_SCREEN_SIZE);
    for (u16 row = 0; row < 32; row++)
    {
        CpuFill16(0, tilemap + row * 32 + 30, 2 * sizeof(*tilemap));
        CpuFill16(0, tilemap + 2048 + row * 32 + 30, 2 * sizeof(*tilemap));
    }

    // Extend and lower the battle message frame to cover the 320px SDL2 view.
    u16 originalMessageRows[6][30];
    for (u16 row = 0; row < 6; row++)
        CpuCopy16(tilemap + (row + 14) * 32, originalMessageRows[row], sizeof(originalMessageRows[row]));

    for (u16 y = 14; y < 16; y++)
    {
        CpuFill16(0, tilemap + y * 32, 32 * sizeof(*tilemap));
        CpuFill16(0, tilemap + 1024 + y * 32, 8 * sizeof(*tilemap));
    }

    for (u16 row = 0; row < 6; row++)
    {
        u16 *originalRow = originalMessageRows[row];
        u16 y = row + 16;
        u16 *leftBlockRow = tilemap + y * 32;
        u16 *rightBlockRow = tilemap + 1024 + y * 32;

        leftBlockRow[0] = originalRow[0];
        leftBlockRow[1] = originalRow[1];
        for (u16 x = 2; x < 32; x++)
            leftBlockRow[x] = originalRow[2];
        for (u16 x = 0; x < 6; x++)
            rightBlockRow[x] = originalRow[2];
        rightBlockRow[6] = originalRow[28];
        rightBlockRow[7] = originalRow[29];
    }

    // Extend the move selection frame across the full SDL2 view.
    u16 originalMoveRows[6][30];
    for (u16 row = 0; row < 6; row++)
        CpuCopy16(tilemap + 2048 + (row + 22) * 32, originalMoveRows[row], sizeof(originalMoveRows[row]));

    for (u16 row = 0; row < 6; row++)
    {
        u16 *originalRow = originalMoveRows[row];
        u16 *leftBlockRow = tilemap + 2048 + (row + 22) * 32;
        u16 *rightBlockRow = tilemap + 3072 + (row + 22) * 32;

        // Merge the unused middle compartment into the move list.
        leftBlockRow[19] = originalRow[2];
        leftBlockRow[20] = originalRow[2];
        // Keep the move panel's right edge and place the PP panel edge beside it.
        leftBlockRow[28] = originalRow[28];
        leftBlockRow[29] = originalRow[29];
        leftBlockRow[30] = originalRow[0];
        leftBlockRow[31] = originalRow[2];
        for (u16 x = 0; x < 6; x++)
            rightBlockRow[x] = originalRow[2];
        rightBlockRow[6] = originalRow[28];
        rightBlockRow[7] = originalRow[29];
    }

    // Extend and lower the action prompt and command frames into the right map blocks.
    u16 originalRows[6][30];
    for (u16 row = 0; row < 6; row++)
        CpuCopy16(tilemap + 2048 + (row + 2) * 32, originalRows[row], sizeof(originalRows[row]));

    for (u16 y = 34; y < 36; y++)
    {
        u16 *leftBlockRow = tilemap + 2048 + (y - 32) * 32;
        u16 *rightBlockRow = tilemap + 3072 + (y - 32) * 32;

        CpuFill16(0, leftBlockRow, 32 * sizeof(*leftBlockRow));
        CpuFill16(0, rightBlockRow, 8 * sizeof(*rightBlockRow));
    }

    for (u16 row = 0; row < 6; row++)
    {
        u16 *originalRow = originalRows[row];
        u16 y = row + 36;
        u16 *leftBlockRow = tilemap + 2048 + (y - 32) * 32;
        u16 *rightBlockRow = tilemap + 3072 + (y - 32) * 32;

        leftBlockRow[0] = originalRow[0];
        leftBlockRow[1] = originalRow[1];
        for (u16 x = 2; x < 25; x++)
            leftBlockRow[x] = originalRow[2];
        leftBlockRow[25] = originalRow[15];
        leftBlockRow[26] = originalRow[16];
        for (u16 x = 27; x < 32; x++)
            leftBlockRow[x] = originalRow[17];
        for (u16 x = 0; x < 7; x++)
            rightBlockRow[x] = originalRow[17];
        rightBlockRow[7] = originalRow[29];
    }
    CopyBgTilemapBufferToVram(0);
}

static void RestoreBattleBg0Rows(u16 *tilemap, u16 startY, const u16 (*savedRows)[40], u16 rowCount)
{
    u16 row;

    for (row = 0; row < rowCount; row++)
    {
        u16 y = startY + row;
        u16 blockOffset = (y / 32) * 2048 + (y % 32) * 32;

        CpuCopy16(savedRows[row], tilemap + blockOffset, 32 * sizeof(*tilemap));
        CpuCopy16(savedRows[row] + 32, tilemap + blockOffset + 1024, 8 * sizeof(*tilemap));
    }
}

static void HideBattleBg0Rows(u16 *tilemap, u16 startY, u16 (*savedRows)[40], u16 rowCount)
{
    u16 row;

    for (row = 0; row < rowCount; row++)
    {
        u16 y = startY + row;
        u16 blockOffset = (y / 32) * 2048 + (y % 32) * 32;

        CpuCopy16(tilemap + blockOffset, savedRows[row], 32 * sizeof(*tilemap));
        CpuCopy16(tilemap + blockOffset + 1024, savedRows[row] + 32, 8 * sizeof(*tilemap));
        CpuFill16(0, tilemap + blockOffset, 32 * sizeof(*tilemap));
        CpuFill16(0, tilemap + blockOffset + 1024, 8 * sizeof(*tilemap));
    }
}

static bool8 RestoreActiveBattleMenuViewport(u16 *tilemap)
{
    bool8 changed = FALSE;

    if (sBattleActionMenuTopRowHidden)
    {
        RestoreBattleBg0Rows(tilemap, 19, sBattleActionMenuTopRows, ARRAY_COUNT(sBattleActionMenuTopRows));
        sBattleActionMenuTopRowHidden = FALSE;
        changed = TRUE;
    }
    if (sBattleMoveMenuTopRowHidden)
    {
        RestoreBattleBg0Rows(tilemap, 36, sBattleMoveMenuTopRows, ARRAY_COUNT(sBattleMoveMenuTopRows));
        sBattleMoveMenuTopRowHidden = FALSE;
        changed = TRUE;
    }

    return changed;
}

void BattleMessagePrepareViewport(void)
{
    u16 *tilemap = GetBgTilemapBuffer(0);

    if (tilemap != NULL && RestoreActiveBattleMenuViewport(tilemap))
    {
        CopyBgTilemapBufferToVram(0);
        ProcessDma3Requests();
    }
}

void BattleActionMenuDeferViewportRows(void)
{
    u16 *tilemap = GetBgTilemapBuffer(0);
    u16 row;

    if (tilemap == NULL || !sBattleMoveMenuTopRowHidden)
        return;

    for (row = 0; row < ARRAY_COUNT(sBattleMoveMenuTopRows); row++)
    {
        u16 y = 36 + row;
        u16 blockOffset = (y / 32) * 2048 + (y % 32) * 32;

        CpuFill16(0, tilemap + blockOffset, 32 * sizeof(*tilemap));
        CpuFill16(0, tilemap + blockOffset + 1024, 8 * sizeof(*tilemap));
    }
}

void BattleActionMenuPrepareViewport(void)
{
    u16 *tilemap = GetBgTilemapBuffer(0);

    if (tilemap == NULL)
        return;

    if (sBattleMoveMenuTopRowHidden)
    {
        RestoreBattleBg0Rows(tilemap, 36, sBattleMoveMenuTopRows, ARRAY_COUNT(sBattleMoveMenuTopRows));
        sBattleMoveMenuTopRowHidden = FALSE;
    }

    if (sBattleActionMenuTopRowHidden)
        return;

    HideBattleBg0Rows(tilemap, 19, sBattleActionMenuTopRows, ARRAY_COUNT(sBattleActionMenuTopRows));
    sBattleActionMenuTopRowHidden = TRUE;
    CopyBgTilemapBufferToVram(0);
    ProcessDma3Requests();
}

void BattleMoveMenuPrepareViewport(void)
{
    u16 *tilemap = GetBgTilemapBuffer(0);

    if (tilemap == NULL)
        return;

    if (sBattleActionMenuTopRowHidden)
    {
        RestoreBattleBg0Rows(tilemap, 19, sBattleActionMenuTopRows, ARRAY_COUNT(sBattleActionMenuTopRows));
        sBattleActionMenuTopRowHidden = FALSE;
    }

    if (sBattleMoveMenuTopRowHidden)
        return;

    HideBattleBg0Rows(tilemap, 36, sBattleMoveMenuTopRows, ARRAY_COUNT(sBattleMoveMenuTopRows));
    sBattleMoveMenuTopRowHidden = TRUE;
    CopyBgTilemapBufferToVram(0);
    ProcessDma3Requests();
}

void LoadBattleTextboxAndBackground(void)
{
#ifdef PLATFORM_SDL2
    const u8 *bpeeTiles = PpuStatic_GetData(RomAssets_GetStaticHandle(ROM_CAT_BATTLE, 16));
    const struct PpuPaletteSlot *bpeePal = PpuPalette_GetSlot(RomAssets_GetPaletteHandle(ROM_CAT_BATTLE, 15));

    if (bpeeTiles != NULL)
        CpuCopy16(bpeeTiles, (void *)(BG_CHAR_ADDR(0)), 0x1000);
#ifndef REQUIRE_BPEE_ROM
    else
        LZDecompressVram(gBattleTextboxTiles, (void *)(BG_CHAR_ADDR(0)));
#endif

    LoadBattleTextboxTilemap();

    if (bpeePal != NULL)
        LoadPalette(bpeePal->unfaded, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
#ifndef REQUIRE_BPEE_ROM
    else
        LoadCompressedPalette(gBattleTextboxPalette, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
#endif
#else
    LZDecompressVram(gBattleTextboxTiles, (void *)(BG_CHAR_ADDR(0)));
    LoadBattleTextboxTilemap();
    LoadCompressedPalette(gBattleTextboxPalette, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
#endif
    LoadBattleMenuWindowGfx();
    DrawMainBattleBackground();
}

static void DrawLinkBattleParticipantPokeballs(u8 taskId, u8 multiplayerId, u8 bgId, u8 destX, u8 destY)
{
    s32 i;
    u16 pokeballStatuses = 0;
    u16 tiles[6];

    if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
    {
        if (gTasks[taskId].data[5] != 0)
        {
            switch (multiplayerId)
            {
            case 0:
                pokeballStatuses = 0x3F & gTasks[taskId].data[3];
                break;
            case 1:
                pokeballStatuses = (0xFC0 & gTasks[taskId].data[4]) >> 6;
                break;
            case 2:
                pokeballStatuses = (0xFC0 & gTasks[taskId].data[3]) >> 6;
                break;
            case 3:
                pokeballStatuses = 0x3F & gTasks[taskId].data[4];
                break;
            }
        }
        else
        {
            switch (multiplayerId)
            {
            case 0:
                pokeballStatuses = 0x3F & gTasks[taskId].data[3];
                break;
            case 1:
                pokeballStatuses = 0x3F & gTasks[taskId].data[4];
                break;
            case 2:
                pokeballStatuses = (0xFC0 & gTasks[taskId].data[3]) >> 6;
                break;
            case 3:
                pokeballStatuses = (0xFC0 & gTasks[taskId].data[4]) >> 6;
                break;
            }
        }

        for (i = 0; i < 3; i++)
            tiles[i] = ((pokeballStatuses & (3 << (i * 2))) >> (i * 2)) + 0x6001;

        CopyToBgTilemapBufferRect_ChangePalette(bgId, tiles, destX, destY, 3, 1, 0x11);
        CopyBgTilemapBufferToVram(bgId);
    }
    else
    {
        if (multiplayerId == gBattleScripting.multiplayerId)
            pokeballStatuses = gTasks[taskId].data[3];
        else
            pokeballStatuses = gTasks[taskId].data[4];

        for (i = 0; i < 6; i++)
            tiles[i] = ((pokeballStatuses & (3 << (i * 2))) >> (i * 2)) + 0x6001;

        CopyToBgTilemapBufferRect_ChangePalette(bgId, tiles, destX, destY, 6, 1, 0x11);
        CopyBgTilemapBufferToVram(bgId);
    }
}

static void DrawLinkBattleVsScreenOutcomeText(void)
{
    if (gBattleOutcome == B_OUTCOME_DREW)
    {
        BattlePutTextOnWindow(gText_Draw, B_WIN_VS_OUTCOME_DRAW);
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
    {
        if (gBattleOutcome == B_OUTCOME_WON)
        {
            switch (gLinkPlayers[gBattleScripting.multiplayerId].id)
            {
            case 0:
                BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_LEFT);
                BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_RIGHT);
                break;
            case 1:
                BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_RIGHT);
                BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_LEFT);
                break;
            case 2:
                BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_LEFT);
                BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_RIGHT);
                break;
            case 3:
                BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_RIGHT);
                BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_LEFT);
                break;
            }
        }
        else
        {
            switch (gLinkPlayers[gBattleScripting.multiplayerId].id)
            {
            case 0:
                BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_RIGHT);
                BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_LEFT);
                break;
            case 1:
                BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_LEFT);
                BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_RIGHT);
                break;
            case 2:
                BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_RIGHT);
                BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_LEFT);
                break;
            case 3:
                BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_LEFT);
                BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_RIGHT);
                break;
            }
        }
    }
    else if (gBattleOutcome == B_OUTCOME_WON)
    {
        if (gLinkPlayers[gBattleScripting.multiplayerId].id != 0)
        {
            BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_RIGHT);
            BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_LEFT);
        }
        else
        {
            BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_LEFT);
            BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_RIGHT);
        }
    }
    else
    {
        if (gLinkPlayers[gBattleScripting.multiplayerId].id != 0)
        {
            BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_LEFT);
            BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_RIGHT);
        }
        else
        {
            BattlePutTextOnWindow(gText_Win, B_WIN_VS_OUTCOME_RIGHT);
            BattlePutTextOnWindow(gText_Loss, B_WIN_VS_OUTCOME_LEFT);
        }
    }
}

void InitLinkBattleVsScreen(u8 taskId)
{
    struct LinkPlayer *linkPlayer;
    u8 *name;
    s32 i, palId;

    switch (gTasks[taskId].data[0])
    {
    case 0:
        if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
        {
            for (i = 0; i < MAX_LINK_PLAYERS; i++)
            {
                name = gLinkPlayers[i].name;
                linkPlayer = &gLinkPlayers[i];

                switch (linkPlayer->id)
                {
                case 0:
                    BattlePutTextOnWindow(name, B_WIN_VS_MULTI_PLAYER_1);
                    DrawLinkBattleParticipantPokeballs(taskId, linkPlayer->id, 1, 2, 4);
                    break;
                case 1:
                    BattlePutTextOnWindow(name, B_WIN_VS_MULTI_PLAYER_2);
                    DrawLinkBattleParticipantPokeballs(taskId, linkPlayer->id, 2, 2, 4);
                    break;
                case 2:
                    BattlePutTextOnWindow(name, B_WIN_VS_MULTI_PLAYER_3);
                    DrawLinkBattleParticipantPokeballs(taskId, linkPlayer->id, 1, 2, 8);
                    break;
                case 3:
                    BattlePutTextOnWindow(name, B_WIN_VS_MULTI_PLAYER_4);
                    DrawLinkBattleParticipantPokeballs(taskId, linkPlayer->id, 2, 2, 8);
                    break;
                }
            }
        }
        else
        {
            u8 playerId = gBattleScripting.multiplayerId;
            u8 opponentId = playerId ^ BIT_SIDE;
            u8 opponentId_copy = opponentId;

            if (gLinkPlayers[playerId].id != 0)
                opponentId = playerId, playerId = opponentId_copy;

            name = gLinkPlayers[playerId].name;
            BattlePutTextOnWindow(name, B_WIN_VS_PLAYER);

            name = gLinkPlayers[opponentId].name;
            BattlePutTextOnWindow(name, B_WIN_VS_OPPONENT);

            DrawLinkBattleParticipantPokeballs(taskId, playerId, 1, 2, 7);
            DrawLinkBattleParticipantPokeballs(taskId, opponentId, 2, 2, 7);
        }
        gTasks[taskId].data[0]++;
        break;
    case 1:
        palId = AllocSpritePalette(TAG_VS_LETTERS);
        gPlttBufferUnfaded[OBJ_PLTT_ID(palId) + 15] = gPlttBufferFaded[OBJ_PLTT_ID(palId) + 15] = RGB_WHITE;
        gBattleStruct->linkBattleVsSpriteId_V = CreateSprite(&sVsLetter_V_SpriteTemplate, 111, 80, 0);
        gBattleStruct->linkBattleVsSpriteId_S = CreateSprite(&sVsLetter_S_SpriteTemplate, 129, 80, 0);
        gSprites[gBattleStruct->linkBattleVsSpriteId_V].invisible = TRUE;
        gSprites[gBattleStruct->linkBattleVsSpriteId_S].invisible = TRUE;
        gTasks[taskId].data[0]++;
        break;
    case 2:
        if (gTasks[taskId].data[5] != 0)
        {
            gBattle_BG1_X = -(20) - (Sin2(gTasks[taskId].data[1]) / 32);
            gBattle_BG2_X = -(140) - (Sin2(gTasks[taskId].data[2]) / 32);
            gBattle_BG1_Y = -36;
            gBattle_BG2_Y = -36;
        }
        else
        {
            gBattle_BG1_X = -(20) - (Sin2(gTasks[taskId].data[1]) / 32);
            gBattle_BG1_Y = (Cos2(gTasks[taskId].data[1]) / 32) - 164;
            gBattle_BG2_X = -(140) - (Sin2(gTasks[taskId].data[2]) / 32);
            gBattle_BG2_Y = (Cos2(gTasks[taskId].data[2]) / 32) - 164;
        }

        if (gTasks[taskId].data[2] != 0)
        {
            gTasks[taskId].data[2] -= 2;
            gTasks[taskId].data[1] += 2;
        }
        else
        {
            if (gTasks[taskId].data[5] != 0)
                DrawLinkBattleVsScreenOutcomeText();

            PlaySE(SE_M_HARDEN);
            DestroyTask(taskId);
            gSprites[gBattleStruct->linkBattleVsSpriteId_V].invisible = FALSE;
            gSprites[gBattleStruct->linkBattleVsSpriteId_S].invisible = FALSE;
            SetSpriteSheetTileOffset(&gSprites[gBattleStruct->linkBattleVsSpriteId_S], 0x40);
            gSprites[gBattleStruct->linkBattleVsSpriteId_V].data[0] = 0;
            gSprites[gBattleStruct->linkBattleVsSpriteId_S].data[0] = 1;
            gSprites[gBattleStruct->linkBattleVsSpriteId_V].data[1] = gSprites[gBattleStruct->linkBattleVsSpriteId_V].x;
            gSprites[gBattleStruct->linkBattleVsSpriteId_S].data[1] = gSprites[gBattleStruct->linkBattleVsSpriteId_S].x;
            gSprites[gBattleStruct->linkBattleVsSpriteId_V].data[2] = 0;
            gSprites[gBattleStruct->linkBattleVsSpriteId_S].data[2] = 0;
        }
        break;
    }
}

void DrawBattleEntryBackground(void)
{
    if (gBattleTypeFlags & BATTLE_TYPE_LINK)
    {
        LZDecompressVram(gBattleVSFrame_Gfx, (void *)(BG_CHAR_ADDR(1)));
        LZDecompressVram(gVsLettersGfx, (void *)OBJ_VRAM0);
        LoadCompressedPalette(gBattleVSFrame_Pal, BG_PLTT_ID(6), PLTT_SIZE_4BPP);
        SetBgAttribute(1, BG_ATTR_SCREENSIZE, 1);
        SetGpuReg(REG_OFFSET_BG1CNT, 0x5C04);
        CopyToBgTilemapBuffer(1, gBattleVSFrame_Tilemap, 0, 0);
        CopyToBgTilemapBuffer(2, gBattleVSFrame_Tilemap, 0, 0);
        CopyBgTilemapBufferToVram(1);
        CopyBgTilemapBufferToVram(2);
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG1 | WININ_WIN0_BG2 | WININ_WIN0_OBJ | WININ_WIN0_CLR);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR);
        gBattle_BG1_Y = 0xFF5C;
        gBattle_BG2_Y = 0xFF5C;
        LoadCompressedSpriteSheetUsingHeap(&sVsLettersSpriteSheet);
    }
    else if (gBattleTypeFlags & (BATTLE_TYPE_FRONTIER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_EREADER_TRAINER))
    {
        if (!(gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER) || gPartnerTrainerId == TRAINER_STEVEN_PARTNER)
        {
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(24, (void *)(BG_CHAR_ADDR(1)));
#else
            LZDecompressVram(gBattleEnvironmentAnimTiles_Building, (void *)(BG_CHAR_ADDR(1)));
#endif
            LZDecompressVram(gBattleEnvironmentAnimTilemap_Building, (void *)(BG_SCREEN_ADDR(28)));
        }
        else
        {
            // Set up bg for the multi battle intro where both teams slide in facing the screen.
            // Note Steven's multi battle (which has a dedicated back pic) is excluded above.
            SetBgAttribute(1, BG_ATTR_CHARBASEINDEX, 2);
            SetBgAttribute(2, BG_ATTR_CHARBASEINDEX, 2);
            CopyToBgTilemapBuffer(1, gMultiBattleIntroBg_Opponent_Tilemap, 0, 0);
            CopyToBgTilemapBuffer(2, gMultiBattleIntroBg_Player_Tilemap, 0, 0);
            CopyBgTilemapBufferToVram(1);
            CopyBgTilemapBufferToVram(2);
        }
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_GROUDON)
    {
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvTilesIdx(29, (void *)(BG_CHAR_ADDR(1)));
#else
        LZDecompressVram(gBattleEnvironmentAnimTiles_Cave, (void *)(BG_CHAR_ADDR(1)));
#endif
        LZDecompressVram(gBattleEnvironmentAnimTilemap_Cave, (void *)(BG_SCREEN_ADDR(28)));
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_KYOGRE)
    {
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvTilesIdx(61, (void *)(BG_CHAR_ADDR(1)));
#else
        LZDecompressVram(gBattleEnvironmentAnimTiles_Underwater, (void *)(BG_CHAR_ADDR(1)));
#endif
        LZDecompressVram(gBattleEnvironmentAnimTilemap_Underwater, (void *)(BG_SCREEN_ADDR(28)));
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_RAYQUAZA)
    {
#ifdef REQUIRE_BPEE_ROM
        LoadBattleEnvTilesIdx(46, (void *)(BG_CHAR_ADDR(1)));
#else
        LZDecompressVram(gBattleEnvironmentAnimTiles_Rayquaza, (void *)(BG_CHAR_ADDR(1)));
#endif
        LZDecompressVram(gBattleEnvironmentAnimTilemap_Rayquaza, (void *)(BG_SCREEN_ADDR(28)));
    }
    else
    {
        if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        {
            u8 trainerClass = gTrainers[gTrainerBattleOpponent_A].trainerClass;
            if (trainerClass == TRAINER_CLASS_LEADER)
            {
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(24, (void *)(BG_CHAR_ADDR(1)));
#else
                LZDecompressVram(gBattleEnvironmentAnimTiles_Building, (void *)(BG_CHAR_ADDR(1)));
#endif
                LZDecompressVram(gBattleEnvironmentAnimTilemap_Building, (void *)(BG_SCREEN_ADDR(28)));
                return;
            }
            else if (trainerClass == TRAINER_CLASS_CHAMPION)
            {
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(24, (void *)(BG_CHAR_ADDR(1)));
#else
                LZDecompressVram(gBattleEnvironmentAnimTiles_Building, (void *)(BG_CHAR_ADDR(1)));
#endif
                LZDecompressVram(gBattleEnvironmentAnimTilemap_Building, (void *)(BG_SCREEN_ADDR(28)));
                return;
            }
        }

        if (GetCurrentMapBattleScene() == MAP_BATTLE_SCENE_NORMAL)
        {
            LZDecompressVram(sBattleEnvironmentTable[gBattleEnvironment].entryTileset, (void *)(BG_CHAR_ADDR(1)));
            LZDecompressVram(sBattleEnvironmentTable[gBattleEnvironment].entryTilemap, (void *)(BG_SCREEN_ADDR(28)));
        }
        else
        {
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(24, (void *)(BG_CHAR_ADDR(1)));
#else
            LZDecompressVram(gBattleEnvironmentAnimTiles_Building, (void *)(BG_CHAR_ADDR(1)));
#endif
            LZDecompressVram(gBattleEnvironmentAnimTilemap_Building, (void *)(BG_SCREEN_ADDR(28)));
        }
    }
}

bool8 LoadChosenBattleElement(u8 caseId)
{
    bool8 ret = FALSE;

    switch (caseId)
    {
    case 0:
#ifdef REQUIRE_BPEE_ROM
        {
            const void *bpeeTiles = PpuStatic_GetData(RomAssets_GetStaticHandle(ROM_CAT_BATTLE, 14));
            if (bpeeTiles != NULL)
                CpuCopy16(bpeeTiles, (void *)(BG_CHAR_ADDR(0)), 0x1000);
        }
#else
        LZDecompressVram(gBattleTextboxTiles, (void *)(BG_CHAR_ADDR(0)));
#endif
        break;
    case 1:
        LoadBattleTextboxTilemap();
        break;
    case 2:
#ifdef REQUIRE_BPEE_ROM
        {
            const struct PpuPaletteSlot *bpeePal = PpuPalette_GetSlot(RomAssets_GetPaletteHandle(ROM_CAT_BATTLE, 15));
            if (bpeePal != NULL)
                LoadPalette(bpeePal->unfaded, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
        }
#else
        LoadCompressedPalette(gBattleTextboxPalette, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
#endif
        break;
    case 3:
        if (gBattleTypeFlags & (BATTLE_TYPE_FRONTIER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_EREADER_TRAINER))
        {
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(28, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Building, (void *)(BG_CHAR_ADDR(2)));
#endif
        }
        else if (gBattleTypeFlags & BATTLE_TYPE_GROUDON)
        {
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvTilesIdx(32, (void *)(BG_CHAR_ADDR(2)));
#else
            LZDecompressVram(gBattleEnvironmentTiles_Cave, (void *)(BG_CHAR_ADDR(2)));
#endif
        }
        else
        {
            if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
            {
                u8 trainerClass = gTrainers[gTrainerBattleOpponent_A].trainerClass;
                if (trainerClass == TRAINER_CLASS_LEADER)
                {
#ifdef REQUIRE_BPEE_ROM
                    LoadBattleEnvTilesIdx(28, (void *)(BG_CHAR_ADDR(2)));
#else
                    LZDecompressVram(gBattleEnvironmentTiles_Building, (void *)(BG_CHAR_ADDR(2)));
#endif
                    break;
                }
                else if (trainerClass == TRAINER_CLASS_CHAMPION)
                {
#ifdef REQUIRE_BPEE_ROM
                    LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
                    LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
                    break;
                }
            }

            switch (GetCurrentMapBattleScene())
            {
            default:
            case MAP_BATTLE_SCENE_NORMAL:
#ifdef PLATFORM_SDL2
                LoadBattleEnvTiles(gBattleEnvironment, sBattleEnvironmentTable[gBattleEnvironment].tileset, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(sBattleEnvironmentTable[gBattleEnvironment].tileset, (void *)(BG_CHAR_ADDR(2)));
#endif
                break;
            case MAP_BATTLE_SCENE_GYM:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(28, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Building, (void *)(BG_CHAR_ADDR(2)));
#endif
                break;
            case MAP_BATTLE_SCENE_MAGMA:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
                break;
            case MAP_BATTLE_SCENE_AQUA:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
                break;
            case MAP_BATTLE_SCENE_SIDNEY:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
                break;
            case MAP_BATTLE_SCENE_PHOEBE:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
                break;
            case MAP_BATTLE_SCENE_GLACIA:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
                break;
            case MAP_BATTLE_SCENE_DRAKE:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(56, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Stadium, (void *)(BG_CHAR_ADDR(2)));
#endif
                break;
            case MAP_BATTLE_SCENE_FRONTIER:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvTilesIdx(28, (void *)(BG_CHAR_ADDR(2)));
#else
                LZDecompressVram(gBattleEnvironmentTiles_Building, (void *)(BG_CHAR_ADDR(2)));
#endif
                break;
            }
        }
        break;
    case 4:
        if (gBattleTypeFlags & (BATTLE_TYPE_FRONTIER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_EREADER_TRAINER))
        {
            LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Building);
        }
        else if (gBattleTypeFlags & BATTLE_TYPE_KYOGRE_GROUDON)
        {
            if (gGameVersion == VERSION_RUBY)
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Cave);
            else
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Water);
        }
        else
        {
            if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
            {
                u8 trainerClass = gTrainers[gTrainerBattleOpponent_A].trainerClass;
                if (trainerClass == TRAINER_CLASS_LEADER)
                {
                    LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Building);
                    break;
                }
                else if (trainerClass == TRAINER_CLASS_CHAMPION)
                {
                    LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
                    break;
                }
            }

            switch (GetCurrentMapBattleScene())
            {
            default:
            case MAP_BATTLE_SCENE_NORMAL:
                LoadBattleTerrainTilemap(sBattleEnvironmentTable[gBattleEnvironment].tilemap);
                break;
            case MAP_BATTLE_SCENE_GYM:
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Building);
                break;
            case MAP_BATTLE_SCENE_MAGMA:
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
                break;
            case MAP_BATTLE_SCENE_AQUA:
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
                break;
            case MAP_BATTLE_SCENE_SIDNEY:
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
                break;
            case MAP_BATTLE_SCENE_PHOEBE:
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
                break;
            case MAP_BATTLE_SCENE_GLACIA:
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
                break;
            case MAP_BATTLE_SCENE_DRAKE:
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Stadium);
                break;
            case MAP_BATTLE_SCENE_FRONTIER:
                LoadBattleTerrainTilemap(gBattleEnvironmentTilemap_Building);
                break;
            }
        }
        break;
    case 5:
        if (gBattleTypeFlags & (BATTLE_TYPE_FRONTIER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_EREADER_TRAINER))
        {
#ifdef REQUIRE_BPEE_ROM
            LoadBattleEnvPalIdx(50);
#else
            LoadCompressedPalette(gBattleEnvironmentPalette_Frontier, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
        }
        else if (gBattleTypeFlags & BATTLE_TYPE_KYOGRE_GROUDON)
        {
            if (gGameVersion == VERSION_RUBY)
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(30);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_Groudon, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
            else
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(65);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_Kyogre, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
        }
        else
        {
            if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
            {
                u8 trainerClass = gTrainers[gTrainerBattleOpponent_A].trainerClass;
                if (trainerClass == TRAINER_CLASS_LEADER)
                {
#ifdef REQUIRE_BPEE_ROM
                    LoadBattleEnvPalIdx(26);
#else
                    LoadCompressedPalette(gBattleEnvironmentPalette_BuildingLeader, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                    break;
                }
                else if (trainerClass == TRAINER_CLASS_CHAMPION)
                {
#ifdef REQUIRE_BPEE_ROM
                    LoadBattleEnvPalIdx(57);
#else
                    LoadCompressedPalette(gBattleEnvironmentPalette_StadiumWallace, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                    break;
                }
            }

            switch (GetCurrentMapBattleScene())
            {
            default:
            case MAP_BATTLE_SCENE_NORMAL:
#ifdef PLATFORM_SDL2
                LoadBattleEnvPalette(gBattleEnvironment, sBattleEnvironmentTable[gBattleEnvironment].palette, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#else
                LoadCompressedPalette(sBattleEnvironmentTable[gBattleEnvironment].palette, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                break;
            case MAP_BATTLE_SCENE_GYM:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(25);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_BuildingGym, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                break;
            case MAP_BATTLE_SCENE_MAGMA:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(53);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_StadiumMagma, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                break;
            case MAP_BATTLE_SCENE_AQUA:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(49);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_StadiumAqua, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                break;
            case MAP_BATTLE_SCENE_SIDNEY:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(55);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_StadiumSidney, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                break;
            case MAP_BATTLE_SCENE_PHOEBE:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(54);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_StadiumPhoebe, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                break;
            case MAP_BATTLE_SCENE_GLACIA:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(52);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_StadiumGlacia, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                break;
            case MAP_BATTLE_SCENE_DRAKE:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(51);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_StadiumDrake, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                break;
            case MAP_BATTLE_SCENE_FRONTIER:
#ifdef REQUIRE_BPEE_ROM
                LoadBattleEnvPalIdx(50);
#else
                LoadCompressedPalette(gBattleEnvironmentPalette_Frontier, BG_PLTT_ID(2), 3 * PLTT_SIZE_4BPP);
#endif
                break;
            }
        }
        break;
    case 6:
        LoadBattleMenuWindowGfx();
        break;
    default:
        ret = TRUE;
        break;
    }

    return ret;
}
