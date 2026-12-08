#ifndef GUARD_PLATFORM_PPU_BG_H
#define GUARD_PLATFORM_PPU_BG_H

#include "global.h"
#include "platform/ppu_static.h"
#include "platform/ppu_alloc.h"

#define PPU_BG_COUNT 4u
#define PPU_BG_MAX_TILEMAP_ENTRIES 4096u  // 64x64 tilemap max (8 KB)
#define PPU_BG_MAX_DYN_TILES_BYTES (128u * 1024u) // 128 KB per layer (4096 4bpp tiles)

struct PpuBgLayerMem
{
    u16 tilemap[PPU_BG_MAX_TILEMAP_ENTRIES];
    u8 dynTiles[PPU_BG_MAX_DYN_TILES_BYTES];
    u32 tilemapEntries;
    u32 dynTilesBytes;
    PpuAssetHandle staticTileset;
    struct PpuTilePool tilePool;
    u8 active;
};

void PpuBg_Init(void);
void PpuBg_ResetLayer(u8 bg);
void PpuBg_SetLayerActive(u8 bg, bool8 active);
bool8 PpuBg_IsLayerActive(u8 bg);
void PpuBg_SetStaticTileset(u8 bg, PpuAssetHandle handle);
void PpuBg_WriteTilemap(u8 bg, u32 entryOffset, const u16 *src, u32 entryCount);
void PpuBg_WriteDynTiles(u8 bg, u32 byteOffset, const void *src, u32 sizeBytes);
const struct PpuBgLayerMem *PpuBg_GetLayer(u8 bg);
struct PpuTilePool *PpuBg_GetTilePool(u8 bg);
u32 PpuBg_GetDynTilesGeneration(void);
u32 PpuBg_GetTilemapGeneration(void);
u32 PpuBg_GetMetaGeneration(void);

#endif // GUARD_PLATFORM_PPU_BG_H
