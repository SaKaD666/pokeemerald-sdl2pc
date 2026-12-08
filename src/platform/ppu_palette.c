#include "platform/ppu_palette.h"

static struct PpuPaletteSlot sPaletteSlots[PPU_PALETTE_MAX_SLOTS];
static u32 sPaletteGeneration = 1;
static u32 sBlendGeneration = 1;

void PpuPalette_Init(void)
{
    u32 i;

    for (i = 0; i < PPU_PALETTE_MAX_SLOTS; i++)
    {
        memset(&sPaletteSlots[i], 0, sizeof(sPaletteSlots[i]));
        sPaletteSlots[i].tag = PPU_PALETTE_TAG_NONE;
    }
    sPaletteGeneration++;
    sBlendGeneration++;
}

u16 PpuPalette_Alloc(const u16 *srcColors, u16 tag, bool8 persistent)
{
    u32 i;

    for (i = 0; i < PPU_PALETTE_MAX_SLOTS; i++)
    {
        if (!sPaletteSlots[i].inUse)
        {
            sPaletteSlots[i].inUse = 1;
            sPaletteSlots[i].tag = tag;
            sPaletteSlots[i].blendColor = 0;
            sPaletteSlots[i].coeff = 0;
            sPaletteSlots[i].persistent = persistent ? 1 : 0;
            if (srcColors != NULL)
                memcpy(sPaletteSlots[i].unfaded, srcColors, sizeof(sPaletteSlots[i].unfaded));
            else
                memset(sPaletteSlots[i].unfaded, 0, sizeof(sPaletteSlots[i].unfaded));
            sPaletteGeneration++;
            sBlendGeneration++;
            return (u16)i;
        }
    }
    return PPU_PALETTE_INVALID;
}

void PpuPalette_Update(u16 paletteId, const u16 *srcColors)
{
    if (paletteId >= PPU_PALETTE_MAX_SLOTS || !sPaletteSlots[paletteId].inUse || srcColors == NULL)
        return;

    memcpy(sPaletteSlots[paletteId].unfaded, srcColors, sizeof(sPaletteSlots[paletteId].unfaded));
    sPaletteSlots[paletteId].blendColor = 0;
    sPaletteSlots[paletteId].coeff = 0;
    sPaletteGeneration++;
    sBlendGeneration++;
}

void PpuPalette_Free(u16 paletteId)
{
    if (paletteId >= PPU_PALETTE_MAX_SLOTS)
        return;

    sPaletteSlots[paletteId].inUse = 0;
    sPaletteSlots[paletteId].tag = PPU_PALETTE_TAG_NONE;
    sPaletteSlots[paletteId].blendColor = 0;
    sPaletteSlots[paletteId].coeff = 0;
    sPaletteSlots[paletteId].persistent = 0;
    sPaletteGeneration++;
    sBlendGeneration++;
}

void PpuPalette_FreeByTag(u16 tag)
{
    u32 i;

    if (tag == PPU_PALETTE_TAG_NONE)
        return;

    for (i = 0; i < PPU_PALETTE_MAX_SLOTS; i++)
    {
        if (sPaletteSlots[i].inUse && sPaletteSlots[i].tag == tag)
            PpuPalette_Free((u16)i);
    }
}

void PpuPalette_ResetScene(void)
{
    u32 i;

    for (i = 0; i < PPU_PALETTE_MAX_SLOTS; i++)
    {
        if (sPaletteSlots[i].inUse && !sPaletteSlots[i].persistent)
            PpuPalette_Free((u16)i);
    }
}

void PpuPalette_Blend(u16 paletteId, u8 coeff, u16 blendColor)
{
    if (paletteId >= PPU_PALETTE_MAX_SLOTS || !sPaletteSlots[paletteId].inUse)
        return;

    if (coeff > 16)
        coeff = 16;

    if (sPaletteSlots[paletteId].coeff != coeff || sPaletteSlots[paletteId].blendColor != blendColor)
    {
        sPaletteSlots[paletteId].coeff = coeff;
        sPaletteSlots[paletteId].blendColor = blendColor;
        sBlendGeneration++;
    }
}

const struct PpuPaletteSlot *PpuPalette_GetSlot(u16 paletteId)
{
    if (paletteId >= PPU_PALETTE_MAX_SLOTS || !sPaletteSlots[paletteId].inUse)
        return NULL;
    return &sPaletteSlots[paletteId];
}

void PpuPalette_UploadUnfadedBuffer(u16 *dst)
{
    u32 i;

    if (dst == NULL)
        return;

    for (i = 0; i < PPU_PALETTE_MAX_SLOTS; i++)
    {
        if (sPaletteSlots[i].inUse)
            memcpy(&dst[i * PPU_PALETTE_COLORS_PER_SLOT], sPaletteSlots[i].unfaded, sizeof(sPaletteSlots[i].unfaded));
    }
}

void PpuPalette_UploadBlendParams(u32 *dst)
{
    u32 i;

    if (dst == NULL)
        return;

    for (i = 0; i < PPU_PALETTE_MAX_SLOTS; i++)
    {
        if (sPaletteSlots[i].inUse)
            dst[i] = (u32)sPaletteSlots[i].blendColor | ((u32)sPaletteSlots[i].coeff << 16);
        else
            dst[i] = 0;
    }
}

u32 PpuPalette_GetGeneration(void)
{
    return sPaletteGeneration;
}

u32 PpuPalette_GetBlendGeneration(void)
{
    return sBlendGeneration;
}
