#include "platform/ppu_palette.h"

static struct PpuPaletteSlot sPaletteSlots[PPU_PALETTE_MAX_SLOTS];
static u32 sPaletteGeneration = 1;

void PpuPalette_Init(void)
{
    u32 i;

    for (i = 0; i < PPU_PALETTE_MAX_SLOTS; i++)
    {
        memset(&sPaletteSlots[i], 0, sizeof(sPaletteSlots[i]));
        sPaletteSlots[i].tag = PPU_PALETTE_TAG_NONE;
    }
    sPaletteGeneration++;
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
            sPaletteSlots[i].persistent = persistent ? 1 : 0;
            if (srcColors != NULL)
            {
                memcpy(sPaletteSlots[i].unfaded, srcColors, sizeof(sPaletteSlots[i].unfaded));
                memcpy(sPaletteSlots[i].faded, srcColors, sizeof(sPaletteSlots[i].faded));
            }
            else
            {
                memset(sPaletteSlots[i].unfaded, 0, sizeof(sPaletteSlots[i].unfaded));
                memset(sPaletteSlots[i].faded, 0, sizeof(sPaletteSlots[i].faded));
            }
            sPaletteGeneration++;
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
    memcpy(sPaletteSlots[paletteId].faded, srcColors, sizeof(sPaletteSlots[paletteId].faded));
    sPaletteGeneration++;
}

void PpuPalette_Free(u16 paletteId)
{
    if (paletteId >= PPU_PALETTE_MAX_SLOTS)
        return;

    sPaletteSlots[paletteId].inUse = 0;
    sPaletteSlots[paletteId].tag = PPU_PALETTE_TAG_NONE;
    sPaletteSlots[paletteId].persistent = 0;
    sPaletteGeneration++;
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
    u32 i;
    s32 r2 = blendColor & 0x1F;
    s32 g2 = (blendColor >> 5) & 0x1F;
    s32 b2 = (blendColor >> 10) & 0x1F;

    if (paletteId >= PPU_PALETTE_MAX_SLOTS || !sPaletteSlots[paletteId].inUse)
        return;

    if (coeff > 16)
        coeff = 16;

    for (i = 0; i < PPU_PALETTE_COLORS_PER_SLOT; i++)
    {
        u16 c = sPaletteSlots[paletteId].unfaded[i];
        s32 r = c & 0x1F;
        s32 g = (c >> 5) & 0x1F;
        s32 b = (c >> 10) & 0x1F;

        r += ((r2 - r) * coeff) >> 4;
        g += ((g2 - g) * coeff) >> 4;
        b += ((b2 - b) * coeff) >> 4;
        sPaletteSlots[paletteId].faded[i] = (u16)(r | (g << 5) | (b << 10));
    }
    sPaletteGeneration++;
}

const struct PpuPaletteSlot *PpuPalette_GetSlot(u16 paletteId)
{
    if (paletteId >= PPU_PALETTE_MAX_SLOTS || !sPaletteSlots[paletteId].inUse)
        return NULL;
    return &sPaletteSlots[paletteId];
}

const u16 *PpuPalette_GetFadedColors(u16 paletteId)
{
    const struct PpuPaletteSlot *slot = PpuPalette_GetSlot(paletteId);

    if (slot == NULL)
        return NULL;
    return slot->faded;
}

void PpuPalette_UploadFadedBuffer(u16 *dst)
{
    u32 i;

    if (dst == NULL)
        return;

    for (i = 0; i < PPU_PALETTE_MAX_SLOTS; i++)
    {
        if (sPaletteSlots[i].inUse)
            memcpy(&dst[i * PPU_PALETTE_COLORS_PER_SLOT], sPaletteSlots[i].faded, sizeof(sPaletteSlots[i].faded));
    }
}

u32 PpuPalette_GetGeneration(void)
{
    return sPaletteGeneration;
}
