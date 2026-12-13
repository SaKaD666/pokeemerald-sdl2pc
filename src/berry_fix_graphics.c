#include "global.h"
#include "platform/gfx.h"
#include "decompress.h"
#include "graphics.h"
#include "malloc.h"

// Duplicate of sBerryFixGraphics in berry_fix_program.c
static const struct {
    const u32 *gfx;
    const u32 *tilemap;
    const u16 *pltt;
} sBerryFixGraphics[] = {
    {
        gBerryFixGbaConnect_Gfx,
        gBerryFixGbaConnect_Tilemap,
        gBerryFixGbaConnect_Pal
    }, {
        gBerryFixGameboyLogo_Gfx,
        gBerryFixGameboyLogo_Tilemap,
        gBerryFixGameboyLogo_Pal
    }, {
        gBerryFixGbaTransfer_Gfx,
        gBerryFixGbaTransfer_Tilemap,
        gBerryFixGbaTransfer_Pal
    }, {
        gBerryFixGbaTransferHighlight_Gfx,
        gBerryFixGbaTransferHighlight_Tilemap,
        gBerryFixGbaTransferHighlight_Pal
    }, {
        gBerryFixGbaTransferError_Gfx,
        gBerryFixGbaTransferError_Tilemap,
        gBerryFixGbaTransferError_Pal
    }, {
        gBerryFixWindow_Gfx,
        gBerryFixWindow_Tilemap,
        gBerryFixWindow_Pal
    }
};

// See berry_fix_program.c
static void UNUSED LoadBerryFixGraphics(u32 idx)
{
    REG_DISPCNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BLDCNT = 0;
    {
        static GfxHandle sBerryFixGfxTiles = GFX_HANDLE_INVALID;
        static GfxHandle sBerryFixGfxMap = GFX_HANDLE_INVALID;
        u32 tileSize = GetDecompressedDataSize(sBerryFixGraphics[idx].gfx);
        u32 tileCount = (tileSize + TILE_SIZE_4BPP - 1u) / TILE_SIZE_4BPP;
        u32 mapSize = GetDecompressedDataSize(sBerryFixGraphics[idx].tilemap);
        u32 allocMapBytes = (mapSize > 0x800u) ? mapSize : 0x800u;
        struct GfxLayerDesc desc = {0};

        if (sBerryFixGfxTiles != GFX_HANDLE_INVALID)
        {
            Gfx_DestroyTileSheet(sBerryFixGfxTiles);
            sBerryFixGfxTiles = GFX_HANDLE_INVALID;
        }
        if (sBerryFixGfxMap != GFX_HANDLE_INVALID)
        {
            Gfx_DestroyTilemap(sBerryFixGfxMap);
            sBerryFixGfxMap = GFX_HANDLE_INVALID;
        }
        sBerryFixGfxTiles = Gfx_CreateTileSheet(GFX_ARENA_SCENE, tileCount, 4u, NULL);
        sBerryFixGfxMap = Gfx_CreateTilemapBytes(GFX_ARENA_SCENE, allocMapBytes);
        if (sBerryFixGfxTiles != GFX_HANDLE_INVALID && tileSize > 0)
        {
            u8 *dst = Gfx_GetSheetPtr(sBerryFixGfxTiles);
            void *tmp = Alloc(tileSize);
            if (dst != NULL)
                memset(dst, 0, tileCount * TILE_SIZE_4BPP);
            if (dst != NULL && tmp != NULL)
            {
                LZ77UnCompWram(sBerryFixGraphics[idx].gfx, tmp);
                memcpy(dst, tmp, tileSize);
            }
            if (tmp != NULL)
                Free(tmp);
        }
        if (sBerryFixGfxMap != GFX_HANDLE_INVALID)
        {
            u8 *dst = Gfx_GetTilemapPtr(sBerryFixGfxMap);
            void *tmp = (mapSize > 0) ? Alloc(mapSize) : NULL;
            if (dst != NULL)
                memset(dst, 0, allocMapBytes);
            if (dst != NULL && tmp != NULL)
            {
                LZ77UnCompWram(sBerryFixGraphics[idx].tilemap, tmp);
                memcpy(dst, tmp, mapSize);
            }
            if (tmp != NULL)
                Free(tmp);
        }
        desc.tileset = sBerryFixGfxTiles;
        desc.tilemap = sBerryFixGfxMap;
        desc.isLegacy = FALSE;
        Gfx_SetLayer(0, &desc);
    }
    CpuCopy16(sBerryFixGraphics[idx].pltt, (void *)BG_PLTT, BG_PLTT_SIZE);
    REG_BG0CNT = BGCNT_SCREENBASE(31);
    REG_DISPCNT = DISPCNT_BG0_ON;
}
