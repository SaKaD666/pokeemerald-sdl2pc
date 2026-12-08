#include "platform/rom_assets_bpee.h"
#include "platform/ppu_palette.h"
#include "platform/rom_loader.h"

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

static const struct RomAssetEntry sMonSpriteEntries[] =
{
    // Populated progressively as Pokémon sprite assets are migrated to BPEE ROM.
    { 0, 0, 0, 0 }
};

static const struct RomAssetEntry sTilesetEntries[] =
{
    // Populated progressively as tileset assets are migrated to BPEE ROM.
    { 0, 0, 0, 0 }
};

static const struct RomAssetEntry sUiEntries[] =
{
    // Populated progressively as UI assets are migrated to BPEE ROM.
    { 0, 0, 0, 0 }
};

static PpuAssetHandle sMonSpriteHandles[ARRAY_COUNT(sMonSpriteEntries)];
static PpuAssetHandle sTilesetHandles[ARRAY_COUNT(sTilesetEntries)];
static PpuAssetHandle sUiHandles[ARRAY_COUNT(sUiEntries)];

static u16 sMonSpritePalettes[ARRAY_COUNT(sMonSpriteEntries)];
static u16 sTilesetPalettes[ARRAY_COUNT(sTilesetEntries)];
static u16 sUiPalettes[ARRAY_COUNT(sUiEntries)];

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
    InitCategory(sMonSpriteEntries, ARRAY_COUNT(sMonSpriteEntries), sMonSpriteHandles, sMonSpritePalettes);
    InitCategory(sTilesetEntries, ARRAY_COUNT(sTilesetEntries), sTilesetHandles, sTilesetPalettes);
    InitCategory(sUiEntries, ARRAY_COUNT(sUiEntries), sUiHandles, sUiPalettes);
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
    switch (category)
    {
    case ROM_CAT_MON_SPRITES:
        return (index < ARRAY_COUNT(sMonSpriteHandles)) ? sMonSpriteHandles[index] : PPU_ASSET_INVALID;
    case ROM_CAT_TILESETS:
        return (index < ARRAY_COUNT(sTilesetHandles)) ? sTilesetHandles[index] : PPU_ASSET_INVALID;
    case ROM_CAT_UI:
        return (index < ARRAY_COUNT(sUiHandles)) ? sUiHandles[index] : PPU_ASSET_INVALID;
    default:
        return PPU_ASSET_INVALID;
    }
}

u16 RomAssets_GetPaletteHandle(enum RomAssetCategory category, u32 index)
{
    switch (category)
    {
    case ROM_CAT_MON_SPRITES:
        return (index < ARRAY_COUNT(sMonSpritePalettes)) ? sMonSpritePalettes[index] : PPU_PALETTE_INVALID;
    case ROM_CAT_TILESETS:
        return (index < ARRAY_COUNT(sTilesetPalettes)) ? sTilesetPalettes[index] : PPU_PALETTE_INVALID;
    case ROM_CAT_UI:
        return (index < ARRAY_COUNT(sUiPalettes)) ? sUiPalettes[index] : PPU_PALETTE_INVALID;
    default:
        return PPU_PALETTE_INVALID;
    }
}
