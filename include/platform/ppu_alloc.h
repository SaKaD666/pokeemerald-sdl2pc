#ifndef GUARD_PLATFORM_PPU_ALLOC_H
#define GUARD_PLATFORM_PPU_ALLOC_H

#include "global.h"

#define PPU_ALLOC_INVALID   0xFFFFFFFFu
#define PPU_ALLOC_MAX_TILES 8192u

struct PpuTilePool
{
    u8 bitmap[PPU_ALLOC_MAX_TILES / 8u];
    u32 totalTiles;
    u32 usedTiles;
};

void PpuAlloc_Init(struct PpuTilePool *pool, u32 totalTiles);
u32 PpuAlloc_Alloc(struct PpuTilePool *pool, u32 tileCount);
bool8 PpuAlloc_Reserve(struct PpuTilePool *pool, u32 firstTile, u32 tileCount);
void PpuAlloc_Free(struct PpuTilePool *pool, u32 firstTile, u32 tileCount);
void PpuAlloc_Reset(struct PpuTilePool *pool);
u32 PpuAlloc_GetUsedTiles(const struct PpuTilePool *pool);

#endif // GUARD_PLATFORM_PPU_ALLOC_H
