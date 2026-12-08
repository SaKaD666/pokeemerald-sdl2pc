#include "platform/ppu_bg.h"
#include "platform/debug_tools.h"

static struct PpuBgLayerMem sBgLayers[PPU_BG_COUNT];
static u32 sBgDynTilesGen = 1;
static u32 sBgTilemapGen = 1;
static u32 sBgMetaGen = 1;

void PpuBg_Init(void)
{
    u32 i;

    for (i = 0; i < PPU_BG_COUNT; i++)
        PpuBg_ResetLayer((u8)i);
}

void PpuBg_ResetLayer(u8 bg)
{
    if (bg >= PPU_BG_COUNT)
        return;

#ifdef BOTIS_DEBUG_TOOLS
    if (sBgLayers[bg].tilePool.totalTiles > 0 && sBgLayers[bg].tilePool.usedTiles > 0)
        DebugLog("PpuBg_ResetLayer(%u): resetting pool with %u usedTiles", bg, sBgLayers[bg].tilePool.usedTiles);
#endif
    memset(&sBgLayers[bg], 0, sizeof(sBgLayers[bg]));
    sBgLayers[bg].staticTileset = PPU_ASSET_INVALID;
    PpuAlloc_Init(&sBgLayers[bg].tilePool, PPU_BG_MAX_DYN_TILES_BYTES / 32u);
    sBgDynTilesGen++;
    sBgTilemapGen++;
    sBgMetaGen++;
}

struct PpuTilePool *PpuBg_GetTilePool(u8 bg)
{
    if (bg >= PPU_BG_COUNT)
        return NULL;

    return &sBgLayers[bg].tilePool;
}

void PpuBg_SetLayerActive(u8 bg, bool8 active)
{
    if (bg >= PPU_BG_COUNT)
        return;

    sBgLayers[bg].active = active ? 1 : 0;
    sBgMetaGen++;
}

bool8 PpuBg_IsLayerActive(u8 bg)
{
    if (bg >= PPU_BG_COUNT)
        return FALSE;

    return sBgLayers[bg].active ? TRUE : FALSE;
}

void PpuBg_SetStaticTileset(u8 bg, PpuAssetHandle handle)
{
    if (bg >= PPU_BG_COUNT)
        return;

    sBgLayers[bg].staticTileset = handle;
    sBgMetaGen++;
}

void PpuBg_WriteTilemap(u8 bg, u32 entryOffset, const u16 *src, u32 entryCount)
{
    u32 end;

    if (bg >= PPU_BG_COUNT || src == NULL || entryCount == 0)
        return;
    if (entryOffset >= PPU_BG_MAX_TILEMAP_ENTRIES)
        return;
    if (entryCount > PPU_BG_MAX_TILEMAP_ENTRIES - entryOffset)
        entryCount = PPU_BG_MAX_TILEMAP_ENTRIES - entryOffset;

    memcpy(&sBgLayers[bg].tilemap[entryOffset], src, entryCount * sizeof(u16));
    end = entryOffset + entryCount;
    if (end > sBgLayers[bg].tilemapEntries)
        sBgLayers[bg].tilemapEntries = end;
    sBgTilemapGen++;
}

void PpuBg_WriteDynTiles(u8 bg, u32 byteOffset, const void *src, u32 sizeBytes)
{
    u32 end;

    if (bg >= PPU_BG_COUNT || src == NULL || sizeBytes == 0)
        return;
    if (byteOffset >= PPU_BG_MAX_DYN_TILES_BYTES)
        return;
    if (sizeBytes > PPU_BG_MAX_DYN_TILES_BYTES - byteOffset)
        sizeBytes = PPU_BG_MAX_DYN_TILES_BYTES - byteOffset;

    memcpy(&sBgLayers[bg].dynTiles[byteOffset], src, sizeBytes);
    end = byteOffset + sizeBytes;
    if (end > sBgLayers[bg].dynTilesBytes)
        sBgLayers[bg].dynTilesBytes = end;
    sBgDynTilesGen++;
}

const struct PpuBgLayerMem *PpuBg_GetLayer(u8 bg)
{
    if (bg >= PPU_BG_COUNT)
        return NULL;

    return &sBgLayers[bg];
}

u32 PpuBg_GetDynTilesGeneration(void)
{
    return sBgDynTilesGen;
}

u32 PpuBg_GetTilemapGeneration(void)
{
    return sBgTilemapGen;
}

u32 PpuBg_GetMetaGeneration(void)
{
    return sBgMetaGen;
}
