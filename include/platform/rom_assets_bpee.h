#ifndef GUARD_PLATFORM_ROM_ASSETS_BPEE_H
#define GUARD_PLATFORM_ROM_ASSETS_BPEE_H

#include "global.h"
#include "platform/ppu_static.h"

enum RomAssetCategory
{
    ROM_CAT_UI = 0,
    ROM_CAT_FONTS,
    ROM_CAT_MON_SPRITES,
    ROM_CAT_OVERWORLD,
    ROM_CAT_TILESETS,
    ROM_CAT_BATTLE,
    ROM_CAT_MENUS,
    ROM_CAT_COUNT,
};

#define ROM_UI_TEXT_WINDOW_COUNT 20
#define ROM_UI_TEXT_WINDOW_GFX(i) (u32)(i)
#define ROM_UI_TEXT_WINDOW_PAL(i) (u32)(ROM_UI_TEXT_WINDOW_COUNT + (i))

enum RomUiInterfaceAsset
{
    ROM_UI_IF_ARROW_CURSOR_GFX = ROM_UI_TEXT_WINDOW_COUNT * 2,
    ROM_UI_IF_OUTLINE_CURSOR_GFX,
    ROM_UI_IF_SCROLL_INDICATOR_GFX,
    ROM_UI_IF_RED_PAL,
    ROM_UI_IF_STD_MENU_PAL,
    ROM_UI_IF_HOF_PC_TOPBAR_PAL,
    ROM_UI_IF_MAIN_MENU_BG_PAL,
    ROM_UI_IF_MAIN_MENU_TEXT_PAL,
    ROM_UI_IF_OPTION_MENU_EQUALS_GFX,
    ROM_UI_IF_OPTION_MENU_TEXT_PAL,
    ROM_UI_IF_MENU_INFO_GFX,
    ROM_UI_IF_MENU_INFO1_PAL,
    ROM_UI_IF_MENU_INFO2_PAL,
    ROM_UI_IF_MENU_INFO3_PAL,
    ROM_UI_IF_MON_MARKINGS_GFX,
    ROM_UI_IF_MON_MARKINGS_PAL,
    ROM_UI_IF_MON_MARKINGS_MENU_GFX,
    ROM_UI_IF_MON_MARKINGS_MENU_PAL,
    ROM_UI_IF_STATUS_ICONS_GFX,
    ROM_UI_IF_STATUS_ICONS_PAL,
    ROM_UI_IF_SWAP_LINE_GFX,
    ROM_UI_IF_SWAP_LINE_PAL,
    ROM_UI_IF_UI_LEARN_MOVE_GFX,
    ROM_UI_IF_UI_LEARN_MOVE_PAL,
    ROM_UI_IF_MYSTERY_GIFT_BORDER_GFX,
    ROM_UI_IF_MYSTERY_GIFT_BORDER_PAL,
    ROM_UI_IF_BLANK_GFX,
    ROM_UI_IF_BLANK_LZ_GFX,
    ROM_UI_IF_BLANK_PAL,
    // graphics/map_popup/
    ROM_UI_MP_WOOD_GFX,
    ROM_UI_MP_WOOD_PAL,
    ROM_UI_MP_WOOD_OUTLINE_GFX,
    ROM_UI_MP_MARBLE_GFX,
    ROM_UI_MP_MARBLE_OUTLINE_GFX,
    ROM_UI_MP_MARBLE_OUTLINE_PAL,
    ROM_UI_MP_STONE_GFX,
    ROM_UI_MP_STONE_OUTLINE_GFX,
    ROM_UI_MP_STONE_OUTLINE_PAL,
    ROM_UI_MP_BRICK_GFX,
    ROM_UI_MP_BRICK_OUTLINE_GFX,
    ROM_UI_MP_BRICK_OUTLINE_PAL,
    ROM_UI_MP_UNDERWATER_GFX,
    ROM_UI_MP_UNDERWATER_PAL,
    ROM_UI_MP_UNDERWATER_OUTLINE_GFX,
    ROM_UI_MP_UNDERWATER_OUTLINE_PAL,
    ROM_UI_MP_STONE2_GFX,
    ROM_UI_MP_STONE2_OUTLINE_GFX,
    ROM_UI_MP_STONE2_OUTLINE_PAL,
    // graphics/types/
    ROM_UI_TYPES_MOVE_TYPES_GFX,
    ROM_UI_TYPES_MOVE_TYPES_PAL,
    ROM_UI_COUNT,
};

enum RomMonSpriteAsset
{
    // graphics/balls/
    ROM_MON_BALL_POKE_GFX = 0,
    ROM_MON_BALL_POKE_PAL,
    ROM_MON_BALL_GREAT_GFX,
    ROM_MON_BALL_GREAT_PAL,
    ROM_MON_BALL_SAFARI_GFX,
    ROM_MON_BALL_SAFARI_PAL,
    ROM_MON_BALL_ULTRA_GFX,
    ROM_MON_BALL_ULTRA_PAL,
    ROM_MON_BALL_MASTER_GFX,
    ROM_MON_BALL_MASTER_PAL,
    ROM_MON_BALL_NET_GFX,
    ROM_MON_BALL_NET_PAL,
    ROM_MON_BALL_DIVE_GFX,
    ROM_MON_BALL_DIVE_PAL,
    ROM_MON_BALL_NEST_GFX,
    ROM_MON_BALL_NEST_PAL,
    ROM_MON_BALL_REPEAT_GFX,
    ROM_MON_BALL_REPEAT_PAL,
    ROM_MON_BALL_TIMER_GFX,
    ROM_MON_BALL_TIMER_PAL,
    ROM_MON_BALL_LUXURY_GFX,
    ROM_MON_BALL_LUXURY_PAL,
    ROM_MON_BALL_PREMIER_GFX,
    ROM_MON_BALL_PREMIER_PAL,
    ROM_MON_BALL_OPEN_GFX,
    ROM_MON_COUNT,
};

enum RomFontAsset
{
    ROM_FONT_DOWN_ARROW = 0,
    ROM_FONT_DOWN_ARROW_ALT,
    ROM_FONT_KEYPAD_ICONS,
    ROM_FONT_BRAILLE,
    ROM_FONT_JAPANESE_BOLD,
    ROM_FONT_LATIN_SMALL_NARROW,
    ROM_FONT_LATIN_SMALL,
    ROM_FONT_LATIN_NARROW,
    ROM_FONT_LATIN_SHORT,
    ROM_FONT_LATIN_NORMAL,
    ROM_FONT_JAPANESE_SMALL,
    ROM_FONT_JAPANESE_NORMAL,
    ROM_FONT_JAPANESE_FRLG_MALE,
    ROM_FONT_JAPANESE_FRLG_FEMALE,
    ROM_FONT_JAPANESE_SHORT,
    ROM_FONT_COUNT,
};

/**
 * Pre-decompress and register configured BPEE ROM asset categories into
 * PpuStatic / PpuPalette (persistent = TRUE) at boot.
 */
void RomAssets_Init(void);

/**
 * Return a direct pointer into the in-RAM BPEE ROM buffer at the given
 * ROM offset, or NULL if the ROM is not loaded or the offset is out of range.
 */
const void *RomAssets_GetPtr(u32 romOffset);

/**
 * Return the pre-registered PpuStatic handle for a given category and index,
 * or PPU_ASSET_INVALID if not yet migrated/registered.
 */
PpuAssetHandle RomAssets_GetStaticHandle(enum RomAssetCategory category, u32 index);

/**
 * Return the pre-registered PpuPalette slot for a given category and index,
 * or PPU_PALETTE_INVALID if not yet migrated/registered.
 */
u16 RomAssets_GetPaletteHandle(enum RomAssetCategory category, u32 index);

/**
 * Logical data tables in the in-RAM BPEE ROM buffer.
 */
enum RomDataTable
{
    ROM_DATA_SPECIES_INFO = 0,
    ROM_DATA_EXPERIENCE_TABLES,
    ROM_DATA_BATTLE_MOVES,
    ROM_DATA_ITEMS,
    ROM_DATA_TRAINERS,
    ROM_DATA_HEAL_LOCATIONS,
    ROM_DATA_CONTEST_MOVES,
    ROM_DATA_REGION_MAP_ENTRIES,
    ROM_DATA_MAP_GROUPS,
    ROM_DATA_EVENT_SCRIPTS,
    ROM_DATA_TEXT_TABLES,
    ROM_DATA_SOUND_SONG_TABLE,
    ROM_DATA_SOUND_VOICE_GROUPS,
    ROM_DATA_SOUND_DIRECT_SAMPLES,
    ROM_DATA_SOUND_WAVE_SAMPLES,
    ROM_DATA_SOUND_CRY_TABLES,
    ROM_DATA_SOUND_MUSIC_PLAYERS,
    ROM_DATA_COUNT,
};

/**
 * Return a direct pointer to a logical data table in the in-RAM BPEE ROM
 * buffer, or NULL if not yet mapped or ROM not loaded.
 */
const void *RomData_GetPtr(enum RomDataTable table);

/**
 * Translate a GBA ROM address (0x08xxxxxx) to a pointer in the in-RAM BPEE
 * ROM buffer, or NULL if out of range or ROM not loaded.
 */
const void *RomData_ResolvePtr(u32 gbaAddr);

/**
 * Return TRUE if ptr points inside the in-RAM BPEE ROM buffer.
 */
bool8 RomData_IsRomPtr(const void *ptr);

#endif // GUARD_PLATFORM_ROM_ASSETS_BPEE_H
