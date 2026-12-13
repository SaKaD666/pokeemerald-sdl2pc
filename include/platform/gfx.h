#ifndef GUARD_PLATFORM_GFX_H
#define GUARD_PLATFORM_GFX_H

#include "global.h"

typedef u32 GfxHandle;
#define GFX_HANDLE_INVALID 0u

enum GfxArena
{
    GFX_ARENA_PERSISTENT = 0,
    GFX_ARENA_SCENE      = 1,
    GFX_ARENA_FRAME      = 2,
};

struct GfxLayerDesc
{
    GfxHandle tilemap;
    GfxHandle tileset;
    u16 hofs;
    u16 vofs;
    u8 priority;
    u8 colorMode; // 0 = 4bpp, 1 = 8bpp
    bool8 enabled;
    bool8 isLegacy;
};

struct GfxSpriteInstance
{
    GfxHandle sheet;
    u32 tileOffset;
    GfxHandle palette;
    s16 x;
    s16 y;
    u8 width;
    u8 height;
    u8 priority;
    u8 matrixId;
    bool8 hFlip;
    bool8 vFlip;
    bool8 affine;
};

enum GfxScreenMode
{
    GFX_MODE_LEGACY = 0,
    GFX_MODE_MODERN = 1,
};

void Gfx_Init(void);
void Gfx_ResetArena(enum GfxArena arena);
void Gfx_SetScreenMode(enum GfxScreenMode mode);
enum GfxScreenMode Gfx_GetScreenMode(void);

GfxHandle Gfx_CreateTileSheet(enum GfxArena arena, u32 tileCount, u8 bpp, const void *data);
void Gfx_DestroyTileSheet(GfxHandle sheet);
void Gfx_UpdateTiles(GfxHandle sheet, u32 firstTile, const void *data, u32 tileCount);

GfxHandle Gfx_AcquirePalette(enum GfxArena arena, u16 tag, const u16 *colors, u8 colorCount);
void Gfx_ReleasePalette(GfxHandle pal);
void Gfx_SetPaletteFade(GfxHandle pal, u8 coeff, u16 blendColor);
const void *Gfx_GetPaletteFadeBuffer(u32 *outByteSize);

GfxHandle Gfx_CreateTilemap(enum GfxArena arena, u16 width, u16 height);
GfxHandle Gfx_CreateTilemapBytes(enum GfxArena arena, u32 byteSize);
void Gfx_DestroyTilemap(GfxHandle tilemap);
void Gfx_UpdateTileSheet(GfxHandle sheet, u32 offsetBytes, const void *src, u32 size);
void Gfx_UpdateTilemap(GfxHandle tilemap, u32 offsetBytes, const void *src, u32 size);

void Gfx_SetLayer(u8 layer, const struct GfxLayerDesc *desc);
void Gfx_SyncBgLayerFromCnt(u8 bg, u16 bgcnt);
void Gfx_SubmitSprite(const struct GfxSpriteInstance *inst);

#define GFX_ATLAS_BYTES (8u * 1024u * 1024u)

// Legacy encapsulation & atlas accessors
GfxHandle Gfx_GetLegacyVramSheet(void);
GfxHandle Gfx_GetLegacyPalette(u8 slot);
u16 Gfx_GetFadedColor(u16 paletteIdx, u8 colorIdx);
bool8 Gfx_IsFadeActive(void);
const u8 *Gfx_GetAtlasBuffer(void);
u32 Gfx_GetAtlasUsedBytes(void);
u32 Gfx_GetAtlasUploadSize(void);
u32 Gfx_GetSheetAtlasOffset(GfxHandle sheet);
u8 *Gfx_GetSheetPtr(GfxHandle sheet);
u8 *Gfx_GetTilemapPtr(GfxHandle tilemap);
const void *Gfx_GetSpriteBuffer(u32 *outCount, u32 *outByteSize);
const void *Gfx_GetLayerBuffer(u32 *outByteSize);

// Synchronous VRAM bridge helpers (centralized until Lot 6 cuts gFakeVram)
void Gfx_LoadBgTilesCompressed(u8 charBase, const void *src);
void Gfx_LoadBgTilemapCompressed(u8 mapBase, const void *src);
void Gfx_ClearBgTilemap(u8 mapBase);
void Gfx_FillBgTilemap(u8 mapBase, u16 tile);
void Gfx_SetBgTilemapEntry(u8 mapBase, u16 index, u16 tile);
void Gfx_CopyBgTilemap(u8 srcMapBase, u8 dstMapBase);
void Gfx_WriteBgTilemap(u8 mapBase, const void *src, u32 size);
void Gfx_LoadObjTiles(u32 offset, const void *src, u32 size);
void Gfx_LoadObjTilesCompressed(u32 offset, const void *src);
void *Gfx_GetObjTilesPtr(u32 offset);
void Gfx_LoadBgTilesOffset(u8 charBase, u32 offset, const void *src, u32 size);
u16 *Gfx_GetBgTilemapPtr(u8 mapBase);
u8 *Gfx_GetBgCharPtr(u8 charBase);
void Gfx_ClearLegacyVram(void);
void Gfx_ResetLayers(void);

#endif // GUARD_PLATFORM_GFX_H
