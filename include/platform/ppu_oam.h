#ifndef GUARD_PLATFORM_PPU_OAM_H
#define GUARD_PLATFORM_PPU_OAM_H

#include "global.h"
#include "gba/types.h"
#include "platform/ppu_static.h"
#include "platform/ppu_palette.h"
#include "platform/ppu_alloc.h"

#define PPU_OAM_MAX_ENTRIES 1024u
#define PPU_OAM_MAX_MATRICES 256u
#define PPU_OBJ_DYN_TILES_BYTES (256u * 1024u)

struct PpuOamExtEntry
{
    struct OamData legacy;
    PpuAssetHandle tileHandle;
    u32 tileOffset;
    u16 paletteId;
    u16 matrixId;
    u8 active;
};

void PpuOam_Init(void);
void PpuOam_Clear(void);
void PpuOam_SetEntry(u32 index, const struct PpuOamExtEntry *entry);
const struct PpuOamExtEntry *PpuOam_GetEntry(u32 index);
u32 PpuOam_GetEntryCount(void);
void PpuOam_SetMatrix(u16 matrixId, const struct OamMatrix *matrix);
const struct OamMatrix *PpuOam_GetMatrix(u16 matrixId);
void PpuOam_WriteDynTiles(u32 byteOffset, const void *src, u32 sizeBytes);
const u8 *PpuOam_GetDynTiles(u32 *outUsedBytes);
struct PpuTilePool *PpuOam_GetTilePool(void);
u32 PpuOam_GetEntriesGeneration(void);
u32 PpuOam_GetDynTilesGeneration(void);

#endif // GUARD_PLATFORM_PPU_OAM_H
