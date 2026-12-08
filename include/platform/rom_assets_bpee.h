#ifndef GUARD_PLATFORM_ROM_ASSETS_BPEE_H
#define GUARD_PLATFORM_ROM_ASSETS_BPEE_H

#include "global.h"
#include "platform/ppu_static.h"

enum RomAssetCategory
{
    ROM_CAT_MON_SPRITES = 0,
    ROM_CAT_TILESETS,
    ROM_CAT_UI,
    ROM_CAT_COUNT,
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

#endif // GUARD_PLATFORM_ROM_ASSETS_BPEE_H
