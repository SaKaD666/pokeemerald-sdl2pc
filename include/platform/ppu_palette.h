#ifndef GUARD_PLATFORM_PPU_PALETTE_H
#define GUARD_PLATFORM_PPU_PALETTE_H

#include "global.h"

#define PPU_PALETTE_INVALID 0xFFFFu
#define PPU_PALETTE_TAG_NONE 0xFFFFu
#define PPU_PALETTE_MAX_SLOTS 2048u
#define PPU_PALETTE_COLORS_PER_SLOT 16u

struct PpuPaletteSlot
{
    u16 unfaded[PPU_PALETTE_COLORS_PER_SLOT];
    u16 tag;
    u16 blendColor;
    u8 coeff;
    u8 persistent;
    u8 inUse;
};

void PpuPalette_Init(void);
u16 PpuPalette_Alloc(const u16 *srcColors, u16 tag, bool8 persistent);
void PpuPalette_Update(u16 paletteId, const u16 *srcColors);
void PpuPalette_Free(u16 paletteId);
void PpuPalette_FreeByTag(u16 tag);
void PpuPalette_ResetScene(void);
void PpuPalette_Blend(u16 paletteId, u8 coeff, u16 blendColor);
const struct PpuPaletteSlot *PpuPalette_GetSlot(u16 paletteId);
void PpuPalette_UploadUnfadedBuffer(u16 *dst);
void PpuPalette_UploadBlendParams(u32 *dst);
u32 PpuPalette_GetGeneration(void);
u32 PpuPalette_GetBlendGeneration(void);

#endif // GUARD_PLATFORM_PPU_PALETTE_H
