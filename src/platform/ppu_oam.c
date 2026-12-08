#include "platform/ppu_oam.h"
#include "platform/debug_tools.h"

static struct PpuOamExtEntry sOamEntries[PPU_OAM_MAX_ENTRIES];
static u32 sOamEntryCount = 0;
static struct OamMatrix sOamMatrices[PPU_OAM_MAX_MATRICES];
static u8 sObjDynTiles[PPU_OBJ_DYN_TILES_BYTES];
static u32 sObjDynTilesUsed = 0;
static struct PpuTilePool sObjTilePool;
static u32 sOamEntriesGen = 1;
static u32 sObjDynTilesGen = 1;

void PpuOam_Init(void)
{
#ifdef BOTIS_DEBUG_TOOLS
    if (sObjTilePool.totalTiles > 0 && sObjTilePool.usedTiles > 0)
        DebugLog("PpuOam_Init: resetting OBJ pool with %u usedTiles", sObjTilePool.usedTiles);
#endif
    PpuOam_Clear();
    memset(sObjDynTiles, 0, sizeof(sObjDynTiles));
    sObjDynTilesUsed = 0;
    PpuAlloc_Init(&sObjTilePool, PPU_OBJ_DYN_TILES_BYTES / 32u);
    sObjDynTilesGen++;
}

struct PpuTilePool *PpuOam_GetTilePool(void)
{
    return &sObjTilePool;
}

void PpuOam_Clear(void)
{
    memset(sOamEntries, 0, sizeof(sOamEntries));
    memset(sOamMatrices, 0, sizeof(sOamMatrices));
    sOamEntryCount = 0;
    sOamEntriesGen++;
}

void PpuOam_SetEntry(u32 index, const struct PpuOamExtEntry *entry)
{
    if (index >= PPU_OAM_MAX_ENTRIES || entry == NULL)
        return;

    sOamEntries[index] = *entry;
    if (entry->active && index + 1u > sOamEntryCount)
        sOamEntryCount = index + 1u;
    sOamEntriesGen++;
}

const struct PpuOamExtEntry *PpuOam_GetEntry(u32 index)
{
    if (index >= PPU_OAM_MAX_ENTRIES || !sOamEntries[index].active)
        return NULL;

    return &sOamEntries[index];
}

u32 PpuOam_GetEntryCount(void)
{
    return sOamEntryCount;
}

void PpuOam_SetMatrix(u16 matrixId, const struct OamMatrix *matrix)
{
    if (matrixId >= PPU_OAM_MAX_MATRICES || matrix == NULL)
        return;

    sOamMatrices[matrixId] = *matrix;
}

const struct OamMatrix *PpuOam_GetMatrix(u16 matrixId)
{
    if (matrixId >= PPU_OAM_MAX_MATRICES)
        return NULL;

    return &sOamMatrices[matrixId];
}

void PpuOam_WriteDynTiles(u32 byteOffset, const void *src, u32 sizeBytes)
{
    u32 end;

    if (src == NULL || sizeBytes == 0)
        return;
    if (byteOffset >= PPU_OBJ_DYN_TILES_BYTES)
        return;
    if (sizeBytes > PPU_OBJ_DYN_TILES_BYTES - byteOffset)
        sizeBytes = PPU_OBJ_DYN_TILES_BYTES - byteOffset;

    memcpy(&sObjDynTiles[byteOffset], src, sizeBytes);
    end = byteOffset + sizeBytes;
    if (end > sObjDynTilesUsed)
        sObjDynTilesUsed = end;
    sObjDynTilesGen++;
}

const u8 *PpuOam_GetDynTiles(u32 *outUsedBytes)
{
    if (outUsedBytes != NULL)
        *outUsedBytes = sObjDynTilesUsed;

    return sObjDynTiles;
}

u32 PpuOam_GetEntriesGeneration(void)
{
    return sOamEntriesGen;
}

u32 PpuOam_GetDynTilesGeneration(void)
{
    return sObjDynTilesGen;
}
