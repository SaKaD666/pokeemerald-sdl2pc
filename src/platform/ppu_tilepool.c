#include "platform/ppu_tilepool.h"
#include "platform/debug_tools.h"

static struct PpuTilePool sBgTilePools[PPU_TILEPOOL_BG_COUNT];
static struct PpuTilePool sObjTilePool;

void PpuTilePool_Init(void)
{
    u32 i;

    for (i = 0; i < PPU_TILEPOOL_BG_COUNT; i++)
    {
#ifdef BOTIS_DEBUG_TOOLS
        if (sBgTilePools[i].totalTiles > 0 && sBgTilePools[i].usedTiles > 0)
            DebugLog("PpuTilePool_Init: resetting BG%u pool with %u usedTiles", i, sBgTilePools[i].usedTiles);
#endif
        PpuAlloc_Init(&sBgTilePools[i], PPU_TILEPOOL_BG_TILES);
    }

#ifdef BOTIS_DEBUG_TOOLS
    if (sObjTilePool.totalTiles > 0 && sObjTilePool.usedTiles > 0)
        DebugLog("PpuTilePool_Init: resetting OBJ pool with %u usedTiles", sObjTilePool.usedTiles);
#endif
    PpuAlloc_Init(&sObjTilePool, PPU_TILEPOOL_OBJ_TILES);
}

struct PpuTilePool *PpuTilePool_GetBg(u8 bg)
{
    if (bg >= PPU_TILEPOOL_BG_COUNT)
        return NULL;

    return &sBgTilePools[bg];
}

struct PpuTilePool *PpuTilePool_GetObj(void)
{
    return &sObjTilePool;
}
