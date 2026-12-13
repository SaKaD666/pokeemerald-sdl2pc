#include "global.h"
#include "data.h"
#include "pokemon_icon.h"
#include <stddef.h>
#include <stdint.h>

#define MON_SPRITE_TABLE_COUNT 440

const uint8_t *Platform_GetRomData(size_t *outSize);

static const uint8_t *sRomData = NULL;
static size_t sRomSize = 0;

static const void *RomPtr(u32 gbaPtr)
{
    if (!sRomData || gbaPtr < 0x08000000)
        return NULL;
    u32 offset = gbaPtr - 0x08000000;
    if ((size_t)offset >= sRomSize)
        return NULL;
    return sRomData + offset;
}

static inline u32 RomReadU32(u32 offset)
{
    if (!sRomData || (size_t)offset + 4 > sRomSize)
        return 0;
    const uint8_t *p = sRomData + offset;
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static void PatchCompressedSheetTable(struct CompressedSpriteSheet *dst, u32 romTableOffset, u32 count)
{
    if (romTableOffset == 0)
        return;
    for (u32 i = 0; i < count; i++)
    {
        const void *p = RomPtr(RomReadU32(romTableOffset + i * 8));
        if (p != NULL)
            dst[i].data = p;
    }
}

static void PatchCompressedPaletteTable(struct CompressedSpritePalette *dst, u32 romTableOffset, u32 count)
{
    if (romTableOffset == 0)
        return;
    for (u32 i = 0; i < count; i++)
    {
        const void *p = RomPtr(RomReadU32(romTableOffset + i * 8));
        if (p != NULL)
            dst[i].data = p;
    }
}

static void PatchIconTable(const u8 **dst, u32 romTableOffset, u32 count)
{
    if (romTableOffset == 0)
        return;
    for (u32 i = 0; i < count; i++)
    {
        const void *p = RomPtr(RomReadU32(romTableOffset + i * 4));
        if (p != NULL)
            dst[i] = (const u8 *)p;
    }
}

void RomGraphics_Init(void)
{
    sRomData = Platform_GetRomData(&sRomSize);
    if (!sRomData || sRomSize < 0x200)
        return;

    /* Read table pointers from GFRomHeader (0x128..0x138) */
    u32 frontPicsOff   = RomReadU32(0x128) - 0x08000000;
    u32 backPicsOff    = RomReadU32(0x12C) - 0x08000000;
    u32 normalPalsOff  = RomReadU32(0x130) - 0x08000000;
    u32 shinyPalsOff   = RomReadU32(0x134) - 0x08000000;
    u32 iconsOff       = RomReadU32(0x138) - 0x08000000;

    PatchCompressedSheetTable(gMonFrontPicTable, frontPicsOff, MON_SPRITE_TABLE_COUNT);
    PatchCompressedSheetTable(gMonBackPicTable, backPicsOff, MON_SPRITE_TABLE_COUNT);
    PatchCompressedPaletteTable(gMonPaletteTable, normalPalsOff, MON_SPRITE_TABLE_COUNT);
    PatchCompressedPaletteTable(gMonShinyPaletteTable, shinyPalsOff, MON_SPRITE_TABLE_COUNT);
    PatchIconTable(gMonIconTable, iconsOff, MON_SPRITE_TABLE_COUNT);
}
