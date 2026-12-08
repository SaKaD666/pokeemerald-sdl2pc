#include "platform/rom_assets_bpee.h"
#include "platform/ppu_palette.h"
#include "platform/rom_loader.h"
#include "platform/debug_tools.h"

enum RomAssetEncoding
{
    ROM_ENC_RAW = 0,
    ROM_ENC_LZ77,
    ROM_ENC_RL,
    ROM_ENC_PALETTE_16,
};

struct RomAssetEntry
{
    u32 romOffset;
    u32 rawSizeBytes; // Used only for ROM_ENC_RAW
    u8 encoding;
    u8 ppuType;
};

static const struct RomAssetEntry sUiEntries[] =
{
    // text_window 1..20 tiles (0x120 bytes each, uncompressed 4bpp)
    { 0x50E87C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50E99C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50EABC, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50EBDC, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50ECFC, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50EE1C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50EF3C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50F05C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50F17C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50F29C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50F3BC, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50F4DC, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50F5FC, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50F71C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50F83C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50F95C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50FA7C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50FB9C, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50FCBC, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    { 0x50FDDC, 0x120, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    // text_window 1..20 palettes (16 colors each)
    { 0x50FEFC, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x50FF1C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x50FF3C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x50FF5C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x50FF7C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x50FF9C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x50FFBC, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x50FFDC, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x50FFFC, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x51001C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x51003C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x51005C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x51007C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x51009C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x5100BC, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x5100DC, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x5100FC, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x51011C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x51013C, 0, ROM_ENC_PALETTE_16, 0 },
    { 0x51015C, 0, ROM_ENC_PALETTE_16, 0 },
    // graphics/interface/
    [ROM_UI_IF_ARROW_CURSOR_GFX]        = { 0x614378, 0,      ROM_ENC_LZ77,       PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_OUTLINE_CURSOR_GFX]      = { 0x614338, 0,      ROM_ENC_LZ77,       PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_SCROLL_INDICATOR_GFX]    = { 0x6142C8, 0,      ROM_ENC_LZ77,       PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_RED_PAL]                 = { 0x6142A8, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_STD_MENU_PAL]            = { 0x2FF0C0, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_HOF_PC_TOPBAR_PAL]       = { 0x60F0B0, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_MAIN_MENU_BG_PAL]        = { 0x2FF0A0, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_MAIN_MENU_TEXT_PAL]      = { 0x2FF0C0, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_OPTION_MENU_EQUALS_GFX]  = { 0x55C624, 0x0040, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_OPTION_MENU_TEXT_PAL]    = { 0x55C604, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_MENU_INFO_GFX]           = { 0xDC4378, 0x2000, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_MENU_INFO1_PAL]          = { 0xDC4318, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_MENU_INFO2_PAL]          = { 0xDC4338, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_MENU_INFO3_PAL]          = { 0xDC4358, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_MON_MARKINGS_GFX]        = { 0x59E67C, 0x0800, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_MON_MARKINGS_PAL]        = { 0x59E65C, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_MON_MARKINGS_MENU_GFX]   = { 0xDC9628, 0x0320, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_MON_MARKINGS_MENU_PAL]   = { 0xDC9608, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_STATUS_ICONS_GFX]        = { 0xD96F90, 0,      ROM_ENC_LZ77,       PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_STATUS_ICONS_PAL]        = { 0xD97188, 0,      ROM_ENC_LZ77,       PPU_ASSET_PALETTE },
    [ROM_UI_IF_SWAP_LINE_GFX]           = { 0xD9AF6C, 0,      ROM_ENC_LZ77,       PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_SWAP_LINE_PAL]           = { 0xD9AFAC, 0,      ROM_ENC_LZ77,       PPU_ASSET_PALETTE },
    [ROM_UI_IF_UI_LEARN_MOVE_GFX]       = { 0x5CEA18, 0x0180, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_UI_LEARN_MOVE_PAL]       = { 0x5CE9F8, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_MYSTERY_GIFT_BORDER_GFX] = { 0x2F0568, 0,      ROM_ENC_LZ77,       PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_MYSTERY_GIFT_BORDER_PAL] = { 0x2F0548, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_IF_BLANK_GFX]               = { 0x32A5D8, 0x0800, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_BLANK_LZ_GFX]            = { 0xC0237C, 0,      ROM_ENC_LZ77,       PPU_ASSET_TILES_4BPP },
    [ROM_UI_IF_BLANK_PAL]               = { 0x58D7D0, 0,      ROM_ENC_PALETTE_16, 0 },
    // graphics/map_popup/
    [ROM_UI_MP_WOOD_GFX]                = { 0x57C684, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_WOOD_PAL]                = { 0x57F384, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_MP_WOOD_OUTLINE_GFX]        = { 0x57DD04, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_MARBLE_GFX]              = { 0x57CA44, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_MARBLE_OUTLINE_GFX]      = { 0x57E0C4, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_MARBLE_OUTLINE_PAL]      = { 0x57F3A4, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_MP_STONE_GFX]               = { 0x57CE04, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_STONE_OUTLINE_GFX]       = { 0x57E484, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_STONE_OUTLINE_PAL]       = { 0x57F3C4, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_MP_BRICK_GFX]               = { 0x57D1C4, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_BRICK_OUTLINE_GFX]       = { 0x57E844, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_BRICK_OUTLINE_PAL]       = { 0x57F3E4, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_MP_UNDERWATER_GFX]          = { 0x57D584, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_UNDERWATER_PAL]          = { 0x57F444, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_MP_UNDERWATER_OUTLINE_GFX]  = { 0x57EC04, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_UNDERWATER_OUTLINE_PAL]  = { 0x57F404, 0,      ROM_ENC_PALETTE_16, 0 },
    [ROM_UI_MP_STONE2_GFX]              = { 0x57CE04, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_STONE2_OUTLINE_GFX]      = { 0x57E484, 0x03C0, ROM_ENC_RAW,        PPU_ASSET_TILES_4BPP },
    [ROM_UI_MP_STONE2_OUTLINE_PAL]      = { 0x57F424, 0,      ROM_ENC_PALETTE_16, 0 },
    // graphics/types/
    [ROM_UI_TYPES_MOVE_TYPES_GFX]       = { 0xD971B0, 0,      ROM_ENC_LZ77,       PPU_ASSET_TILES_4BPP },
    [ROM_UI_TYPES_MOVE_TYPES_PAL]       = { 0xD97B84, 0,      ROM_ENC_LZ77,       PPU_ASSET_PALETTE },
};

static const struct RomAssetEntry sFontEntries[] =
{
    [ROM_FONT_DOWN_ARROW]            = { 0x2E968C, 0x00C0, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_DOWN_ARROW_ALT]        = { 0x2E974C, 0x00C0, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_KEYPAD_ICONS]          = { 0x2E9D90, 0x0800, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_BRAILLE]               = { 0x616128, 0x1000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_JAPANESE_BOLD]         = { 0x2EA61C, 0x2000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_LATIN_SMALL_NARROW]    = { 0x62BAE4, 0x8000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_LATIN_SMALL]           = { 0x633CE4, 0x8000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_LATIN_NARROW]          = { 0x63BEE4, 0x8000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_LATIN_SHORT]           = { 0x6440E4, 0x8000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_LATIN_NORMAL]          = { 0x64C2E4, 0x8000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_JAPANESE_SMALL]        = { 0x6544E4, 0x4000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_JAPANESE_NORMAL]       = { 0x6584E4, 0x4000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_JAPANESE_FRLG_MALE]    = { 0x65C4E4, 0x8000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_JAPANESE_FRLG_FEMALE]  = { 0x6646E4, 0x8000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
    [ROM_FONT_JAPANESE_SHORT]        = { 0x66C8E4, 0x8000, ROM_ENC_RAW, PPU_ASSET_TILES_4BPP },
};

static const struct RomAssetEntry sMonSpriteEntries[] =
{
    // graphics/balls/
    [ROM_MON_BALL_POKE_GFX]     = { 0xC0173C, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_POKE_PAL]     = { 0xC017F8, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_GREAT_GFX]    = { 0xC01818, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_GREAT_PAL]    = { 0xC018D4, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_SAFARI_GFX]   = { 0xC018F8, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_SAFARI_PAL]   = { 0xC019BC, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_ULTRA_GFX]    = { 0xC019E0, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_ULTRA_PAL]    = { 0xC01A94, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_MASTER_GFX]   = { 0xC01AB4, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_MASTER_PAL]   = { 0xC01B74, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_NET_GFX]      = { 0xC01B98, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_NET_PAL]      = { 0xC01C58, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_DIVE_GFX]     = { 0xC01C78, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_DIVE_PAL]     = { 0xC01D8C, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_NEST_GFX]     = { 0xC01DB4, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_NEST_PAL]     = { 0xC01E78, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_REPEAT_GFX]   = { 0xC01E9C, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_REPEAT_PAL]   = { 0xC01F5C, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_TIMER_GFX]    = { 0xC01F80, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_TIMER_PAL]    = { 0xC02078, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_LUXURY_GFX]   = { 0xC0209C, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_LUXURY_PAL]   = { 0xC021C8, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_PREMIER_GFX]  = { 0xC021F0, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    [ROM_MON_BALL_PREMIER_PAL]  = { 0xC017F8, 0, ROM_ENC_LZ77, PPU_ASSET_PALETTE },
    [ROM_MON_BALL_OPEN_GFX]     = { 0xC02300, 0, ROM_ENC_LZ77, PPU_ASSET_TILES_4BPP },
    // graphics/pokemon/ (2699 assets)
    #include "rom_assets_bpee_pokemon.inc"
};

static const struct RomAssetEntry sOverworldEntries[] =
{
    // graphics/trainers/ (196 assets)
    #include "rom_assets_bpee_trainers.inc"
    // graphics/object_events/ (314 assets)
    #include "rom_assets_bpee_object_events.inc"
    // graphics/field_effects/ (84 assets)
    #include "rom_assets_bpee_field_effects.inc"
    // graphics/weather/ (12 assets)
    #include "rom_assets_bpee_weather.inc"
    // graphics/door_anims/ (53 assets)
    #include "rom_assets_bpee_door_anims.inc"
    // graphics/rotating_gates/ (8 assets)
    #include "rom_assets_bpee_rotating_gates.inc"
};

static const struct RomAssetEntry sTilesetEntries[] =
{
    // data/tilesets/ (1410 assets)
    #include "rom_assets_bpee_tilesets.inc"
};

static const struct RomAssetEntry sBattleEntries[] =
{
    // Combat & Animations (712 assets)
    #include "rom_assets_bpee_battle.inc"
};

static const struct RomAssetEntry sMenuEntries[] =
{
    // Écrans & Menus principaux (1020 assets)
    #include "rom_assets_bpee_menus.inc"
    // Concours, Battle Frontier & Mini-jeux (431 assets)
    #include "rom_assets_bpee_extra_menus.inc"
};

static PpuAssetHandle sUiHandles[ARRAY_COUNT(sUiEntries)];
static PpuAssetHandle sFontHandles[ARRAY_COUNT(sFontEntries)];
static PpuAssetHandle sMonSpriteHandles[ARRAY_COUNT(sMonSpriteEntries)];
static PpuAssetHandle sOverworldHandles[ARRAY_COUNT(sOverworldEntries)];
static PpuAssetHandle sTilesetHandles[ARRAY_COUNT(sTilesetEntries)];
static PpuAssetHandle sBattleHandles[ARRAY_COUNT(sBattleEntries)];
static PpuAssetHandle sMenuHandles[ARRAY_COUNT(sMenuEntries)];

static u16 sUiPalettes[ARRAY_COUNT(sUiEntries)];
static u16 sFontPalettes[ARRAY_COUNT(sFontEntries)];
static u16 sMonSpritePalettes[ARRAY_COUNT(sMonSpriteEntries)];
static u16 sOverworldPalettes[ARRAY_COUNT(sOverworldEntries)];
static u16 sTilesetPalettes[ARRAY_COUNT(sTilesetEntries)];
static u16 sBattlePalettes[ARRAY_COUNT(sBattleEntries)];
static u16 sMenuPalettes[ARRAY_COUNT(sMenuEntries)];

struct RomCategoryTable
{
    const struct RomAssetEntry *entries;
    PpuAssetHandle *staticHandles;
    u16 *paletteHandles;
    u32 count;
};

static const struct RomCategoryTable sCategories[ROM_CAT_COUNT] =
{
    [ROM_CAT_UI]          = { sUiEntries,        sUiHandles,        sUiPalettes,        ARRAY_COUNT(sUiEntries) },
    [ROM_CAT_FONTS]       = { sFontEntries,      sFontHandles,      sFontPalettes,      ARRAY_COUNT(sFontEntries) },
    [ROM_CAT_MON_SPRITES] = { sMonSpriteEntries, sMonSpriteHandles, sMonSpritePalettes, ARRAY_COUNT(sMonSpriteEntries) },
    [ROM_CAT_OVERWORLD]   = { sOverworldEntries, sOverworldHandles, sOverworldPalettes, ARRAY_COUNT(sOverworldEntries) },
    [ROM_CAT_TILESETS]    = { sTilesetEntries,   sTilesetHandles,   sTilesetPalettes,   ARRAY_COUNT(sTilesetEntries) },
    [ROM_CAT_BATTLE]      = { sBattleEntries,    sBattleHandles,    sBattlePalettes,    ARRAY_COUNT(sBattleEntries) },
    [ROM_CAT_MENUS]       = { sMenuEntries,      sMenuHandles,      sMenuPalettes,      ARRAY_COUNT(sMenuEntries) },
};

static void InitCategory(const struct RomAssetEntry *entries,
                         u32 count,
                         PpuAssetHandle *outStaticHandles,
                         u16 *outPaletteHandles)
{
    u32 i;
    const void *ptr;

    for (i = 0; i < count; i++)
    {
        outStaticHandles[i] = PPU_ASSET_INVALID;
        outPaletteHandles[i] = PPU_PALETTE_INVALID;

        if (entries[i].romOffset == 0)
            continue;

        ptr = RomAssets_GetPtr(entries[i].romOffset);
        if (ptr == NULL)
            continue;

        switch (entries[i].encoding)
        {
        case ROM_ENC_RAW:
            outStaticHandles[i] = PpuStatic_Register(ptr, entries[i].rawSizeBytes, entries[i].ppuType, PPU_STATIC_TAG_NONE, TRUE);
            break;
        case ROM_ENC_LZ77:
            outStaticHandles[i] = PpuStatic_RegisterLZ77((const u32 *)ptr, entries[i].ppuType, PPU_STATIC_TAG_NONE, TRUE);
            break;
        case ROM_ENC_RL:
            outStaticHandles[i] = PpuStatic_RegisterRL((const u32 *)ptr, entries[i].ppuType, PPU_STATIC_TAG_NONE, TRUE);
            break;
        case ROM_ENC_PALETTE_16:
            outPaletteHandles[i] = PpuPalette_Alloc((const u16 *)ptr, PPU_PALETTE_TAG_NONE, TRUE);
            break;
        default:
            break;
        }
    }
}

void RomAssets_Init(void)
{
    u32 cat;

    for (cat = 0; cat < ROM_CAT_COUNT; cat++)
    {
        InitCategory(sCategories[cat].entries,
                     sCategories[cat].count,
                     sCategories[cat].staticHandles,
                     sCategories[cat].paletteHandles);
    }

#ifdef BOTIS_DEBUG_TOOLS
    {
        u32 staticBytes = 0;
        u32 palActive = 0;
        u32 palPersistent = 0;
        u16 palId;

        PpuStatic_GetPoolBuffer(&staticBytes);
        for (palId = 0; palId < PPU_PALETTE_MAX_SLOTS; palId++)
        {
            const struct PpuPaletteSlot *slot = PpuPalette_GetSlot(palId);
            if (slot != NULL && slot->inUse)
            {
                palActive++;
                if (slot->persistent)
                    palPersistent++;
            }
        }
        DebugLog("RomAssets_Init: PpuStatic usedBytes=%u, PpuPalette active=%u persistent=%u",
                 staticBytes, palActive, palPersistent);
    }
#endif
}

const void *RomAssets_GetPtr(u32 romOffset)
{
    u32 romSize = 0;
    const u8 *rom = RomLoader_GetData(&romSize);

    if (rom == NULL || romOffset >= romSize)
        return NULL;

    return (const void *)(rom + romOffset);
}

PpuAssetHandle RomAssets_GetStaticHandle(enum RomAssetCategory category, u32 index)
{
    if (category >= ROM_CAT_COUNT || index >= sCategories[category].count)
        return PPU_ASSET_INVALID;

    return sCategories[category].staticHandles[index];
}

u16 RomAssets_GetPaletteHandle(enum RomAssetCategory category, u32 index)
{
    if (category >= ROM_CAT_COUNT || index >= sCategories[category].count)
        return PPU_PALETTE_INVALID;

    return sCategories[category].paletteHandles[index];
}

static const u32 sRomDataOffsets[ROM_DATA_COUNT] =
{
    [ROM_DATA_SPECIES_INFO]      = 0x3203CC,
    [ROM_DATA_EXPERIENCE_TABLES] = 0x31F72C,
    [ROM_DATA_BATTLE_MOVES]      = 0x31C898,
    [ROM_DATA_ITEMS]             = 0x5839A0,
    [ROM_DATA_TRAINERS]           = 0x310030,
    [ROM_DATA_HEAL_LOCATIONS]     = 0x59F53C,
    [ROM_DATA_CONTEST_MOVES]      = 0x2FF030,
    [ROM_DATA_REGION_MAP_ENTRIES] = 0x5A147C,
    [ROM_DATA_MAP_GROUPS]         = 0x486578,
    [ROM_DATA_EVENT_SCRIPTS]       = 0,
    [ROM_DATA_TEXT_TABLES]         = 0,
    [ROM_DATA_SOUND_SONG_TABLE]    = 0x6B49F0,
    [ROM_DATA_SOUND_VOICE_GROUPS]  = 0,
    [ROM_DATA_SOUND_DIRECT_SAMPLES]= 0,
    [ROM_DATA_SOUND_WAVE_SAMPLES]  = 0,
    [ROM_DATA_SOUND_CRY_TABLES]    = 0x69DCF4,
    [ROM_DATA_SOUND_MUSIC_PLAYERS] = 0,
};

const void *RomData_GetPtr(enum RomDataTable table)
{
    if (table >= ROM_DATA_COUNT || sRomDataOffsets[table] == 0)
        return NULL;

    return RomAssets_GetPtr(sRomDataOffsets[table]);
}

const void *RomData_ResolvePtr(u32 gbaAddr)
{
    if (gbaAddr < 0x08000000u || gbaAddr >= 0x0A000000u)
        return NULL;

    return RomAssets_GetPtr(gbaAddr - 0x08000000u);
}

bool8 RomData_IsRomPtr(const void *ptr)
{
    u32 romSize = 0;
    const u8 *rom = RomLoader_GetData(&romSize);
    uintptr_t addr = (uintptr_t)ptr;
    uintptr_t base = (uintptr_t)rom;

    if (rom == NULL || ptr == NULL)
        return FALSE;

    return (addr >= base && addr < base + romSize) ? TRUE : FALSE;
}
