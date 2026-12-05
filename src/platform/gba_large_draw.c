#ifdef RENDERER_LARGE_DRAW
#include "global.h"
#include "bg.h"
#include <stdbool.h>
#include "day_night.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "main.h"
#include "platform/dma.h"
#include "platform/framedraw.h"
#include "platform/debug_tools.h"
#include "platform/gpu_renderer.h"
#ifdef PLATFORM_SDL2
#include "sprite.h"
#ifdef PERF_PROFILE_LOG
extern uint64_t SDL_GetPerformanceCounter(void);
struct PerfDrawStats {
    uint64_t oamTicks;
    uint64_t bgTicks[4];
    uint64_t sprTicks;
    uint64_t dmaTicks;
    uint64_t backdropTicks;
    uint64_t compTicks;
    uint64_t glowTicks;
    uint64_t scanTicks;
    uint32_t directFrames;
    uint32_t slowFrames;
    uint32_t winFrames;
    uint32_t blendFrames;
    uint32_t semiFrames;
    uint32_t weatherIdFrames;
    uint32_t bgCacheHits;
    uint32_t bgCacheMisses;
};
struct PerfDrawStats gPerfDrawStats;
#endif
#endif

#define mosaicBGEffectX (REG_MOSAIC & 0xF)
#define mosaicBGEffectY ((REG_MOSAIC >> 4) & 0xF)
#define mosaicSpriteEffectX ((REG_MOSAIC >> 8) & 0xF)
#define mosaicSpriteEffectY ((REG_MOSAIC >> 12) & 0xF)
#define applyBGHorizontalMosaicEffect(x) (x - (x % (mosaicBGEffectX+1)))
#define applyBGVerticalMosaicEffect(y) (y - (y % (mosaicBGEffectY+1)))
#define applySpriteHorizontalMosaicEffect(x) (x - (x % (mosaicSpriteEffectX+1)))
#define applySpriteVerticalMosaicEffect(y) (y - (y % (mosaicSpriteEffectY+1)))

#define getAlphaBit(x) ((x >> 15) & 1)
#define getRedChannel(x) ((x >>  0) & 0x1F)
#define getGreenChannel(x) ((x >>  5) & 0x1F)
#define getBlueChannel(x) ((x >>  10) & 0x1F)
#define isbgEnabled(x) ((REG_DISPCNT >> 8) & 0xF) & (1 << x)

#define WINMASK_BG0    (1 << 0)
#define WINMASK_BG1    (1 << 1)
#define WINMASK_BG2    (1 << 2)
#define WINMASK_BG3    (1 << 3)
#define WINMASK_OBJ    (1 << 4)
#define WINMASK_CLR    (1 << 5)
#define WINMASK_WINOUT  (1 << 6)

struct scanlineData {
    uint16_t layers[4][DISPLAY_WIDTH];
    uint16_t spriteLayers[4][DISPLAY_WIDTH];
    uint16_t bgcnts[4];
    uint16_t winMask[DISPLAY_WIDTH];
    //priority bookkeeping
    char bgtoprio[4]; //background to priority
    char prioritySortedBgs[4][4];
    char prioritySortedBgsCount[4];
};

struct bgPriority {
    char priority;
    char subPriority;
};

static const uint16_t bgMapSizes[][2] =
{
    {32, 32},
    {64, 32},
    {32, 64},
    {64, 64},
};

#define BG_ROW_CACHE_MAX_TILES ((DISPLAY_WIDTH / 8) + 2)

struct BgRowTileEntry {
    const uint8_t *tileData;
    const uint16_t *tilePal;
    uint8_t span;
    uint8_t tileXStart;
    uint8_t flags; // bit 0: hFlip, bit 1: vFlip
};

struct BgRowTileCache {
    uint32_t frameId;
    uint16_t control;
    uint16_t hoffs;
    uint32_t rowBase;
    uint8_t count;
    bool hasNonEmpty;
    struct BgRowTileEntry tiles[BG_ROW_CACHE_MAX_TILES];
    uint16_t weatherPal[16][16];
};

static uint32_t sCurrentFrameId;
static struct BgRowTileCache sBgRowTileCache[4];
static bool sFrameWeatherIdentity;

static inline bool HasMidFrameGraphicsIntr(void)
{
    if ((REG_DISPSTAT & DISPSTAT_HBLANK_INTR) && gMain.hblankCallback != NULL)
        return true;
    return (REG_DISPSTAT & DISPSTAT_VCOUNT_INTR) && gMain.vcountCallback != NULL;
}

static void memsetu16(uint16_t *dst, uint16_t fill, size_t count)
{
    uint64_t fill64 = (uint64_t)fill * 0x0001000100010001ULL;
    size_t i = 0;

    while (i + 4 <= count)
    {
        memcpy(dst + i, &fill64, sizeof(fill64));
        i += 4;
    }
    while (i < count)
    {
        dst[i++] = fill;
    }
}

static inline void Draw4bppTileSpan(uint16_t *dst, const uint8_t *rowData, const uint16_t *tilePal,
                                    unsigned int tileXStart, unsigned int span, bool hFlip, uint32_t packed,
                                    bool fillBackdrop, uint16_t backdropColor)
{
    if (span == 8)
    {
        if (!hFlip)
        {
            uint32_t p0 = packed & 0x0Fu, p1 = (packed >> 4) & 0x0Fu;
            uint32_t p2 = (packed >> 8) & 0x0Fu, p3 = (packed >> 12) & 0x0Fu;
            uint32_t p4 = (packed >> 16) & 0x0Fu, p5 = (packed >> 20) & 0x0Fu;
            uint32_t p6 = (packed >> 24) & 0x0Fu, p7 = (packed >> 28) & 0x0Fu;
            if (((packed - 0x11111111u) & ~packed & 0x88888888u) == 0)
            {
                uint64_t out0 = ((uint64_t)tilePal[p0]
                                | ((uint64_t)tilePal[p1] << 16)
                                | ((uint64_t)tilePal[p2] << 32)
                                | ((uint64_t)tilePal[p3] << 48))
                                | 0x8000800080008000ULL;
                uint64_t out1 = ((uint64_t)tilePal[p4]
                                | ((uint64_t)tilePal[p5] << 16)
                                | ((uint64_t)tilePal[p6] << 32)
                                | ((uint64_t)tilePal[p7] << 48))
                                | 0x8000800080008000ULL;
                memcpy(dst, &out0, sizeof(out0));
                memcpy(dst + 4, &out1, sizeof(out1));
            }
            else if (fillBackdrop)
            {
                uint64_t out0 = (uint64_t)(p0 ? (tilePal[p0] | 0x8000) : backdropColor)
                              | ((uint64_t)(p1 ? (tilePal[p1] | 0x8000) : backdropColor) << 16)
                              | ((uint64_t)(p2 ? (tilePal[p2] | 0x8000) : backdropColor) << 32)
                              | ((uint64_t)(p3 ? (tilePal[p3] | 0x8000) : backdropColor) << 48);
                uint64_t out1 = (uint64_t)(p4 ? (tilePal[p4] | 0x8000) : backdropColor)
                              | ((uint64_t)(p5 ? (tilePal[p5] | 0x8000) : backdropColor) << 16)
                              | ((uint64_t)(p6 ? (tilePal[p6] | 0x8000) : backdropColor) << 32)
                              | ((uint64_t)(p7 ? (tilePal[p7] | 0x8000) : backdropColor) << 48);
                memcpy(dst, &out0, sizeof(out0));
                memcpy(dst + 4, &out1, sizeof(out1));
            }
            else
            {
                if (p0) dst[0] = tilePal[p0] | 0x8000;
                if (p1) dst[1] = tilePal[p1] | 0x8000;
                if (p2) dst[2] = tilePal[p2] | 0x8000;
                if (p3) dst[3] = tilePal[p3] | 0x8000;
                if (p4) dst[4] = tilePal[p4] | 0x8000;
                if (p5) dst[5] = tilePal[p5] | 0x8000;
                if (p6) dst[6] = tilePal[p6] | 0x8000;
                if (p7) dst[7] = tilePal[p7] | 0x8000;
            }
        }
        else
        {
            uint32_t p0 = (packed >> 28) & 0x0Fu, p1 = (packed >> 24) & 0x0Fu;
            uint32_t p2 = (packed >> 20) & 0x0Fu, p3 = (packed >> 16) & 0x0Fu;
            uint32_t p4 = (packed >> 12) & 0x0Fu, p5 = (packed >> 8) & 0x0Fu;
            uint32_t p6 = (packed >> 4) & 0x0Fu, p7 = packed & 0x0Fu;
            if (((packed - 0x11111111u) & ~packed & 0x88888888u) == 0)
            {
                uint64_t out0 = ((uint64_t)tilePal[p0]
                                | ((uint64_t)tilePal[p1] << 16)
                                | ((uint64_t)tilePal[p2] << 32)
                                | ((uint64_t)tilePal[p3] << 48))
                                | 0x8000800080008000ULL;
                uint64_t out1 = ((uint64_t)tilePal[p4]
                                | ((uint64_t)tilePal[p5] << 16)
                                | ((uint64_t)tilePal[p6] << 32)
                                | ((uint64_t)tilePal[p7] << 48))
                                | 0x8000800080008000ULL;
                memcpy(dst, &out0, sizeof(out0));
                memcpy(dst + 4, &out1, sizeof(out1));
            }
            else if (fillBackdrop)
            {
                uint64_t out0 = (uint64_t)(p0 ? (tilePal[p0] | 0x8000) : backdropColor)
                              | ((uint64_t)(p1 ? (tilePal[p1] | 0x8000) : backdropColor) << 16)
                              | ((uint64_t)(p2 ? (tilePal[p2] | 0x8000) : backdropColor) << 32)
                              | ((uint64_t)(p3 ? (tilePal[p3] | 0x8000) : backdropColor) << 48);
                uint64_t out1 = (uint64_t)(p4 ? (tilePal[p4] | 0x8000) : backdropColor)
                              | ((uint64_t)(p5 ? (tilePal[p5] | 0x8000) : backdropColor) << 16)
                              | ((uint64_t)(p6 ? (tilePal[p6] | 0x8000) : backdropColor) << 32)
                              | ((uint64_t)(p7 ? (tilePal[p7] | 0x8000) : backdropColor) << 48);
                memcpy(dst, &out0, sizeof(out0));
                memcpy(dst + 4, &out1, sizeof(out1));
            }
            else
            {
                if (p0) dst[0] = tilePal[p0] | 0x8000;
                if (p1) dst[1] = tilePal[p1] | 0x8000;
                if (p2) dst[2] = tilePal[p2] | 0x8000;
                if (p3) dst[3] = tilePal[p3] | 0x8000;
                if (p4) dst[4] = tilePal[p4] | 0x8000;
                if (p5) dst[5] = tilePal[p5] | 0x8000;
                if (p6) dst[6] = tilePal[p6] | 0x8000;
                if (p7) dst[7] = tilePal[p7] | 0x8000;
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < span; i++)
        {
            unsigned int tileX = hFlip ? (7 - (tileXStart + i)) : (tileXStart + i);
            uint8_t pixel = rowData[tileX >> 1];
            pixel = (tileX & 1) ? (pixel >> 4) : (pixel & 0xF);
            if (pixel != 0)
                dst[i] = tilePal[pixel] | 0x8000;
            else if (fillBackdrop)
                dst[i] = backdropColor;
        }
    }
}

static bool RenderBGScanline(int bgNum, uint16_t control, uint16_t hoffs, uint16_t voffs, int lineNum, uint16_t *line,
                             bool fillBackdrop, uint16_t backdropColor, bool allowRowCache)
{
    unsigned int charBaseBlock = (control >> 2) & 3;
    unsigned int screenBaseBlock = (control >> 8) & 0x1F;
    unsigned int bitsPerPixel = ((control >> 7) & 1) ? 8 : 4;
    unsigned int mapWidth = bgMapSizes[control >> 14][0];
    unsigned int mapHeight = bgMapSizes[control >> 14][1];
    const uint16_t *bgmap = (const uint16_t *)BG_SCREEN_ADDR(screenBaseBlock);
    uint8_t *bgtiles = (uint8_t *)BG_CHAR_ADDR(charBaseBlock);
    uint16_t *pal = (uint16_t *)PLTT;
    const struct FieldTileSource *const *fieldSources = NULL;
    unsigned int viewWidth = DISPLAY_WIDTH;
#ifdef PLATFORM_SDL2
    if (IsFrameViewGbaSize())
        viewWidth = GBA_DISPLAY_WIDTH;
    u32 mapEntryLimit = (BG_VRAM_SIZE - screenBaseBlock * BG_SCREEN_SIZE) / sizeof(*bgmap);
#endif

    if ((control >> 14) == 1 && bitsPerPixel == 4)
        fieldSources = GetDisplayedFieldTileSources(bgNum, screenBaseBlock);

    hoffs &= 0x1FF;
    voffs &= 0x1FF;

    if (!(control & BGCNT_MOSAIC) || (REG_MOSAIC & 0xFF) == 0)
    {
        unsigned int yy = (lineNum + voffs) & 0x1FF;
        unsigned int blockY = (mapHeight == 64) ? (yy >> 8) : 0;
        unsigned int rowBase = blockY * (mapWidth >> 5) * 0x400 + ((yy & 0xFF) >> 3) * 32;
        unsigned int baseTileY = yy & 7;
        const struct Tileset *cachedWeatherTileset = NULL;
        unsigned int cachedWeatherPalNum = 0xFF;
        uint16_t cachedWeatherPal[16];
        bool weatherIdentity = (fieldSources != NULL) ? sFrameWeatherIdentity : TRUE;
        bool canCacheRow = (bitsPerPixel == 4 && allowRowCache);
        struct BgRowTileCache *rowCache = &sBgRowTileCache[bgNum];
        if (canCacheRow && rowCache->frameId == sCurrentFrameId && rowCache->control == control
         && rowCache->hoffs == hoffs && rowCache->rowBase == rowBase)
        {
#ifdef PERF_PROFILE_LOG
            gPerfDrawStats.bgCacheHits++;
#endif
            if (!rowCache->hasNonEmpty)
            {
                if (fillBackdrop)
                    memsetu16(line, backdropColor, viewWidth);
                return false;
            }
            bool hasPixels = false;
            unsigned int x = 0;
            for (uint8_t t = 0; t < rowCache->count; t++)
            {
                const struct BgRowTileEntry *cached = &rowCache->tiles[t];
                if (cached->tileData != NULL)
                {
                    unsigned int tileY = (cached->flags & 2) ? (7 - baseTileY) : baseTileY;
                    const uint8_t *rowData = cached->tileData + tileY * 4;
                    uint32_t packed;
                    memcpy(&packed, rowData, sizeof(packed));
                    if (packed != 0)
                    {
                        hasPixels = true;
                        Draw4bppTileSpan(&line[x], rowData, cached->tilePal,
                                         cached->tileXStart, cached->span,
                                         (cached->flags & 1) != 0, packed,
                                         fillBackdrop, backdropColor);
                    }
                    else if (fillBackdrop)
                    {
                        memsetu16(&line[x], backdropColor, cached->span);
                    }
                }
                else if (fillBackdrop)
                {
                    memsetu16(&line[x], backdropColor, cached->span);
                }
                x += cached->span;
            }
            return hasPixels;
        }
        bool hasPixels = false;
        bool populateCache = canCacheRow;
#ifdef PERF_PROFILE_LOG
        gPerfDrawStats.bgCacheMisses++;
#endif
        uint8_t cacheCount = 0;
        bool cacheHasNonEmpty = false;
        bool tile0Empty = false;
        const bool isWideMap = (mapWidth == 64);
        const unsigned int tileBytes = bitsPerPixel * 8;
#ifdef PLATFORM_SDL2
        u32 packedBankCount = 0;
        const u8 *packedBanks = GetPublishedBgTilemapPackedBanks(bgNum, control, sizeof(*bgmap), &packedBankCount);
        bool fieldUi = bgNum == 0 && screenBaseBlock == FIELD_UI_MAP_BASE
                    && charBaseBlock == FIELD_UI_CHAR_BASE && (control >> 14) == FIELD_UI_SCREEN_SIZE
                    && bitsPerPixel == 4 && IsWideFieldUi();
        const u32 charVramBase = charBaseBlock * BG_CHAR_SIZE;
#endif
        if (bitsPerPixel == 4
#ifdef PLATFORM_SDL2
         && charVramBase + TILE_SIZE_4BPP <= BG_VRAM_SIZE
#endif
        )
        {
            uint64_t t0[4];
            memcpy(t0, bgtiles, sizeof(t0));
            tile0Empty = (t0[0] | t0[1] | t0[2] | t0[3]) == 0;
        }

        for (unsigned int x = 0; x < viewWidth; )
        {
            unsigned int xx = (x + hoffs) & 0x1FF;
            unsigned int tileXStart = xx & 7;
            unsigned int span = 8 - tileXStart;
            if (x + span > viewWidth)
                span = viewWidth - x;

            unsigned int blockX = isWideMap ? (xx >> 8) : 0;
            unsigned int tileIndex = rowBase + blockX * 0x400 + ((xx & 0xFF) >> 3);
#ifdef PLATFORM_SDL2
            if (tileIndex >= mapEntryLimit)
            {
                if (populateCache && cacheCount < BG_ROW_CACHE_MAX_TILES)
                {
                    rowCache->tiles[cacheCount++] = (struct BgRowTileEntry){
                        .tileData = NULL,
                        .span = (uint8_t)span,
                    };
                }
                if (fillBackdrop)
                    memsetu16(&line[x], backdropColor, span);
                x += span;
                continue;
            }
#endif
            uint16_t entry = bgmap[tileIndex];
            unsigned int tileNum = entry & 0x3FF;
#ifdef PLATFORM_SDL2
            u8 banks = (packedBanks != NULL && tileIndex < packedBankCount)
                     ? ((packedBanks[tileIndex >> 2] >> ((tileIndex & 3) << 1)) & 3)
                     : 0;
            if (tile0Empty && tileNum == 0 && !(banks & BG_TILEMAP_TILE_BANK))
            {
                if (populateCache && cacheCount < BG_ROW_CACHE_MAX_TILES)
                {
                    rowCache->tiles[cacheCount++] = (struct BgRowTileEntry){
                        .tileData = NULL,
                        .span = (uint8_t)span,
                    };
                }
                if (fillBackdrop)
                    memsetu16(&line[x], backdropColor, span);
                x += span;
                continue;
            }
            unsigned int paletteNum = (entry >> 12) & 0xF;
            if (banks & BG_TILEMAP_PALETTE_BANK)
                paletteNum += BG_PLTT_SIZE / PLTT_SIZE_4BPP;
#else
            if (tile0Empty && tileNum == 0)
            {
                if (populateCache && cacheCount < BG_ROW_CACHE_MAX_TILES)
                {
                    rowCache->tiles[cacheCount++] = (struct BgRowTileEntry){
                        .tileData = NULL,
                        .span = (uint8_t)span,
                    };
                }
                if (fillBackdrop)
                    memsetu16(&line[x], backdropColor, span);
                x += span;
                continue;
            }
            unsigned int paletteNum = (entry >> 12) & 0xF;
#endif
            bool vFlip = (entry & (1 << 11)) != 0;
            unsigned int tileY = vFlip ? (7 - baseTileY) : baseTileY;
            bool hFlip = (entry & (1 << 10)) != 0;
            uint32_t tileLoc = tileNum * tileBytes;
            const struct FieldTileSource *source = fieldSources == NULL ? NULL : GetDisplayedFieldTileSource(fieldSources, tileIndex);
            const uint8_t *tileData;
#ifdef PLATFORM_SDL2
            if (banks & BG_TILEMAP_TILE_BANK)
            {
                u32 offset = charVramBase + tileLoc;
                if (offset + tileBytes > BG_VRAM_EXT_SIZE)
                {
                    if (populateCache && cacheCount < BG_ROW_CACHE_MAX_TILES)
                    {
                        rowCache->tiles[cacheCount++] = (struct BgRowTileEntry){
                            .tileData = NULL,
                            .span = (uint8_t)span,
                        };
                    }
                    if (fillBackdrop)
                        memsetu16(&line[x], backdropColor, span);
                    x += span;
                    continue;
                }
                tileData = (const u8 *)(BG_VRAM_EXT + offset);
            }
            else if (fieldUi && tileLoc >= BG_CHAR_SIZE)
                tileData = gFieldUiUpperTiles + tileLoc - BG_CHAR_SIZE;
            else
#endif
            if (source != NULL && tileNum >= NUM_TILES_IN_PRIMARY)
                tileData = source->tiles + (tileNum - NUM_TILES_IN_PRIMARY) * TILE_SIZE_4BPP;
            else
            {
#ifdef PLATFORM_SDL2
                if (charVramBase + tileLoc + tileBytes > BG_VRAM_SIZE)
                {
                    if (populateCache && cacheCount < BG_ROW_CACHE_MAX_TILES)
                    {
                        rowCache->tiles[cacheCount++] = (struct BgRowTileEntry){
                            .tileData = NULL,
                            .span = (uint8_t)span,
                        };
                    }
                    if (fillBackdrop)
                        memsetu16(&line[x], backdropColor, span);
                    x += span;
                    continue;
                }
#endif
                tileData = bgtiles + tileLoc;
            }

            if (bitsPerPixel == 4)
            {
                bool isFieldSecPal = (source != NULL && paletteNum >= NUM_PALS_IN_PRIMARY && paletteNum < NUM_PALS_TOTAL);
                const uint16_t *tilePal;
                if (!weatherIdentity && isFieldSecPal)
                {
                    uint16_t *dstWeatherPal = populateCache ? rowCache->weatherPal[paletteNum] : cachedWeatherPal;
                    if (source->tileset != cachedWeatherTileset || paletteNum != cachedWeatherPalNum)
                    {
                        cachedWeatherTileset = source->tileset;
                        cachedWeatherPalNum = paletteNum;
                        for (unsigned int p = 1; p < 16; p++)
                            dstWeatherPal[p] = GetDisplayedFieldPaletteWeatherColor(paletteNum, GetTilesetPalettesForSeason(source->tileset)[paletteNum][p]);
                    }
                    tilePal = dstWeatherPal;
                }
                else
                {
                    tilePal = isFieldSecPal ? GetTilesetPalettesForSeason(source->tileset)[paletteNum] : &pal[16 * paletteNum];
                }
                if (populateCache && cacheCount < BG_ROW_CACHE_MAX_TILES)
                {
                    cacheHasNonEmpty = true;
                    rowCache->tiles[cacheCount++] = (struct BgRowTileEntry){
                        .tileData = tileData,
                        .tilePal = tilePal,
                        .span = (uint8_t)span,
                        .tileXStart = (uint8_t)tileXStart,
                        .flags = (uint8_t)((hFlip ? 1 : 0) | (vFlip ? 2 : 0)),
                    };
                }
                const uint8_t *rowData = tileData + tileY * 4;
                uint32_t packed;
                memcpy(&packed, rowData, sizeof(packed));
                if (packed == 0)
                {
                    if (fillBackdrop)
                        memsetu16(&line[x], backdropColor, span);
                    x += span;
                    continue;
                }
                hasPixels = true;
                Draw4bppTileSpan(&line[x], rowData, tilePal, tileXStart, span, hFlip, packed,
                                 fillBackdrop, backdropColor);
            }
            else
            {
                const uint8_t *rowData = tileData + tileY * bitsPerPixel;
#ifdef PLATFORM_SDL2
                const uint16_t *tilePal = (banks & BG_TILEMAP_PALETTE_BANK) ? &pal[BG_PLTT_SIZE / sizeof(*pal)] : pal;
                for (unsigned int i = 0; i < span; i++)
                {
                    unsigned int tileX = hFlip ? (7 - (tileXStart + i)) : (tileXStart + i);
                    uint8_t pixel = rowData[tileX];
                    if (pixel != 0)
                    {
                        hasPixels = true;
                        line[x + i] = tilePal[pixel] | 0x8000;
                    }
                }
#else
                hasPixels = true;
                for (unsigned int i = 0; i < span; i++)
                {
                    unsigned int tileX = hFlip ? (7 - (tileXStart + i)) : (tileXStart + i);
                    line[x + i] = pal[rowData[tileX]] | 0x8000;
                }
#endif
            }
            x += span;
        }
        if (populateCache)
        {
            rowCache->frameId = sCurrentFrameId;
            rowCache->control = control;
            rowCache->hoffs = hoffs;
            rowCache->rowBase = rowBase;
            rowCache->count = cacheCount;
            rowCache->hasNonEmpty = cacheHasNonEmpty;
        }
        return hasPixels;
    }

    bool hasPixels = false;
#ifdef PLATFORM_SDL2
    u32 packedBankCount = 0;
    const u8 *packedBanks = GetPublishedBgTilemapPackedBanks(bgNum, control, sizeof(*bgmap), &packedBankCount);
    bool fieldUi = bgNum == 0 && screenBaseBlock == FIELD_UI_MAP_BASE
                && charBaseBlock == FIELD_UI_CHAR_BASE && (control >> 14) == FIELD_UI_SCREEN_SIZE
                && bitsPerPixel == 4 && IsWideFieldUi();
#endif

    lineNum = applyBGVerticalMosaicEffect(lineNum);

    for (unsigned int x = 0; x < DISPLAY_WIDTH; x++)
    {
        // adjust for scroll
        unsigned int xx;
        if (control & BGCNT_MOSAIC)
            xx = (applyBGHorizontalMosaicEffect(x) + hoffs) & 0x1FF;
        else
            xx = (x + hoffs) & 0x1FF;
        
        unsigned int yy = (lineNum + voffs) & 0x1FF;
        
        // Text maps are stored in 32x32 blocks, ordered left to right then top to bottom.
        unsigned int blockX = mapWidth == 64 ? xx / 256 : 0;
        unsigned int blockY = mapHeight == 64 ? yy / 256 : 0;
        unsigned int block = blockY * (mapWidth / 32) + blockX;
        unsigned int tileIndex = block * 0x400 + ((yy & 0xFF) / 8) * 32 + (xx & 0xFF) / 8;
#ifdef PLATFORM_SDL2
        if (tileIndex >= mapEntryLimit)
            continue;
#endif
        uint16_t entry = bgmap[tileIndex];

        unsigned int tileNum = entry & 0x3FF;
        unsigned int paletteNum = (entry >> 12) & 0xF;
#ifdef PLATFORM_SDL2
        u8 banks = (packedBanks != NULL && tileIndex < packedBankCount)
                 ? ((packedBanks[tileIndex >> 2] >> ((tileIndex & 3) << 1)) & 3)
                 : 0;
        if (banks & BG_TILEMAP_PALETTE_BANK)
            paletteNum += BG_PLTT_SIZE / PLTT_SIZE_4BPP;
#endif
        
        unsigned int tileX = xx % 8;
        unsigned int tileY = yy % 8;

        // Flip if necessary
        if (entry & (1 << 10))
            tileX = 7 - tileX;
        if (entry & (1 << 11))
            tileY = 7 - tileY;

        uint16_t tileLoc = tileNum * (bitsPerPixel * 8);
        uint16_t tileLocY = tileY * bitsPerPixel;
        uint16_t tileLocX = tileX;
        if (bitsPerPixel == 4)
            tileLocX /= 2;

        const struct FieldTileSource *source = fieldSources == NULL ? NULL : GetDisplayedFieldTileSource(fieldSources, tileIndex);
        const uint8_t *tileData;
#ifdef PLATFORM_SDL2
        if (banks & BG_TILEMAP_TILE_BANK)
        {
            u32 offset = charBaseBlock * BG_CHAR_SIZE + tileLoc;

            if (offset + bitsPerPixel * 8 > BG_VRAM_EXT_SIZE)
                continue;

            tileData = (const u8 *)(BG_VRAM_EXT + offset);
        }
        else if (fieldUi && tileLoc >= BG_CHAR_SIZE)
            tileData = gFieldUiUpperTiles + tileLoc - BG_CHAR_SIZE;
        else
#endif
        if (source != NULL && tileNum >= NUM_TILES_IN_PRIMARY)
            tileData = source->tiles + (tileNum - NUM_TILES_IN_PRIMARY) * TILE_SIZE_4BPP;
        else
        {
#ifdef PLATFORM_SDL2
            if (charBaseBlock * BG_CHAR_SIZE + tileLoc + bitsPerPixel * 8 > BG_VRAM_SIZE)
                continue;
#endif
            tileData = bgtiles + tileLoc;
        }

        uint8_t pixel = tileData[tileLocY + tileLocX];

        if (bitsPerPixel == 4) {
            if (tileX & 1)
                pixel >>= 4;
            else
                pixel &= 0xF;

            if (pixel != 0)
            {
                hasPixels = true;
                if (source != NULL && paletteNum >= NUM_PALS_IN_PRIMARY && paletteNum < NUM_PALS_TOTAL)
                    line[x] = GetDisplayedFieldPaletteWeatherColor(paletteNum, GetTilesetPalettesForSeason(source->tileset)[paletteNum][pixel]) | 0x8000;
                else
                    line[x] = pal[16 * paletteNum + pixel] | 0x8000;
            }
        }
        else {
#ifdef PLATFORM_SDL2
            unsigned int colorIndex = pixel;

            if (pixel == 0)
                continue;
            if (banks & BG_TILEMAP_PALETTE_BANK)
                colorIndex += BG_PLTT_SIZE / sizeof(*pal);
            hasPixels = true;
            line[x] = pal[colorIndex] | 0x8000;
#else
            hasPixels = true;
            line[x] = pal[pixel] | 0x8000;
#endif
        }
    }
    return hasPixels;
}

static inline uint32_t getBgX(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2X;
    if (bgNumber == 3)
        return REG_BG3X;
    return 0;
}

static inline uint32_t getBgY(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2Y;
    if (bgNumber == 3)
        return REG_BG3Y;
    return 0;
}

static inline uint16_t getBgPA(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2PA;
    if (bgNumber == 3)
        return REG_BG3PA;
    return 0;
}

static inline uint16_t getBgPB(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2PB;
    if (bgNumber == 3)
        return REG_BG3PB;
    return 0;
}

static inline uint16_t getBgPC(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2PC;
    if (bgNumber == 3)
        return REG_BG3PC;
    return 0;
}

static inline uint16_t getBgPD(int bgNumber)
{
    if (bgNumber == 2)
        return REG_BG2PD;
    if (bgNumber == 3)
        return REG_BG3PD;
    return 0;
}

static void RenderRotScaleBGScanline(int bgNum, uint16_t control, uint16_t x, uint16_t y, int lineNum, uint16_t *line)
{
    vBgCnt *bgcnt = (vBgCnt *)&control;
    unsigned int charBaseBlock = bgcnt->charBaseBlock;
    unsigned int screenBaseBlock = bgcnt->screenBaseBlock;
    uint8_t *bgtiles = (uint8_t *)(VRAM_ + charBaseBlock * 0x4000);
    uint8_t *bgmap = (uint8_t *)(VRAM_ + screenBaseBlock * 0x800);
    uint16_t *pal = (uint16_t *)PLTT;
    int viewWidth = DISPLAY_WIDTH;
#ifdef PLATFORM_SDL2
    if (IsFrameViewGbaSize())
        viewWidth = GBA_DISPLAY_WIDTH;
    u32 mapEntryLimit = (BG_VRAM_SIZE - screenBaseBlock * BG_SCREEN_SIZE) / sizeof(*bgmap);
    u32 packedBankCount = 0;
    const u8 *packedBanks = GetPublishedBgTilemapPackedBanks(bgNum, control, sizeof(*bgmap), &packedBankCount);
#endif

    if (control & BGCNT_MOSAIC)
        lineNum = applyBGVerticalMosaicEffect(lineNum);
    

    s16 pa = getBgPA(bgNum);
    s16 pb = getBgPB(bgNum);
    s16 pc = getBgPC(bgNum);
    s16 pd = getBgPD(bgNum);

    int sizeX = 128;
    int sizeY = 128;

    switch (bgcnt->screenSize)
    {
    case 0:
        break;
    case 1:
        sizeX = sizeY = 256;
        break;
    case 2:
        sizeX = sizeY = 512;
        break;
    case 3:
        sizeX = sizeY = 1024;
        break;
    }

    int maskX = sizeX - 1;
    int maskY = sizeY - 1;

    int yshift = ((control >> 14) & 3) + 4;

    /*int dx = pa & 0x7FFF;
    if (pa & 0x8000)
        dx |= 0xFFFF8000;
    int dmx = pb & 0x7FFF;
    if (pb & 0x8000)
        dmx |= 0xFFFF8000;
    int dy = pc & 0x7FFF;
    if (pc & 0x8000)
        dy |= 0xFFFF8000;
    int dmy = pd & 0x7FFF;
    if (pd & 0x8000)
        dmy |= 0xFFFF8000;*/

    s32 currentX = getBgX(bgNum);
    s32 currentY = getBgY(bgNum);
    //sign extend 28 bit number
    currentX = ((currentX & (1 << 27)) ? (currentX | (s32)0xF0000000) : currentX);
    currentY = ((currentY & (1 << 27)) ? (currentY | (s32)0xF0000000) : currentY);

    currentX += lineNum * pb;
    currentY += lineNum * pd;

    int realX = currentX;
    int realY = currentY;

    if (pa == 0x100 && pc == 0)
    {
        int pixelY = realY >> 8;
        if (bgcnt->areaOverflowMode)
            pixelY &= maskY;
        else if (pixelY < 0 || pixelY >= sizeY)
            return;

        u32 rowBase = (u32)((pixelY >> 3) << yshift);
        u32 tileYOffset = (u32)((pixelY & 7) * 8);
        int basePixelX = realX >> 8;

        for (int x = 0; x < viewWidth; )
        {
            int pixelX = basePixelX + x;
            if (bgcnt->areaOverflowMode)
            {
                pixelX &= maskX;
            }
            else if (pixelX < 0 || pixelX >= sizeX)
            {
                x++;
                continue;
            }

            unsigned int tileXStart = (unsigned int)(pixelX & 7);
            int span = 8 - (int)tileXStart;
            if (x + span > viewWidth)
                span = viewWidth - x;
            if (!bgcnt->areaOverflowMode && pixelX + span > sizeX)
                span = sizeX - pixelX;

            u32 entry = (u32)(pixelX >> 3) + rowBase;
#ifdef PLATFORM_SDL2
            if (entry >= mapEntryLimit)
            {
                x += span;
                continue;
            }
#endif
            u32 tileOffset = bgmap[entry] * TILE_SIZE_8BPP;
            const u8 *tile = bgtiles + tileOffset;
            unsigned int paletteOffset = 0;

#ifdef PLATFORM_SDL2
            u8 banks = (packedBanks != NULL && entry < packedBankCount)
                     ? ((packedBanks[entry >> 2] >> ((entry & 3) << 1)) & 3)
                     : 0;
            if (banks & BG_TILEMAP_TILE_BANK)
            {
                u32 offset = charBaseBlock * BG_CHAR_SIZE + tileOffset;
                if (offset + TILE_SIZE_8BPP > BG_VRAM_EXT_SIZE)
                {
                    x += span;
                    continue;
                }
                tile = (const u8 *)(BG_VRAM_EXT + offset);
            }
            if (banks & BG_TILEMAP_PALETTE_BANK)
                paletteOffset = BG_PLTT_SIZE / sizeof(*pal);
#endif
            const u8 *rowData = tile + tileYOffset + tileXStart;
            const u16 *tilePal = pal + paletteOffset;
            for (int i = 0; i < span; i++)
            {
                u8 pixel = rowData[i];
                if (pixel != 0)
                    line[x + i] = tilePal[pixel] | 0x8000;
            }
            x += span;
        }
    }
    else
    for (int x = 0; x < viewWidth; x++, realX += pa, realY += pc)
    {
        int pixelX = realX >> 8;
        int pixelY = realY >> 8;

        if (bgcnt->areaOverflowMode)
        {
            pixelX &= maskX;
            pixelY &= maskY;
        }
        else if (pixelX < 0 || pixelY < 0 || pixelX >= sizeX || pixelY >= sizeY)
        {
            continue;
        }

        u32 entry = (pixelX >> 3) + ((pixelY >> 3) << yshift);
#ifdef PLATFORM_SDL2
        if (entry >= mapEntryLimit)
            continue;
#endif
        u32 tileOffset = bgmap[entry] * TILE_SIZE_8BPP;
        u32 pixelOffset = (pixelY & 7) * 8 + (pixelX & 7);
        const u8 *tile = bgtiles + tileOffset;
        unsigned int paletteOffset = 0;

#ifdef PLATFORM_SDL2
        u8 banks = (packedBanks != NULL && entry < packedBankCount)
                 ? ((packedBanks[entry >> 2] >> ((entry & 3) << 1)) & 3)
                 : 0;
        if (banks & BG_TILEMAP_TILE_BANK)
        {
            u32 offset = charBaseBlock * BG_CHAR_SIZE + tileOffset;

            if (offset + TILE_SIZE_8BPP > BG_VRAM_EXT_SIZE)
                continue;

            tile = (const u8 *)(BG_VRAM_EXT + offset);
        }
        if (banks & BG_TILEMAP_PALETTE_BANK)
            paletteOffset = BG_PLTT_SIZE / sizeof(*pal);
#endif

        u8 pixel = tile[pixelOffset];
        if (pixel != 0)
            line[x] = pal[paletteOffset + pixel] | 0x8000;
    }
    //the only way i could figure out how to get accurate mosaic on affine bgs 
    //luckily i dont think pokemon emerald uses mosaic on affine bgs
    if (control & BGCNT_MOSAIC && mosaicBGEffectX > 0)
    {
        for (int x = 0; x < viewWidth; x++)
        {
            uint16_t color = line[applyBGHorizontalMosaicEffect(x)];
            line[x] = color;
            
        }
    }
}

const u8 spriteSizes[][2] =
{
    {8, 16},
    {8, 32},
    {16, 32},
    {32, 64},
};

static uint16_t alphaBlendColor(uint16_t targetA, uint16_t targetB)
{
    unsigned int eva = REG_BLDALPHA & 0x1F;
    unsigned int evb = (REG_BLDALPHA >> 8) & 0x1F;
    // shift right by 4 = division by 16
    unsigned int r = ((getRedChannel(targetA) * eva) + (getRedChannel(targetB) * evb)) >> 4;
    unsigned int g = ((getGreenChannel(targetA) * eva) + (getGreenChannel(targetB) * evb)) >> 4;
    unsigned int b = ((getBlueChannel(targetA) * eva) + (getBlueChannel(targetB) * evb)) >> 4;
    
    if (r > 31)
        r = 31;
    if (g > 31)
        g = 31;
    if (b > 31)
        b = 31;

     return r | (g << 5) | (b << 10) | (1 << 15);
}

static uint16_t alphaBrightnessIncrease(uint16_t targetA)
{
    unsigned int evy = (REG_BLDY & 0x1F);
    unsigned int r = getRedChannel(targetA) + (31 - getRedChannel(targetA)) * evy / 16;
    unsigned int g = getGreenChannel(targetA) + (31 - getGreenChannel(targetA)) * evy / 16;
    unsigned int b = getBlueChannel(targetA) + (31 - getBlueChannel(targetA)) * evy / 16;
    
    if (r > 31)
        r = 31;
    if (g > 31)
        g = 31;
    if (b > 31)
        b = 31;
    
     return r | (g << 5) | (b << 10) | (1 << 15);
}

static uint16_t alphaBrightnessDecrease(uint16_t targetA)
{
    unsigned int evy = (REG_BLDY & 0x1F);
    unsigned int r = getRedChannel(targetA) - getRedChannel(targetA) * evy / 16;
    unsigned int g = getGreenChannel(targetA) - getGreenChannel(targetA) * evy / 16;
    unsigned int b = getBlueChannel(targetA) - getBlueChannel(targetA) * evy / 16;
    
    if (r > 31)
        r = 31;
    if (g > 31)
        g = 31;
    if (b > 31)
        b = 31;
    
     return r | (g << 5) | (b << 10) | (1 << 15);
}

static uint16_t sSpriteSpanMinX[4];
static uint16_t sSpriteSpanMaxX[4];
static uint8_t sRowSpritePrioMask[DISPLAY_HEIGHT];
static uint8_t sRowSpritePrioIndices[DISPLAY_HEIGHT][4][OAM_ENTRY_COUNT];
static uint8_t sRowSpritePrioIndexCount[DISPLAY_HEIGHT][4];
static uint8_t sRowObjWinMask[DISPLAY_HEIGHT];
static uint16_t sRowSpriteMinX[DISPLAY_HEIGHT][4];
static uint16_t sRowSpriteMaxX[DISPLAY_HEIGHT][4];
static bool sUseActiveOamList;

static inline void GetSpriteRowSpan(uint16_t vcount, unsigned int prio, uint16_t *minXOut, uint16_t *maxXOut)
{
    if (sUseActiveOamList)
    {
        *minXOut = sRowSpriteMinX[vcount][prio];
        *maxXOut = sRowSpriteMaxX[vcount][prio];
    }
    else
    {
        *minXOut = sSpriteSpanMinX[prio];
        *maxXOut = sSpriteSpanMaxX[prio];
    }
}

//outputs the blended pixel in colorOutput, the prxxx are the bg priority and subpriority, pixelpos is pixel offset in scanline
static bool alphaBlendSelectTargetB(struct scanlineData* scanline, uint16_t* colorOutput, int prnum, int prsub, int pixelpos, uint16_t vcount, bool spriteBlendEnabled, uint8_t spritePriorityMask)
{   
    //iterate trough every possible bg to blend with, starting from specified priorities from arguments
    for (unsigned int blndprnum = prnum; blndprnum <= 3; blndprnum++)
    {
        //check if sprite is available to blend with, if sprite blending is enabled
        if (spriteBlendEnabled && (spritePriorityMask & (1u << blndprnum)))
        {
            uint16_t sprMinX, sprMaxX;
            GetSpriteRowSpan(vcount, blndprnum, &sprMinX, &sprMaxX);
            if (pixelpos >= sprMinX && pixelpos < sprMaxX
             && getAlphaBit(scanline->spriteLayers[blndprnum][pixelpos]) == 1)
            {
                *colorOutput = scanline->spriteLayers[blndprnum][pixelpos];
                return true;
            }
        }
            
        for (unsigned int blndprsub = prsub; blndprsub < scanline->prioritySortedBgsCount[blndprnum]; blndprsub++)
        {
            char currLayer = scanline->prioritySortedBgs[blndprnum][blndprsub];
            if (getAlphaBit( scanline->layers[currLayer][pixelpos] ) == 1 && REG_BLDCNT & ( 1 << (8 + currLayer)) && isbgEnabled(currLayer))
            {
                *colorOutput = scanline->layers[currLayer][pixelpos];
                return true;
            }
            //if we hit a non target layer we should bail
            if ( getAlphaBit( scanline->layers[currLayer][pixelpos] ) == 1 && isbgEnabled(currLayer) && prnum != blndprnum )
            {
                return false;
            }
        }
        prsub = 0; //start from zero in the next iteration
    }
    //no background got hit, check if backdrop is enabled and return it if enabled otherwise fail
    if (REG_BLDCNT & BLDCNT_TGT2_BD)
    {
        *colorOutput = *(uint16_t*)PLTT;
        return true;
    }
    else
    {
        return false;
    }
}

//checks if window horizontal is in bounds and takes account WIN wraparound
static bool winCheckHorizontalBounds(u16 left, u16 right, u16 xpos)
{
    if (left > right)
        return (xpos >= left || xpos < right);
    else
        return (xpos >= left && xpos < right);
}

// Parts of this code heavily borrowed from NanoboyAdvance.
#ifdef PLATFORM_SDL2
static bool8 sGbaSizedFrameView;
static bool8 sGbaZoomedFrameView;
static uint16_t sGbaZoomFrame[GBA_DISPLAY_HEIGHT * GBA_DISPLAY_WIDTH];

void SetFrameViewToGbaSize(bool8 enabled)
{
    sGbaSizedFrameView = enabled;
    if (!enabled)
        sGbaZoomedFrameView = FALSE;
}

void SetFrameViewGbaZoom(bool8 enabled)
{
    sGbaZoomedFrameView = enabled;
}

bool8 IsFrameViewGbaSize(void)
{
    return sGbaSizedFrameView;
}
#endif

#define OAM_FLAG_AFFINE      (1u << 0)
#define OAM_FLAG_DOUBLE_SIZE (1u << 1)
#define OAM_FLAG_SEMI_TRANS  (1u << 2)
#define OAM_FLAG_FLIP_X      (1u << 3)
#define OAM_FLAG_FLIP_Y      (1u << 4)
#define OAM_FLAG_8BPP        (1u << 5)
#define OAM_FLAG_MOSAIC      (1u << 6)
#define OAM_FLAG_HAS_HANDLES (1u << 7)

struct ActiveOamEntry {
    const uint16_t *palette;
    int16_t yStart;
    int16_t yEnd;
    int16_t xCenter;
    int16_t yCenter;
    int16_t minLocalX;
    int16_t maxLocalX;
    uint16_t width;
    uint16_t height;
    uint16_t halfWidth;
    uint16_t halfHeight;
    uint16_t tileNum;
    uint16_t tileLimit;
    uint8_t index;
    uint8_t priority;
    uint8_t tilesPerRow;
    uint8_t matrixNum;
    uint8_t flags;
};

static struct ActiveOamEntry sActiveSprites[OAM_ENTRY_COUNT];
static int sActiveSpriteCount;
static struct ActiveOamEntry sActiveSpritesByPrio[4][OAM_ENTRY_COUNT];
static int sActiveSpritePrioCount[4];
static struct ActiveOamEntry sActiveObjWinSprites[OAM_ENTRY_COUNT];
static int sActiveObjWinSpriteCount;
static bool sHasSemiTransparentOam;

static void CollectActiveOams(int viewWidth, int viewHeight)
{
    sActiveSpriteCount = 0;
    sActiveObjWinSpriteCount = 0;
    sHasSemiTransparentOam = false;
    for (int p = 0; p < 4; p++)
    {
        sActiveSpritePrioCount[p] = 0;
        sSpriteSpanMinX[p] = (uint16_t)viewWidth;
        sSpriteSpanMaxX[p] = 0;
    }
    memset(sRowSpritePrioMask, 0, (size_t)viewHeight);
    memset(sRowSpritePrioIndexCount, 0, (size_t)viewHeight * sizeof(sRowSpritePrioIndexCount[0]));
    memset(sRowObjWinMask, 0, (size_t)viewHeight);

    const bool mapping1D = (REG_DISPCNT & 0x40) != 0;

    for (int i = OAM_ENTRY_COUNT - 1; i >= 0; i--)
    {
        struct OamData *oam = &((struct OamData *)OAM)[i];
        bool isAffine = oam->affineMode & 1;
        bool doubleSizeOrDisabled = (oam->affineMode >> 1) & 1;
        unsigned int width;
        unsigned int height;
        int32_t x;
        int32_t y;
        int half_width;
        int half_height;

        if (!isAffine && doubleSizeOrDisabled)
            continue;

        if (oam->shape == 0)
        {
            width = (1 << oam->size) * 8;
            height = width;
        }
        else if (oam->shape == 1)
        {
            width = spriteSizes[oam->size][1];
            height = spriteSizes[oam->size][0];
        }
        else if (oam->shape == 2)
        {
            width = spriteSizes[oam->size][0];
            height = spriteSizes[oam->size][1];
        }
        else
            continue;

        half_width = width / 2;
        half_height = height / 2;
        x = oam->x;
        y = oam->y;
        if (x >= viewWidth)
            x -= 512;
        if (y >= viewHeight)
            y -= 256;
        if (isAffine && doubleSizeOrDisabled)
        {
            half_width *= 2;
            half_height *= 2;
        }

        if (y + half_height * 2 <= 0 || y >= viewHeight)
            continue;

        int minX = x;
        int maxX = x + half_width * 2;
        if (minX < 0)
            minX = 0;
        if (maxX > viewWidth)
            maxX = viewWidth;
        if (minX >= maxX)
            continue;

        uint8_t matrixNum = 0;
        if (isAffine)
        {
#ifdef PLATFORM_SDL2
            u16 param = oam->affineParam;
            matrixNum = oam->matrixNum;
            if ((param & ~OAM_AFFINE_HANDLE_MASK) == OAM_AFFINE_HANDLE_TAG)
                matrixNum = param & OAM_AFFINE_HANDLE_MASK;
            if (matrixNum >= OAM_MATRIX_COUNT)
                continue;
#else
            matrixNum = oam->matrixNum * 4;
#endif
        }

        unsigned int tileNum = oam->tileNum;
        unsigned int paletteNum = oam->paletteNum;
        bool hasHandles = false;
#ifdef PLATFORM_SDL2
        const struct OamResourceHandles *handles = &gOamResourceHandles[i];
        hasHandles = handles->hasHandles;
        if (hasHandles)
        {
            if (handles->tile >= TOTAL_OBJ_TILE_COUNT || handles->tileBase >= TOTAL_OBJ_TILE_COUNT
             || handles->tile / LEGACY_OBJ_TILE_COUNT != handles->tileBank)
                continue;

            tileNum = handles->tile;
            if (handles->palette < OBJ_PLTT_CAPACITY / PLTT_SIZE_4BPP)
                paletteNum = handles->palette;
        }
        unsigned int tileLimit = (tileNum / LEGACY_OBJ_TILE_COUNT + 1) * LEGACY_OBJ_TILE_COUNT;
#else
        unsigned int tileLimit = 0;
#endif
        bool is8BPP = (oam->bpp & 1) != 0;
        bool flipX = !isAffine && ((oam->matrixNum >> 3) & 1);
        bool flipY = !isAffine && ((oam->matrixNum >> 4) & 1);
        int xCenter = x + half_width;
        int yCenter = y + half_height;
        int minLocalX = -half_width;
        int maxLocalX = half_width;
        if (minLocalX + xCenter < 0)
            minLocalX = -xCenter;
        if (maxLocalX + xCenter >= viewWidth)
            maxLocalX = viewWidth - 1 - xCenter;
        if (!isAffine && oam->mosaic == 0 && maxLocalX >= half_width)
            maxLocalX = half_width - 1;

        uint8_t flags = (uint8_t)((isAffine ? OAM_FLAG_AFFINE : 0)
                      | (doubleSizeOrDisabled ? OAM_FLAG_DOUBLE_SIZE : 0)
                      | (oam->objMode == 1 ? OAM_FLAG_SEMI_TRANS : 0)
                      | (flipX ? OAM_FLAG_FLIP_X : 0)
                      | (flipY ? OAM_FLAG_FLIP_Y : 0)
                      | (is8BPP ? OAM_FLAG_8BPP : 0)
                      | (oam->mosaic == 1 ? OAM_FLAG_MOSAIC : 0)
                      | (hasHandles ? OAM_FLAG_HAS_HANDLES : 0));

        struct ActiveOamEntry entry = {
            .palette = (const uint16_t *)OBJ_PLTT + (is8BPP ? 0 : paletteNum * 16),
            .yStart = (int16_t)y,
            .yEnd = (int16_t)(y + half_height * 2),
            .xCenter = (int16_t)xCenter,
            .yCenter = (int16_t)yCenter,
            .minLocalX = (int16_t)minLocalX,
            .maxLocalX = (int16_t)maxLocalX,
            .width = (uint16_t)width,
            .height = (uint16_t)height,
            .halfWidth = (uint16_t)half_width,
            .halfHeight = (uint16_t)half_height,
            .tileNum = (uint16_t)tileNum,
            .tileLimit = (uint16_t)tileLimit,
            .index = (uint8_t)i,
            .priority = oam->priority,
            .tilesPerRow = (uint8_t)(mapping1D ? (width >> 3) : 16),
            .matrixNum = matrixNum,
            .flags = flags,
        };
        int rowStart = entry.yStart < 0 ? 0 : entry.yStart;
        int rowEnd = entry.yEnd > viewHeight ? viewHeight : entry.yEnd;
        if (oam->objMode == 2)
        {
            for (int row = rowStart; row < rowEnd; row++)
                sRowObjWinMask[row] = 1;
            sActiveObjWinSprites[sActiveObjWinSpriteCount++] = entry;
        }
        else
        {
            uint8_t prio = oam->priority;
            uint8_t prioBit = (uint8_t)(1u << prio);
            if (oam->objMode == 1)
                sHasSemiTransparentOam = true;
            if ((uint16_t)minX < sSpriteSpanMinX[prio])
                sSpriteSpanMinX[prio] = (uint16_t)minX;
            if ((uint16_t)maxX > sSpriteSpanMaxX[prio])
                sSpriteSpanMaxX[prio] = (uint16_t)maxX;
            uint8_t prioIdx = (uint8_t)sActiveSpritePrioCount[prio];
            for (int row = rowStart; row < rowEnd; row++)
            {
                sRowSpritePrioIndices[row][prio][sRowSpritePrioIndexCount[row][prio]++] = prioIdx;
                if (!(sRowSpritePrioMask[row] & prioBit))
                {
                    sRowSpriteMinX[row][prio] = (uint16_t)minX;
                    sRowSpriteMaxX[row][prio] = (uint16_t)maxX;
                    sRowSpritePrioMask[row] |= prioBit;
                }
                else
                {
                    if ((uint16_t)minX < sRowSpriteMinX[row][prio])
                        sRowSpriteMinX[row][prio] = (uint16_t)minX;
                    if ((uint16_t)maxX > sRowSpriteMaxX[row][prio])
                        sRowSpriteMaxX[row][prio] = (uint16_t)maxX;
                }
            }
            sActiveSprites[sActiveSpriteCount++] = entry;
            sActiveSpritesByPrio[prio][sActiveSpritePrioCount[prio]++] = entry;
        }
    }
}

static inline void Draw4bppDirectSpriteRow(uint16_t *pixels, const uint8_t *tiledata, const uint16_t *palette,
                                           int xCenter, int minLocalX, int maxLocalX,
                                           unsigned int halfWidth, unsigned int width,
                                           unsigned int tileNum, unsigned int rowBlockOffset,
                                           unsigned int tileY, unsigned int tileLimit,
                                           bool flipX, bool hasHandles, bool semiTransBlend)
{
    const uint8_t *rowOffsetData = tiledata + tileY * 4;
    for (int local_x = minLocalX; local_x <= maxLocalX; )
    {
        unsigned int tex_x = (unsigned int)(local_x + (int)halfWidth);
        unsigned int span = 8 - (tex_x & 7);
        int rem = maxLocalX - local_x + 1;
        if ((int)span > rem)
            span = (unsigned int)rem;

        unsigned int src_tex_x = flipX ? (width - 1 - tex_x) : tex_x;
        unsigned int block_x = src_tex_x >> 3;
        unsigned int pixelTile = tileNum + rowBlockOffset + block_x;
#ifdef PLATFORM_SDL2
        if (!hasHandles)
            pixelTile %= LEGACY_OBJ_TILE_COUNT;
        if (pixelTile >= tileLimit)
        {
            local_x += (int)span;
            continue;
        }
#endif
        const uint8_t *rowData = rowOffsetData + pixelTile * TILE_SIZE_4BPP;
        uint32_t packed;
        memcpy(&packed, rowData, sizeof(packed));
        if (packed == 0)
        {
            local_x += (int)span;
            continue;
        }

        uint16_t *dst = &pixels[local_x + xCenter];
        unsigned int startTileX = src_tex_x & 7;
        if (semiTransBlend)
        {
            if (!flipX)
            {
                for (unsigned int k = 0; k < span; k++)
                {
                    unsigned int tx = startTileX + k;
                    uint8_t pixel = rowData[tx >> 1];
                    pixel = (tx & 1) ? (pixel >> 4) : (pixel & 0xF);
                    if (pixel != 0)
                        dst[k] = alphaBlendColor(palette[pixel], dst[k]) | (1 << 15);
                }
            }
            else
            {
                for (unsigned int k = 0; k < span; k++)
                {
                    unsigned int tx = startTileX - k;
                    uint8_t pixel = rowData[tx >> 1];
                    pixel = (tx & 1) ? (pixel >> 4) : (pixel & 0xF);
                    if (pixel != 0)
                        dst[k] = alphaBlendColor(palette[pixel], dst[k]) | (1 << 15);
                }
            }
        }
        else if (span == 8)
        {
            if (!flipX)
            {
                uint32_t p0 = packed & 0x0Fu, p1 = (packed >> 4) & 0x0Fu;
                uint32_t p2 = (packed >> 8) & 0x0Fu, p3 = (packed >> 12) & 0x0Fu;
                uint32_t p4 = (packed >> 16) & 0x0Fu, p5 = (packed >> 20) & 0x0Fu;
                uint32_t p6 = (packed >> 24) & 0x0Fu, p7 = (packed >> 28) & 0x0Fu;
                if (((packed - 0x11111111u) & ~packed & 0x88888888u) == 0)
                {
                    uint64_t out0 = ((uint64_t)palette[p0]
                                    | ((uint64_t)palette[p1] << 16)
                                    | ((uint64_t)palette[p2] << 32)
                                    | ((uint64_t)palette[p3] << 48))
                                    | 0x8000800080008000ULL;
                    uint64_t out1 = ((uint64_t)palette[p4]
                                    | ((uint64_t)palette[p5] << 16)
                                    | ((uint64_t)palette[p6] << 32)
                                    | ((uint64_t)palette[p7] << 48))
                                    | 0x8000800080008000ULL;
                    memcpy(dst, &out0, sizeof(out0));
                    memcpy(dst + 4, &out1, sizeof(out1));
                }
                else
                {
                    if (p0) dst[0] = palette[p0] | (1 << 15);
                    if (p1) dst[1] = palette[p1] | (1 << 15);
                    if (p2) dst[2] = palette[p2] | (1 << 15);
                    if (p3) dst[3] = palette[p3] | (1 << 15);
                    if (p4) dst[4] = palette[p4] | (1 << 15);
                    if (p5) dst[5] = palette[p5] | (1 << 15);
                    if (p6) dst[6] = palette[p6] | (1 << 15);
                    if (p7) dst[7] = palette[p7] | (1 << 15);
                }
            }
            else
            {
                uint32_t p0 = (packed >> 28) & 0x0Fu, p1 = (packed >> 24) & 0x0Fu;
                uint32_t p2 = (packed >> 20) & 0x0Fu, p3 = (packed >> 16) & 0x0Fu;
                uint32_t p4 = (packed >> 12) & 0x0Fu, p5 = (packed >> 8) & 0x0Fu;
                uint32_t p6 = (packed >> 4) & 0x0Fu, p7 = packed & 0x0Fu;
                if (((packed - 0x11111111u) & ~packed & 0x88888888u) == 0)
                {
                    uint64_t out0 = ((uint64_t)palette[p0]
                                    | ((uint64_t)palette[p1] << 16)
                                    | ((uint64_t)palette[p2] << 32)
                                    | ((uint64_t)palette[p3] << 48))
                                    | 0x8000800080008000ULL;
                    uint64_t out1 = ((uint64_t)palette[p4]
                                    | ((uint64_t)palette[p5] << 16)
                                    | ((uint64_t)palette[p6] << 32)
                                    | ((uint64_t)palette[p7] << 48))
                                    | 0x8000800080008000ULL;
                    memcpy(dst, &out0, sizeof(out0));
                    memcpy(dst + 4, &out1, sizeof(out1));
                }
                else
                {
                    if (p0) dst[0] = palette[p0] | (1 << 15);
                    if (p1) dst[1] = palette[p1] | (1 << 15);
                    if (p2) dst[2] = palette[p2] | (1 << 15);
                    if (p3) dst[3] = palette[p3] | (1 << 15);
                    if (p4) dst[4] = palette[p4] | (1 << 15);
                    if (p5) dst[5] = palette[p5] | (1 << 15);
                    if (p6) dst[6] = palette[p6] | (1 << 15);
                    if (p7) dst[7] = palette[p7] | (1 << 15);
                }
            }
        }
        else if (!flipX)
        {
            for (unsigned int k = 0; k < span; k++)
            {
                unsigned int tx = startTileX + k;
                uint8_t pixel = rowData[tx >> 1];
                pixel = (tx & 1) ? (pixel >> 4) : (pixel & 0xF);
                if (pixel != 0)
                    dst[k] = palette[pixel] | (1 << 15);
            }
        }
        else
        {
            for (unsigned int k = 0; k < span; k++)
            {
                unsigned int tx = startTileX - k;
                uint8_t pixel = rowData[tx >> 1];
                pixel = (tx & 1) ? (pixel >> 4) : (pixel & 0xF);
                if (pixel != 0)
                    dst[k] = palette[pixel] | (1 << 15);
            }
        }
        local_x += (int)span;
    }
}

static inline void Draw8bppDirectSpriteRow(uint16_t *pixels, const uint8_t *tiledata, const uint16_t *palette,
                                           int xCenter, int minLocalX, int maxLocalX,
                                           unsigned int halfWidth, unsigned int width,
                                           unsigned int tileNum, unsigned int rowBlockOffset,
                                           unsigned int tileY, unsigned int tileLimit,
                                           bool flipX, bool hasHandles, bool semiTransBlend)
{
    const uint8_t *rowOffsetData = tiledata + tileY * 8;

    for (int local_x = minLocalX; local_x <= maxLocalX; )
    {
        unsigned int tex_x = (unsigned int)(local_x + (int)halfWidth);
        unsigned int span = 8 - (tex_x & 7);
        int rem = maxLocalX - local_x + 1;
        if ((int)span > rem)
            span = (unsigned int)rem;

        unsigned int src_tex_x = flipX ? (width - 1 - tex_x) : tex_x;
        unsigned int block_x = src_tex_x >> 3;
        unsigned int pixelTile = tileNum + (rowBlockOffset + block_x) * 2;
#ifdef PLATFORM_SDL2
        if (!hasHandles)
            pixelTile %= LEGACY_OBJ_TILE_COUNT;
        if (pixelTile + 1 >= tileLimit)
        {
            local_x += (int)span;
            continue;
        }
#endif
        const uint8_t *rowData = rowOffsetData + pixelTile * TILE_SIZE_4BPP;
        uint64_t packed;
        memcpy(&packed, rowData, sizeof(packed));
        if (packed == 0)
        {
            local_x += (int)span;
            continue;
        }

        uint16_t *dst = &pixels[local_x + xCenter];
        unsigned int startTileX = src_tex_x & 7;
        if (semiTransBlend)
        {
            if (!flipX)
            {
                for (unsigned int k = 0; k < span; k++)
                {
                    uint8_t pixel = rowData[startTileX + k];
                    if (pixel != 0)
                        dst[k] = alphaBlendColor(palette[pixel], dst[k]) | (1 << 15);
                }
            }
            else
            {
                for (unsigned int k = 0; k < span; k++)
                {
                    uint8_t pixel = rowData[startTileX - k];
                    if (pixel != 0)
                        dst[k] = alphaBlendColor(palette[pixel], dst[k]) | (1 << 15);
                }
            }
        }
        else if (span == 8)
        {
            if (!flipX)
            {
                if (rowData[0]) dst[0] = palette[rowData[0]] | (1 << 15);
                if (rowData[1]) dst[1] = palette[rowData[1]] | (1 << 15);
                if (rowData[2]) dst[2] = palette[rowData[2]] | (1 << 15);
                if (rowData[3]) dst[3] = palette[rowData[3]] | (1 << 15);
                if (rowData[4]) dst[4] = palette[rowData[4]] | (1 << 15);
                if (rowData[5]) dst[5] = palette[rowData[5]] | (1 << 15);
                if (rowData[6]) dst[6] = palette[rowData[6]] | (1 << 15);
                if (rowData[7]) dst[7] = palette[rowData[7]] | (1 << 15);
            }
            else
            {
                if (rowData[7]) dst[0] = palette[rowData[7]] | (1 << 15);
                if (rowData[6]) dst[1] = palette[rowData[6]] | (1 << 15);
                if (rowData[5]) dst[2] = palette[rowData[5]] | (1 << 15);
                if (rowData[4]) dst[3] = palette[rowData[4]] | (1 << 15);
                if (rowData[3]) dst[4] = palette[rowData[3]] | (1 << 15);
                if (rowData[2]) dst[5] = palette[rowData[2]] | (1 << 15);
                if (rowData[1]) dst[6] = palette[rowData[1]] | (1 << 15);
                if (rowData[0]) dst[7] = palette[rowData[0]] | (1 << 15);
            }
        }
        else if (!flipX)
        {
            for (unsigned int k = 0; k < span; k++)
            {
                uint8_t pixel = rowData[startTileX + k];
                if (pixel != 0)
                    dst[k] = palette[pixel] | (1 << 15);
            }
        }
        else
        {
            for (unsigned int k = 0; k < span; k++)
            {
                uint8_t pixel = rowData[startTileX - k];
                if (pixel != 0)
                    dst[k] = palette[pixel] | (1 << 15);
            }
        }
        local_x += (int)span;
    }
}

static void DrawSpritesPriorityDirect(uint16_t *pixels, uint16_t vcount, unsigned int prio)
{
    const struct ActiveOamEntry *list = sActiveSpritesByPrio[prio];
    const uint8_t *rowIndices = sRowSpritePrioIndices[vcount][prio];
    int count = sRowSpritePrioIndexCount[vcount][prio];
    const uint8_t *tiledata = (const uint8_t *)(VRAM_ + 0x10000);
    bool bldTgt2 = (REG_BLDCNT & (BLDCNT_TGT2_BG0 | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_BD)) != 0;
    int16_t matrix[2][2];

    for (int iter = 0; iter < count; iter++)
    {
        const struct ActiveOamEntry *e = &list[rowIndices[iter]];

        uint8_t flags = e->flags;
        int local_y = (flags & OAM_FLAG_MOSAIC) ? applySpriteVerticalMosaicEffect(vcount) - e->yCenter : vcount - e->yCenter;
        bool flipX = (flags & OAM_FLAG_FLIP_X) != 0;
        bool flipY = (flags & OAM_FLAG_FLIP_Y) != 0;
        bool is8BPP = (flags & OAM_FLAG_8BPP) != 0;
        bool hasHandles = (flags & OAM_FLAG_HAS_HANDLES) != 0;
        bool semiTransBlend = ((flags & OAM_FLAG_SEMI_TRANS) != 0) && bldTgt2;

        if (!(flags & (OAM_FLAG_AFFINE | OAM_FLAG_MOSAIC)))
        {
            int tex_y = local_y + e->halfHeight;
            if (tex_y < 0 || tex_y >= (int)e->height)
                continue;
            if (flipY)
                tex_y = e->height - tex_y - 1;

            unsigned int block_y = (unsigned int)tex_y >> 3;
            unsigned int tile_y = (unsigned int)tex_y & 7;
            unsigned int row_block_offset = block_y * e->tilesPerRow;

            if (!is8BPP)
            {
                Draw4bppDirectSpriteRow(pixels, tiledata, e->palette,
                                        e->xCenter, e->minLocalX, e->maxLocalX,
                                        e->halfWidth, e->width, e->tileNum, row_block_offset,
                                        tile_y, e->tileLimit, flipX, hasHandles, semiTransBlend);
                continue;
            }

            Draw8bppDirectSpriteRow(pixels, tiledata, e->palette,
                                    e->xCenter, e->minLocalX, e->maxLocalX,
                                    e->halfWidth, e->width, e->tileNum, row_block_offset,
                                    tile_y, e->tileLimit, flipX, hasHandles, semiTransBlend);
            continue;
        }

        if (flags & OAM_FLAG_AFFINE)
        {
#ifdef PLATFORM_SDL2
            const struct OamMatrix *affine = &gPublishedOamMatrices[e->matrixNum];
            matrix[0][0] = affine->a;
            matrix[0][1] = affine->b;
            matrix[1][0] = affine->c;
            matrix[1][1] = affine->d;
#else
            struct OamData *oam1 = &((struct OamData *)OAM)[e->matrixNum];
            struct OamData *oam2 = &((struct OamData *)OAM)[e->matrixNum + 1];
            struct OamData *oam3 = &((struct OamData *)OAM)[e->matrixNum + 2];
            struct OamData *oam4 = &((struct OamData *)OAM)[e->matrixNum + 3];
            matrix[0][0] = oam1->affineParam;
            matrix[0][1] = oam2->affineParam;
            matrix[1][0] = oam3->affineParam;
            matrix[1][1] = oam4->affineParam;
#endif
        }
        else
        {
            matrix[0][0] = 0x100;
            matrix[0][1] = 0;
            matrix[1][0] = 0;
            matrix[1][1] = 0x100;
        }

        int32_t curTexX = matrix[0][0] * e->minLocalX + matrix[0][1] * local_y;
        int32_t curTexY = matrix[1][0] * e->minLocalX + matrix[1][1] * local_y;
        const bool isMosaic = (flags & OAM_FLAG_MOSAIC) != 0;

        for (int local_x = e->minLocalX; local_x <= e->maxLocalX; local_x++, curTexX += matrix[0][0], curTexY += matrix[1][0])
        {
            int global_x = local_x + e->xCenter;
            int tex_x;
            int tex_y;
            if (isMosaic)
            {
                int local_mosaicX = applySpriteHorizontalMosaicEffect(global_x) - e->xCenter;
                tex_x = ((matrix[0][0] * local_mosaicX + matrix[0][1] * local_y) >> 8) + (e->width / 2);
                tex_y = ((matrix[1][0] * local_mosaicX + matrix[1][1] * local_y) >> 8) + (e->height / 2);
            }
            else
            {
                tex_x = (curTexX >> 8) + (e->width / 2);
                tex_y = (curTexY >> 8) + (e->height / 2);
            }

            if (tex_x < 0 || tex_y < 0 || tex_x >= (int)e->width || tex_y >= (int)e->height)
                continue;
            if (flipX)
                tex_x = e->width - tex_x - 1;
            if (flipY)
                tex_y = e->height - tex_y - 1;

            unsigned int tile_x = (unsigned int)tex_x & 7;
            unsigned int tile_y = (unsigned int)tex_y & 7;
            unsigned int block_x = (unsigned int)tex_x >> 3;
            unsigned int block_y = (unsigned int)tex_y >> 3;
            unsigned int pixelTile = e->tileNum + ((block_y * e->tilesPerRow) + block_x) * (is8BPP ? 2 : 1);
#ifdef PLATFORM_SDL2
            if (!hasHandles)
                pixelTile %= LEGACY_OBJ_TILE_COUNT;
            if (pixelTile + (is8BPP ? 1 : 0) >= e->tileLimit)
                continue;
#endif
            uint16_t pixel;
            if (!is8BPP)
            {
                pixel = tiledata[pixelTile * TILE_SIZE_4BPP + (tile_y * 4) + (tile_x / 2)];
                pixel = (tile_x & 1) ? (pixel >> 4) : (pixel & 0xF);
            }
            else
            {
                pixel = tiledata[pixelTile * TILE_SIZE_4BPP + (tile_y * 8) + tile_x];
            }

            if (pixel != 0 && global_x >= 0 && global_x < DISPLAY_WIDTH)
                pixels[global_x] = (semiTransBlend ? alphaBlendColor(e->palette[pixel], pixels[global_x]) : e->palette[pixel]) | (1 << 15);
        }
    }
}

static void DrawSprites(struct scanlineData* scanline, uint16_t vcount, bool windowsEnabled, bool drawObjWindow, uint8_t *spritePriorityMask)
{
    int i;
    int viewWidth = DISPLAY_WIDTH;
    int viewHeight = DISPLAY_HEIGHT;
#ifdef PLATFORM_SDL2
    if (IsFrameViewGbaSize())
    {
        viewWidth = GBA_DISPLAY_WIDTH;
        viewHeight = GBA_DISPLAY_HEIGHT;
    }
#endif
    void *objtiles = VRAM_ + 0x10000;
    unsigned int blendMode = (REG_BLDCNT >> 6) & 3;
    bool winShouldBlendPixel = true;

    int16_t matrix[2][2] = {};

    if (!drawObjWindow && !(REG_DISPCNT & (1 << 6)))
    {
        static bool sWarned2dObj = false;
        if (!sWarned2dObj)
        {
            sWarned2dObj = true;
            puts("2-D OBJ Character mapping not supported.");
        }
    }

    const struct ActiveOamEntry *activeList = NULL;
    int loopCount = OAM_ENTRY_COUNT;
    if (sUseActiveOamList)
    {
        activeList = drawObjWindow ? sActiveObjWinSprites : sActiveSprites;
        loopCount = drawObjWindow ? sActiveObjWinSpriteCount : sActiveSpriteCount;
        if (loopCount == 0)
            return;
    }

    for (int iter = 0; iter < loopCount; iter++)
    {
        if (activeList != NULL)
        {
            if (vcount < activeList[iter].yStart || vcount >= activeList[iter].yEnd)
                continue;
            i = activeList[iter].index;
        }
        else
        {
            i = OAM_ENTRY_COUNT - 1 - iter;
        }
        struct OamData *oam = &((struct OamData *)OAM)[i];
        unsigned int width;
        unsigned int height;
        uint16_t *pixels;

        bool isAffine  = oam->affineMode & 1;
        bool doubleSizeOrDisabled = (oam->affineMode >> 1) & 1;
        bool isSemiTransparent = (oam->objMode == 1);
        if ((oam->objMode == 2) != drawObjWindow)
            continue;

        if (!(isAffine) && doubleSizeOrDisabled) // disable for non-affine
        {
            continue;
        }

        if (oam->shape == 0)
        {
            width = (1 << oam->size) * 8;
            height = (1 << oam->size) * 8;
        }
        else if (oam->shape == 1) // wide
        {
            width = spriteSizes[oam->size][1];
            height = spriteSizes[oam->size][0];
        }
        else if (oam->shape == 2) // tall
        {
            width = spriteSizes[oam->size][0];
            height = spriteSizes[oam->size][1];
        }
        else
        {
            continue; // prohibited, do not draw
        }

        int half_width = width / 2;
        int half_height = height / 2;

        int32_t x = oam->x;
        int32_t y = oam->y;

        if (x >= viewWidth)
            x -= 512;
        if (y >= viewHeight)
            y -= 256;

        if (isAffine && doubleSizeOrDisabled) // double size for affine
        {
            half_width *= 2;
            half_height *= 2;
        }

        // Does this sprite actually draw on this scanline?
        if (vcount < y || vcount >= (y + half_height * 2))
            continue;

        pixels = scanline->spriteLayers[oam->priority];
        if (!drawObjWindow && !(*spritePriorityMask & (1u << oam->priority)))
        {
            uint16_t minX, maxX;
            GetSpriteRowSpan(vcount, oam->priority, &minX, &maxX);
            if (minX < maxX)
                memset(pixels + minX, 0, (size_t)(maxX - minX) * sizeof(uint16_t));
            *spritePriorityMask |= (uint8_t)(1u << oam->priority);
        }

        if (isAffine)
        {
#ifdef PLATFORM_SDL2
            u16 param = oam->affineParam;
            u8 matrixNum = oam->matrixNum;
            if ((param & ~OAM_AFFINE_HANDLE_MASK) == OAM_AFFINE_HANDLE_TAG)
                matrixNum = param & OAM_AFFINE_HANDLE_MASK;
            if (matrixNum >= OAM_MATRIX_COUNT)
                continue;

            const struct OamMatrix *affine = &gPublishedOamMatrices[matrixNum];
            matrix[0][0] = affine->a;
            matrix[0][1] = affine->b;
            matrix[1][0] = affine->c;
            matrix[1][1] = affine->d;
#else
            //TODO: there is probably a better way to do this
            u8 matrixNum = oam->matrixNum * 4;

            struct OamData *oam1 = &((struct OamData *)OAM)[matrixNum];
            struct OamData *oam2 = &((struct OamData *)OAM)[matrixNum + 1];
            struct OamData *oam3 = &((struct OamData *)OAM)[matrixNum + 2];
            struct OamData *oam4 = &((struct OamData *)OAM)[matrixNum + 3];

            matrix[0][0] = oam1->affineParam;
            matrix[0][1] = oam2->affineParam;
            matrix[1][0] = oam3->affineParam;
            matrix[1][1] = oam4->affineParam;
#endif
        }

        x += half_width;
        y += half_height;

        {
            int local_y = (oam->mosaic == 1) ? applySpriteVerticalMosaicEffect(vcount) - y : vcount - y;
            bool flipX  = !isAffine && ((oam->matrixNum >> 3) & 1);
            bool flipY  = !isAffine && ((oam->matrixNum >> 4) & 1);
            bool is8BPP  = oam->bpp & 1;
            unsigned int tileNum = oam->tileNum;
            unsigned int paletteNum = oam->paletteNum;
#ifdef PLATFORM_SDL2
            const struct OamResourceHandles *handles = &gOamResourceHandles[i];
            if (handles->hasHandles)
            {
                if (handles->tile >= TOTAL_OBJ_TILE_COUNT || handles->tileBase >= TOTAL_OBJ_TILE_COUNT
                 || handles->tile / LEGACY_OBJ_TILE_COUNT != handles->tileBank)
                    continue;

                tileNum = handles->tile;
                if (handles->palette < OBJ_PLTT_CAPACITY / PLTT_SIZE_4BPP)
                    paletteNum = handles->palette;
            }
            unsigned int tileLimit = (tileNum / LEGACY_OBJ_TILE_COUNT + 1) * LEGACY_OBJ_TILE_COUNT;
#endif
            const uint8_t *tiledata = (const uint8_t *)objtiles;
            const uint16_t *palette = (const uint16_t *)OBJ_PLTT + (is8BPP ? 0 : paletteNum * 16);
            unsigned int tilesPerRow = (REG_DISPCNT & 0x40) ? (width >> 3) : 16;

            int min_local_x = -half_width;
            int max_local_x = half_width;
            if (min_local_x + x < 0)
                min_local_x = -x;
            if (max_local_x + x >= viewWidth)
                max_local_x = viewWidth - 1 - x;

            if (!isAffine && oam->mosaic == 0)
            {
                int tex_y = local_y + half_height;
                if (tex_y < 0 || tex_y >= (int)height)
                    continue;
                if (flipY)
                    tex_y = height - tex_y - 1;

                unsigned int block_y = (unsigned int)tex_y >> 3;
                unsigned int tile_y = (unsigned int)tex_y & 7;
                unsigned int row_block_offset = block_y * tilesPerRow;

                if (max_local_x >= (int)half_width)
                    max_local_x = (int)half_width - 1;

                if (!is8BPP && !drawObjWindow && !isSemiTransparent
                 && (blendMode == 0 || !(REG_BLDCNT & BLDCNT_TGT1_OBJ)))
                {
#ifdef PLATFORM_SDL2
                    bool hasHandles = handles->hasHandles;
#else
                    bool hasHandles = false;
                    unsigned int tileLimit = 0;
#endif
                    if (max_local_x >= half_width)
                        max_local_x = half_width - 1;
                    Draw4bppDirectSpriteRow(pixels, tiledata, palette,
                                            x, min_local_x, max_local_x,
                                            half_width, width, tileNum, row_block_offset,
                                            tile_y, tileLimit, flipX, hasHandles, false);
                    continue;
                }

                for (int local_x = min_local_x; local_x <= max_local_x; local_x++)
                {
                    int global_x = local_x + x;
                    int tex_x = local_x + half_width;
                    if (flipX)
                        tex_x = width - tex_x - 1;

                    unsigned int block_x = (unsigned int)tex_x >> 3;
                    unsigned int tile_x = (unsigned int)tex_x & 7;
                    unsigned int pixelTile = tileNum + (row_block_offset + block_x) * (is8BPP ? 2 : 1);
#ifdef PLATFORM_SDL2
                    if (!handles->hasHandles)
                        pixelTile %= LEGACY_OBJ_TILE_COUNT;
                    if (pixelTile + (is8BPP ? 1 : 0) >= tileLimit)
                        continue;
#endif
                    uint16_t pixel;
                    if (!is8BPP)
                    {
                        pixel = tiledata[pixelTile * TILE_SIZE_4BPP + (tile_y * 4) + (tile_x >> 1)];
                        pixel = (tile_x & 1) ? (pixel >> 4) : (pixel & 0xF);
                    }
                    else
                    {
                        pixel = tiledata[pixelTile * TILE_SIZE_4BPP + (tile_y * 8) + tile_x];
                    }

                    if (pixel != 0)
                    {
                        uint16_t color = palette[pixel];
                        if (drawObjWindow)
                        {
                            if (scanline->winMask[global_x] & WINMASK_WINOUT)
                                scanline->winMask[global_x] = (REG_WINOUT >> 8) & 0x3F;
                            continue;
                        }
                        if (isSemiTransparent && (REG_BLDCNT & BLDCNT_TGT2_BG0 || REG_BLDCNT & BLDCNT_TGT2_BG1 || REG_BLDCNT & BLDCNT_TGT2_BG2 || REG_BLDCNT & BLDCNT_TGT2_BG3 || REG_BLDCNT & BLDCNT_TGT2_BD))
                        {
                            uint16_t targetA = color;
                            uint16_t targetB = 0;
                            if (alphaBlendSelectTargetB(scanline, &targetB, oam->priority, 0, global_x, vcount, false, 0))
                                color = alphaBlendColor(targetA, targetB);
                        }
                        else if (REG_BLDCNT & BLDCNT_TGT1_OBJ && winShouldBlendPixel)
                        {
                            switch (blendMode)
                            {
                            case 2:
                                color = alphaBrightnessIncrease(color);
                                break;
                            case 3:
                                color = alphaBrightnessDecrease(color);
                                break;
                            }
                        }
                        pixels[global_x] = color | (1 << 15);
                    }
                }
                continue;
            }

            if (!isAffine)
            {
                matrix[0][0] = 0x100;
                matrix[0][1] = 0;
                matrix[1][0] = 0;
                matrix[1][1] = 0x100;
            }

            for (int local_x = min_local_x; local_x <= max_local_x; local_x++)
            {
                int local_mosaicX;
                int tex_x;
                int tex_y;

                unsigned int global_x = local_x + x;

                if (oam->mosaic == 1)
                {
                    //mosaic effect has to be applied to global coordinates otherwise the mosaic will scroll
                    local_mosaicX = applySpriteHorizontalMosaicEffect(global_x) - x;
                    tex_x = ((matrix[0][0] * local_mosaicX + matrix[0][1] * local_y) >> 8) + (width / 2);
                    tex_y = ((matrix[1][0] * local_mosaicX + matrix[1][1] * local_y) >> 8) + (height / 2);
                }else{
                    tex_x = ((matrix[0][0] * local_x + matrix[0][1] * local_y) >> 8) + (width / 2);
                    tex_y = ((matrix[1][0] * local_x + matrix[1][1] * local_y) >> 8) + (height / 2);
                }

                /* Check if transformed coordinates are inside bounds. */

                if (tex_x < 0 || tex_y < 0 || tex_x >= (int)width || tex_y >= (int)height)
                    continue;

                if (flipX)
                    tex_x = width  - tex_x - 1;
                if (flipY)
                    tex_y = height - tex_y - 1;

                int tile_x = tex_x % 8;
                int tile_y = tex_y % 8;
                int block_x = tex_x / 8;
                int block_y = tex_y / 8;
                int block_offset = ((block_y * tilesPerRow) + block_x);
                uint16_t pixel = 0;
                unsigned int pixelTile = tileNum + block_offset * (is8BPP ? 2 : 1);

#ifdef PLATFORM_SDL2
                if (!handles->hasHandles)
                    pixelTile %= LEGACY_OBJ_TILE_COUNT;
                if (pixelTile + (is8BPP ? 1 : 0) >= tileLimit)
                    continue;
#endif
                if (!is8BPP)
                {
                    pixel = tiledata[pixelTile * TILE_SIZE_4BPP + (tile_y * 4) + (tile_x / 2)];
                    if (tile_x & 1)
                        pixel >>= 4;
                    else
                        pixel &= 0xF;
                }
                else
                {
                    pixel = tiledata[pixelTile * TILE_SIZE_4BPP + (tile_y * 8) + tile_x];
                }

                if (pixel != 0)
                {
                    uint16_t color = palette[pixel];;
                    
                    //if sprite mode is 2 then write to the window mask instead
                    if (drawObjWindow)
                    {
                        if (scanline->winMask[global_x] & WINMASK_WINOUT)
                            scanline->winMask[global_x] = (REG_WINOUT >> 8) & 0x3F;
                        continue;
                    }
                    //this code runs if pixel is to be drawn
                    if (global_x < DISPLAY_WIDTH)
                    {
                        //check if its enabled in the window (if window is enabled)
                        winShouldBlendPixel = (windowsEnabled == false || scanline->winMask[global_x] & WINMASK_CLR);
                        
                        //has to be separated from the blend mode switch statement because of OBJ semi transparancy feature
                        if ((blendMode == 1 && REG_BLDCNT & BLDCNT_TGT1_OBJ && winShouldBlendPixel) || isSemiTransparent)
                        {
                            uint16_t targetA = color;
                            uint16_t targetB = 0;
                            if (alphaBlendSelectTargetB(scanline, &targetB, oam->priority, 0, global_x, vcount, false, 0))
                            {
                                color = alphaBlendColor(targetA, targetB);
                            }
                        }
                        else if (REG_BLDCNT & BLDCNT_TGT1_OBJ && winShouldBlendPixel)
                        {
                            switch (blendMode)
                            {
                            case 2:
                                color = alphaBrightnessIncrease(color);
                                break;
                            case 3:
                                color = alphaBrightnessDecrease(color);
                                break;
                            }
                        }
                        
                        //write pixel to pixel framebuffer
                        pixels[global_x] = color | (1 << 15);
                    }
                }
            }
        }
    }
}

static struct scanlineData sScanlineData;

struct FrameRenderState {
    unsigned int mode;
    unsigned char numOfBgs;
    unsigned int blendMode;
    uint16_t backdropColor;
    bool hasWindows;
    bool win0On;
    bool win1On;
    bool objWinOn;
    uint16_t win0Left, win0Right, win0Top, win0Bottom;
    uint16_t win1Left, win1Right, win1Top, win1Bottom;
};

static unsigned int ComputeEffectiveBlendMode(void)
{
    unsigned int blendMode = (REG_BLDCNT >> 6) & 3;
    if (blendMode == 1)
    {
        if ((REG_BLDCNT & 0x3F) == 0 || ((REG_BLDALPHA & 0x1F) >= 16 && ((REG_BLDALPHA >> 8) & 0x1F) == 0))
            blendMode = 0;
    }
    else if ((blendMode == 2 || blendMode == 3) && (REG_BLDY & 0x1F) == 0)
    {
        blendMode = 0;
    }
    return blendMode;
}

static uint16_t ComputeBackdropColor(void)
{
    unsigned int blendMode = (REG_BLDCNT >> 6) & 3;
    uint16_t backdropColor = *(uint16_t *)PLTT;
    if (REG_BLDCNT & BLDCNT_TGT1_BD)
    {
        switch (blendMode)
        {
        case 2:
            backdropColor = alphaBrightnessIncrease(backdropColor);
            break;
        case 3:
            backdropColor = alphaBrightnessDecrease(backdropColor);
            break;
        }
    }
    return backdropColor;
}

static void InitFrameRenderState(struct FrameRenderState *state, struct scanlineData *scanline)
{
    int bgnum;

    state->mode = REG_DISPCNT & 3;
    state->numOfBgs = (state->mode == 0 ? 4 : 3);
    state->blendMode = ComputeEffectiveBlendMode();
    state->backdropColor = ComputeBackdropColor();

    state->win0On = (REG_DISPCNT & DISPCNT_WIN0_ON) != 0;
    state->win1On = (REG_DISPCNT & DISPCNT_WIN1_ON) != 0;
    state->objWinOn = ((REG_DISPCNT & DISPCNT_OBJWIN_ON) && (REG_DISPCNT & DISPCNT_OBJ_ON));
    state->hasWindows = state->win0On || state->win1On || state->objWinOn;

    if (state->win0On)
    {
#ifdef PLATFORM_SDL2
        u32 horizontalBounds = GetGpuWindowHorizontalBounds(GPU_WINDOW_0);
        state->win0Left = horizontalBounds >> 16;
        state->win0Right = horizontalBounds & 0xFFFF;
#else
        state->win0Left = REG_WIN0H >> 8;
        state->win0Right = REG_WIN0H & 0xFF;
#endif
        state->win0Bottom = REG_WIN0V & 0xFF;
        state->win0Top = (REG_WIN0V & 0xFF00) >> 8;
    }
    if (state->win1On)
    {
#ifdef PLATFORM_SDL2
        u32 horizontalBounds = GetGpuWindowHorizontalBounds(GPU_WINDOW_1);
        state->win1Left = horizontalBounds >> 16;
        state->win1Right = horizontalBounds & 0xFFFF;
#else
        state->win1Left = REG_WIN1H >> 8;
        state->win1Right = REG_WIN1H & 0xFF;
#endif
        state->win1Bottom = REG_WIN1V & 0xFF;
        state->win1Top = (REG_WIN1V & 0xFF00) >> 8;
    }

    memset(scanline->prioritySortedBgsCount, 0, sizeof(scanline->prioritySortedBgsCount));
    for (bgnum = 0; bgnum < state->numOfBgs; bgnum++)
    {
        uint16_t bgcnt = *(uint16_t *)(REG_ADDR_BG0CNT + bgnum * 2);
        uint16_t priority = bgcnt & 3;
        char priorityCount = scanline->prioritySortedBgsCount[priority];

        scanline->bgcnts[bgnum] = bgcnt;
        scanline->bgtoprio[bgnum] = priority;
        scanline->prioritySortedBgs[priority][priorityCount] = bgnum;
        scanline->prioritySortedBgsCount[priority]++;
    }
}

static void DrawScanline(uint16_t *pixels, uint16_t vcount, const struct FrameRenderState *frameState,
                         bool needsBackdrop, uint16_t backdropColor)
{
    struct scanlineData *const scanline = &sScanlineData;
    unsigned int mode;
    unsigned char numOfBgs;
    int bgnum, prnum;
    unsigned int blendMode;
    unsigned int xpos;
    bool bgHasPixels[4] = {false, false, false, false};

    bool hasWindows;
    bool windowsEnabled = false;
    uint16_t WIN0bottom = 0, WIN0top = 0, WIN0right = 0, WIN0left = 0;
    uint16_t WIN1bottom = 0, WIN1top = 0, WIN1right = 0, WIN1left = 0;
    bool WIN0enable = false;
    bool WIN1enable = false;
    bool hasUniformWindow = false;
    uint8_t uniformWinMask = 0x3F;

    if (frameState != NULL)
    {
        mode = frameState->mode;
        numOfBgs = frameState->numOfBgs;
        blendMode = frameState->blendMode;
        hasWindows = frameState->hasWindows;

        if (hasWindows)
        {
            if (frameState->win0On)
            {
                WIN0left = frameState->win0Left;
                WIN0right = frameState->win0Right;
                WIN0top = frameState->win0Top;
                WIN0bottom = frameState->win0Bottom;
                WIN0enable = (WIN0top > WIN0bottom)
                    ? (vcount >= WIN0top || vcount < WIN0bottom)
                    : (vcount >= WIN0top && vcount < WIN0bottom);
                windowsEnabled = true;
            }
            if (frameState->win1On)
            {
                WIN1left = frameState->win1Left;
                WIN1right = frameState->win1Right;
                WIN1top = frameState->win1Top;
                WIN1bottom = frameState->win1Bottom;
                WIN1enable = (WIN1top > WIN1bottom)
                    ? (vcount >= WIN1top || vcount < WIN1bottom)
                    : (vcount >= WIN1top && vcount < WIN1bottom);
                windowsEnabled = true;
            }
            if (frameState->objWinOn)
                windowsEnabled = true;
        }
    }
    else
    {
        mode = REG_DISPCNT & 3;
        numOfBgs = (mode == 0 ? 4 : 3);
        blendMode = ComputeEffectiveBlendMode();
        hasWindows = (REG_DISPCNT & (DISPCNT_WIN0_ON | DISPCNT_WIN1_ON | DISPCNT_OBJWIN_ON)) != 0;

        if (hasWindows)
        {
            if (REG_DISPCNT & DISPCNT_WIN0_ON)
            {
#ifdef PLATFORM_SDL2
                u32 horizontalBounds = GetGpuWindowHorizontalBounds(GPU_WINDOW_0);
                WIN0left = horizontalBounds >> 16;
                WIN0right = horizontalBounds & 0xFFFF;
#else
                WIN0left = REG_WIN0H >> 8;
                WIN0right = REG_WIN0H & 0xFF;
#endif
                WIN0bottom = (REG_WIN0V & 0xFF);
                WIN0top = (REG_WIN0V & 0xFF00) >> 8;
                if (WIN0top > WIN0bottom)
                    WIN0enable = (vcount >= WIN0top || vcount < WIN0bottom);
                else
                    WIN0enable = (vcount >= WIN0top && vcount < WIN0bottom);
                windowsEnabled = true;
            }
            if (REG_DISPCNT & DISPCNT_WIN1_ON)
            {
#ifdef PLATFORM_SDL2
                u32 horizontalBounds = GetGpuWindowHorizontalBounds(GPU_WINDOW_1);
                WIN1left = horizontalBounds >> 16;
                WIN1right = horizontalBounds & 0xFFFF;
#else
                WIN1left = REG_WIN1H >> 8;
                WIN1right = REG_WIN1H & 0xFF;
#endif
                WIN1bottom = (REG_WIN1V & 0xFF);
                WIN1top = (REG_WIN1V & 0xFF00) >> 8;
                if (WIN1top > WIN1bottom)
                    WIN1enable = (vcount >= WIN1top || vcount < WIN1bottom);
                else
                    WIN1enable = (vcount >= WIN1top && vcount < WIN1bottom);
                windowsEnabled = true;
            }
            if ((REG_DISPCNT & DISPCNT_OBJWIN_ON) && (REG_DISPCNT & DISPCNT_OBJ_ON))
                windowsEnabled = true;
        }
    }

    if (windowsEnabled && !(REG_DISPCNT & DISPCNT_OBJWIN_ON))
    {
        if (!WIN0enable && !WIN1enable)
        {
            hasUniformWindow = true;
            uniformWinMask = (REG_WINOUT & 0x3F) | WINMASK_WINOUT;
        }
        else if (WIN0enable && WIN0left == 0 && WIN0right >= DISPLAY_WIDTH)
        {
            hasUniformWindow = true;
            uniformWinMask = REG_WININ & 0x3F;
        }
        else if (!WIN0enable && WIN1enable && WIN1left == 0 && WIN1right >= DISPLAY_WIDTH)
        {
            hasUniformWindow = true;
            uniformWinMask = (REG_WININ >> 8) & 0x3F;
        }
    }

    bool directBgRender = ((!windowsEnabled || hasUniformWindow) && blendMode == 0 && (!sHasSemiTransparentOam || sUseActiveOamList) && (mode == 0 || mode == 1));
    uint8_t spritePriorityMask = 0;

    if (frameState == NULL)
    {
        memset(scanline->prioritySortedBgsCount, 0, sizeof(scanline->prioritySortedBgsCount));
        for (bgnum = 0; bgnum < numOfBgs; bgnum++)
        {
            uint16_t bgcnt = *(uint16_t *)(REG_ADDR_BG0CNT + bgnum * 2);
            uint16_t priority;
            scanline->bgcnts[bgnum] = bgcnt;
            scanline->bgtoprio[bgnum] = priority = (bgcnt & 3);

            char priorityCount = scanline->prioritySortedBgsCount[priority];
            scanline->prioritySortedBgs[priority][priorityCount] = bgnum;
            scanline->prioritySortedBgsCount[priority]++;
            if (!directBgRender && isbgEnabled(bgnum))
                memset(scanline->layers[bgnum], 0, sizeof(scanline->layers[bgnum]));
        }
    }
    else if (!directBgRender)
    {
        for (bgnum = 0; bgnum < numOfBgs; bgnum++)
        {
            if (isbgEnabled(bgnum))
                memset(scanline->layers[bgnum], 0, sizeof(scanline->layers[bgnum]));
        }
    }

    if (directBgRender)
    {
        bool objDirectVisible = (REG_DISPCNT & DISPCNT_OBJ_ON) && (uniformWinMask & WINMASK_OBJ);
        bool allowRowCache = (frameState != NULL) || !HasMidFrameGraphicsIntr();
        int firstBackdropBg = -1;
        if (needsBackdrop)
        {
            bool foundLowestBg = false;
            for (prnum = 3; prnum >= 0 && !foundLowestBg; prnum--)
            {
                for (char prsub = scanline->prioritySortedBgsCount[prnum] - 1; prsub >= 0; prsub--)
                {
                    char bg = scanline->prioritySortedBgs[prnum][prsub];
                    if (!(isbgEnabled(bg)) || !(uniformWinMask & (1 << bg)))
                        continue;
                    uint16_t bgcnt = scanline->bgcnts[bg];
                    if (!(mode == 1 && bg == 2) && ((bgcnt >> 7) & 1) == 0
                     && (!(bgcnt & BGCNT_MOSAIC) || (REG_MOSAIC & 0xFF) == 0))
                        firstBackdropBg = bg;
                    foundLowestBg = true;
                    break;
                }
            }
            if (firstBackdropBg < 0)
            {
#ifdef PERF_PROFILE_LOG
                uint64_t tBd0 = SDL_GetPerformanceCounter();
#endif
                memsetu16(pixels, backdropColor, DISPLAY_WIDTH);
#ifdef PERF_PROFILE_LOG
                gPerfDrawStats.backdropTicks += SDL_GetPerformanceCounter() - tBd0;
#endif
            }
        }
#ifdef PERF_PROFILE_LOG
        if (vcount == 0)
            gPerfDrawStats.directFrames++;
        uint64_t tSpr0 = SDL_GetPerformanceCounter();
#endif
        if (!sUseActiveOamList && objDirectVisible)
            DrawSprites(scanline, vcount, false, false, &spritePriorityMask);
#ifdef PERF_PROFILE_LOG
        gPerfDrawStats.sprTicks += SDL_GetPerformanceCounter() - tSpr0;
#endif

        for (prnum = 3; prnum >= 0; prnum--)
        {
            if (prnum == 0)
            {
#ifdef PERF_PROFILE_LOG
                uint64_t tGlow0 = SDL_GetPerformanceCounter();
#endif
                DayNight_ApplyGlowScanline(pixels, vcount);
#ifdef PERF_PROFILE_LOG
                gPerfDrawStats.glowTicks += SDL_GetPerformanceCounter() - tGlow0;
#endif
            }
            for (char prsub = scanline->prioritySortedBgsCount[prnum] - 1; prsub >= 0; prsub--)
            {
                char bg = scanline->prioritySortedBgs[prnum][prsub];
                if (!(isbgEnabled(bg)) || !(uniformWinMask & (1 << bg)))
                    continue;
#ifdef PERF_PROFILE_LOG
                uint64_t tBg0 = SDL_GetPerformanceCounter();
#endif
                if (mode == 1 && bg == 2)
                {
                    RenderRotScaleBGScanline(bg, scanline->bgcnts[bg], REG_BG2X, REG_BG2Y, vcount, pixels);
                }
                else
                {
                    uint16_t bghoffs = *(uint16_t *)(REG_ADDR_BG0HOFS + bg * 4);
                    uint16_t bgvoffs = *(uint16_t *)(REG_ADDR_BG0VOFS + bg * 4);
                    RenderBGScanline(bg, scanline->bgcnts[bg], bghoffs, bgvoffs, vcount, pixels,
                                     (bg == firstBackdropBg), backdropColor, allowRowCache);
                }
#ifdef PERF_PROFILE_LOG
                gPerfDrawStats.bgTicks[(int)bg] += SDL_GetPerformanceCounter() - tBg0;
#endif
            }
            if (objDirectVisible)
            {
                if (sUseActiveOamList)
                {
                    if (sRowSpritePrioMask[vcount] & (1u << prnum))
                    {
#ifdef PERF_PROFILE_LOG
                        uint64_t tSc0 = SDL_GetPerformanceCounter();
#endif
                        DrawSpritesPriorityDirect(pixels, vcount, (unsigned int)prnum);
#ifdef PERF_PROFILE_LOG
                        gPerfDrawStats.sprTicks += SDL_GetPerformanceCounter() - tSc0;
#endif
                    }
                }
                else if (spritePriorityMask & (1u << prnum))
                {
#ifdef PERF_PROFILE_LOG
                    uint64_t tSc0 = SDL_GetPerformanceCounter();
#endif
                    uint16_t *src = scanline->spriteLayers[prnum];
                    uint16_t minX, maxX;
                    GetSpriteRowSpan(vcount, prnum, &minX, &maxX);
                    for (xpos = minX; xpos < maxX; xpos++)
                    {
                        uint16_t color = src[xpos];
                        if (getAlphaBit(color))
                            pixels[xpos] = color;
                    }
#ifdef PERF_PROFILE_LOG
                    gPerfDrawStats.sprTicks += SDL_GetPerformanceCounter() - tSc0;
#endif
                }
            }
        }
        return;
    }
    if (needsBackdrop)
    {
#ifdef PERF_PROFILE_LOG
        uint64_t tBd0 = SDL_GetPerformanceCounter();
#endif
        memsetu16(pixels, backdropColor, DISPLAY_WIDTH);
#ifdef PERF_PROFILE_LOG
        gPerfDrawStats.backdropTicks += SDL_GetPerformanceCounter() - tBd0;
#endif
    }
    bool allowRowCache = (frameState != NULL) || !HasMidFrameGraphicsIntr();
#ifdef PERF_PROFILE_LOG
    if (vcount == 0)
    {
        gPerfDrawStats.slowFrames++;
        if (hasWindows) gPerfDrawStats.winFrames++;
        if (blendMode != 0) gPerfDrawStats.blendFrames++;
        if (sHasSemiTransparentOam) gPerfDrawStats.semiFrames++;
    }
#endif
    
    switch (mode)
    {
    case 0:
        // All backgrounds are text mode
        for (bgnum = 3; bgnum >= 0; bgnum--)
        {
            if (isbgEnabled(bgnum))
            {
#ifdef PERF_PROFILE_LOG
                uint64_t tBg0 = SDL_GetPerformanceCounter();
#endif
                uint16_t bghoffs = *(uint16_t *)(REG_ADDR_BG0HOFS + bgnum * 4);
                uint16_t bgvoffs = *(uint16_t *)(REG_ADDR_BG0VOFS + bgnum * 4);
                
                bgHasPixels[bgnum] = RenderBGScanline(bgnum, scanline->bgcnts[bgnum], bghoffs, bgvoffs, vcount, scanline->layers[bgnum],
                                                      false, 0, allowRowCache);
#ifdef PERF_PROFILE_LOG
                gPerfDrawStats.bgTicks[bgnum] += SDL_GetPerformanceCounter() - tBg0;
#endif
            }
        }
        
        break;
    case 1:
        // BG2 is affine
        bgnum = 2;
        if (isbgEnabled(bgnum))
        {
#ifdef PERF_PROFILE_LOG
            uint64_t tBg0 = SDL_GetPerformanceCounter();
#endif
            RenderRotScaleBGScanline(bgnum, scanline->bgcnts[bgnum], REG_BG2X, REG_BG2Y, vcount, scanline->layers[bgnum]);
            bgHasPixels[bgnum] = true;
#ifdef PERF_PROFILE_LOG
            gPerfDrawStats.bgTicks[bgnum] += SDL_GetPerformanceCounter() - tBg0;
#endif
        }
        // BG0 and BG1 are text mode
        for (bgnum = 1; bgnum >= 0; bgnum--)
        {
            if (isbgEnabled(bgnum))
            {
#ifdef PERF_PROFILE_LOG
                uint64_t tBg0 = SDL_GetPerformanceCounter();
#endif
                uint16_t bghoffs = *(uint16_t *)(REG_ADDR_BG0HOFS + bgnum * 4);
                uint16_t bgvoffs = *(uint16_t *)(REG_ADDR_BG0VOFS + bgnum * 4);
                
                bgHasPixels[bgnum] = RenderBGScanline(bgnum, scanline->bgcnts[bgnum], bghoffs, bgvoffs, vcount, scanline->layers[bgnum],
                                                      false, 0, allowRowCache);
#ifdef PERF_PROFILE_LOG
                gPerfDrawStats.bgTicks[bgnum] += SDL_GetPerformanceCounter() - tBg0;
#endif
            }
        }
        break;
    default:
        DBGPRINTF("Video mode %u is unsupported.\n", mode);
        break;
    }
    
    if (windowsEnabled && !hasUniformWindow)
    {
        for (xpos = 0; xpos < DISPLAY_WIDTH; xpos++)
        {
            //win0 checks
            if (WIN0enable && winCheckHorizontalBounds(WIN0left, WIN0right, xpos))
                scanline->winMask[xpos] = REG_WININ & 0x3F;
            //win1 checks
            else if (WIN1enable && winCheckHorizontalBounds(WIN1left, WIN1right, xpos))
                scanline->winMask[xpos] = (REG_WININ >> 8) & 0x3F;
            else
                scanline->winMask[xpos] = (REG_WINOUT & 0x3F) | WINMASK_WINOUT;
        }
    }

#ifdef PERF_PROFILE_LOG
    uint64_t tSpr0 = SDL_GetPerformanceCounter();
#endif
    if (REG_DISPCNT & DISPCNT_OBJ_ON)
    {
        if ((REG_DISPCNT & DISPCNT_OBJWIN_ON) && (!sUseActiveOamList || sRowObjWinMask[vcount]))
            DrawSprites(scanline, vcount, windowsEnabled, true, &spritePriorityMask);
        if (!sUseActiveOamList || sRowSpritePrioMask[vcount] != 0)
        {
            if (hasUniformWindow)
            {
                if (uniformWinMask & WINMASK_CLR)
                    DrawSprites(scanline, vcount, false, false, &spritePriorityMask);
                else
                {
                    memset(scanline->winMask, uniformWinMask, sizeof(scanline->winMask));
                    DrawSprites(scanline, vcount, true, false, &spritePriorityMask);
                }
            }
            else
            {
                DrawSprites(scanline, vcount, windowsEnabled, false, &spritePriorityMask);
            }
        }
    }
#ifdef PERF_PROFILE_LOG
    uint64_t tComp0 = SDL_GetPerformanceCounter();
    gPerfDrawStats.sprTicks += tComp0 - tSpr0;
#endif

    bool isSpriteBlendingEnabled = ((REG_DISPCNT & DISPCNT_OBJ_ON) && (REG_BLDCNT & BLDCNT_TGT2_OBJ));

    //iterate trough every priority in order
    for (prnum = 3; prnum >= 0; prnum--)
    {
        if (prnum == 0)
        {
#ifdef PERF_PROFILE_LOG
            uint64_t tGlow0 = SDL_GetPerformanceCounter();
#endif
            DayNight_ApplyGlowScanline(pixels, vcount);
#ifdef PERF_PROFILE_LOG
            gPerfDrawStats.glowTicks += SDL_GetPerformanceCounter() - tGlow0;
#endif
        }
        for (char prsub = scanline->prioritySortedBgsCount[prnum] - 1; prsub >= 0; prsub--)
        {
            char bgnum = scanline->prioritySortedBgs[prnum][prsub];
            //if background is enabled then draw it
            if (isbgEnabled(bgnum) && bgHasPixels[bgnum])
            {
                if (hasUniformWindow && !(uniformWinMask & (1 << bgnum)))
                    continue;
                uint16_t *src = scanline->layers[bgnum];
                bool bgBlendActive = (blendMode != 0) && (REG_BLDCNT & (1 << bgnum))
                                  && (!hasUniformWindow || ((uniformWinMask & WINMASK_CLR) != 0));
                if ((!windowsEnabled || hasUniformWindow) && !bgBlendActive)
                {
                    for (xpos = 0; xpos + 4 <= DISPLAY_WIDTH; xpos += 4)
                    {
                        uint64_t v;
                        memcpy(&v, &src[xpos], sizeof(v));
                        uint64_t mask = v & 0x8000800080008000ULL;
                        if (mask == 0)
                            continue;
                        if (mask == 0x8000800080008000ULL)
                        {
                            memcpy(&pixels[xpos], &v, sizeof(v));
                            continue;
                        }
                        if (getAlphaBit(src[xpos]))
                            pixels[xpos] = src[xpos];
                        if (getAlphaBit(src[xpos + 1]))
                            pixels[xpos + 1] = src[xpos + 1];
                        if (getAlphaBit(src[xpos + 2]))
                            pixels[xpos + 2] = src[xpos + 2];
                        if (getAlphaBit(src[xpos + 3]))
                            pixels[xpos + 3] = src[xpos + 3];
                    }
                    for (; xpos < DISPLAY_WIDTH; xpos++)
                    {
                        uint16_t color = src[xpos];
                        if (getAlphaBit(color))
                            pixels[xpos] = color;
                    }
                    continue;
                }
                //copy all pixels to framebuffer 
                for (xpos = 0; xpos < DISPLAY_WIDTH; xpos++)
                {
                    uint16_t color = src[xpos];
                    bool winEffectEnable = true;
                    
                    if (!getAlphaBit(color))
                        continue; //do nothing if alpha bit is not set
                    
                    if (windowsEnabled)
                    {
                        uint16_t mask = hasUniformWindow ? uniformWinMask : scanline->winMask[xpos];
                        winEffectEnable = ((mask & WINMASK_CLR) >> 5);
                        //if bg is disabled inside the window then do not draw the pixel
                        if (!(mask & (1 << bgnum)))
                            continue;
                    }
                    
                    //blending code
                    if (blendMode != 0 && REG_BLDCNT & (1 << bgnum) && winEffectEnable)
                    {
                        uint16_t targetA = color;
                        uint16_t targetB = 0;
                        
                        switch (blendMode)
                        {
                        case 1:
                            //find targetB and blend it
                            if (alphaBlendSelectTargetB(scanline, &targetB, prnum, prsub+1, xpos, vcount, isSpriteBlendingEnabled, spritePriorityMask))
                            {
                                color = alphaBlendColor(targetA, targetB);
                            }
                            break;
                        case 2:
                            color = alphaBrightnessIncrease(targetA);
                            break;
                        case 3:
                            color = alphaBrightnessDecrease(targetA);
                            break;
                        }
                    }
                    //write the pixel to scanline buffer output
                    pixels[xpos] = color;
                }
            }
        }
        //draw sprites on current priority
        if ((REG_DISPCNT & DISPCNT_OBJ_ON) && (spritePriorityMask & (1u << prnum)))
        {
            if (hasUniformWindow && !(uniformWinMask & WINMASK_OBJ))
                continue;
            uint16_t *src = scanline->spriteLayers[prnum];
            uint16_t minX, maxX;
            GetSpriteRowSpan(vcount, prnum, &minX, &maxX);
            if (!windowsEnabled || hasUniformWindow)
            {
                for (xpos = minX; xpos < maxX; xpos++)
                {
                    uint16_t color = src[xpos];
                    if (getAlphaBit(color))
                        pixels[xpos] = color;
                }
            }
            else
            {
                for (xpos = minX; xpos < maxX; xpos++)
                {
                    if (getAlphaBit(src[xpos]))
                    {
                        //check if sprite pixel draws inside window
                        if (!(scanline->winMask[xpos] & WINMASK_OBJ))
                            continue;
                        //draw the pixel
                        pixels[xpos] = src[xpos];
                    }
                }
            }
        }
    }
#ifdef PERF_PROFILE_LOG
    gPerfDrawStats.compTicks += SDL_GetPerformanceCounter() - tComp0;
#endif
}

struct GpuScanlineState gGpuScanlineStates[DISPLAY_HEIGHT];
bool gUseGpuComputeRenderer = false;
uint8_t gGpuSnapshotVram[VRAM_SIZE];
uint8_t gGpuSnapshotPltt[PLTT_SIZE];
uint8_t gGpuSnapshotOam[OAM_SIZE];
uint32_t gGpuSnapshotOamHandles[256];
uint8_t gGpuSnapshotOamMatrices[512];
bool gGpuSnapshotValid = false;

struct GpuFieldSecCache
{
    const struct FieldTileSource *slots[4];
    bool litWindow;
};

static struct GpuFieldSecCache sGpuFieldSecCache[4];

void FillGpuFieldSecBuffer(void *dst, uint32_t frameIdx)
{
    uint8_t *out = (uint8_t *)dst;
    uint8_t *tileMap = out;
    uint16_t *secPals = (uint16_t *)(out + 2048);
    uint8_t *secTiles = out + 4096;
    const struct FieldTileSource *slots[4] = { NULL, NULL, NULL, NULL };
    struct GpuFieldSecCache *cache = &sGpuFieldSecCache[frameIdx & 3u];
    bool litWindow = DayNight_IsLitWindowActive();
    int slotCount = 0;

    memset(tileMap, 0, 2048);
    const struct FieldTileSource *const *fieldSources = NULL;
    for (int bg = 1; bg <= 3 && fieldSources == NULL; bg++)
    {
        uint16_t cnt = *(uint16_t *)(REG_ADDR_BG0CNT + bg * 2);
        if (((cnt >> 14) & 3) == 1 && ((cnt >> 7) & 1) == 0)
            fieldSources = GetDisplayedFieldTileSources((u8)bg, (u8)((cnt >> 8) & 0x1F));
    }
    if (fieldSources == NULL)
        return;

    for (unsigned int idx = 0; idx < 2048; idx++)
    {
        const struct FieldTileSource *src = GetDisplayedFieldTileSource(fieldSources, idx);
        if (src == NULL || src->tiles == NULL || src->tileset == NULL)
            continue;
        int found = -1;
        for (int s = 0; s < slotCount; s++)
        {
            if (slots[s] == src)
            {
                found = s;
                break;
            }
        }
        if (found < 0 && slotCount < 4)
        {
            found = slotCount++;
            slots[found] = src;
            if (cache->slots[found] != src || cache->litWindow != litWindow)
            {
                memcpy(secTiles + found * 16384, src->tiles, 16384);
                DayNight_PatchTilesetData(src->tileset, secTiles + found * 16384);
                cache->slots[found] = src;
            }
            for (unsigned int p = 0; p < 16; p++)
            {
                for (unsigned int c = 0; c < 16; c++)
                {
                    uint16_t col = GetTilesetPalettesForSeason(src->tileset)[p][c];
                    if (DayNight_IsLitWindowActive() && (DayNight_GetLitWindowMask((u8)p) & (1u << c)) != 0)
                        col = DayNight_GetWindowColor((u8)c, col);
                    else if (!sFrameWeatherIdentity && p >= NUM_PALS_IN_PRIMARY && p < NUM_PALS_TOTAL && c > 0)
                        col = GetDisplayedFieldPaletteWeatherColor(p, col);
                    secPals[found * 256 + p * 16 + c] = col;
                }
            }
        }
        if (found >= 0)
            tileMap[idx] = (uint8_t)(found + 1);
    }
    cache->litWindow = litWindow;
}

void FillGpuOamHandles(uint32_t *dst)
{
    for (int i = 0; i < OAM_ENTRY_COUNT; i++)
    {
        uint32_t flags = 0;
#ifdef PLATFORM_SDL2
        const struct OamResourceHandles *h = &gOamResourceHandles[i];
        if (h->hasHandles)
        {
            flags |= 1u;
            if (h->palette >= 16)
                flags |= 2u;
            flags |= ((uint32_t)(h->palette & 0x1Fu) << 2);
            flags |= ((uint32_t)h->tile << 16);
        }
#else
        flags |= ((uint32_t)1024u << 16);
#endif
        dst[i] = flags;
    }
}

static void CaptureGpuScanlineState(uint16_t vcount, struct GpuScanlineState *out,
                                    uint16_t backdropColor, bool gbaView, bool gbaZoom)
{
    out->dispcnt = REG_DISPCNT;
    out->bgcnt[0] = REG_BG0CNT;
    out->bgcnt[1] = REG_BG1CNT;
    out->bgcnt[2] = REG_BG2CNT;
    out->bgcnt[3] = REG_BG3CNT;
    out->bghofs[0] = REG_BG0HOFS;
    out->bghofs[1] = REG_BG1HOFS;
    out->bghofs[2] = REG_BG2HOFS;
    out->bghofs[3] = REG_BG3HOFS;
    out->bgvoffs[0] = REG_BG0VOFS;
    out->bgvoffs[1] = REG_BG1VOFS;
    out->bgvoffs[2] = REG_BG2VOFS;
    out->bgvoffs[3] = REG_BG3VOFS;
    out->bg2x = (int32_t)REG_BG2X;
    out->bg2y = (int32_t)REG_BG2Y;
    out->bg2pa = (int16_t)REG_BG2PA;
    out->bg2pb = (int16_t)REG_BG2PB;
    out->bg2pc = (int16_t)REG_BG2PC;
    out->bg2pd = (int16_t)REG_BG2PD;
    out->bg3x = (int32_t)REG_BG3X;
    out->bg3y = (int32_t)REG_BG3Y;
    out->bg3pa = (int16_t)REG_BG3PA;
    out->bg3pb = (int16_t)REG_BG3PB;
    out->bg3pc = (int16_t)REG_BG3PC;
    out->bg3pd = (int16_t)REG_BG3PD;
    out->win0h = REG_WIN0H;
    out->win0v = REG_WIN0V;
    out->win1h = REG_WIN1H;
    out->win1v = REG_WIN1V;
    out->winin = REG_WININ;
    out->winout = REG_WINOUT;
    out->bldcnt = REG_BLDCNT;
    out->bldalpha = REG_BLDALPHA;
    out->bldy = REG_BLDY;
    out->mosaic = REG_MOSAIC;
    out->backdropColor = backdropColor;
    out->viewFlags = (gbaView ? GPU_VIEW_FLAG_GBA_VIEW : 0u)
                   | (gbaZoom ? GPU_VIEW_FLAG_GBA_ZOOM : 0u)
                   | (IsWideFieldUi() ? GPU_VIEW_FLAG_WIDE_FIELD_UI : 0u)
                   | (sFrameWeatherIdentity ? GPU_VIEW_FLAG_WEATHER_IDENTITY : 0u);
    out->glowEnabled = gbaView ? 0u : 1u;
#ifdef PLATFORM_SDL2
    out->pad[0] = GetGpuWindowHorizontalBounds(GPU_WINDOW_0);
    out->pad[1] = GetGpuWindowHorizontalBounds(GPU_WINDOW_1);
#else
    out->pad[0] = ((uint32_t)(REG_WIN0H >> 8) << 16) | (REG_WIN0H & 0xFFu);
    out->pad[1] = ((uint32_t)(REG_WIN1H >> 8) << 16) | (REG_WIN1H & 0xFFu);
#endif
    (void)vcount;
}

static bool CanUseFastTileRowFrame(const struct FrameRenderState *frameState,
                                   bool midFrameIntr, bool runHblankDma, bool gbaView)
{
    if (midFrameIntr || runHblankDma || gbaView)
        return false;
    if (REG_DISPSTAT & DISPSTAT_HBLANK_INTR)
        return false;
    if (frameState->mode != 0 || frameState->hasWindows || frameState->blendMode != 0 || sHasSemiTransparentOam)
        return false;
    if ((REG_DISPCNT & DISPCNT_OBJ_ON) && !sUseActiveOamList)
        return false;
    bool mosaicActive = (REG_MOSAIC & 0xFF) != 0;
    for (int bg = 0; bg < 4; bg++)
    {
        if (!(isbgEnabled(bg)))
            continue;
        uint16_t bgcnt = sScanlineData.bgcnts[bg];
        if ((bgcnt >> 7) & 1)
            return false;
        if (mosaicActive && (bgcnt & BGCNT_MOSAIC))
            return false;
    }
    return true;
}

static void RenderBG4bppTileRows(int bgNum, uint16_t control, uint16_t hoffs, uint16_t voffs,
                                 uint16_t *pixels, bool fillBackdrop, uint16_t backdropColor)
{
    unsigned int charBaseBlock = (control >> 2) & 3;
    unsigned int screenBaseBlock = (control >> 8) & 0x1F;
    unsigned int mapWidth = bgMapSizes[control >> 14][0];
    unsigned int mapHeight = bgMapSizes[control >> 14][1];
    const uint16_t *bgmap = (const uint16_t *)BG_SCREEN_ADDR(screenBaseBlock);
    const uint8_t *bgtiles = (const uint8_t *)BG_CHAR_ADDR(charBaseBlock);
    const uint16_t *pal = (const uint16_t *)PLTT;
    const struct FieldTileSource *const *fieldSources = NULL;
#ifdef PLATFORM_SDL2
    u32 mapEntryLimit = (BG_VRAM_SIZE - screenBaseBlock * BG_SCREEN_SIZE) / sizeof(*bgmap);
    u32 packedBankCount = 0;
    const u8 *packedBanks = GetPublishedBgTilemapPackedBanks(bgNum, control, sizeof(*bgmap), &packedBankCount);
    bool fieldUi = bgNum == 0 && screenBaseBlock == FIELD_UI_MAP_BASE
                && charBaseBlock == FIELD_UI_CHAR_BASE && (control >> 14) == FIELD_UI_SCREEN_SIZE
                && IsWideFieldUi();
    const u32 charVramBase = charBaseBlock * BG_CHAR_SIZE;
#endif

    if ((control >> 14) == 1)
        fieldSources = GetDisplayedFieldTileSources(bgNum, screenBaseBlock);

    hoffs &= 0x1FF;
    voffs &= 0x1FF;

    const bool isWideMap = (mapWidth == 64);
    const bool weatherIdentity = (fieldSources != NULL) ? sFrameWeatherIdentity : TRUE;
    const struct Tileset *cachedWeatherTileset = NULL;
    unsigned int cachedWeatherPalNum = 0xFF;
    uint16_t cachedWeatherPal[16];
    bool tile0Empty = false;
#ifdef PLATFORM_SDL2
    if (charVramBase + TILE_SIZE_4BPP <= BG_VRAM_SIZE)
#endif
    {
        uint64_t t0[4];
        memcpy(t0, bgtiles, sizeof(t0));
        tile0Empty = (t0[0] | t0[1] | t0[2] | t0[3]) == 0;
    }

    for (unsigned int y = 0; y < DISPLAY_HEIGHT; )
    {
        unsigned int yy = (y + voffs) & 0x1FF;
        unsigned int baseTileY = yy & 7;
        unsigned int rows = 8 - baseTileY;
        if (y + rows > DISPLAY_HEIGHT)
            rows = DISPLAY_HEIGHT - y;

        unsigned int blockY = (mapHeight == 64) ? (yy >> 8) : 0;
        unsigned int rowBase = blockY * (mapWidth >> 5) * 0x400 + ((yy & 0xFF) >> 3) * 32;

        for (unsigned int x = 0; x < DISPLAY_WIDTH; )
        {
            unsigned int xx = (x + hoffs) & 0x1FF;
            unsigned int tileXStart = xx & 7;
            unsigned int span = 8 - tileXStart;
            if (x + span > DISPLAY_WIDTH)
                span = DISPLAY_WIDTH - x;

            unsigned int blockX = isWideMap ? (xx >> 8) : 0;
            unsigned int tileIndex = rowBase + blockX * 0x400 + ((xx & 0xFF) >> 3);
#ifdef PLATFORM_SDL2
            if (tileIndex >= mapEntryLimit)
            {
                if (fillBackdrop)
                {
                    for (unsigned int r = 0; r < rows; r++)
                        memsetu16(&pixels[(y + r) * DISPLAY_WIDTH + x], backdropColor, span);
                }
                x += span;
                continue;
            }
#endif
            uint16_t entry = bgmap[tileIndex];
            unsigned int tileNum = entry & 0x3FF;
#ifdef PLATFORM_SDL2
            u8 banks = (packedBanks != NULL && tileIndex < packedBankCount)
                     ? ((packedBanks[tileIndex >> 2] >> ((tileIndex & 3) << 1)) & 3)
                     : 0;
            if (tile0Empty && tileNum == 0 && !(banks & BG_TILEMAP_TILE_BANK))
            {
                if (fillBackdrop)
                {
                    for (unsigned int r = 0; r < rows; r++)
                        memsetu16(&pixels[(y + r) * DISPLAY_WIDTH + x], backdropColor, span);
                }
                x += span;
                continue;
            }
            unsigned int paletteNum = (entry >> 12) & 0xF;
            if (banks & BG_TILEMAP_PALETTE_BANK)
                paletteNum += BG_PLTT_SIZE / PLTT_SIZE_4BPP;
#else
            if (tile0Empty && tileNum == 0)
            {
                if (fillBackdrop)
                {
                    for (unsigned int r = 0; r < rows; r++)
                        memsetu16(&pixels[(y + r) * DISPLAY_WIDTH + x], backdropColor, span);
                }
                x += span;
                continue;
            }
            unsigned int paletteNum = (entry >> 12) & 0xF;
#endif
            bool vFlip = (entry & (1 << 11)) != 0;
            bool hFlip = (entry & (1 << 10)) != 0;
            uint32_t tileLoc = tileNum * TILE_SIZE_4BPP;
            const struct FieldTileSource *source = fieldSources == NULL ? NULL : GetDisplayedFieldTileSource(fieldSources, tileIndex);
            const uint8_t *tileData;
#ifdef PLATFORM_SDL2
            if (banks & BG_TILEMAP_TILE_BANK)
            {
                u32 offset = charVramBase + tileLoc;
                if (offset + TILE_SIZE_4BPP > BG_VRAM_EXT_SIZE)
                {
                    if (fillBackdrop)
                    {
                        for (unsigned int r = 0; r < rows; r++)
                            memsetu16(&pixels[(y + r) * DISPLAY_WIDTH + x], backdropColor, span);
                    }
                    x += span;
                    continue;
                }
                tileData = (const u8 *)(BG_VRAM_EXT + offset);
            }
            else if (fieldUi && tileLoc >= BG_CHAR_SIZE)
                tileData = gFieldUiUpperTiles + tileLoc - BG_CHAR_SIZE;
            else
#endif
            if (source != NULL && tileNum >= NUM_TILES_IN_PRIMARY)
                tileData = source->tiles + (tileNum - NUM_TILES_IN_PRIMARY) * TILE_SIZE_4BPP;
            else
            {
#ifdef PLATFORM_SDL2
                if (charVramBase + tileLoc + TILE_SIZE_4BPP > BG_VRAM_SIZE)
                {
                    if (fillBackdrop)
                    {
                        for (unsigned int r = 0; r < rows; r++)
                            memsetu16(&pixels[(y + r) * DISPLAY_WIDTH + x], backdropColor, span);
                    }
                    x += span;
                    continue;
                }
#endif
                tileData = bgtiles + tileLoc;
            }

            bool isFieldSecPal = (source != NULL && paletteNum >= NUM_PALS_IN_PRIMARY && paletteNum < NUM_PALS_TOTAL);
            const uint16_t *tilePal;
            if (!weatherIdentity && isFieldSecPal)
            {
                if (source->tileset != cachedWeatherTileset || paletteNum != cachedWeatherPalNum)
                {
                    cachedWeatherTileset = source->tileset;
                    cachedWeatherPalNum = paletteNum;
                    for (unsigned int p = 1; p < 16; p++)
                        cachedWeatherPal[p] = GetDisplayedFieldPaletteWeatherColor(paletteNum, GetTilesetPalettesForSeason(source->tileset)[paletteNum][p]);
                }
                tilePal = cachedWeatherPal;
            }
            else
            {
                tilePal = isFieldSecPal ? GetTilesetPalettesForSeason(source->tileset)[paletteNum] : &pal[16 * paletteNum];
            }

            for (unsigned int r = 0; r < rows; r++)
            {
                unsigned int tileY = vFlip ? (7 - (baseTileY + r)) : (baseTileY + r);
                const uint8_t *rowData = tileData + tileY * 4;
                uint32_t packed;
                memcpy(&packed, rowData, sizeof(packed));
                uint16_t *dst = &pixels[(y + r) * DISPLAY_WIDTH + x];
                if (packed != 0)
                    Draw4bppTileSpan(dst, rowData, tilePal, tileXStart, span, hFlip, packed,
                                     fillBackdrop, backdropColor);
                else if (fillBackdrop)
                    memsetu16(dst, backdropColor, span);
            }
            x += span;
        }
        y += rows;
    }
}

static void DrawFastTileRowFrame(uint16_t *pixels, const struct FrameRenderState *frameState)
{
    uint16_t backdropColor = frameState->backdropColor;
    bool objDirectVisible = (REG_DISPCNT & DISPCNT_OBJ_ON) != 0;
    int8_t firstBackdropBg = -1;
    bool foundLowestBg = false;

    for (int prnum = 3; prnum >= 0 && !foundLowestBg; prnum--)
    {
        for (int prsub = sScanlineData.prioritySortedBgsCount[prnum] - 1; prsub >= 0; prsub--)
        {
            char bg = sScanlineData.prioritySortedBgs[prnum][prsub];
            if (!(isbgEnabled(bg)))
                continue;
            firstBackdropBg = bg;
            foundLowestBg = true;
            break;
        }
    }

    if (firstBackdropBg < 0)
    {
#ifdef PERF_PROFILE_LOG
        uint64_t tBd0 = SDL_GetPerformanceCounter();
#endif
        memsetu16(pixels, backdropColor, DISPLAY_WIDTH * DISPLAY_HEIGHT);
#ifdef PERF_PROFILE_LOG
        gPerfDrawStats.backdropTicks += SDL_GetPerformanceCounter() - tBd0;
#endif
    }
#ifdef PERF_PROFILE_LOG
    gPerfDrawStats.directFrames++;
#endif

    for (int prnum = 3; prnum >= 0; prnum--)
    {
        if (prnum == 0)
        {
#ifdef PERF_PROFILE_LOG
            uint64_t tGlow0 = SDL_GetPerformanceCounter();
#endif
            for (uint16_t y = 0; y < DISPLAY_HEIGHT; y++)
                DayNight_ApplyGlowScanline(&pixels[y * DISPLAY_WIDTH], y);
#ifdef PERF_PROFILE_LOG
            gPerfDrawStats.glowTicks += SDL_GetPerformanceCounter() - tGlow0;
#endif
        }

        for (int prsub = sScanlineData.prioritySortedBgsCount[prnum] - 1; prsub >= 0; prsub--)
        {
            char bg = sScanlineData.prioritySortedBgs[prnum][prsub];
            if (!(isbgEnabled(bg)))
                continue;
#ifdef PERF_PROFILE_LOG
            uint64_t tBg0 = SDL_GetPerformanceCounter();
#endif
            uint16_t bghoffs = *(uint16_t *)(REG_ADDR_BG0HOFS + bg * 4);
            uint16_t bgvoffs = *(uint16_t *)(REG_ADDR_BG0VOFS + bg * 4);
            RenderBG4bppTileRows(bg, sScanlineData.bgcnts[bg], bghoffs, bgvoffs, pixels,
                                 (bg == firstBackdropBg), backdropColor);
#ifdef PERF_PROFILE_LOG
            gPerfDrawStats.bgTicks[(int)bg] += SDL_GetPerformanceCounter() - tBg0;
#endif
        }

        if (objDirectVisible && sActiveSpritePrioCount[prnum] > 0)
        {
#ifdef PERF_PROFILE_LOG
            uint64_t tSpr0 = SDL_GetPerformanceCounter();
#endif
            for (uint16_t y = 0; y < DISPLAY_HEIGHT; y++)
            {
                if (sRowSpritePrioIndexCount[y][prnum] > 0)
                    DrawSpritesPriorityDirect(&pixels[y * DISPLAY_WIDTH], y, (unsigned int)prnum);
            }
#ifdef PERF_PROFILE_LOG
            gPerfDrawStats.sprTicks += SDL_GetPerformanceCounter() - tSpr0;
#endif
        }
    }
}

void DrawFrame(uint16_t *pixels)
{
    int i;
    int scanlineCount = DISPLAY_HEIGHT;
    sFrameWeatherIdentity = IsDisplayedFieldPaletteWeatherIdentity();
#ifdef PERF_PROFILE_LOG
    if (sFrameWeatherIdentity)
        gPerfDrawStats.weatherIdFrames++;
#endif
#ifdef PLATFORM_SDL2
    const bool8 gbaView = sGbaSizedFrameView;
    const bool8 gbaZoom = gbaView && sGbaZoomedFrameView;
    const int viewX = GBA_VIEW_X;
    const int viewY = GBA_VIEW_Y;
    uint16_t scanlinePixels[DISPLAY_WIDTH];

    if (gbaView)
    {
        if (!gbaZoom)
            memset(pixels, 0, DISPLAY_WIDTH * DISPLAY_HEIGHT * sizeof(*pixels));
        scanlineCount = GBA_DISPLAY_HEIGHT;
    }
    int activeViewWidth = gbaView ? GBA_DISPLAY_WIDTH : DISPLAY_WIDTH;
    sUseActiveOamList = !gUseGpuComputeRenderer && (REG_DISPCNT & DISPCNT_OBJ_ON) && !HasMidFrameGraphicsIntr();
    sHasSemiTransparentOam = (!gUseGpuComputeRenderer && (REG_DISPCNT & DISPCNT_OBJ_ON)) ? !sUseActiveOamList : false;
    if (sUseActiveOamList)
    {
#ifdef PERF_PROFILE_LOG
        uint64_t tOam0 = SDL_GetPerformanceCounter();
#endif
        CollectActiveOams(activeViewWidth, scanlineCount);
#ifdef PERF_PROFILE_LOG
        gPerfDrawStats.oamTicks += SDL_GetPerformanceCounter() - tOam0;
#endif
    }
    else
    {
        for (int p = 0; p < 4; p++)
        {
            sSpriteSpanMinX[p] = 0;
            sSpriteSpanMaxX[p] = (uint16_t)activeViewWidth;
        }
    }
#else
    sUseActiveOamList = !gUseGpuComputeRenderer && (REG_DISPCNT & DISPCNT_OBJ_ON) && !HasMidFrameGraphicsIntr();
    sHasSemiTransparentOam = (!gUseGpuComputeRenderer && (REG_DISPCNT & DISPCNT_OBJ_ON)) ? !sUseActiveOamList : false;
    if (sUseActiveOamList)
        CollectActiveOams(DISPLAY_WIDTH, scanlineCount);
    else
    {
        for (int p = 0; p < 4; p++)
        {
            sSpriteSpanMinX[p] = 0;
            sSpriteSpanMaxX[p] = DISPLAY_WIDTH;
        }
    }
#endif

    sCurrentFrameId++;
    if (sCurrentFrameId == 0)
    {
        for (int b = 0; b < 4; b++)
            sBgRowTileCache[b].frameId = 0;
        sCurrentFrameId = 1;
    }

    bool midFrameIntr = HasMidFrameGraphicsIntr();
    struct FrameRenderState frameState;
    const struct FrameRenderState *frameStatePtr = NULL;
    bool runHblankDma = true;
    bool useFastTileRowFrame = false;
    if (!midFrameIntr)
    {
        InitFrameRenderState(&frameState, &sScanlineData);
        frameStatePtr = &frameState;
        runHblankDma = HasEnabledDma(DMA_HBLANK);
#ifdef PLATFORM_SDL2
        useFastTileRowFrame = CanUseFastTileRowFrame(&frameState, midFrameIntr, runHblankDma, gbaView);
#else
        useFastTileRowFrame = CanUseFastTileRowFrame(&frameState, midFrameIntr, runHblankDma, false);
#endif
    }
    if (useFastTileRowFrame && !gUseGpuComputeRenderer)
    {
#ifdef PERF_PROFILE_LOG
        uint64_t tScan0 = SDL_GetPerformanceCounter();
#endif
        DrawFastTileRowFrame(pixels, &frameState);
#ifdef PERF_PROFILE_LOG
        gPerfDrawStats.scanTicks += SDL_GetPerformanceCounter() - tScan0;
#endif
        return;
    }

    for (i = 0; i < scanlineCount; i++)
    {
        uint16_t *row = &pixels[i * DISPLAY_WIDTH];
        REG_VCOUNT = i;
        if ((REG_DISPSTAT & DISPSTAT_VCOUNT_INTR) && ((REG_DISPSTAT >> 8) & 0xFF) == REG_VCOUNT)
        {
            REG_DISPSTAT |= INTR_FLAG_VCOUNT;
            gIntrTable[0]();
        }

        uint16_t backdropColor = midFrameIntr ? ComputeBackdropColor() : frameState.backdropColor;

        if (gUseGpuComputeRenderer)
        {
#ifdef PLATFORM_SDL2
            CaptureGpuScanlineState((uint16_t)i, &gGpuScanlineStates[i], backdropColor, gbaView, gbaZoom);
#else
            CaptureGpuScanlineState((uint16_t)i, &gGpuScanlineStates[i], backdropColor, false, false);
#endif
        }
        else
        {
#ifdef PERF_PROFILE_LOG
        uint64_t tScan0 = SDL_GetPerformanceCounter();
#endif
#ifdef PLATFORM_SDL2
        if (gbaView)
        {
            memsetu16(scanlinePixels, backdropColor, GBA_DISPLAY_WIDTH);
            DrawScanline(scanlinePixels, i, frameStatePtr, false, 0);
            if (gbaZoom)
                memcpy(&sGbaZoomFrame[i * GBA_DISPLAY_WIDTH], scanlinePixels,
                       GBA_DISPLAY_WIDTH * sizeof(*pixels));
            else
                memcpy(&pixels[(i + viewY) * DISPLAY_WIDTH + viewX], scanlinePixels,
                       GBA_DISPLAY_WIDTH * sizeof(*pixels));
        }
        else
#endif
        {
            DrawScanline(row, i, frameStatePtr, true, backdropColor);
        }
#ifdef PERF_PROFILE_LOG
        gPerfDrawStats.scanTicks += SDL_GetPerformanceCounter() - tScan0;
#endif
        }
        
        if (midFrameIntr || runHblankDma || (REG_DISPSTAT & DISPSTAT_HBLANK_INTR))
        {
#ifdef PERF_PROFILE_LOG
            uint64_t tDma0 = SDL_GetPerformanceCounter();
#endif
            REG_DISPSTAT |= INTR_FLAG_HBLANK;

            if (midFrameIntr || runHblankDma)
                RunDMAs(DMA_HBLANK);

            if (REG_DISPSTAT & DISPSTAT_HBLANK_INTR)
                gIntrTable[3]();

            REG_DISPSTAT &= ~INTR_FLAG_HBLANK;
#ifdef PERF_PROFILE_LOG
            gPerfDrawStats.dmaTicks += SDL_GetPerformanceCounter() - tDma0;
#endif
        }
        REG_DISPSTAT &= ~INTR_FLAG_VCOUNT;
    }

    if (gUseGpuComputeRenderer)
    {
        memcpy(gGpuSnapshotVram, (const void *)VRAM_, VRAM_SIZE);
        memcpy(gGpuSnapshotPltt, (const void *)PLTT, PLTT_SIZE);
        memcpy(gGpuSnapshotOam, (const void *)OAM, OAM_SIZE);
        FillGpuOamHandles(gGpuSnapshotOamHandles);
        memcpy(gGpuSnapshotOamMatrices, gPublishedOamMatrices, 512);
        gGpuSnapshotValid = true;
    }

#ifdef PLATFORM_SDL2
    if (gbaZoom)
    {
        for (int y = 0; y < DISPLAY_HEIGHT; y++)
        {
            const uint16_t *srcRow = &sGbaZoomFrame[(12 + (y * 3) / 4) * GBA_DISPLAY_WIDTH];
            uint16_t *dstRow = &pixels[y * DISPLAY_WIDTH];
            for (int x = 0; x < DISPLAY_WIDTH; x++)
                dstRow[x] = srcRow[(x * 3) / 4];
        }
    }
#endif
}
#endif
