#include "platform/gfx.h"
#include "palette.h"
#include <string.h>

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

struct GfxTilemapSlot
{
    u16 gen;
    u8 arena;
    bool8 active;
    u16 width;
    u16 height;
};

static struct GfxSheetSlot sSheets[GFX_MAX_SHEETS];
static struct GfxPaletteSlot sPalettes[GFX_MAX_PALETTES];
static struct GfxTilemapSlot sTilemaps[GFX_MAX_TILEMAPS];
static struct GfxLayerDesc sLayers[GFX_MAX_LAYERS];
static struct GfxSpriteInstance sSprites[GFX_MAX_SPRITES];
static u32 sSpriteCount = 0;

static GfxHandle sLegacyVramSheet = GFX_HANDLE_INVALID;
static GfxHandle sLegacyPalettes[64];
static enum GfxScreenMode sScreenMode = GFX_MODE_LEGACY;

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

    // Reserve legacy VRAM sheet (192 KB = 6144 4bpp tiles) and 64 legacy palettes
    sLegacyVramSheet = Gfx_CreateTileSheet(GFX_ARENA_PERSISTENT, 6144u, 4u, NULL);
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
    (void)data;

    for (i = 0; i < GFX_MAX_SHEETS; i++)
    {
        if (!sSheets[i].active)
        {
            sSheets[i].active = TRUE;
            sSheets[i].arena = (u8)arena;
            sSheets[i].bpp = bpp;
            sSheets[i].tileCount = tileCount;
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
    (void)firstTile;
    (void)data;
    (void)tileCount;

    if (sheet == GFX_HANDLE_INVALID || idx >= GFX_MAX_SHEETS)
        return;
    if (!sSheets[idx].active || sSheets[idx].gen != HandleGen(sheet))
        return;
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
    }
}

GfxHandle Gfx_CreateTilemap(enum GfxArena arena, u16 width, u16 height)
{
    u32 i;

    for (i = 0; i < GFX_MAX_TILEMAPS; i++)
    {
        if (!sTilemaps[i].active)
        {
            sTilemaps[i].active = TRUE;
            sTilemaps[i].arena = (u8)arena;
            sTilemaps[i].width = width;
            sTilemaps[i].height = height;
            return MakeHandle(i, sTilemaps[i].gen);
        }
    }
    return GFX_HANDLE_INVALID;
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
