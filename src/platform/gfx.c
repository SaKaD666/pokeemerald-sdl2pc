#include <stdlib.h>
#include <string.h>
#include "platform/gfx.h"
#include "bg.h"
#include "gpu_regs.h"
#include "decompress.h"
#include "palette.h"

#define GFX_MAX_SHEETS    256u
#define GFX_MAX_PALETTES  128u
#define GFX_MAX_TILEMAPS  64u
#define GFX_MAX_LAYERS    4u
#define GFX_MAX_SPRITES   512u

struct GfxSheetSlot
{
    u16 gen;
    u8 arena;
    u8 bpp;
    bool8 active;
    u32 tileCount;
    u32 atlasOffset;
};

struct GfxPaletteSlot
{
    u16 gen;
    u8 arena;
    u8 colorCount;
    bool8 active;
    u16 tag;
    u16 refCount;
};

struct GfxGpuPaletteFade
{
    u32 coeff;
    u32 blendColor;
};

struct GfxTilemapSlot
{
    u16 gen;
    u8 arena;
    bool8 active;
    u16 width;
    u16 height;
    u32 atlasOffset;
};

static struct GfxSheetSlot sSheets[GFX_MAX_SHEETS];
static struct GfxPaletteSlot sPalettes[GFX_MAX_PALETTES];
static struct GfxGpuPaletteFade sPaletteFades[GFX_MAX_PALETTES];
static struct GfxTilemapSlot sTilemaps[GFX_MAX_TILEMAPS];
static struct GfxLayerDesc sLayers[GFX_MAX_LAYERS];
static struct GfxSpriteInstance sSprites[GFX_MAX_SPRITES];
static u32 sSpriteCount = 0;

static GfxHandle sLegacyVramSheet = GFX_HANDLE_INVALID;
static GfxHandle sLegacyPalettes[64];
static enum GfxScreenMode sScreenMode = GFX_MODE_MODERN;
static u8 *sAtlasBuffer = NULL;
static u32 sAtlasPersistentEnd = 0;
static u32 sAtlasSceneCursor = 0;
static GfxHandle sCharBaseSheets[4];
static GfxHandle sMapBaseTilemaps[32];


void Gfx_SetScreenMode(enum GfxScreenMode mode)
{
    sScreenMode = mode;
}

enum GfxScreenMode Gfx_GetScreenMode(void)
{
    return sScreenMode;
}

static GfxHandle MakeHandle(u32 index, u16 gen)
{
    return ((u32)gen << 16) | (index & 0xFFFFu);
}

static u32 HandleIndex(GfxHandle h)
{
    return h & 0xFFFFu;
}

static u16 HandleGen(GfxHandle h)
{
    return (u16)(h >> 16);
}

void Gfx_Init(void)
{
    u32 i;

    memset(sSheets, 0, sizeof(sSheets));
    memset(sPalettes, 0, sizeof(sPalettes));
    memset(sPaletteFades, 0, sizeof(sPaletteFades));
    memset(sTilemaps, 0, sizeof(sTilemaps));
    memset(sLayers, 0, sizeof(sLayers));
    memset(sSprites, 0, sizeof(sSprites));
    sSpriteCount = 0;

    for (i = 0; i < GFX_MAX_SHEETS; i++)
        sSheets[i].gen = 1;
    for (i = 0; i < GFX_MAX_PALETTES; i++)
        sPalettes[i].gen = 1;
    for (i = 0; i < GFX_MAX_TILEMAPS; i++)
        sTilemaps[i].gen = 1;

    if (sAtlasBuffer == NULL)
        sAtlasBuffer = (u8 *)calloc(1, GFX_ATLAS_BYTES);
    sAtlasPersistentEnd = VRAM_SIZE;
    sAtlasSceneCursor = VRAM_SIZE;

    // Reserve 64 legacy palettes
    sLegacyVramSheet = Gfx_CreateTileSheet(GFX_ARENA_PERSISTENT, 0u, 4u, NULL);
    for (i = 0; i < 64u; i++)
        sLegacyPalettes[i] = Gfx_AcquirePalette(GFX_ARENA_PERSISTENT, (u16)(0xFF00u + i), NULL, 16u);
}

void Gfx_ResetArena(enum GfxArena arena)
{
    u32 i;

    if (arena == GFX_ARENA_FRAME)
    {
        sSpriteCount = 0;
        return;
    }
    if (arena == GFX_ARENA_SCENE)
    {
        sAtlasSceneCursor = sAtlasPersistentEnd;
        memset(sLayers, 0, sizeof(sLayers));
    }

    for (i = 0; i < GFX_MAX_SHEETS; i++)
    {
        if (sSheets[i].active && sSheets[i].arena == (u8)arena)
        {
            sSheets[i].active = FALSE;
            sSheets[i].gen++;
        }
    }
    for (i = 0; i < GFX_MAX_PALETTES; i++)
    {
        if (sPalettes[i].active && sPalettes[i].arena == (u8)arena)
        {
            sPalettes[i].active = FALSE;
            sPalettes[i].refCount = 0;
            sPalettes[i].gen++;
        }
    }
    for (i = 0; i < GFX_MAX_TILEMAPS; i++)
    {
        if (sTilemaps[i].active && sTilemaps[i].arena == (u8)arena)
        {
            sTilemaps[i].active = FALSE;
            sTilemaps[i].gen++;
        }
    }
}

GfxHandle Gfx_CreateTileSheet(enum GfxArena arena, u32 tileCount, u8 bpp, const void *data)
{
    u32 i;
    u32 tileBytes = (bpp == 8u) ? 64u : 32u;
    u32 byteSize = tileCount * tileBytes;
    u32 offset = 0;

    for (i = 0; i < GFX_MAX_SHEETS; i++)
    {
        if (!sSheets[i].active)
        {
            memset(sCharBaseSheets, 0, sizeof(sCharBaseSheets));
    memset(sMapBaseTilemaps, 0, sizeof(sMapBaseTilemaps));
    if (arena == GFX_ARENA_PERSISTENT)
            {
                if (sAtlasPersistentEnd + byteSize > GFX_ATLAS_BYTES)
                    return GFX_HANDLE_INVALID;
                offset = sAtlasPersistentEnd;
                sAtlasPersistentEnd += byteSize;
                if (sAtlasSceneCursor < sAtlasPersistentEnd)
                    sAtlasSceneCursor = sAtlasPersistentEnd;
            }
            else
            {
                if (sAtlasSceneCursor + byteSize > GFX_ATLAS_BYTES)
                    sAtlasSceneCursor = sAtlasPersistentEnd;
                if (sAtlasSceneCursor + byteSize > GFX_ATLAS_BYTES)
                    return GFX_HANDLE_INVALID;
                offset = sAtlasSceneCursor;
                sAtlasSceneCursor += byteSize;
            }

            sSheets[i].active = TRUE;
            sSheets[i].arena = (u8)arena;
            sSheets[i].bpp = bpp;
            sSheets[i].tileCount = tileCount;
            sSheets[i].atlasOffset = offset;
            if (data != NULL && sAtlasBuffer != NULL && byteSize > 0)
                memcpy(sAtlasBuffer + offset, data, byteSize);
            return MakeHandle(i, sSheets[i].gen);
        }
    }
    return GFX_HANDLE_INVALID;
}

void Gfx_DestroyTileSheet(GfxHandle sheet)
{
    u32 idx = HandleIndex(sheet);

    if (sheet == GFX_HANDLE_INVALID || idx >= GFX_MAX_SHEETS)
        return;
    if (!sSheets[idx].active || sSheets[idx].gen != HandleGen(sheet))
        return;

    sSheets[idx].active = FALSE;
    sSheets[idx].gen++;
}

void Gfx_UpdateTiles(GfxHandle sheet, u32 firstTile, const void *data, u32 tileCount)
{
    u32 idx = HandleIndex(sheet);
    u32 tileBytes;
    u32 byteOffset;
    u32 byteSize;

    if (sheet == GFX_HANDLE_INVALID || idx >= GFX_MAX_SHEETS || data == NULL || sAtlasBuffer == NULL)
        return;
    if (!sSheets[idx].active || sSheets[idx].gen != HandleGen(sheet))
        return;
    if (firstTile + tileCount > sSheets[idx].tileCount)
        return;

    tileBytes = (sSheets[idx].bpp == 8u) ? 64u : 32u;
    byteOffset = sSheets[idx].atlasOffset + firstTile * tileBytes;
    byteSize = tileCount * tileBytes;
    if (byteOffset + byteSize <= GFX_ATLAS_BYTES)
        memcpy(sAtlasBuffer + byteOffset, data, byteSize);
}

GfxHandle Gfx_AcquirePalette(enum GfxArena arena, u16 tag, const u16 *colors, u8 colorCount)
{
    u32 i;
    (void)colors;

    if (tag != 0xFFFFu)
    {
        for (i = 0; i < GFX_MAX_PALETTES; i++)
        {
            if (sPalettes[i].active && sPalettes[i].tag == tag)
            {
                sPalettes[i].refCount++;
                return MakeHandle(i, sPalettes[i].gen);
            }
        }
    }

    for (i = 0; i < GFX_MAX_PALETTES; i++)
    {
        if (!sPalettes[i].active)
        {
            sPalettes[i].active = TRUE;
            sPalettes[i].arena = (u8)arena;
            sPalettes[i].tag = tag;
            sPalettes[i].colorCount = colorCount;
            sPalettes[i].refCount = 1;
            return MakeHandle(i, sPalettes[i].gen);
        }
    }
    return GFX_HANDLE_INVALID;
}

void Gfx_ReleasePalette(GfxHandle pal)
{
    u32 idx = HandleIndex(pal);

    if (pal == GFX_HANDLE_INVALID || idx >= GFX_MAX_PALETTES)
        return;
    if (!sPalettes[idx].active || sPalettes[idx].gen != HandleGen(pal))
        return;

    if (sPalettes[idx].refCount > 1)
        sPalettes[idx].refCount--;
    else
    {
        sPalettes[idx].active = FALSE;
        sPalettes[idx].refCount = 0;
        sPalettes[idx].gen++;
        sPaletteFades[idx].coeff = 0;
        sPaletteFades[idx].blendColor = 0;
    }
}

void Gfx_SetPaletteFade(GfxHandle pal, u8 coeff, u16 blendColor)
{
    u32 idx = HandleIndex(pal);

    if (pal == GFX_HANDLE_INVALID || idx >= GFX_MAX_PALETTES)
        return;
    if (!sPalettes[idx].active || sPalettes[idx].gen != HandleGen(pal))
        return;

    sPaletteFades[idx].coeff = coeff;
    sPaletteFades[idx].blendColor = blendColor;
}

const void *Gfx_GetPaletteFadeBuffer(u32 *outByteSize)
{
    if (outByteSize != NULL)
        *outByteSize = sizeof(sPaletteFades);
    return sPaletteFades;
}

GfxHandle Gfx_CreateTilemap(enum GfxArena arena, u16 width, u16 height)
{
    u32 i;

    for (i = 0; i < GFX_MAX_TILEMAPS; i++)
    {
        if (!sTilemaps[i].active)
        {
            u32 byteSize = (u32)width * (u32)height * 2u;
            u32 offset;
            if (arena == GFX_ARENA_PERSISTENT)
            {
                if (sAtlasPersistentEnd + byteSize > GFX_ATLAS_BYTES)
                    return GFX_HANDLE_INVALID;
                offset = sAtlasPersistentEnd;
                sAtlasPersistentEnd += byteSize;
                if (sAtlasSceneCursor < sAtlasPersistentEnd)
                    sAtlasSceneCursor = sAtlasPersistentEnd;
            }
            else
            {
                if (sAtlasSceneCursor + byteSize > GFX_ATLAS_BYTES)
                    sAtlasSceneCursor = sAtlasPersistentEnd;
                if (sAtlasSceneCursor + byteSize > GFX_ATLAS_BYTES)
                    return GFX_HANDLE_INVALID;
                offset = sAtlasSceneCursor;
                sAtlasSceneCursor += byteSize;
            }
            sTilemaps[i].active = TRUE;
            sTilemaps[i].arena = (u8)arena;
            sTilemaps[i].width = width;
            sTilemaps[i].height = height;
            sTilemaps[i].atlasOffset = offset;
            return MakeHandle(i, sTilemaps[i].gen);
        }
    }
    return GFX_HANDLE_INVALID;
}

void Gfx_SyncBgLayerFromCnt(u8 bg, u16 bgcnt)
{
    if (bg >= 4)
        return;
    sLayers[bg].priority = (u8)(bgcnt & 3u);
    sLayers[bg].colorMode = (bgcnt & BGCNT_256COLOR) ? 1u : 0u;
}

void Gfx_SetLayer(u8 layer, const struct GfxLayerDesc *desc)
{
    if (layer >= GFX_MAX_LAYERS || desc == NULL)
        return;
    sLayers[layer] = *desc;
}

void Gfx_SubmitSprite(const struct GfxSpriteInstance *inst)
{
    if (inst == NULL || sSpriteCount >= GFX_MAX_SPRITES)
        return;
    sSprites[sSpriteCount++] = *inst;
}

GfxHandle Gfx_GetLegacyVramSheet(void)
{
    return sLegacyVramSheet;
}

GfxHandle Gfx_GetLegacyPalette(u8 slot)
{
    if (slot >= 64u)
        return GFX_HANDLE_INVALID;
    return sLegacyPalettes[slot];
}

u16 Gfx_GetFadedColor(u16 paletteIdx, u8 colorIdx)
{
    u32 offset = (u32)paletteIdx * 16u + (u32)colorIdx;
    if (offset >= PLTT_BUFFER_SIZE)
        return 0;
    return gPlttBufferFaded[offset];
}

bool8 Gfx_IsFadeActive(void)
{
    return gPaletteFade.active;
}

const u8 *Gfx_GetAtlasBuffer(void)
{
    return sAtlasBuffer;
}

u32 Gfx_GetAtlasUsedBytes(void)
{
    return sAtlasSceneCursor;
}

u32 Gfx_GetSheetAtlasOffset(GfxHandle sheet)
{
    u32 idx = HandleIndex(sheet);
    if (sheet == GFX_HANDLE_INVALID || idx >= GFX_MAX_SHEETS)
        return 0;
    if (!sSheets[idx].active || sSheets[idx].gen != HandleGen(sheet))
        return 0;
    return sSheets[idx].atlasOffset;
}

void Gfx_UpdateTileSheet(GfxHandle sheet, u32 offsetBytes, const void *src, u32 size)
{
    u32 idx = HandleIndex(sheet);
    if (sheet == 0 || idx >= GFX_MAX_SHEETS || src == NULL || size == 0)
        return;
    if (!sSheets[idx].active || sSheets[idx].gen != HandleGen(sheet))
        return;
    u32 tileBytes = (sSheets[idx].bpp == 8u) ? 64u : 32u;
    if (offsetBytes + size > sSheets[idx].tileCount * tileBytes)
        return;
    if (sAtlasBuffer != NULL)
        memcpy(sAtlasBuffer + sSheets[idx].atlasOffset + offsetBytes, src, size);
}

void Gfx_UpdateTilemap(GfxHandle tilemap, u32 offsetBytes, const void *src, u32 size)
{
    u32 idx = HandleIndex(tilemap);
    u32 gen = HandleGen(tilemap);
    u32 byteSize;

    if (src == NULL || size == 0)
        return;
    if (idx >= GFX_MAX_TILEMAPS || !sTilemaps[idx].active || sTilemaps[idx].gen != gen)
        return;
    byteSize = (u32)sTilemaps[idx].width * (u32)sTilemaps[idx].height * 2u;
    if (offsetBytes >= byteSize)
        return;
    if (offsetBytes + size > byteSize)
        size = byteSize - offsetBytes;
    memcpy(sAtlasBuffer + sTilemaps[idx].atlasOffset + offsetBytes, src, size);
}

const void *Gfx_GetSpriteBuffer(u32 *outCount, u32 *outByteSize)
{
    if (outCount != NULL)
        *outCount = sSpriteCount;
    if (outByteSize != NULL)
        *outByteSize = sSpriteCount * (u32)sizeof(struct GfxSpriteInstance);
    return sSprites;
}

static u32 Gfx_GetTilemapAtlasOffset(GfxHandle tilemap)
{
    u32 idx = HandleIndex(tilemap);
    u32 gen = HandleGen(tilemap);
    if (idx >= GFX_MAX_TILEMAPS || !sTilemaps[idx].active || sTilemaps[idx].gen != gen)
        return 0;
    return sTilemaps[idx].atlasOffset;
}

const void *Gfx_GetLayerBuffer(u32 *outByteSize)
{
    static struct
    {
        u32 tilemap;
        u32 tileset;
        u32 offsets;
        u32 flags;
    } sGpuLayers[4];
    u16 dispcnt = GetGpuReg(REG_OFFSET_DISPCNT);
    u8 bg;

    for (bg = 0; bg < 4; bg++)
    {
        bool8 modern;

        if (sLayers[bg].tileset != GFX_HANDLE_INVALID)
        {
            sLayers[bg].hofs = GetGpuReg(REG_OFFSET_BG0HOFS + bg * 4);
            sLayers[bg].vofs = GetGpuReg(REG_OFFSET_BG0VOFS + bg * 4);
            sLayers[bg].enabled = ((dispcnt & (DISPCNT_BG0_ON << bg)) != 0);
        }
        modern = (!sLayers[bg].isLegacy
                  && sLayers[bg].tilemap != GFX_HANDLE_INVALID
                  && sLayers[bg].tileset != GFX_HANDLE_INVALID);
        sGpuLayers[bg].tilemap = Gfx_GetTilemapAtlasOffset(sLayers[bg].tilemap);
        sGpuLayers[bg].tileset = Gfx_GetSheetAtlasOffset(sLayers[bg].tileset);
        sGpuLayers[bg].offsets = (u32)sLayers[bg].hofs | ((u32)sLayers[bg].vofs << 16);
        sGpuLayers[bg].flags = modern ? 1u : 0u;
    }
    if (outByteSize != NULL)
        *outByteSize = sizeof(sGpuLayers);
    return sGpuLayers;
}

static u8 *GetLegacyRegionBase(void)
{
    if (sAtlasBuffer == NULL)
        Gfx_Init();
    return sAtlasBuffer;
}

#define LEGACY_BG_CHAR_ADDR(n)   (GetLegacyRegionBase() + (0x4000 * (n)))
#define LEGACY_BG_SCREEN_ADDR(n) (GetLegacyRegionBase() + (0x800 * (n)))
#define LEGACY_OBJ_VRAM0         (GetLegacyRegionBase() + 0x10000)

void Gfx_LoadBgTilesCompressed(u8 charBase, const void *src)
{
    u32 size = GetDecompressedDataSize(src);
    if (charBase < 4 && size > 0)
    {
        void *tmp = malloc(size);
        if (tmp != NULL)
        {
            LZ77UnCompWram(src, tmp);
            sCharBaseSheets[charBase] = Gfx_CreateTileSheet(GFX_ARENA_SCENE, size / 32u, 4u, tmp);
            memcpy((void *)LEGACY_BG_CHAR_ADDR(charBase), tmp, size);
            free(tmp);
            return;
        }
    }
    LZ77UnCompVram(src, (void *)LEGACY_BG_CHAR_ADDR(charBase));
}

void Gfx_LoadBgTilemapCompressed(u8 mapBase, const void *src)
{
    u32 size = GetDecompressedDataSize(src);
    if (mapBase < 32 && size > 0)
    {
        void *tmp = malloc(size);
        if (tmp != NULL)
        {
            LZ77UnCompWram(src, tmp);
            sMapBaseTilemaps[mapBase] = Gfx_CreateTilemap(GFX_ARENA_SCENE, 32u, (u16)(size / 64u));
            if (sMapBaseTilemaps[mapBase] != 0)
            {
                u32 off = Gfx_GetSheetAtlasOffset(sMapBaseTilemaps[mapBase]);
                if (off != 0)
                    memcpy(sAtlasBuffer + off, tmp, size);
            }
            memcpy((void *)LEGACY_BG_SCREEN_ADDR(mapBase), tmp, size);
            free(tmp);
            return;
        }
    }
    LZ77UnCompVram(src, (void *)LEGACY_BG_SCREEN_ADDR(mapBase));
}

void Gfx_ClearBgTilemap(u8 mapBase)
{
    DmaClear16(3, Gfx_GetBgTilemapPtr(mapBase), BG_SCREEN_SIZE);
}

void Gfx_FillBgTilemap(u8 mapBase, u16 tile)
{
    u16 *dst = Gfx_GetBgTilemapPtr(mapBase);
    for (u32 i = 0; i < 32 * 32; i++)
        dst[i] = tile;
    InvalidateBgTilemapVramRange(dst, BG_SCREEN_SIZE);
}

void Gfx_SetBgTilemapEntry(u8 mapBase, u16 index, u16 tile)
{
    u16 *dst = Gfx_GetBgTilemapPtr(mapBase);
    dst[index] = tile;
    InvalidateBgTilemapVramRange(&dst[index], sizeof(u16));
}

void Gfx_CopyBgTilemap(u8 srcMapBase, u8 dstMapBase)
{
    CpuCopy16((void *)Gfx_GetBgTilemapPtr(srcMapBase), (void *)Gfx_GetBgTilemapPtr(dstMapBase), BG_SCREEN_SIZE);
}

void Gfx_WriteBgTilemap(u8 mapBase, const void *src, u32 size)
{
    DmaCopy16(3, src, (void *)Gfx_GetBgTilemapPtr(mapBase), size);
}

void Gfx_LoadObjTiles(u32 offset, const void *src, u32 size)
{
    if (src != NULL && size > 0)
        Gfx_CreateTileSheet(GFX_ARENA_SCENE, size / 32u, 4u, src);
    DmaCopy16(3, src, (void *)(LEGACY_OBJ_VRAM0 + offset), size);
}

void Gfx_LoadObjTilesCompressed(u32 offset, const void *src)
{
    u32 size = GetDecompressedDataSize(src);
    if (size > 0)
    {
        void *tmp = malloc(size);
        if (tmp != NULL)
        {
            LZ77UnCompWram(src, tmp);
            Gfx_CreateTileSheet(GFX_ARENA_SCENE, size / 32u, 4u, tmp);
            memcpy((void *)(LEGACY_OBJ_VRAM0 + offset), tmp, size);
            free(tmp);
            return;
        }
    }
    LZ77UnCompVram(src, (void *)(LEGACY_OBJ_VRAM0 + offset));
}

void *Gfx_GetObjTilesPtr(u32 offset)
{
    return (void *)(LEGACY_OBJ_VRAM0 + offset);
}

void Gfx_LoadBgTilesOffset(u8 charBase, u32 offset, const void *src, u32 size)
{
    CpuFastCopy(src, (void *)(LEGACY_BG_CHAR_ADDR(charBase) + offset), size);
}

u16 *Gfx_GetBgTilemapPtr(u8 mapBase)
{
    return (u16 *)LEGACY_BG_SCREEN_ADDR(mapBase);
}

u8 *Gfx_GetBgCharPtr(u8 charBase)
{
    return (u8 *)LEGACY_BG_CHAR_ADDR(charBase);
}

void Gfx_ResetLayers(void)
{
    u8 i;

    for (i = 0; i < 4; i++)
    {
        memset(&sLayers[i], 0, sizeof(sLayers[i]));
        sLayers[i].isLegacy = TRUE;
    }
}

void Gfx_ClearLegacyVram(void)
{
    DmaFill16(3, 0, (void *)GetLegacyRegionBase(), VRAM_SIZE);
    Gfx_ResetLayers();
}
