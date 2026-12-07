#include "platform/ppu_alloc.h"
#include <string.h>

static bool8 IsTileUsed(const struct PpuTilePool *pool, u32 tile)
{
    return (pool->bitmap[tile >> 3] & (1u << (tile & 7u))) != 0;
}

static void SetTileUsed(struct PpuTilePool *pool, u32 tile, bool8 used)
{
    u8 mask = (u8)(1u << (tile & 7u));

    if (used)
        pool->bitmap[tile >> 3] |= mask;
    else
        pool->bitmap[tile >> 3] &= (u8)~mask;
}

void PpuAlloc_Init(struct PpuTilePool *pool, u32 totalTiles)
{
    if (pool == NULL)
        return;

    if (totalTiles > PPU_ALLOC_MAX_TILES)
        totalTiles = PPU_ALLOC_MAX_TILES;

    pool->totalTiles = totalTiles;
    PpuAlloc_Reset(pool);
}

void PpuAlloc_Reset(struct PpuTilePool *pool)
{
    if (pool == NULL)
        return;

    memset(pool->bitmap, 0, sizeof(pool->bitmap));
    pool->usedTiles = 0;

    // Reserve tile 0 as the default empty/transparent tile.
    if (pool->totalTiles > 0)
        SetTileUsed(pool, 0, TRUE);
}

u32 PpuAlloc_Alloc(struct PpuTilePool *pool, u32 tileCount)
{
    u32 runStart = 1;
    u32 runLen = 0;
    u32 i;

    if (pool == NULL || tileCount == 0 || tileCount >= pool->totalTiles)
        return PPU_ALLOC_INVALID;

    for (i = 1; i < pool->totalTiles; i++)
    {
        if (!IsTileUsed(pool, i))
        {
            if (runLen == 0)
                runStart = i;
            runLen++;
            if (runLen == tileCount)
            {
                u32 j;
                for (j = 0; j < tileCount; j++)
                    SetTileUsed(pool, runStart + j, TRUE);
                pool->usedTiles += tileCount;
                return runStart;
            }
        }
        else
        {
            runLen = 0;
        }
    }

    return PPU_ALLOC_INVALID;
}

bool8 PpuAlloc_Reserve(struct PpuTilePool *pool, u32 firstTile, u32 tileCount)
{
    u32 i;

    if (pool == NULL || tileCount == 0)
        return FALSE;

    if (firstTile >= pool->totalTiles || firstTile + tileCount > pool->totalTiles)
        return FALSE;

    for (i = 0; i < tileCount; i++)
    {
        u32 tile = firstTile + i;
        if (tile == 0)
            continue;
        if (!IsTileUsed(pool, tile))
        {
            SetTileUsed(pool, tile, TRUE);
            pool->usedTiles++;
        }
    }

    return TRUE;
}

void PpuAlloc_Free(struct PpuTilePool *pool, u32 firstTile, u32 tileCount)
{
    u32 i;

    if (pool == NULL || tileCount == 0 || firstTile == PPU_ALLOC_INVALID)
        return;

    if (firstTile >= pool->totalTiles)
        return;

    if (firstTile + tileCount > pool->totalTiles)
        tileCount = pool->totalTiles - firstTile;

    for (i = 0; i < tileCount; i++)
    {
        u32 tile = firstTile + i;
        if (tile == 0)
            continue;
        if (IsTileUsed(pool, tile))
        {
            SetTileUsed(pool, tile, FALSE);
            if (pool->usedTiles > 0)
                pool->usedTiles--;
        }
    }
}

u32 PpuAlloc_GetUsedTiles(const struct PpuTilePool *pool)
{
    if (pool == NULL)
        return 0;

    return pool->usedTiles;
}
