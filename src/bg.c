#include <limits.h>
#include <stdlib.h>
#include "global.h"
#include "platform/gfx.h"
#include "bg.h"
#include "dma3.h"
#ifdef PLATFORM_SDL2
#include "platform/ppu_tilepool.h"
#include "platform/ppu_alloc.h"
#include "platform/debug_tools.h"
static void UpdateBgGfxLayer(u8 bg);
static void SyncBgLayerTilemap(u8 bg, u32 byteOffset, const void *src, u32 size);
#endif
#include "gpu_regs.h"
#include "palette.h"
#include "battle_bg.h"
#include "main.h"
#include "field_camera.h"
#include "platform/system.h"

#define DISPCNT_ALL_BG_AND_MODE_BITS    (DISPCNT_BG_ALL_ON | 0x7)

struct BgControl
{
    struct BgConfig {
        u8 visible:1;
        u8 unknown_1:1;
        u8 screenSize:2;
        u8 priority:2;
        u8 mosaic:1;
        u8 wraparound:1;

        u8 charBaseIndex:2;
        u8 mapBaseIndex:5;
        u8 paletteMode:1;

        u8 unknown_2; // Assigned to but never read
        u8 unknown_3; // Assigned to but never read
    } configs[NUM_BACKGROUNDS];

    u16 bgVisibilityAndMode;
};

struct BgConfig2
{
    u32 baseTile:10;
    u32 basePalette:4;
    u32 unk_3:18;

    void *tilemap;
    s32 bg_x;
    s32 bg_y;
};

static struct BgControl sGpuBgConfigs;
static struct BgConfig2 sGpuBgConfigs2[NUM_BACKGROUNDS];
static u32 sDmaBusyBitfield[NUM_BACKGROUNDS];

COMMON_DATA u32 gWindowTileAutoAllocEnabled = 0;

static const struct BgConfig sZeroedBgControlStruct = { 0 };

static u32 GetBgType(u8 bg);

static struct Dma3Transfer sBgExtendedTilesTransfers[2];
static bool8 sBgExtendedTilesInvalidated;
static u64 sBgExtendedTilesGeneration;
static struct Dma3Transfer sBattleMessageTilesTransfer;

#define BATTLE_MESSAGE_TILE_OFFSET (BATTLE_MESSAGE_WINDOW_BASE_BLOCK * TILE_SIZE_4BPP)
#define BATTLE_MESSAGE_TILE_BYTES (BATTLE_MESSAGE_TILE_COUNT * TILE_SIZE_4BPP)

static bool8 UsesBattleMessageTileBank(u8 bg)
{
    return gMain.inBattle && bg == 0 && GetBgType(bg) == BG_TYPE_NORMAL
        && GetBgAttribute(bg, BG_ATTR_CHARBASEINDEX) == 0
        && GetBgAttribute(bg, BG_ATTR_MAPBASEINDEX) == 24
        && GetBgAttribute(bg, BG_ATTR_SCREENSIZE) == 3
        && GetBgAttribute(bg, BG_ATTR_PALETTEMODE) == 0;
}

#ifdef PLATFORM_SDL2
static GfxHandle sBgExtTilesSheet = GFX_HANDLE_INVALID;

static u8 *GetBgExtTilesPtr(void)
{
    if (sBgExtTilesSheet == GFX_HANDLE_INVALID)
        return NULL;
    return Gfx_GetSheetPtr(sBgExtTilesSheet);
}

static u8 *GetOrAllocBgExtTilesPtr(void)
{
    if (sBgExtTilesSheet == GFX_HANDLE_INVALID)
    {
        u8 *ptr;
        sBgExtTilesSheet = Gfx_CreateTileSheet(GFX_ARENA_SCENE, BG_VRAM_EXT_SIZE / TILE_SIZE_4BPP, 4u, NULL);
        if (sBgExtTilesSheet == GFX_HANDLE_INVALID)
            return NULL;
        ptr = Gfx_GetSheetPtr(sBgExtTilesSheet);
        if (ptr != NULL)
            memset(ptr, 0, BG_VRAM_EXT_SIZE);
        return ptr;
    }
    return Gfx_GetSheetPtr(sBgExtTilesSheet);
}

u32 GetBgExtTilesAtlasOffset(void)
{
    if (sBgExtTilesSheet == GFX_HANDLE_INVALID)
        return 0;
    return Gfx_GetSheetAtlasOffset(sBgExtTilesSheet);
}
#endif

static bool8 IsBattleMessageTileRange(uintptr_t start, u32 size)
{
#ifdef PLATFORM_SDL2
    u8 *extPtr = GetBgExtTilesPtr();
    uintptr_t base;
    uintptr_t offset;

    if (extPtr == NULL)
        return FALSE;
    base = (uintptr_t)extPtr + BATTLE_MESSAGE_TILE_OFFSET;
    offset = start - base;
#else
    uintptr_t base = (uintptr_t)GetOrAllocBgExtTilesPtr() + BATTLE_MESSAGE_TILE_OFFSET;
    uintptr_t offset = start - base;
#endif

    return start >= base && offset < BATTLE_MESSAGE_TILE_BYTES
        && size <= BATTLE_MESSAGE_TILE_BYTES - offset;
}


enum Dma3TransferState GetBgExtendedTilesTransferState(void)
{
    enum Dma3TransferState first = sBgExtendedTilesTransfers[0].state;
    enum Dma3TransferState second = sBgExtendedTilesTransfers[1].state;

    if (first == DMA3_TRANSFER_PENDING || second == DMA3_TRANSFER_PENDING)
        return DMA3_TRANSFER_PENDING;
    if (first == DMA3_TRANSFER_CANCELLED || second == DMA3_TRANSFER_CANCELLED
     || (second == DMA3_TRANSFER_COMPLETED && sBgExtendedTilesInvalidated))
        return DMA3_TRANSFER_CANCELLED;

    return second;
}

// Indexed by physical tilemap entry (16-bit text or 8-bit affine).
static u8 *sBgTilemapBanks[NUM_BACKGROUNDS];
static u8 sPendingBgTilemapPublications[NUM_BACKGROUNDS];
static u64 sPendingBgTilemapTilesGeneration[NUM_BACKGROUNDS];
static u8 sPendingBgTilemapPublicationCount;

static void RemovePendingBgTilemapPublication(u8 index)
{
    sPendingBgTilemapPublicationCount--;
    for (; index < sPendingBgTilemapPublicationCount; index++)
        sPendingBgTilemapPublications[index] = sPendingBgTilemapPublications[index + 1];
}

static void CancelPendingBgTilemapPublication(u8 bg)
{
    u8 i;

    for (i = 0; i < sPendingBgTilemapPublicationCount; i++)
    {
        if (sPendingBgTilemapPublications[i] == bg)
        {
            RemovePendingBgTilemapPublication(i);
            return;
        }
    }
}

struct PublishedBgTilemapBanks
{
    u8 *packed;
    const void *map;
    u32 count;
    u16 control;
    u8 entrySize;
};

static struct PublishedBgTilemapBanks sPublishedBgTilemapBanks[NUM_BACKGROUNDS];

static bool8 TilemapUsesBank(const u8 *packed, u32 count, u8 bank)
{
    u32 i;

    if (packed == NULL)
        return FALSE;

    for (i = 0; i < (count + 3) / 4; i++)
    {
        if (packed[i] & (bank * 0x55))
            return TRUE;
    }
    return FALSE;
}

bool8 QueueBgExtendedTiles(const void *src, u32 size)
{
    struct Dma3Transfer previousFirst = sBgExtendedTilesTransfers[0];
    struct Dma3Transfer previousSecond = sBgExtendedTilesTransfers[1];
    u8 bg;

    if (size != BG_VRAM_EXT_SIZE || UsesBattleMessageTileBank(0))
        return FALSE;

    for (bg = 0; bg < NUM_BACKGROUNDS; bg++)
    {
        const struct PublishedBgTilemapBanks *published = &sPublishedBgTilemapBanks[bg];

        if (TilemapUsesBank(published->packed, published->count, BG_TILEMAP_TILE_BANK))
            return FALSE;
    }

#ifdef PLATFORM_SDL2
    {
        u8 *extPtr = GetOrAllocBgExtTilesPtr();
        if (extPtr == NULL || !RequestDma3TrackedCopyPair(src, extPtr, BG_VRAM_EXT_SIZE / 2, 1, sBgExtendedTilesTransfers))
        {
            sBgExtendedTilesTransfers[0] = previousFirst;
            sBgExtendedTilesTransfers[1] = previousSecond;
            return FALSE;
        }
    }
#else
    if (!RequestDma3TrackedCopyPair(src, (void *)(uintptr_t)GetOrAllocBgExtTilesPtr(), BG_VRAM_EXT_SIZE / 2, 1, sBgExtendedTilesTransfers))
    {
        sBgExtendedTilesTransfers[0] = previousFirst;
        sBgExtendedTilesTransfers[1] = previousSecond;
        return FALSE;
    }
#endif

    sBgExtendedTilesGeneration++;
    sBgExtendedTilesInvalidated = FALSE;
    return TRUE;
}


static void ResetBgTilemapRamBanks(u8 bg)
{
    CancelPendingBgTilemapPublication(bg);
    if (bg == 0)
    {
        CancelDma3TrackedCopy(&sBattleMessageTilesTransfer);
        sBattleMessageTilesTransfer.state = DMA3_TRANSFER_IDLE;
    }
    free(sBgTilemapBanks[bg]);
    sBgTilemapBanks[bg] = NULL;
}

static void ResetBgTilemapBanks(u8 bg)
{
    ResetBgTilemapRamBanks(bg);
    free(sPublishedBgTilemapBanks[bg].packed);
    sPublishedBgTilemapBanks[bg] = (struct PublishedBgTilemapBanks){0};
}

static u32 GetBgTilemapEntryCount(u8 bg)
{
    if (GetBgTilemapBuffer(bg) == NULL)
        return 0;

    switch (GetBgType(bg))
    {
    case BG_TYPE_NORMAL:
        return GetBgMetricTextMode(bg, 0) * (BG_SCREEN_SIZE / sizeof(u16));
    case BG_TYPE_AFFINE:
        return GetBgMetricAffineMode(bg, 0) * 0x100;
    default:
        return 0;
    }
}

static void ClearPackedBgTilemapBanks(u8 *packed, u32 first, u32 end)
{
    for (; first < end; first++)
        packed[first / 4] &= ~(3u << ((first % 4) * 2));
}

static void ClearBgTilemapEntryBanks(u8 bg, u32 first, u32 count)
{
    if (sBgTilemapBanks[bg] != NULL)
        ClearPackedBgTilemapBanks(sBgTilemapBanks[bg], first, min(first + count, GetBgTilemapEntryCount(bg)));
}

static void UpdateBgTilemapBanksAfterTextWrite(u8 bg, u32 entry, bool8 keepsPalette)
{
    if (sBgTilemapBanks[bg] == NULL)
        return;

    if (keepsPalette)
        SetBgTilemapEntryBanks(bg, entry, GetBgTilemapEntryBanks(bg, entry) & BG_TILEMAP_PALETTE_BANK);
    else
        ClearBgTilemapEntryBanks(bg, entry, 1);
}

static bool8 OverlapsBgExtendedTiles(uintptr_t start, u32 size)
{
#ifdef PLATFORM_SDL2
    u8 *extPtr = GetBgExtTilesPtr();
    if (extPtr == NULL)
        return FALSE;
    return size != 0 && start < (uintptr_t)extPtr + BG_VRAM_EXT_SIZE && start + size > (uintptr_t)extPtr;
#else
    return size != 0 && start < (uintptr_t)GetOrAllocBgExtTilesPtr() + BG_VRAM_EXT_SIZE && start + size > (uintptr_t)GetOrAllocBgExtTilesPtr();
#endif
}

static void InvalidateBgExtendedTiles(void)
{
    u8 bg;

    if (IsDma3TransferWriting(&sBgExtendedTilesTransfers[0])
     || IsDma3TransferWriting(&sBgExtendedTilesTransfers[1]))
        return;

    // An older queued write runs before either part of the replacement.
    if (IsDma3RequestWriting() && GetBgExtendedTilesTransferState() == DMA3_TRANSFER_PENDING)
        return;

    CancelDma3TrackedCopy(&sBgExtendedTilesTransfers[0]);
    CancelDma3TrackedCopy(&sBgExtendedTilesTransfers[1]);
    sBgExtendedTilesInvalidated = TRUE;
    CancelDma3TrackedCopy(&sBattleMessageTilesTransfer);
    sBattleMessageTilesTransfer.state = DMA3_TRANSFER_IDLE;

    for (bg = 0; bg < NUM_BACKGROUNDS; bg++)
    {
        struct PublishedBgTilemapBanks *published = &sPublishedBgTilemapBanks[bg];
        u32 i;

        if (published->packed == NULL)
            continue;

        for (i = 0; i < (published->count + 3) / 4; i++)
            published->packed[i] &= 0xAA; // Keep the palette bits.
    }
}

static void InvalidatePublishedBgTilemapVramRange(const volatile void *dest, u32 size)
{
    uintptr_t start = (uintptr_t)dest;
    u8 bg;

    if (size == 0)
        return;

    if (OverlapsBgExtendedTiles(start, size)
     && !(UsesBattleMessageTileBank(0) && IsBattleMessageTileRange(start, size)))
        InvalidateBgExtendedTiles();

    for (bg = 0; bg < NUM_BACKGROUNDS; bg++)
    {
        const struct PublishedBgTilemapBanks *published = &sPublishedBgTilemapBanks[bg];
        uintptr_t map = (uintptr_t)published->map;
        uintptr_t firstByte, endByte;
        u32 entrySize = published->entrySize;

        if (published->packed == NULL)
            continue;

        firstByte = max(start, map);
        endByte = min(start + size, map + published->count * entrySize);
        if (firstByte < endByte)
            ClearPackedBgTilemapBanks(published->packed, (firstByte - map) / entrySize,
                                      (endByte - map + entrySize - 1) / entrySize);
    }
}

static void CancelPendingBgTilemapPublicationsInRange(const volatile void *dest, u32 size);

void NotifyBgDma3WriteQueued(const void *dest, u32 size, const struct Dma3Transfer *transfer)
{
    CancelPendingBgTilemapPublicationsInRange(dest, size);

    if (transfer != &sBgExtendedTilesTransfers[0] && transfer != &sBgExtendedTilesTransfers[1]
     && OverlapsBgExtendedTiles((uintptr_t)dest, size))
    {
        CancelDma3TrackedCopy(&sBgExtendedTilesTransfers[0]);
        CancelDma3TrackedCopy(&sBgExtendedTilesTransfers[1]);
    }
}

void InvalidateBgTilemapVramRange(const volatile void *dest, u32 size)
{
    if (!IsDma3RequestWriting())
        CancelPendingBgTilemapPublicationsInRange(dest, size);

    InvalidatePublishedBgTilemapVramRange(dest, size);
}

// Character base, color depth, screen base and map dimensions.
#define BG_TILEMAP_CONTROL_MASK (BGCNT_CHARBASE(3) | BGCNT_256COLOR | BGCNT_SCREENBASE(31) | BGCNT_TXT512x512)

enum BgTilemapPublicationResult
{
    BG_TILEMAP_PUBLICATION_INVALID,
    BG_TILEMAP_PUBLICATION_NO_MEMORY,
    BG_TILEMAP_PUBLICATION_READY,
};

static enum BgTilemapPublicationResult PrepareBgTilemapPublication(u8 bg, struct PublishedBgTilemapBanks *publication)
{
    u32 count = GetBgTilemapEntryCount(bg);
    u32 entrySize, size, offset;
    u8 *packed = NULL;

    if (count == 0)
        return BG_TILEMAP_PUBLICATION_INVALID;

    entrySize = GetBgType(bg) == BG_TYPE_AFFINE ? 1 : sizeof(u16);
    size = count * entrySize;
    offset = GetBgAttribute(bg, BG_ATTR_MAPBASEINDEX) * BG_SCREEN_SIZE;
    if (offset >= BG_VRAM_SIZE || size > BG_VRAM_SIZE - offset)
        return BG_TILEMAP_PUBLICATION_INVALID;

    if (sBgTilemapBanks[bg] != NULL)
    {
        u32 packedSize = (count + 3) / 4;

        packed = malloc(packedSize);
        if (packed == NULL)
            return BG_TILEMAP_PUBLICATION_NO_MEMORY;
        memcpy(packed, sBgTilemapBanks[bg], packedSize);
    }

    *publication = (struct PublishedBgTilemapBanks){
        .packed = packed,
        .map = (const void *)Bg_GetLayerTilemapPtr(bg, BG_SCREEN_SIZE),
        .count = count,
        .control = BGCNT_CHARBASE(GetBgAttribute(bg, BG_ATTR_CHARBASEINDEX))
                 | BGCNT_SCREENBASE(GetBgAttribute(bg, BG_ATTR_MAPBASEINDEX))
                 | (GetBgAttribute(bg, BG_ATTR_PALETTEMODE) << 7)
                 | (GetBgAttribute(bg, BG_ATTR_SCREENSIZE) << 14),
        .entrySize = entrySize,
    };
    return BG_TILEMAP_PUBLICATION_READY;
}

static void CommitBgTilemapPublication(u8 bg, const struct PublishedBgTilemapBanks *publication)
{
    void *map = (void *)publication->map;
    u32 size = publication->count * publication->entrySize;

    InvalidatePublishedBgTilemapVramRange(map, size);
    memcpy(map, GetBgTilemapBuffer(bg), size);
    free(sPublishedBgTilemapBanks[bg].packed);
    sPublishedBgTilemapBanks[bg] = *publication;
#ifdef PLATFORM_SDL2
    SyncBgLayerTilemap(bg, 0, GetBgTilemapBuffer(bg), size);
#endif
}

void ClearPendingBgTilemapPublications(void)
{
    sPendingBgTilemapPublicationCount = 0;
}

static bool8 PendingBgTilemapPublicationOverlaps(u8 index, uintptr_t start, u32 size)
{
    u8 bg = sPendingBgTilemapPublications[index];
    uintptr_t map = (uintptr_t)Bg_GetLayerTilemapPtr(bg, BG_SCREEN_SIZE);
    u32 mapSize = GetBgAttribute(bg, BG_ATTR_METRIC);

    return mapSize != 0 && size != 0 && start < map + mapSize && map < start + size;
}

static void CancelPendingBgTilemapPublicationsInRange(const volatile void *dest, u32 size)
{
    uintptr_t start = (uintptr_t)dest;
    u8 i = 0;

#ifdef PLATFORM_SDL2
    return;
#else
    if (size == 0 || start >= (uintptr_t)((u8 *)VRAM) + BG_VRAM_SIZE || start + size <= (uintptr_t)((u8 *)VRAM))
        return;
#endif

    while (i < sPendingBgTilemapPublicationCount)
    {
        if (PendingBgTilemapPublicationOverlaps(i, start, size))
            RemovePendingBgTilemapPublication(i);
        else
            i++;
    }
}

static bool8 HasEarlierOverlappingBgPublication(u8 index, uintptr_t start, u32 size)
{
    u8 i;

    for (i = 0; i < index; i++)
    {
        if (PendingBgTilemapPublicationOverlaps(i, start, size))
            return TRUE;
    }
    return FALSE;
}

static enum Dma3TransferState GetBgTilemapDependencies(u8 bg, u32 count, u64 generation, enum Dma3TransferState tiles)
{
    if (TilemapUsesBank(sBgTilemapBanks[bg], count, BG_TILEMAP_TILE_BANK))
    {
#ifdef PLATFORM_SDL2
        u8 *extPtr = GetBgExtTilesPtr();
        if (extPtr == NULL)
            return DMA3_TRANSFER_CANCELLED;
        if (UsesBattleMessageTileBank(bg))
        {
            if (HasPendingDma3Write((const void *)((uintptr_t)extPtr + BATTLE_MESSAGE_TILE_OFFSET), BATTLE_MESSAGE_TILE_BYTES))
                return DMA3_TRANSFER_PENDING;
            if (sBattleMessageTilesTransfer.state != DMA3_TRANSFER_COMPLETED)
                return DMA3_TRANSFER_CANCELLED;
        }
        else
        {
            if (generation != sBgExtendedTilesGeneration)
                return DMA3_TRANSFER_CANCELLED;
            if (tiles == DMA3_TRANSFER_PENDING
             || HasPendingDma3Write((const void *)extPtr, BG_VRAM_EXT_SIZE))
                return DMA3_TRANSFER_PENDING;
            if (tiles != DMA3_TRANSFER_COMPLETED)
                return DMA3_TRANSFER_CANCELLED;
        }
#else
        if (UsesBattleMessageTileBank(bg))
        {
            if (HasPendingDma3Write((const void *)((uintptr_t)GetOrAllocBgExtTilesPtr() + BATTLE_MESSAGE_TILE_OFFSET), BATTLE_MESSAGE_TILE_BYTES))
                return DMA3_TRANSFER_PENDING;
            if (sBattleMessageTilesTransfer.state != DMA3_TRANSFER_COMPLETED)
                return DMA3_TRANSFER_CANCELLED;
        }
        else
        {
            if (generation != sBgExtendedTilesGeneration)
                return DMA3_TRANSFER_CANCELLED;
            if (tiles == DMA3_TRANSFER_PENDING
             || HasPendingDma3Write((const void *)(uintptr_t)GetOrAllocBgExtTilesPtr(), BG_VRAM_EXT_SIZE))
                return DMA3_TRANSFER_PENDING;
            if (tiles != DMA3_TRANSFER_COMPLETED)
                return DMA3_TRANSFER_CANCELLED;
        }
#endif
    }

    if (TilemapUsesBank(sBgTilemapBanks[bg], count, BG_TILEMAP_PALETTE_BANK))
    {
        const void *palette = (const void *)(PLTT + BG_PLTT_SIZE);

        if (HasPendingDma3Write(palette, BG_PLTT_SIZE)
         || memcmp(palette, gPlttBufferFaded + BG_PLTT_SIZE / sizeof(u16), BG_PLTT_SIZE) != 0)
            return DMA3_TRANSFER_PENDING;
    }

    return DMA3_TRANSFER_COMPLETED;
}

u64 GetBgExtendedTilesGeneration(void)
{
    return sBgExtendedTilesGeneration;
}

enum Dma3TransferState PublishFieldBgTilemaps(u64 generation)
{
    struct PublishedBgTilemapBanks publications[NUM_BACKGROUNDS] = {0};
    enum Dma3TransferState tiles = GetBgExtendedTilesTransferState();
    enum Dma3TransferState state = DMA3_TRANSFER_COMPLETED;
    u32 totalSize = 0;
    bool8 usesBanks = FALSE;
    u8 bg;

    for (bg = 1; bg < NUM_BACKGROUNDS; bg++)
    {
        u32 count = GetBgTilemapEntryCount(bg);
        u32 size = GetBgAttribute(bg, BG_ATTR_METRIC);
        const void *map = (const void *)Bg_GetLayerTilemapPtr(bg, BG_SCREEN_SIZE);

        if (count == 0)
            return DMA3_TRANSFER_CANCELLED;
        usesBanks |= TilemapUsesBank(sBgTilemapBanks[bg], count, BG_TILEMAP_TILE_BANK | BG_TILEMAP_PALETTE_BANK);
        totalSize += size;
        state = GetBgTilemapDependencies(bg, count, generation, tiles);
        if (state != DMA3_TRANSFER_COMPLETED)
            return state;
        if (HasPendingDma3Write(map, size))
            return DMA3_TRANSFER_PENDING;
    }

    for (bg = 1; bg < NUM_BACKGROUNDS; bg++)
    {
        enum BgTilemapPublicationResult preparation = PrepareBgTilemapPublication(bg, &publications[bg]);

        if (preparation != BG_TILEMAP_PUBLICATION_READY)
        {
            state = preparation == BG_TILEMAP_PUBLICATION_NO_MEMORY
                  ? DMA3_TRANSFER_PENDING
                  : DMA3_TRANSFER_REJECTED;
            break;
        }
    }

    if (state == DMA3_TRANSFER_COMPLETED && usesBanks && !ReserveDma3FrameBytes(totalSize))
        state = DMA3_TRANSFER_PENDING;

    for (bg = 1; bg < NUM_BACKGROUNDS; bg++)
    {
        struct PublishedBgTilemapBanks *publication = &publications[bg];

        if (state == DMA3_TRANSFER_COMPLETED)
        {
            CancelPendingBgTilemapPublicationsInRange(publication->map, publication->count * publication->entrySize);
            CommitBgTilemapPublication(bg, publication);
        }
        else
        {
            free(publication->packed);
        }
    }
    return state;
}

// Return TRUE when the request has been published or discarded.
static bool8 TryPublishPendingBgTilemap(u8 index, enum Dma3TransferState tiles)
{
    u8 bg = sPendingBgTilemapPublications[index];
    u32 count = GetBgTilemapEntryCount(bg);
    uintptr_t map;
    u32 size;

    if (count == 0)
        return TRUE;

    enum Dma3TransferState state = GetBgTilemapDependencies(bg, count, sPendingBgTilemapTilesGeneration[bg], tiles);

    if (state != DMA3_TRANSFER_COMPLETED)
        return state != DMA3_TRANSFER_PENDING;

    map = (uintptr_t)Bg_GetLayerTilemapPtr(bg, BG_SCREEN_SIZE);
    size = GetBgAttribute(bg, BG_ATTR_METRIC);
    if (HasEarlierOverlappingBgPublication(index, map, size)
     || HasPendingDma3Write((const void *)map, size))
        return FALSE;

    struct PublishedBgTilemapBanks publication;
    enum BgTilemapPublicationResult preparation = PrepareBgTilemapPublication(bg, &publication);

    if (preparation == BG_TILEMAP_PUBLICATION_NO_MEMORY)
        return FALSE;
    if (preparation == BG_TILEMAP_PUBLICATION_INVALID)
        return TRUE;
    if (!ReserveDma3FrameBytes(size))
    {
        free(publication.packed);
        return FALSE;
    }

    CommitBgTilemapPublication(bg, &publication);
    return TRUE;
}

void ProcessPendingBgTilemapPublications(void)
{
    enum Dma3TransferState tiles = GetBgExtendedTilesTransferState();
    u8 i = 0;

    while (i < sPendingBgTilemapPublicationCount)
    {
        if (TryPublishPendingBgTilemap(i, tiles))
            RemovePendingBgTilemapPublication(i);
        else
            i++;
    }
}

const u8 *GetPublishedBgTilemapPackedBanks(u8 bg, u16 control, u8 entrySize, u32 *count)
{
    const struct PublishedBgTilemapBanks *published;

    if (IsInvalidBg(bg))
        return NULL;

    published = &sPublishedBgTilemapBanks[bg];
    if (published->packed == NULL || published->control != (control & BG_TILEMAP_CONTROL_MASK)
     || published->entrySize != entrySize)
        return NULL;

    *count = published->count;
    return published->packed;
}

u8 GetPublishedBgTilemapEntryBanks(u8 bg, u16 control, u8 entrySize, u32 entry)
{
    const struct PublishedBgTilemapBanks *published;

    if (IsInvalidBg(bg))
        return 0;

    published = &sPublishedBgTilemapBanks[bg];
    if (published->packed == NULL || published->control != (control & BG_TILEMAP_CONTROL_MASK)
     || published->entrySize != entrySize || entry >= published->count)
        return 0;

    return (published->packed[entry / 4] >> ((entry % 4) * 2)) & 3;
}

void InvalidateBgTilemapRamRange(const volatile void *dest, u32 size)
{
    uintptr_t start = (uintptr_t)dest;
    u8 bg;

    if (size == 0)
        return;

    for (bg = 0; bg < NUM_BACKGROUNDS; bg++)
    {
        uintptr_t map;
        uintptr_t firstByte, endByte;
        u32 entrySize, firstEntry, endEntry;

        if (sBgTilemapBanks[bg] == NULL)
            continue;

        map = (uintptr_t)GetBgTilemapBuffer(bg);
        entrySize = GetBgType(bg) == BG_TYPE_AFFINE ? 1 : sizeof(u16);
        firstByte = max(start, map);
        endByte = min(start + size, map + GetBgTilemapEntryCount(bg) * entrySize);
        if (firstByte >= endByte)
            continue;

        firstEntry = (firstByte - map) / entrySize;
        endEntry = (endByte - map + entrySize - 1) / entrySize;
        ClearBgTilemapEntryBanks(bg, firstEntry, endEntry - firstEntry);
    }
}

bool8 SetBgTilemapEntryBanks(u8 bg, u32 entry, u8 banks)
{
    u32 count = GetBgTilemapEntryCount(bg);
    u32 shift = (entry % 4) * 2;
    u8 *packed;

    if (entry >= count || banks > (BG_TILEMAP_TILE_BANK | BG_TILEMAP_PALETTE_BANK))
        return FALSE;

    if (sBgTilemapBanks[bg] == NULL)
    {
        if (banks == 0)
            return TRUE;
        sBgTilemapBanks[bg] = calloc((count + 3) / 4, sizeof(u8));
        if (sBgTilemapBanks[bg] == NULL)
            return FALSE;
    }

    packed = &sBgTilemapBanks[bg][entry / 4];
    *packed = (*packed & ~(3u << shift)) | (banks << shift);
    return TRUE;
}

u8 GetBgTilemapEntryBanks(u8 bg, u32 entry)
{
    if (entry >= GetBgTilemapEntryCount(bg) || sBgTilemapBanks[bg] == NULL)
        return 0;

    return (sBgTilemapBanks[bg][entry / 4] >> ((entry % 4) * 2)) & 3;
}

void ResetBgs(void)
{
#ifdef PLATFORM_SDL2
    if (sBgExtTilesSheet != GFX_HANDLE_INVALID)
    {
        u8 *extPtr = GetBgExtTilesPtr();
        CancelDma3TrackedCopy(&sBgExtendedTilesTransfers[0]);
        CancelDma3TrackedCopy(&sBgExtendedTilesTransfers[1]);
        CancelDma3TrackedCopy(&sBattleMessageTilesTransfer);
        sBgExtendedTilesTransfers[0].state = DMA3_TRANSFER_IDLE;
        sBgExtendedTilesTransfers[1].state = DMA3_TRANSFER_IDLE;
        sBattleMessageTilesTransfer.state = DMA3_TRANSFER_IDLE;
        sBgExtendedTilesInvalidated = TRUE;
        if (extPtr != NULL)
            CancelPendingDma3Writes(extPtr, BG_VRAM_EXT_SIZE);
        Gfx_DestroyTileSheet(sBgExtTilesSheet);
        sBgExtTilesSheet = GFX_HANDLE_INVALID;
    }
#endif
    ResetBgControlStructs();
    sGpuBgConfigs.bgVisibilityAndMode = 0;
    SetTextModeAndHideBgs();
}

static void SetBgModeInternal(u8 bgMode)
{
    if (GetBgMode() != bgMode)
    {
        u8 bg;

        for (bg = 0; bg < NUM_BACKGROUNDS; bg++)
            ResetBgTilemapBanks(bg);
    }
    sGpuBgConfigs.bgVisibilityAndMode &= ~0x7;
    sGpuBgConfigs.bgVisibilityAndMode |= bgMode;
}

u8 GetBgMode(void)
{
    return sGpuBgConfigs.bgVisibilityAndMode & 0x7;
}

void ResetBgControlStructs(void)
{
    int i;

    for (i = 0; i < NUM_BACKGROUNDS; i++)
    {
        ResetBgTilemapBanks(i);
        sGpuBgConfigs.configs[i] = sZeroedBgControlStruct;
    }
}

void Unused_ResetBgControlStruct(u8 bg)
{
    if (!IsInvalidBg(bg))
    {
        ResetBgTilemapBanks(bg);
        sGpuBgConfigs.configs[bg] = sZeroedBgControlStruct;
    }
}

enum
{
    BG_CTRL_ATTR_VISIBLE = 1,
    BG_CTRL_ATTR_CHARBASEINDEX = 2,
    BG_CTRL_ATTR_MAPBASEINDEX = 3,
    BG_CTRL_ATTR_SCREENSIZE = 4,
    BG_CTRL_ATTR_PALETTEMODE = 5,
    BG_CTRL_ATTR_PRIORITY = 6,
    BG_CTRL_ATTR_MOSAIC = 7,
    BG_CTRL_ATTR_WRAPAROUND = 8,
};

static void SetBgControlAttributes(u8 bg, u8 charBaseIndex, u8 mapBaseIndex, u8 screenSize, u8 paletteMode, u8 priority, u8 mosaic, u8 wraparound)
{
    if (!IsInvalidBg(bg))
    {
        const struct BgConfig *config = &sGpuBgConfigs.configs[bg];

        if ((charBaseIndex != 0xFF && charBaseIndex != config->charBaseIndex)
         || (mapBaseIndex != 0xFF && mapBaseIndex != config->mapBaseIndex)
         || (screenSize != 0xFF && screenSize != config->screenSize)
         || (paletteMode != 0xFF && paletteMode != config->paletteMode))
            ResetBgTilemapBanks(bg);
        if (charBaseIndex != 0xFF)
        {
            sGpuBgConfigs.configs[bg].charBaseIndex = charBaseIndex;
        }

        if (mapBaseIndex != 0xFF)
        {
            sGpuBgConfigs.configs[bg].mapBaseIndex = mapBaseIndex;
        }

        if (screenSize != 0xFF)
        {
            sGpuBgConfigs.configs[bg].screenSize = screenSize;
        }

        if (paletteMode != 0xFF)
        {
            sGpuBgConfigs.configs[bg].paletteMode = paletteMode;
        }

        if (priority != 0xFF)
        {
            sGpuBgConfigs.configs[bg].priority = priority;
        }

        if (mosaic != 0xFF)
        {
            sGpuBgConfigs.configs[bg].mosaic = mosaic;
        }

        if (wraparound != 0xFF)
        {
            sGpuBgConfigs.configs[bg].wraparound = wraparound;
        }
        sGpuBgConfigs.configs[bg].unknown_2 = 0;
        sGpuBgConfigs.configs[bg].unknown_3 = 0;

        sGpuBgConfigs.configs[bg].visible = 1;
#ifdef PLATFORM_SDL2
        if (charBaseIndex != 0xFF || mapBaseIndex != 0xFF || screenSize != 0xFF)
            UpdateBgGfxLayer(bg);
#endif
    }
}

static u16 GetBgControlAttribute(u8 bg, u8 attributeId)
{
    if (!IsInvalidBg(bg) && sGpuBgConfigs.configs[bg].visible)
    {
        switch (attributeId)
        {
        case BG_CTRL_ATTR_VISIBLE:
            return sGpuBgConfigs.configs[bg].visible;
        case BG_CTRL_ATTR_CHARBASEINDEX:
            return sGpuBgConfigs.configs[bg].charBaseIndex;
        case BG_CTRL_ATTR_MAPBASEINDEX:
            return sGpuBgConfigs.configs[bg].mapBaseIndex;
        case BG_CTRL_ATTR_SCREENSIZE:
            return sGpuBgConfigs.configs[bg].screenSize;
        case BG_CTRL_ATTR_PALETTEMODE:
            return sGpuBgConfigs.configs[bg].paletteMode;
        case BG_CTRL_ATTR_PRIORITY:
            return sGpuBgConfigs.configs[bg].priority;
        case BG_CTRL_ATTR_MOSAIC:
            return sGpuBgConfigs.configs[bg].mosaic;
        case BG_CTRL_ATTR_WRAPAROUND:
            return sGpuBgConfigs.configs[bg].wraparound;
        }
    }

    return 0xFF;
}

// Field BG0 tile IDs 512–1023 overlap map blocks in simulated GBA VRAM.
u8 ALIGNED(4) gFieldUiUpperTiles[BG_CHAR_SIZE];

bool32 IsWideFieldUi(void)
{
    return GetBgAttribute(0, BG_ATTR_MAPBASEINDEX) == FIELD_UI_MAP_BASE
        && GetBgAttribute(0, BG_ATTR_CHARBASEINDEX) == FIELD_UI_CHAR_BASE
        && GetBgAttribute(0, BG_ATTR_SCREENSIZE) == FIELD_UI_SCREEN_SIZE
        && GetBgAttribute(0, BG_ATTR_PALETTEMODE) == 0;
}

u8 LoadBgVram(u8 bg, const void *src, u16 size, u16 destOffset, u8 mode)
{
    u16 offset;
    s8 cursor;

    if (IsInvalidBg(bg) || !sGpuBgConfigs.configs[bg].visible)
        return -1;

    switch (mode)
    {
    case 0x1:
#ifdef PLATFORM_SDL2
        if (UsesBattleMessageTileBank(bg)
         && destOffset >= BATTLE_MESSAGE_TILE_OFFSET
         && (u32)(destOffset - BATTLE_MESSAGE_TILE_OFFSET) < BATTLE_MESSAGE_TILE_BYTES
         && size <= BATTLE_MESSAGE_TILE_BYTES - (u32)(destOffset - BATTLE_MESSAGE_TILE_OFFSET))
        {
            u8 *extPtr = GetOrAllocBgExtTilesPtr();
            void *dest = (extPtr != NULL) ? (void *)(extPtr + destOffset) : NULL;

            if (dest == NULL)
                return -1;
            if (destOffset != BATTLE_MESSAGE_TILE_OFFSET || size != BATTLE_MESSAGE_TILE_BYTES)
                return RequestDma3Copy(src, dest, size, 0);

            CancelDma3TrackedCopy(&sBattleMessageTilesTransfer);
            return RequestDma3TrackedCopyWithSlot(src, dest, size, 0, &sBattleMessageTilesTransfer);
        }
#else
        if (UsesBattleMessageTileBank(bg)
         && IsBattleMessageTileRange((uintptr_t)GetOrAllocBgExtTilesPtr() + destOffset, size))
        {
            void *dest = (void *)((uintptr_t)GetOrAllocBgExtTilesPtr() + destOffset);

            if (destOffset != BATTLE_MESSAGE_TILE_OFFSET || size != BATTLE_MESSAGE_TILE_BYTES)
                return RequestDma3Copy(src, dest, size, 0);

            CancelDma3TrackedCopy(&sBattleMessageTilesTransfer);
            return RequestDma3TrackedCopyWithSlot(src, dest, size, 0, &sBattleMessageTilesTransfer);
        }
#endif

        if (bg == 0 && IsWideFieldUi() && (u32)destOffset + size > BG_CHAR_SIZE)
        {
            if (destOffset < BG_CHAR_SIZE || (u32)destOffset + size > 2 * BG_CHAR_SIZE)
                return -1;
            return RequestDma3Copy(src, gFieldUiUpperTiles + destOffset - BG_CHAR_SIZE, size, 0);
        }
        offset = sGpuBgConfigs.configs[bg].charBaseIndex * BG_CHAR_SIZE;
        offset = destOffset + offset;
#ifdef PLATFORM_SDL2
        cursor = 0;
#else
        cursor = RequestDma3Copy(src, (void *)(offset + (uintptr_t)((u8 *)VRAM)), size, 0);
#endif
        if (cursor == -1)
            return -1;
        break;
    case 0x2:
        offset = sGpuBgConfigs.configs[bg].mapBaseIndex * BG_SCREEN_SIZE;
        offset = destOffset + offset;
#ifdef PLATFORM_SDL2
        cursor = 0;
#else
        cursor = RequestDma3Copy(src, (void *)(offset + (uintptr_t)((u8 *)VRAM)), size, 0);
#endif
        if (cursor == -1)
            return -1;
        break;
    default:
        cursor = -1;
        break;
    }

    return cursor;
}

static void ShowBgInternal(u8 bg)
{
    u16 value;
    if (!IsInvalidBg(bg) && sGpuBgConfigs.configs[bg].visible)
    {
        value = sGpuBgConfigs.configs[bg].priority |
                (sGpuBgConfigs.configs[bg].charBaseIndex << 2) |
                (sGpuBgConfigs.configs[bg].mosaic << 6) |
                (sGpuBgConfigs.configs[bg].paletteMode << 7) |
                (sGpuBgConfigs.configs[bg].mapBaseIndex << 8) |
                (sGpuBgConfigs.configs[bg].wraparound << 13) |
                (sGpuBgConfigs.configs[bg].screenSize << 14);

        SetGpuReg((bg << 1) + REG_OFFSET_BG0CNT, value);

        sGpuBgConfigs.bgVisibilityAndMode |= 1 << (bg + 8);
        sGpuBgConfigs.bgVisibilityAndMode &= DISPCNT_ALL_BG_AND_MODE_BITS;
#ifdef PLATFORM_SDL2
        UpdateBgGfxLayer(bg);
#endif
    }
}

static void HideBgInternal(u8 bg)
{
    if (!IsInvalidBg(bg))
    {
        sGpuBgConfigs.bgVisibilityAndMode &= ~(1 << (bg + 8));
        sGpuBgConfigs.bgVisibilityAndMode &= DISPCNT_ALL_BG_AND_MODE_BITS;
    }
}

static void SyncBgVisibilityAndMode(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT, (GetGpuReg(REG_OFFSET_DISPCNT) & ~DISPCNT_ALL_BG_AND_MODE_BITS) | sGpuBgConfigs.bgVisibilityAndMode);
}

void SetTextModeAndHideBgs(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT, GetGpuReg(REG_OFFSET_DISPCNT) & ~DISPCNT_ALL_BG_AND_MODE_BITS);
}

static void SetBgAffineInternal(u8 bg, s32 srcCenterX, s32 srcCenterY, s16 dispCenterX, s16 dispCenterY, s16 scaleX, s16 scaleY, u16 rotationAngle)
{
    struct BgAffineSrcData src;
    struct BgAffineDstData dest;

    switch (sGpuBgConfigs.bgVisibilityAndMode & 0x7)
    {
    default:
    case 0:
        return;
    case 1:
        if (bg != 2)
            return;
        break;
    case 2:
        if (bg != 2 && bg != 3)
            return;
        break;
    }

    src.texX = srcCenterX;
    src.texY = srcCenterY;
    src.scrX = dispCenterX;
    src.scrY = dispCenterY;
    src.sx = scaleX;
    src.sy = scaleY;
    src.alpha = rotationAngle;

    BgAffineSet(&src, &dest, 1);

    SetGpuReg(REG_OFFSET_BG2PA, dest.pa);
    SetGpuReg(REG_OFFSET_BG2PB, dest.pb);
    SetGpuReg(REG_OFFSET_BG2PC, dest.pc);
    SetGpuReg(REG_OFFSET_BG2PD, dest.pd);
    SetGpuReg(REG_OFFSET_BG2PA, dest.pa);
    SetGpuReg(REG_OFFSET_BG2X_L, (s16)(dest.dx));
    SetGpuReg(REG_OFFSET_BG2X_H, (s16)(dest.dx >> 16));
    SetGpuReg(REG_OFFSET_BG2Y_L, (s16)(dest.dy));
    SetGpuReg(REG_OFFSET_BG2Y_H, (s16)(dest.dy >> 16));
}

bool8 IsInvalidBg(u8 bg)
{
    if (bg >= NUM_BACKGROUNDS)
        return TRUE;
    else
        return FALSE;
}

// From FRLG. Dummied out.
int BgTileAllocOp(int bg, int offset, int count, int mode)
{
    return 0;
}

#ifdef PLATFORM_SDL2
static GfxHandle sBgCharSheet[4];
static u32 sBgCharSheetBytes[4];
static GfxHandle sBgLayerTilemap[4];
static u32 sBgLayerTilemapBytes[4];
static bool8 sBgModernEnabled = TRUE;
#endif

void Bg_ResetDynamicResources(void)
{
    u8 i;
    for (i = 0; i < 4; i++)
    {
        if (sBgCharSheet[i] != GFX_HANDLE_INVALID)
        {
            u8 *ptr = Gfx_GetSheetPtr(sBgCharSheet[i]);
            if (ptr != NULL && sBgCharSheetBytes[i] > 0)
                CancelPendingDma3Writes(ptr, sBgCharSheetBytes[i]);
            Gfx_DestroyTileSheet(sBgCharSheet[i]);
            sBgCharSheet[i] = GFX_HANDLE_INVALID;
        }
        sBgCharSheetBytes[i] = 0;
        if (sBgLayerTilemap[i] != GFX_HANDLE_INVALID)
        {
            u8 *ptr = Gfx_GetTilemapPtr(sBgLayerTilemap[i]);
            if (ptr != NULL && sBgLayerTilemapBytes[i] > 0)
                CancelPendingDma3Writes(ptr, sBgLayerTilemapBytes[i]);
            Gfx_DestroyTilemap(sBgLayerTilemap[i]);
            sBgLayerTilemap[i] = GFX_HANDLE_INVALID;
        }
        sBgLayerTilemapBytes[i] = 0;
    }
}

void ResetBgsAndClearDma3BusyFlags(u32 leftoverFireRedLeafGreenVariable)
{
    ResetBgs();
#ifdef PLATFORM_SDL2
    Bg_ResetDynamicResources();
    sBgModernEnabled = TRUE;
    Gfx_ResetLayers();
#endif


    gWindowTileAutoAllocEnabled = leftoverFireRedLeafGreenVariable;
}

void InitBgsFromTemplates(u8 bgMode, const struct BgTemplate *templates, u8 numTemplates)
{
    int i;
    u8 bg;

    SetBgModeInternal(bgMode);
    ResetBgControlStructs();

    for (i = 0; i < numTemplates; i++)
    {
        bg = templates[i].bg;
        if (bg < NUM_BACKGROUNDS)
        {
            SetBgControlAttributes(bg,
                                   templates[i].charBaseIndex,
                                   templates[i].mapBaseIndex,
                                   templates[i].screenSize,
                                   templates[i].paletteMode,
                                   templates[i].priority,
                                   0,
                                   0);

            sGpuBgConfigs2[bg].baseTile = templates[i].baseTile;
            sGpuBgConfigs2[bg].basePalette = 0;
            sGpuBgConfigs2[bg].unk_3 = 0;

            sGpuBgConfigs2[bg].tilemap = NULL;
            sGpuBgConfigs2[bg].bg_x = 0;
            sGpuBgConfigs2[bg].bg_y = 0;
        }
    }
}

void InitBgFromTemplate(const struct BgTemplate *template)
{
    u8 bg = template->bg;

    if (bg < NUM_BACKGROUNDS)
    {
        ResetBgTilemapBanks(bg);
        SetBgControlAttributes(bg,
                               template->charBaseIndex,
                               template->mapBaseIndex,
                               template->screenSize,
                               template->paletteMode,
                               template->priority,
                               0,
                               0);

        sGpuBgConfigs2[bg].baseTile = template->baseTile;
        sGpuBgConfigs2[bg].basePalette = 0;
        sGpuBgConfigs2[bg].unk_3 = 0;

        sGpuBgConfigs2[bg].tilemap = NULL;
        sGpuBgConfigs2[bg].bg_x = 0;
        sGpuBgConfigs2[bg].bg_y = 0;
    }
}

void SetBgMode(u8 bgMode)
{
    SetBgModeInternal(bgMode);
}

#ifdef PLATFORM_SDL2
static bool8 EnsureBgCharSheet(u8 charBase, u32 neededBytes)
{
    u32 allocBytes;
    u32 tileCount;
    GfxHandle newSheet;
    u8 *newPtr;

    if (charBase >= 4)
        return FALSE;

    allocBytes = (neededBytes < BG_CHAR_SIZE) ? BG_CHAR_SIZE : neededBytes;
    allocBytes = (allocBytes + 31u) & ~31u;

    if (sBgCharSheet[charBase] != GFX_HANDLE_INVALID && sBgCharSheetBytes[charBase] >= allocBytes)
        return TRUE;

    tileCount = (allocBytes + 31u) / 32u;
    newSheet = Gfx_CreateTileSheet(GFX_ARENA_SCENE, tileCount, 4u, NULL);
    if (newSheet == GFX_HANDLE_INVALID)
    {
#ifdef BOTIS_DEBUG_TOOLS
        DebugLog("EnsureBgCharSheet failed cb=%u allocBytes=%u", charBase, allocBytes);
#endif
        return FALSE;
    }

    newPtr = Gfx_GetSheetPtr(newSheet);
    if (newPtr != NULL)
    {
        if (sBgCharSheet[charBase] != GFX_HANDLE_INVALID)
        {
            u8 *oldPtr = Gfx_GetSheetPtr(sBgCharSheet[charBase]);
            u32 oldBytes = sBgCharSheetBytes[charBase];
            if (oldPtr != NULL && oldBytes > 0)
            {
                memcpy(newPtr, oldPtr, oldBytes);
                CancelPendingDma3Writes(oldPtr, oldBytes);
            }
            if (allocBytes > oldBytes)
                memset(newPtr + oldBytes, 0, allocBytes - oldBytes);
            Gfx_DestroyTileSheet(sBgCharSheet[charBase]);
        }
        else
        {
            memset(newPtr, 0, allocBytes);
        }
    }

    sBgCharSheet[charBase] = newSheet;
    sBgCharSheetBytes[charBase] = allocBytes;
    return TRUE;
}

static void SyncBgLayerTilemap(u8 bg, u32 byteOffset, const void *src, u32 size)
{
    u16 rawMetric;
    u32 metric;
    u32 needed;
    u32 allocBytes;

    if (bg >= 4 || src == NULL || size == 0)
        return;

    rawMetric = GetBgAttribute(bg, BG_ATTR_METRIC);
    metric = (rawMetric == 0xFFFFu) ? 0u : (u32)rawMetric;
    needed = byteOffset + size;
    allocBytes = (metric > needed) ? metric : needed;

    if (sBgLayerTilemap[bg] == GFX_HANDLE_INVALID || sBgLayerTilemapBytes[bg] < allocBytes)
    {
        GfxHandle newMap = Gfx_CreateTilemapBytes(GFX_ARENA_SCENE, allocBytes);
        if (newMap == GFX_HANDLE_INVALID)
        {
#ifdef BOTIS_DEBUG_TOOLS
            DebugLog("SyncBgLayerTilemap failed bg=%u allocBytes=%u", bg, allocBytes);
#endif
            return;
        }
        {
            u8 *newPtr = Gfx_GetTilemapPtr(newMap);
            if (newPtr != NULL)
            {
                if (sBgLayerTilemap[bg] != GFX_HANDLE_INVALID)
                {
                    u8 *oldPtr = Gfx_GetTilemapPtr(sBgLayerTilemap[bg]);
                    u32 oldBytes = sBgLayerTilemapBytes[bg];
                    if (oldPtr != NULL && oldBytes > 0)
                    {
                        memcpy(newPtr, oldPtr, oldBytes);
                        CancelPendingDma3Writes(oldPtr, oldBytes);
                    }
                    if (allocBytes > oldBytes)
                        memset(newPtr + oldBytes, 0, allocBytes - oldBytes);
                    Gfx_DestroyTilemap(sBgLayerTilemap[bg]);
                }
                else
                {
                    memset(newPtr, 0, allocBytes);
                }
            }
        }
        sBgLayerTilemap[bg] = newMap;
        sBgLayerTilemapBytes[bg] = allocBytes;
    }

    Gfx_UpdateTilemap(sBgLayerTilemap[bg], byteOffset, src, size);
    UpdateBgGfxLayer(bg);
}
#endif

void UpdateBgTilesetFromVramOffset(u32 vramOffset, const void *src, u32 size)
{
#ifdef PLATFORM_SDL2
    if (sBgCharSheet[0] == GFX_HANDLE_INVALID || src == NULL || size == 0)
        return;
    if (vramOffset < sBgCharSheetBytes[0] && size <= sBgCharSheetBytes[0] - vramOffset)
        Gfx_UpdateTileSheet(sBgCharSheet[0], vramOffset, src, size);
#endif
}

static bool8 EnsureBgLayerTilemap(u8 bg, u32 minBytes)
{
    GfxHandle oldMap;
    u32 oldBytes;
    u8 *oldPtr;
    GfxHandle newMap;
    u8 *newPtr;

    if (bg >= 4 || minBytes == 0)
        return FALSE;

    oldMap = sBgLayerTilemap[bg];
    oldBytes = sBgLayerTilemapBytes[bg];
    if (oldMap != GFX_HANDLE_INVALID && oldBytes >= minBytes)
        return TRUE;

    newMap = Gfx_CreateTilemapBytes(GFX_ARENA_SCENE, minBytes);
    if (newMap == GFX_HANDLE_INVALID)
        return FALSE;

    newPtr = Gfx_GetTilemapPtr(newMap);
    oldPtr = (oldMap != GFX_HANDLE_INVALID) ? Gfx_GetTilemapPtr(oldMap) : NULL;
    if (newPtr != NULL)
    {
        if (oldPtr != NULL && oldBytes > 0)
            memcpy(newPtr, oldPtr, oldBytes);
        if (minBytes > oldBytes)
            memset(newPtr + oldBytes, 0, minBytes - oldBytes);
    }
    if (oldMap != GFX_HANDLE_INVALID)
    {
        if (oldPtr != NULL && oldBytes > 0)
            CancelPendingDma3Writes(oldPtr, oldBytes);
        Gfx_DestroyTilemap(oldMap);
    }
    sBgLayerTilemap[bg] = newMap;
    sBgLayerTilemapBytes[bg] = minBytes;
    return TRUE;
}

static void UpdateBgGfxLayer(u8 bg)
{
    struct GfxLayerDesc desc;
    u8 cb;

    if (bg >= 4)
        return;
    cb = (u8)GetBgControlAttribute(bg, BG_CTRL_ATTR_CHARBASEINDEX);
    if (cb >= 4)
        return;
    if (sBgCharSheet[cb] == GFX_HANDLE_INVALID || sBgLayerTilemap[bg] == GFX_HANDLE_INVALID)
    {
        if (sBgModernEnabled && sGpuBgConfigs.configs[bg].visible)
        {
            u32 metric;
            if (Gfx_IsLayerModern(bg))
                return;
            metric = GetBgAttribute(bg, BG_ATTR_METRIC);
            if (metric != 0 && metric != 0xFFFFu)
            {
                EnsureBgCharSheet(cb, BG_CHAR_SIZE);
                EnsureBgLayerTilemap(bg, metric);
            }
        }
        if (sBgCharSheet[cb] == GFX_HANDLE_INVALID || sBgLayerTilemap[bg] == GFX_HANDLE_INVALID)
            return;
    }

    desc.tilemap = sBgLayerTilemap[bg];
    desc.tileset = sBgCharSheet[cb];
    desc.hofs = (u16)sGpuBgConfigs2[bg].bg_x;
    desc.vofs = (u16)sGpuBgConfigs2[bg].bg_y;
    desc.priority = (u8)GetBgControlAttribute(bg, BG_CTRL_ATTR_PRIORITY);
    desc.colorMode = (GetBgControlAttribute(bg, BG_CTRL_ATTR_PALETTEMODE) == 0) ? 0u : 1u;
    desc.enabled = TRUE;
    desc.isLegacy = !sBgModernEnabled;
    Gfx_SetLayer(bg, &desc);
}

#ifdef PLATFORM_SDL2
void Bg_SetModernEnabled(bool8 enabled)
{
    u8 bg;
    sBgModernEnabled = enabled;
    for (bg = 0; bg < 4; bg++)
        UpdateBgGfxLayer(bg);
}

u8 *Bg_GetCharSheetPtr(u8 charBase, u32 minBytes)
{
    GfxHandle prevSheet;
    u32 prevBytes;
    u8 b;

    if (charBase >= 4)
        return NULL;

    prevSheet = sBgCharSheet[charBase];
    prevBytes = sBgCharSheetBytes[charBase];
    if (EnsureBgCharSheet(charBase, minBytes))
    {
        if (sBgCharSheet[charBase] != prevSheet || sBgCharSheetBytes[charBase] != prevBytes)
        {
            for (b = 0; b < 4; b++)
            {
                if (GetBgControlAttribute(b, BG_CTRL_ATTR_VISIBLE)
                 && GetBgControlAttribute(b, BG_CTRL_ATTR_CHARBASEINDEX) == charBase)
                    UpdateBgGfxLayer(b);
            }
        }
    }
    if (sBgCharSheet[charBase] == GFX_HANDLE_INVALID)
        return NULL;
    return Gfx_GetSheetPtr(sBgCharSheet[charBase]);
}

void Bg_WriteCharSheet(u8 charBase, u32 byteOffset, const void *src, u32 size)
{
    if (src == NULL || size == 0 || charBase >= 4)
        return;
    if (Bg_GetCharSheetPtr(charBase, byteOffset + size) == NULL)
        return;
    Gfx_UpdateTileSheet(sBgCharSheet[charBase], byteOffset, src, size);
}

u8 *Bg_GetLayerTilemapPtr(u8 bg, u32 minBytes)
{
    GfxHandle prevMap;
    u32 prevBytes;

    if (bg >= 4 || minBytes == 0)
        return NULL;

    prevMap = sBgLayerTilemap[bg];
    prevBytes = sBgLayerTilemapBytes[bg];
    if (EnsureBgLayerTilemap(bg, minBytes))
    {
        if (sBgLayerTilemap[bg] != prevMap || sBgLayerTilemapBytes[bg] != prevBytes)
            UpdateBgGfxLayer(bg);
    }
    if (sBgLayerTilemap[bg] == GFX_HANDLE_INVALID)
        return NULL;
    return Gfx_GetTilemapPtr(sBgLayerTilemap[bg]);
}
#endif

u16 LoadBgTiles(u8 bg, const void *src, u16 size, u16 destOffset)
{
    u16 tileOffset;
    u8 cursor;

#ifdef PLATFORM_SDL2
    if (destOffset == 0xFFFF)
    {
        u32 tileCount = (size + 31u) / 32u;
        u32 allocated = PpuAlloc_Alloc(PpuTilePool_GetBg(bg), tileCount);
        if (allocated == PPU_ALLOC_INVALID)
            return (u16)-1;
        destOffset = (u16)allocated;
    }
#endif

    if (GetBgControlAttribute(bg, BG_CTRL_ATTR_PALETTEMODE) == 0)
    {
        tileOffset = (sGpuBgConfigs2[bg].baseTile + destOffset) * 0x20;
    }
    else
    {
        tileOffset = (sGpuBgConfigs2[bg].baseTile + destOffset) * 0x40;
    }

    cursor = LoadBgVram(bg, src, size, tileOffset, DISPCNT_MODE_1);
#ifdef PLATFORM_SDL2
    if (cursor != (u8)-1 && bg < 4 && src != NULL && size > 0)
    {
        bool8 isBattleMsg = (UsesBattleMessageTileBank(bg)
            && tileOffset >= BATTLE_MESSAGE_TILE_OFFSET
            && (u32)(tileOffset - BATTLE_MESSAGE_TILE_OFFSET) < BATTLE_MESSAGE_TILE_BYTES
            && size <= BATTLE_MESSAGE_TILE_BYTES - (u32)(tileOffset - BATTLE_MESSAGE_TILE_OFFSET));
        bool8 isWideUiHigh = (bg == 0 && IsWideFieldUi() && (u32)tileOffset + (u32)size > BG_CHAR_SIZE);

        if (!isBattleMsg && !isWideUiHigh)
        {
            u8 cb = (u8)GetBgControlAttribute(bg, BG_CTRL_ATTR_CHARBASEINDEX);
            u32 needed = (u32)tileOffset + (u32)size;
            if (EnsureBgCharSheet(cb, needed))
            {
                u8 b;
                Gfx_UpdateTileSheet(sBgCharSheet[cb], tileOffset, src, size);
                for (b = 0; b < 4; b++)
                {
                    if (sGpuBgConfigs.configs[b].visible && (u8)GetBgControlAttribute(b, BG_CTRL_ATTR_CHARBASEINDEX) == cb)
                        UpdateBgGfxLayer(b);
                }
            }
        }
    }
#endif

    if (cursor == 0xFF)
    {
        return -1;
    }

    sDmaBusyBitfield[cursor / 0x20] |= (1u << (cursor % 0x20));

    if (gWindowTileAutoAllocEnabled == TRUE)
        BgTileAllocOp(bg, tileOffset / 0x20, size / 0x20, 1);

    return cursor;
}

u16 LoadBgTilemap(u8 bg, const void *src, u16 size, u16 destOffset)
{
    u8 cursor = LoadBgVram(bg, src, size, destOffset * 2, DISPCNT_MODE_2);
#ifdef PLATFORM_SDL2
    if (cursor != (u8)-1 && bg < 4 && src != NULL && size > 0)
        SyncBgLayerTilemap(bg, (u32)destOffset * 2u, src, size);
#endif

    if (cursor == 0xFF)
    {
        return -1;
    }

    sDmaBusyBitfield[cursor / 0x20] |= (1u << (cursor % 0x20));

    return cursor;
}

u16 Unused_LoadBgPalette(u8 bg, const void *src, u16 size, u16 destOffset)
{
    s8 cursor;

    if (!IsInvalidBg32(bg))
    {
        u16 paletteOffset = PLTT_OFFSET_4BPP(sGpuBgConfigs2[bg].basePalette) + (destOffset * 2);
        cursor = RequestDma3Copy(src, (void *)(paletteOffset + BG_PLTT), size, 0);

        if (cursor == -1)
            return -1;
    }
    else
    {
        return -1;
    }

    sDmaBusyBitfield[cursor / 0x20] |= (1u << (cursor % 0x20));

    return (u8)cursor;
}

bool8 IsDma3ManagerBusyWithBgCopy(void)
{
    int i;
    bool8 busy = FALSE;

    RunDMAsAndVBlank();
    for (i = 0; i < 0x80; i++)
    {
        u8 div = i / 0x20;
        u8 mod = i % 0x20;

        if (sDmaBusyBitfield[div] & (1u << mod))
        {
            s8 reqSpace = CheckForSpaceForDma3Request(i);
            if (reqSpace == -1)
                busy = TRUE;
            else
                sDmaBusyBitfield[div] &= ~(1u << mod);
        }
    }

    busy |= sPendingBgTilemapPublicationCount != 0;
    return busy;
}

void ShowBg(u8 bg)
{
    ShowBgInternal(bg);
    SyncBgVisibilityAndMode();
}

void HideBg(u8 bg)
{
    HideBgInternal(bg);
    SyncBgVisibilityAndMode();
}

void SetBgAttribute(u8 bg, u8 attributeId, u8 value)
{
    switch (attributeId)
    {
    case BG_ATTR_CHARBASEINDEX:
        SetBgControlAttributes(bg, value, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        break;
    case BG_ATTR_MAPBASEINDEX:
        SetBgControlAttributes(bg, 0xFF, value, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
        break;
    case BG_ATTR_SCREENSIZE:
        SetBgControlAttributes(bg, 0xFF, 0xFF, value, 0xFF, 0xFF, 0xFF, 0xFF);
        break;
    case BG_ATTR_PALETTEMODE:
        SetBgControlAttributes(bg, 0xFF, 0xFF, 0xFF, value, 0xFF, 0xFF, 0xFF);
        break;
    case BG_ATTR_PRIORITY:
        SetBgControlAttributes(bg, 0xFF, 0xFF, 0xFF, 0xFF, value, 0xFF, 0xFF);
        break;
    case BG_ATTR_MOSAIC:
        SetBgControlAttributes(bg, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, value, 0xFF);
        break;
    case BG_ATTR_WRAPAROUND:
        SetBgControlAttributes(bg, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, value);
        break;
    }
}

u16 GetBgAttribute(u8 bg, u8 attributeId)
{
    switch (attributeId)
    {
    case BG_ATTR_CHARBASEINDEX:
        return GetBgControlAttribute(bg, BG_CTRL_ATTR_CHARBASEINDEX);
    case BG_ATTR_MAPBASEINDEX:
        return GetBgControlAttribute(bg, BG_CTRL_ATTR_MAPBASEINDEX);
    case BG_ATTR_SCREENSIZE:
        return GetBgControlAttribute(bg, BG_CTRL_ATTR_SCREENSIZE);
    case BG_ATTR_PALETTEMODE:
        return GetBgControlAttribute(bg, BG_CTRL_ATTR_PALETTEMODE);
    case BG_ATTR_PRIORITY:
        return GetBgControlAttribute(bg, BG_CTRL_ATTR_PRIORITY);
    case BG_ATTR_MOSAIC:
        return GetBgControlAttribute(bg, BG_CTRL_ATTR_MOSAIC);
    case BG_ATTR_WRAPAROUND:
        return GetBgControlAttribute(bg, BG_CTRL_ATTR_WRAPAROUND);
    case BG_ATTR_METRIC:
        switch (GetBgType(bg))
        {
        case BG_TYPE_NORMAL:
            return GetBgMetricTextMode(bg, 0) * 0x800;
        case BG_TYPE_AFFINE:
            return GetBgMetricAffineMode(bg, 0) * 0x100;
        default:
            return 0;
        }
    case BG_ATTR_TYPE:
        return GetBgType(bg);
    case BG_ATTR_BASETILE:
        return sGpuBgConfigs2[bg].baseTile;
    default:
        return -1;
    }
}

s32 ChangeBgX(u8 bg, s32 value, u8 op)
{
    u8 mode;
    u16 temp1;
    u16 temp2;

    if (IsInvalidBg32(bg) || !GetBgControlAttribute(bg, BG_CTRL_ATTR_VISIBLE))
    {
        return -1;
    }

    switch (op)
    {
    case BG_COORD_SET:
    default:
        sGpuBgConfigs2[bg].bg_x = value;
        break;
    case BG_COORD_ADD:
        sGpuBgConfigs2[bg].bg_x += value;
        break;
    case BG_COORD_SUB:
        sGpuBgConfigs2[bg].bg_x -= value;
        break;
    }

    mode = GetBgMode();

    switch (bg)
    {
    case 0:
        temp1 = sGpuBgConfigs2[0].bg_x >> 0x8;
        SetGpuReg(REG_OFFSET_BG0HOFS, temp1);
        break;
    case 1:
        temp1 = sGpuBgConfigs2[1].bg_x >> 0x8;
        SetGpuReg(REG_OFFSET_BG1HOFS, temp1);
        break;
    case 2:
        if (mode == 0)
        {
            temp1 = sGpuBgConfigs2[2].bg_x >> 0x8;
            SetGpuReg(REG_OFFSET_BG2HOFS, temp1);
        }
        else
        {
            temp1 = sGpuBgConfigs2[2].bg_x >> 0x10;
            temp2 = sGpuBgConfigs2[2].bg_x & 0xFFFF;
            SetGpuReg(REG_OFFSET_BG2X_H, temp1);
            SetGpuReg(REG_OFFSET_BG2X_L, temp2);
        }
        break;
    case 3:
        if (mode == 0)
        {
            temp1 = sGpuBgConfigs2[3].bg_x >> 0x8;
            SetGpuReg(REG_OFFSET_BG3HOFS, temp1);
        }
        else if (mode == 2)
        {
            temp1 = sGpuBgConfigs2[3].bg_x >> 0x10;
            temp2 = sGpuBgConfigs2[3].bg_x & 0xFFFF;
            SetGpuReg(REG_OFFSET_BG3X_H, temp1);
            SetGpuReg(REG_OFFSET_BG3X_L, temp2);
        }
        break;
    }

    return sGpuBgConfigs2[bg].bg_x;
}

s32 GetBgX(u8 bg)
{
    if (IsInvalidBg32(bg))
        return -1;
    else if (!GetBgControlAttribute(bg, BG_CTRL_ATTR_VISIBLE))
        return -1;
    else
        return sGpuBgConfigs2[bg].bg_x;
}

s32 ChangeBgY(u8 bg, s32 value, u8 op)
{
    u8 mode;
    u16 temp1;
    u16 temp2;

    if (IsInvalidBg32(bg) || !GetBgControlAttribute(bg, BG_CTRL_ATTR_VISIBLE))
    {
        return -1;
    }

    switch (op)
    {
    case BG_COORD_SET:
    default:
        sGpuBgConfigs2[bg].bg_y = value;
        break;
    case BG_COORD_ADD:
        sGpuBgConfigs2[bg].bg_y += value;
        break;
    case BG_COORD_SUB:
        sGpuBgConfigs2[bg].bg_y -= value;
        break;
    }

    mode = GetBgMode();

    switch (bg)
    {
    case 0:
        temp1 = sGpuBgConfigs2[0].bg_y >> 0x8;
        SetGpuReg(REG_OFFSET_BG0VOFS, temp1);
        break;
    case 1:
        temp1 = sGpuBgConfigs2[1].bg_y >> 0x8;
        SetGpuReg(REG_OFFSET_BG1VOFS, temp1);
        break;
    case 2:
        if (mode == 0)
        {
            temp1 = sGpuBgConfigs2[2].bg_y >> 0x8;
            SetGpuReg(REG_OFFSET_BG2VOFS, temp1);
        }
        else
        {
            temp1 = sGpuBgConfigs2[2].bg_y >> 0x10;
            temp2 = sGpuBgConfigs2[2].bg_y & 0xFFFF;
            SetGpuReg(REG_OFFSET_BG2Y_H, temp1);
            SetGpuReg(REG_OFFSET_BG2Y_L, temp2);
        }
        break;
    case 3:
        if (mode == 0)
        {
            temp1 = sGpuBgConfigs2[3].bg_y >> 0x8;
            SetGpuReg(REG_OFFSET_BG3VOFS, temp1);
        }
        else if (mode == 2)
        {
            temp1 = sGpuBgConfigs2[3].bg_y >> 0x10;
            temp2 = sGpuBgConfigs2[3].bg_y & 0xFFFF;
            SetGpuReg(REG_OFFSET_BG3Y_H, temp1);
            SetGpuReg(REG_OFFSET_BG3Y_L, temp2);
        }
        break;
    }

    return sGpuBgConfigs2[bg].bg_y;
}

s32 ChangeBgY_ScreenOff(u8 bg, s32 value, u8 op)
{
    u8 mode;
    u16 temp1;
    u16 temp2;

    if (IsInvalidBg32(bg) || !GetBgControlAttribute(bg, BG_CTRL_ATTR_VISIBLE))
    {
        return -1;
    }

    switch (op)
    {
    case BG_COORD_SET:
    default:
        sGpuBgConfigs2[bg].bg_y = value;
        break;
    case BG_COORD_ADD:
        sGpuBgConfigs2[bg].bg_y += value;
        break;
    case BG_COORD_SUB:
        sGpuBgConfigs2[bg].bg_y -= value;
        break;
    }

    mode = GetBgMode();

    switch (bg)
    {
    case 0:
        temp1 = sGpuBgConfigs2[0].bg_y >> 0x8;
        SetGpuReg_ForcedBlank(REG_OFFSET_BG0VOFS, temp1);
        break;
    case 1:
        temp1 = sGpuBgConfigs2[1].bg_y >> 0x8;
        SetGpuReg_ForcedBlank(REG_OFFSET_BG1VOFS, temp1);
        break;
    case 2:
        if (mode == 0)
        {
            temp1 = sGpuBgConfigs2[2].bg_y >> 0x8;
            SetGpuReg_ForcedBlank(REG_OFFSET_BG2VOFS, temp1);

        }
        else
        {
            temp1 = sGpuBgConfigs2[2].bg_y >> 0x10;
            temp2 = sGpuBgConfigs2[2].bg_y & 0xFFFF;
            SetGpuReg_ForcedBlank(REG_OFFSET_BG2Y_H, temp1);
            SetGpuReg_ForcedBlank(REG_OFFSET_BG2Y_L, temp2);
        }
        break;
    case 3:
        if (mode == 0)
        {
            temp1 = sGpuBgConfigs2[3].bg_y >> 0x8;
            SetGpuReg_ForcedBlank(REG_OFFSET_BG3VOFS, temp1);
        }
        else if (mode == 2)
        {
            temp1 = sGpuBgConfigs2[3].bg_y >> 0x10;
            temp2 = sGpuBgConfigs2[3].bg_y & 0xFFFF;
            SetGpuReg_ForcedBlank(REG_OFFSET_BG3Y_H, temp1);
            SetGpuReg_ForcedBlank(REG_OFFSET_BG3Y_L, temp2);
        }
        break;
    }

    return sGpuBgConfigs2[bg].bg_y;
}

s32 GetBgY(u8 bg)
{
    if (IsInvalidBg32(bg))
        return -1;
    else if (!GetBgControlAttribute(bg, BG_CTRL_ATTR_VISIBLE))
        return -1;
    else
        return sGpuBgConfigs2[bg].bg_y;
}

void SetBgAffine(u8 bg, s32 srcCenterX, s32 srcCenterY, s16 dispCenterX, s16 dispCenterY, s16 scaleX, s16 scaleY, u16 rotationAngle)
{
    SetBgAffineInternal(bg, srcCenterX, srcCenterY, dispCenterX, dispCenterY, scaleX, scaleY, rotationAngle);
}

u8 Unused_AdjustBgMosaic(u8 val, u8 mode)
{
    u16 mosaic = GetGpuReg(REG_OFFSET_MOSAIC);
    s16 bgH = mosaic & 0xF;
    s16 bgV = (mosaic >> 4) & 0xF;

    mosaic &= 0xFF00; // clear background mosaic sizes

    switch (mode)
    {
    case BG_MOSAIC_SET_HV:
    default:
        bgH = val & 0xF;
        bgV = val >> 0x4;
        break;
    case BG_MOSAIC_SET_H:
        bgH = val & 0xF;
        break;
    case BG_MOSAIC_ADD_H:
        if ((bgH + val) > 0xF)
        {
            bgH = 0xF;
        }
        else
        {
            bgH += val;
        }
        break;
    case BG_MOSAIC_SUB_H:
        if ((bgH - val) < 0)
        {
            bgH = 0x0;
        }
        else
        {
            bgH -= val;
        }
        break;
    case BG_MOSAIC_SET_V:
        bgV = val & 0xF;
        break;
    case BG_MOSAIC_ADD_V:
        if ((bgV + val) > 0xF)
        {
            bgV = 0xF;
        }
        else
        {
            bgV += val;
        }
        break;
    case BG_MOSAIC_SUB_V:
        if ((bgV - val) < 0)
        {
            bgV = 0x0;
        }
        else
        {
            bgV -= val;
        }
        break;
    }

    mosaic |= ((bgV << 0x4) & 0xF0);
    mosaic |= (bgH & 0xF);

    SetGpuReg(REG_OFFSET_MOSAIC, mosaic);

    return mosaic;
}

void SetBgTilemapBuffer(u8 bg, void *tilemap)
{
    if (!IsInvalidBg32(bg) && GetBgControlAttribute(bg, BG_CTRL_ATTR_VISIBLE))
    {
        // The previous map remains visible until its VRAM entries are replaced.
        if (sGpuBgConfigs2[bg].tilemap != tilemap)
            ResetBgTilemapRamBanks(bg);
        sGpuBgConfigs2[bg].tilemap = tilemap;
    }
}

void UnsetBgTilemapBuffer(u8 bg)
{
    SetBgTilemapBuffer(bg, NULL);
}

void *GetBgTilemapBuffer(u8 bg)
{
    if (IsInvalidBg32(bg))
        return NULL;
    else if (!GetBgControlAttribute(bg, BG_CTRL_ATTR_VISIBLE))
        return NULL;
    else
        return sGpuBgConfigs2[bg].tilemap;
}

void CopyToBgTilemapBuffer(u8 bg, const void *src, u16 mode, u16 destOffset)
{
    if (!IsInvalidBg32(bg) && !IsTileMapOutsideWram(bg))
    {
        if (mode != 0)
            CpuCopy16(src, (void *)(sGpuBgConfigs2[bg].tilemap + (destOffset * 2)), mode);
        else
            LZ77UnCompWram(src, (void *)(sGpuBgConfigs2[bg].tilemap + (destOffset * 2)));
    }
}

void CopyBgTilemapBufferToVram(u8 bg)
{
    u16 sizeToLoad;

    if (!IsInvalidBg32(bg) && !IsTileMapOutsideWram(bg))
    {
        switch (GetBgType(bg))
        {
        case BG_TYPE_NORMAL:
            sizeToLoad = GetBgMetricTextMode(bg, 0) * 0x800;
            break;
        case BG_TYPE_AFFINE:
            sizeToLoad = GetBgMetricAffineMode(bg, 0) * 0x100;
            break;
        default:
            sizeToLoad = 0;
            break;
        }
        if (QueueFieldTilemapCopy(bg, sGpuBgConfigs2[bg].tilemap, sizeToLoad))
            return;
        if (sBgTilemapBanks[bg] != NULL)
        {
            CancelPendingBgTilemapPublication(bg);
            sPendingBgTilemapTilesGeneration[bg] = sBgExtendedTilesGeneration;
            sPendingBgTilemapPublications[sPendingBgTilemapPublicationCount++] = bg;
            return;
        }
        LoadBgTilemap(bg, sGpuBgConfigs2[bg].tilemap, sizeToLoad, 0);
    }
}

void CopyToBgTilemapBufferRect(u8 bg, const void *src, u8 destX, u8 destY, u8 width, u8 height)
{
    u16 destX16;
    u16 destY16;
    u16 mode;

    if (!IsInvalidBg32(bg) && !IsTileMapOutsideWram(bg))
    {
        switch (GetBgType(bg))
        {
        case BG_TYPE_NORMAL:
        {
            const u16 *srcCopy = src;
            for (destY16 = destY; destY16 < (destY + height); destY16++)
            {
                ClearBgTilemapEntryBanks(bg, destY16 * 0x20 + destX, width);
                for (destX16 = destX; destX16 < (destX + width); destX16++)
                {
                    ((u16 *)sGpuBgConfigs2[bg].tilemap)[((destY16 * 0x20) + destX16)] = *srcCopy++;
                }
            }
            break;
        }
        case BG_TYPE_AFFINE:
        {
            const u8 *srcCopy = src;
            mode = GetBgMetricAffineMode(bg, 0x1);
            for (destY16 = destY; destY16 < (destY + height); destY16++)
            {
                ClearBgTilemapEntryBanks(bg, destY16 * mode + destX, width);
                for (destX16 = destX; destX16 < (destX + width); destX16++)
                {
                    ((u8 *)sGpuBgConfigs2[bg].tilemap)[((destY16 * mode) + destX16)] = *srcCopy++;
                }
            }
            break;
        }
        }
    }
}

void CopyToBgTilemapBufferRect_ChangePalette(u8 bg, const void *src, u8 destX, u8 destY, u8 rectWidth, u8 rectHeight, u8 palette)
{
    CopyRectToBgTilemapBufferRect(bg, src, 0, 0, rectWidth, rectHeight, destX, destY, rectWidth, rectHeight, palette, 0, 0);
}

void CopyRectToBgTilemapBufferRect(u8 bg, const void *src, u8 srcX, u8 srcY, u8 srcWidth, u8 srcHeight, u8 destX, u8 destY, u8 rectWidth, u8 rectHeight, u8 palette1, s16 tileOffset, s16 palette2)
{
    u16 screenWidth, screenHeight, screenSize;
    u16 var;
    const void *srcPtr;
    u16 i, j;

    if (!IsInvalidBg32(bg) && !IsTileMapOutsideWram(bg))
    {
        screenSize = GetBgControlAttribute(bg, BG_CTRL_ATTR_SCREENSIZE);
        screenWidth = GetBgMetricTextMode(bg, 0x1) * 0x20;
        screenHeight = GetBgMetricTextMode(bg, 0x2) * 0x20;
        switch (GetBgType(bg))
        {
        case BG_TYPE_NORMAL:
            srcPtr = src + ((srcY * srcWidth) + srcX) * 2;
            for (i = destY; i < (destY + rectHeight); i++)
            {
                for (j = destX; j < (destX + rectWidth); j++)
                {
                    u16 index = GetTileMapIndexFromCoords(j, i, screenSize, screenWidth, screenHeight);
                    CopyTileMapEntry(srcPtr, sGpuBgConfigs2[bg].tilemap + (index * 2), palette1, tileOffset, palette2);
                    UpdateBgTilemapBanksAfterTextWrite(bg, index, palette1 == 16 && palette2 == 0);
                    srcPtr += 2;
                }
                srcPtr += (srcWidth - rectWidth) * 2;
            }
            break;
        case BG_TYPE_AFFINE:
            srcPtr = src + ((srcY * srcWidth) + srcX);
            var = GetBgMetricAffineMode(bg, 0x1);
            for (i = destY; i < (destY + rectHeight); i++)
            {
                ClearBgTilemapEntryBanks(bg, i * var + destX, rectWidth);
                for (j = destX; j < (destX + rectWidth); j++)
                {
                    *(u8 *)(sGpuBgConfigs2[bg].tilemap + ((var * i) + j)) = *(u8 *)(srcPtr) + tileOffset;
                    srcPtr++;
                }
                srcPtr += (srcWidth - rectWidth);
            }
            break;
        }
    }
}

void FillBgTilemapBufferRect_Palette0(u8 bg, u16 tileNum, u8 x, u8 y, u8 width, u8 height)
{
    u16 x16;
    u16 y16;
    u16 mode;

    if (!IsInvalidBg32(bg) && !IsTileMapOutsideWram(bg))
    {
        switch (GetBgType(bg))
        {
        case BG_TYPE_NORMAL:
        {
            u16 attribute = GetBgControlAttribute(bg, BG_CTRL_ATTR_SCREENSIZE);
            u16 modeWidth = GetBgMetricTextMode(bg, 0x1) * 0x20;
            u16 modeHeight = GetBgMetricTextMode(bg, 0x2) * 0x20;
            for (y16 = y; y16 < (y + height); y16++)
            {
                for (x16 = x; x16 < (x + width); x16++)
                {
                    u16 index = GetTileMapIndexFromCoords(x16, y16, attribute, modeWidth, modeHeight);
                    ClearBgTilemapEntryBanks(bg, index, 1);
                    ((u16 *)sGpuBgConfigs2[bg].tilemap)[index] = tileNum;
                }
            }
            break;
        }
        case BG_TYPE_AFFINE:
            mode = GetBgMetricAffineMode(bg, 0x1);
            for (y16 = y; y16 < (y + height); y16++)
            {
                ClearBgTilemapEntryBanks(bg, y16 * mode + x, width);
                for (x16 = x; x16 < (x + width); x16++)
                {
                    ((u8 *)sGpuBgConfigs2[bg].tilemap)[((y16 * mode) + x16)] = tileNum;
                }
            }
            break;
        }
    }
}

void FillBgTilemapBufferRect(u8 bg, u16 tileNum, u8 x, u8 y, u8 width, u8 height, u8 palette)
{
    WriteSequenceToBgTilemapBuffer(bg, tileNum, x, y, width, height, palette, 0);
}

void WriteSequenceToBgTilemapBuffer(u8 bg, u16 firstTileNum, u8 x, u8 y, u8 width, u8 height, u8 paletteSlot, s16 tileNumDelta)
{
    u16 mode;
    u16 mode2;
    u16 attribute;
    u16 mode3;
    u16 x16, y16;

    if (!IsInvalidBg32(bg) && !IsTileMapOutsideWram(bg))
    {
        attribute = GetBgControlAttribute(bg, BG_CTRL_ATTR_SCREENSIZE);
        mode = GetBgMetricTextMode(bg, 0x1) * 0x20;
        mode2 = GetBgMetricTextMode(bg, 0x2) * 0x20;
        switch (GetBgType(bg))
        {
        case BG_TYPE_NORMAL:
            for (y16 = y; y16 < (y + height); y16++)
            {
                for (x16 = x; x16 < (x + width); x16++)
                {
                    u16 index = GetTileMapIndexFromCoords(x16, y16, attribute, mode, mode2);

                    CopyTileMapEntry(&firstTileNum, &((u16 *)sGpuBgConfigs2[bg].tilemap)[index], paletteSlot, 0, 0);
                    UpdateBgTilemapBanksAfterTextWrite(bg, index, paletteSlot == 16);
                    if (UsesBattleMessageTileBank(bg)
                     && (firstTileNum & 0x3FF) >= BATTLE_MESSAGE_WINDOW_BASE_BLOCK
                     && (firstTileNum & 0x3FF) < BATTLE_MESSAGE_WINDOW_BASE_BLOCK + BATTLE_MESSAGE_TILE_COUNT)
                    {
                        SetBgTilemapEntryBanks(bg, index, GetBgTilemapEntryBanks(bg, index) | BG_TILEMAP_TILE_BANK);
                    }
                    firstTileNum = (firstTileNum & 0xFC00) + ((firstTileNum + tileNumDelta) & 0x3FF);
                }
            }
            break;
        case BG_TYPE_AFFINE:
            mode3 = GetBgMetricAffineMode(bg, 0x1);
            for (y16 = y; y16 < (y + height); y16++)
            {
                ClearBgTilemapEntryBanks(bg, y16 * mode3 + x, width);
                for (x16 = x; x16 < (x + width); x16++)
                {
                    ((u8 *)sGpuBgConfigs2[bg].tilemap)[(y16 * mode3) + x16] = firstTileNum;
                    firstTileNum = (firstTileNum & 0xFC00) + ((firstTileNum + tileNumDelta) & 0x3FF);
                }
            }
            break;
        }
    }
}

u16 GetBgMetricTextMode(u8 bg, u8 whichMetric)
{
    u8 screenSize = GetBgControlAttribute(bg, BG_CTRL_ATTR_SCREENSIZE);

    switch (whichMetric)
    {
    case 0:
        switch (screenSize)
        {
        case 0:
            return 1;
        case 1:
        case 2:
            return 2;
        case 3:
            return 4;
        }
        break;
    case 1:
        switch (screenSize)
        {
        case 0:
            return 1;
        case 1:
            return 2;
        case 2:
            return 1;
        case 3:
            return 2;
        }
        break;
    case 2:
        switch (screenSize)
        {
        case 0:
        case 1:
            return 1;
        case 2:
        case 3:
            return 2;
        }
        break;
    }
    return 0;
}

u32 GetBgMetricAffineMode(u8 bg, u8 whichMetric)
{
    u8 screenSize = GetBgControlAttribute(bg, BG_CTRL_ATTR_SCREENSIZE);

    switch (whichMetric)
    {
    case 0:
        switch (screenSize)
        {
        case 0:
            return 0x1;
        case 1:
            return 0x4;
        case 2:
            return 0x10;
        case 3:
            return 0x40;
        }
        break;
    case 1:
    case 2:
        return 0x10 << screenSize;
    }
    return 0;
}

u32 GetTileMapIndexFromCoords(s32 x, s32 y, s32 screenSize, u32 screenWidth, u32 screenHeight)
{
    x = x & (screenWidth - 1);
    y = y & (screenHeight - 1);

    switch (screenSize)
    {
    case 0:
    case 2:
        break;
    case 3:
        if (y >= 0x20)
            y += 0x20;
    case 1:
        if (x >= 0x20)
        {
            x -= 0x20;
            y += 0x20;
        }
        break;
    }
    return (y * 0x20) + x;
}

void CopyTileMapEntry(const u16 *src, u16 *dest, s32 palette1, s32 tileOffset, s32 palette2)
{
    u16 var;

    switch (palette1)
    {
    case 0 ... 15:
        var = ((*src + tileOffset) & 0xFFF) + ((palette1 + palette2) << 12);
        break;
    case 16:
        var = *dest;
        var &= 0xFC00;
        var += palette2 << 12;
        var |= (*src + tileOffset) & 0x3FF;
        break;
    default:
    case 17:
        var = *src + tileOffset + (palette2 << 12);
        break;
    }
    *dest = var;
}

static u32 GetBgType(u8 bg)
{
    u8 mode = GetBgMode();

    switch (bg)
    {
    case 0:
    case 1:
        switch (mode)
        {
        case 0:
        case 1:
            return BG_TYPE_NORMAL;
        }
        break;
    case 2:
        switch (mode)
        {
        case 0:
            return BG_TYPE_NORMAL;
        case 1:
        case 2:
            return BG_TYPE_AFFINE;
        }
        break;
    case 3:
        switch (mode)
        {
        case 0:
            return BG_TYPE_NORMAL;
        case 2:
            return BG_TYPE_AFFINE;
        }
        break;
    }

    return BG_TYPE_NONE;
}

bool32 IsInvalidBg32(u8 bg)
{
    if (bg >= NUM_BACKGROUNDS)
        return TRUE;
    else
        return FALSE;
}

bool32 IsTileMapOutsideWram(u8 bg)
{
    return sGpuBgConfigs2[bg].tilemap == NULL;
}
