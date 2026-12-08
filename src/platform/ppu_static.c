#include "platform/ppu_static.h"
#include "platform/debug_tools.h"
#include "gba/syscall.h"

static u8 sPool[PPU_STATIC_POOL_BYTES];
static u32 sPoolUsed = 0;
static struct PpuStaticAsset sAssets[PPU_STATIC_MAX_ASSETS];
static u32 sStaticGeneration = 1;
static u32 sStaticDirtyStart = 0;
static u32 sStaticDirtyEnd = 0;

static u32 AlignUp4(u32 value)
{
    return (value + 3u) & ~3u;
}

static PpuAssetHandle MakeHandle(u32 index, u16 generation)
{
    return ((u32)generation << 16) | ((index + 1u) & 0xFFFFu);
}

static bool8 DecodeHandle(PpuAssetHandle handle, u32 *outIndex, u16 *outGeneration)
{
    u32 rawIndex;

    if (handle == PPU_ASSET_INVALID)
        return FALSE;

    rawIndex = (handle & 0xFFFFu);
    if (rawIndex == 0 || rawIndex > PPU_STATIC_MAX_ASSETS)
        return FALSE;

    *outIndex = rawIndex - 1u;
    *outGeneration = (u16)(handle >> 16);
    return TRUE;
}

static void ReclaimPoolTail(void)
{
    u32 maxEnd = 0;
    u32 i;

    for (i = 0; i < PPU_STATIC_MAX_ASSETS; i++)
    {
        if (sAssets[i].inUse)
        {
            u32 end = AlignUp4(sAssets[i].offset + sAssets[i].sizeBytes);
            if (end > maxEnd)
                maxEnd = end;
        }
    }
    sPoolUsed = maxEnd;
}

void PpuStatic_Init(void)
{
    u32 i;

    sPoolUsed = 0;
    for (i = 0; i < PPU_STATIC_MAX_ASSETS; i++)
    {
        sAssets[i].offset = 0;
        sAssets[i].sizeBytes = 0;
        sAssets[i].tag = PPU_STATIC_TAG_NONE;
        sAssets[i].generation = 1;
        sAssets[i].type = 0;
        sAssets[i].persistent = 0;
        sAssets[i].inUse = 0;
    }
}

static s32 AllocSlotAndSpace(u32 sizeBytes, u32 *outOffset)
{
    u32 alignedOffset = AlignUp4(sPoolUsed);
    u32 alignedSize = AlignUp4(sizeBytes);
    u32 i;

    if (sizeBytes == 0 || sizeBytes > PPU_STATIC_POOL_BYTES)
        return -1;
    if (alignedOffset + alignedSize > PPU_STATIC_POOL_BYTES)
        return -1;

    for (i = 0; i < PPU_STATIC_MAX_ASSETS; i++)
    {
        if (!sAssets[i].inUse)
        {
            *outOffset = alignedOffset;
            sPoolUsed = alignedOffset + alignedSize;
            if (sStaticDirtyStart == sStaticDirtyEnd)
            {
                sStaticDirtyStart = alignedOffset;
                sStaticDirtyEnd = sPoolUsed;
            }
            else
            {
                if (alignedOffset < sStaticDirtyStart)
                    sStaticDirtyStart = alignedOffset;
                if (sPoolUsed > sStaticDirtyEnd)
                    sStaticDirtyEnd = sPoolUsed;
            }
            sStaticGeneration++;
            return (s32)i;
        }
    }
    return -1;
}

PpuAssetHandle PpuStatic_Register(const void *src, u32 sizeBytes, u8 type, u16 tag, bool8 persistent)
{
    u32 offset = 0;
    s32 slot;
    struct PpuStaticAsset *asset;

    if (src == NULL || sizeBytes == 0)
        return PPU_ASSET_INVALID;

    slot = AllocSlotAndSpace(sizeBytes, &offset);
    if (slot < 0)
        return PPU_ASSET_INVALID;

    memcpy(&sPool[offset], src, sizeBytes);

    asset = &sAssets[slot];
    asset->offset = offset;
    asset->sizeBytes = sizeBytes;
    asset->tag = tag;
    asset->type = type;
    asset->persistent = persistent ? 1 : 0;
    asset->inUse = 1;
    if (asset->generation == 0)
        asset->generation = 1;

    return MakeHandle((u32)slot, asset->generation);
}

static PpuAssetHandle RegisterCompressed(const u32 *src, u8 type, u16 tag, bool8 persistent, bool8 isRL)
{
    u32 decompSize;
    u32 offset = 0;
    s32 slot;
    struct PpuStaticAsset *asset;

    if (src == NULL)
        return PPU_ASSET_INVALID;

    decompSize = src[0] >> 8;
    if (decompSize == 0)
        return PPU_ASSET_INVALID;

    slot = AllocSlotAndSpace(decompSize, &offset);
    if (slot < 0)
        return PPU_ASSET_INVALID;

    if (isRL)
        RLUnCompWram(src, &sPool[offset]);
    else
        LZ77UnCompWram(src, &sPool[offset]);

    asset = &sAssets[slot];
    asset->offset = offset;
    asset->sizeBytes = decompSize;
    asset->tag = tag;
    asset->type = type;
    asset->persistent = persistent ? 1 : 0;
    asset->inUse = 1;
    if (asset->generation == 0)
        asset->generation = 1;

    return MakeHandle((u32)slot, asset->generation);
}

PpuAssetHandle PpuStatic_RegisterLZ77(const u32 *src, u8 type, u16 tag, bool8 persistent)
{
    return RegisterCompressed(src, type, tag, persistent, FALSE);
}

PpuAssetHandle PpuStatic_RegisterRL(const u32 *src, u8 type, u16 tag, bool8 persistent)
{
    return RegisterCompressed(src, type, tag, persistent, TRUE);
}

const struct PpuStaticAsset *PpuStatic_Get(PpuAssetHandle handle)
{
    u32 index;
    u16 gen;

    if (!DecodeHandle(handle, &index, &gen))
        return NULL;
    if (!sAssets[index].inUse || sAssets[index].generation != gen)
        return NULL;

    return &sAssets[index];
}

const u8 *PpuStatic_GetData(PpuAssetHandle handle)
{
    const struct PpuStaticAsset *asset = PpuStatic_Get(handle);

    if (asset == NULL)
        return NULL;
    return &sPool[asset->offset];
}

void PpuStatic_FreeByTag(u16 tag)
{
    u32 i;
    bool8 freed = FALSE;

    if (tag == PPU_STATIC_TAG_NONE)
        return;

    for (i = 0; i < PPU_STATIC_MAX_ASSETS; i++)
    {
        if (sAssets[i].inUse && sAssets[i].tag == tag)
        {
            sAssets[i].inUse = 0;
            sAssets[i].generation++;
            if (sAssets[i].generation == 0)
                sAssets[i].generation = 1;
            freed = TRUE;
        }
    }

    if (freed)
        ReclaimPoolTail();

#ifdef BOTIS_DEBUG_TOOLS
    {
        u32 activeAssets = 0;
        for (i = 0; i < PPU_STATIC_MAX_ASSETS; i++)
        {
            if (sAssets[i].inUse)
                activeAssets++;
        }
        DebugLog("PpuStatic_ResetScene: usedBytes=%u activeAssets=%u", sPoolUsed, activeAssets);
    }
#endif
}

void PpuStatic_ResetScene(void)
{
    u32 i;
    bool8 freed = FALSE;

    for (i = 0; i < PPU_STATIC_MAX_ASSETS; i++)
    {
        if (sAssets[i].inUse && !sAssets[i].persistent)
        {
            sAssets[i].inUse = 0;
            sAssets[i].generation++;
            if (sAssets[i].generation == 0)
                sAssets[i].generation = 1;
            freed = TRUE;
        }
    }

    if (freed)
        ReclaimPoolTail();

#ifdef BOTIS_DEBUG_TOOLS
    {
        u32 activeAssets = 0;
        for (i = 0; i < PPU_STATIC_MAX_ASSETS; i++)
        {
            if (sAssets[i].inUse)
                activeAssets++;
        }
        DebugLog("PpuStatic_ResetScene: usedBytes=%u activeAssets=%u", sPoolUsed, activeAssets);
    }
#endif
}

const u8 *PpuStatic_GetPoolBuffer(u32 *outUsedBytes)
{
    if (outUsedBytes != NULL)
        *outUsedBytes = sPoolUsed;
    return sPool;
}

u32 PpuStatic_GetGeneration(u32 *outDirtyOffset, u32 *outDirtySize)
{
    if (outDirtyOffset != NULL)
        *outDirtyOffset = sStaticDirtyStart;
    if (outDirtySize != NULL)
        *outDirtySize = (sStaticDirtyEnd > sStaticDirtyStart) ? (sStaticDirtyEnd - sStaticDirtyStart) : 0u;
    return sStaticGeneration;
}
