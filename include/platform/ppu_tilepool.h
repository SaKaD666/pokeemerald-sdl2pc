#ifndef GUARD_PLATFORM_PPU_TILEPOOL_H
#define GUARD_PLATFORM_PPU_TILEPOOL_H

#include "global.h"
#include "platform/ppu_alloc.h"

#define PPU_TILEPOOL_BG_COUNT 4
#define PPU_TILEPOOL_BG_TILES 2048u
#define PPU_TILEPOOL_OBJ_TILES 8192u

void PpuTilePool_Init(void);
struct PpuTilePool *PpuTilePool_GetBg(u8 bg);
struct PpuTilePool *PpuTilePool_GetObj(void);

#endif // GUARD_PLATFORM_PPU_TILEPOOL_H
