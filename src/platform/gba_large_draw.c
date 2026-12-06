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
    uint64_t dmaTicks;
    uint32_t weatherIdFrames;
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

static bool sFrameWeatherIdentity;

static inline bool HasMidFrameGraphicsIntr(void)
{
    if ((REG_DISPSTAT & DISPSTAT_HBLANK_INTR) && gMain.hblankCallback != NULL)
        return true;
    return (REG_DISPSTAT & DISPSTAT_VCOUNT_INTR) && gMain.vcountCallback != NULL;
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

//checks if window horizontal is in bounds and takes account WIN wraparound

// Parts of this code heavily borrowed from NanoboyAdvance.
#ifdef PLATFORM_SDL2
static bool8 sGbaSizedFrameView;
static bool8 sGbaZoomedFrameView;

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


struct GpuScanlineState gGpuScanlineStates[DISPLAY_HEIGHT];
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


void DrawFrame(uint16_t *pixels)
{
    int i;
    int scanlineCount = DISPLAY_HEIGHT;
    (void)pixels;
    sFrameWeatherIdentity = IsDisplayedFieldPaletteWeatherIdentity();
#ifdef PERF_PROFILE_LOG
    if (sFrameWeatherIdentity)
        gPerfDrawStats.weatherIdFrames++;
#endif
#ifdef PLATFORM_SDL2
    const bool8 gbaView = sGbaSizedFrameView;
    const bool8 gbaZoom = gbaView && sGbaZoomedFrameView;

    if (gbaView)
        scanlineCount = GBA_DISPLAY_HEIGHT;
#endif

    bool midFrameIntr = HasMidFrameGraphicsIntr();
    struct FrameRenderState frameState;
    bool runHblankDma = true;
    if (!midFrameIntr)
    {
        InitFrameRenderState(&frameState, &sScanlineData);
        runHblankDma = HasEnabledDma(DMA_HBLANK);
    }

    for (i = 0; i < scanlineCount; i++)
    {
        REG_VCOUNT = i;
        if ((REG_DISPSTAT & DISPSTAT_VCOUNT_INTR) && ((REG_DISPSTAT >> 8) & 0xFF) == REG_VCOUNT)
        {
            REG_DISPSTAT |= INTR_FLAG_VCOUNT;
            gIntrTable[0]();
        }

        uint16_t backdropColor = midFrameIntr ? ComputeBackdropColor() : frameState.backdropColor;

#ifdef PLATFORM_SDL2
        CaptureGpuScanlineState((uint16_t)i, &gGpuScanlineStates[i], backdropColor, gbaView, gbaZoom);
#else
        CaptureGpuScanlineState((uint16_t)i, &gGpuScanlineStates[i], backdropColor, false, false);
#endif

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

    memcpy(gGpuSnapshotVram, (const void *)VRAM_, VRAM_SIZE);
    memcpy(gGpuSnapshotPltt, (const void *)PLTT, PLTT_SIZE);
    memcpy(gGpuSnapshotOam, (const void *)OAM, OAM_SIZE);
    FillGpuOamHandles(gGpuSnapshotOamHandles);
    memcpy(gGpuSnapshotOamMatrices, gPublishedOamMatrices, 512);
    gGpuSnapshotValid = true;
}
#endif
