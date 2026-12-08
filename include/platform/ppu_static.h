#ifndef GUARD_PLATFORM_PPU_STATIC_H
#define GUARD_PLATFORM_PPU_STATIC_H

#include "global.h"

typedef u32 PpuAssetHandle;

#define PPU_ASSET_INVALID 0u
#define PPU_STATIC_TAG_NONE 0xFFFFu
#define PPU_STATIC_MAX_ASSETS 4096u
#define PPU_STATIC_POOL_BYTES (16u * 1024u * 1024u)

enum PpuAssetType
{
    PPU_ASSET_TILES_4BPP = 0,
    PPU_ASSET_TILES_8BPP,
    PPU_ASSET_TILEMAP,
    PPU_ASSET_PALETTE,
};

struct PpuStaticAsset
{
    u32 offset;
    u32 sizeBytes;
    u16 tag;
    u16 generation;
    u8 type;
    u8 persistent;
    u8 inUse;
};

void PpuStatic_Init(void);
PpuAssetHandle PpuStatic_Register(const void *src, u32 sizeBytes, u8 type, u16 tag, bool8 persistent);
PpuAssetHandle PpuStatic_RegisterLZ77(const u32 *src, u8 type, u16 tag, bool8 persistent);
PpuAssetHandle PpuStatic_RegisterRL(const u32 *src, u8 type, u16 tag, bool8 persistent);
const struct PpuStaticAsset *PpuStatic_Get(PpuAssetHandle handle);
const u8 *PpuStatic_GetData(PpuAssetHandle handle);
void PpuStatic_FreeByTag(u16 tag);
void PpuStatic_ResetScene(void);
const u8 *PpuStatic_GetPoolBuffer(u32 *outUsedBytes);
u32 PpuStatic_GetGeneration(u32 *outDirtyOffset, u32 *outDirtySize);

#endif // GUARD_PLATFORM_PPU_STATIC_H
