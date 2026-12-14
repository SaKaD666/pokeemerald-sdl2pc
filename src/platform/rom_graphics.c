#include "global.h"
#include "graphics.h"
#include "data.h"
#include "pokemon_icon.h"
#include "constants/species.h"
#include "constants/items.h"
#include "constants/event_objects.h"
#include "event_object_movement.h"
#include <stddef.h>
#include <stdint.h>

void *malloc(size_t size);

extern const u32 *gItemIconTable[ITEMS_COUNT + 1][2];

#define MON_SPRITE_TABLE_COUNT 412
#define TRAINER_FRONT_COUNT    93
#define TRAINER_BACK_COUNT     8
#define ITEM_ICON_COUNT        (ITEMS_COUNT + 1)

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

static void PatchItemIconTable(const u32 *dst[][2], u32 romTableOffset, u32 count)
{
    if (romTableOffset == 0)
        return;
    for (u32 i = 0; i < count; i++)
    {
        const void *icon = RomPtr(RomReadU32(romTableOffset + i * 8));
        const void *pal  = RomPtr(RomReadU32(romTableOffset + i * 8 + 4));
        if (icon != NULL)
            dst[i][0] = (const u32 *)icon;
        if (pal != NULL)
            dst[i][1] = (const u32 *)pal;
    }
}

#define MAP_LAYOUT_COUNT 441

static struct ObjectEventGraphicsInfo sOverworldInfos[NUM_OBJ_EVENT_GFX];
static struct MapLayout sMapLayouts[MAP_LAYOUT_COUNT];
static bool8 sMapLayoutsPatched = FALSE;

const struct MapLayout *RomGraphics_GetMapLayout(u16 mapLayoutId)
{
    if (!sMapLayoutsPatched || mapLayoutId == 0 || mapLayoutId > MAP_LAYOUT_COUNT)
        return NULL;
    return &sMapLayouts[mapLayoutId - 1];
}

static void PatchMapLayouts(u32 romTableOffset, u32 count)
{
    extern const struct MapLayout *const gMapLayouts[];
    if (romTableOffset == 0)
        return;

    for (u32 i = 0; i < count; i++)
    {
        if (!gMapLayouts[i])
            continue;
        sMapLayouts[i] = *gMapLayouts[i];
        u32 layoutGbaPtr = RomReadU32(romTableOffset + i * 4);
        if (layoutGbaPtr < 0x08000000)
            continue;
        u32 layoutOff = layoutGbaPtr - 0x08000000;
        const void *borderPtr = RomPtr(RomReadU32(layoutOff + 8));
        const void *mapPtr    = RomPtr(RomReadU32(layoutOff + 12));
        if (borderPtr)
            sMapLayouts[i].border = (const u16 *)borderPtr;
        if (mapPtr)
            sMapLayouts[i].map = (const u16 *)mapPtr;
    }
    sMapLayoutsPatched = TRUE;
}

static void PatchObjectEventGraphics(u32 romPtrTableOffset, u32 count)
{
    extern const struct ObjectEventGraphicsInfo *gObjectEventGraphicsInfoPointers[];
    if (romPtrTableOffset == 0)
        return;

    for (u32 i = 0; i < count; i++)
    {
        const struct ObjectEventGraphicsInfo *info = gObjectEventGraphicsInfoPointers[i];
        if (!info || !info->images)
            continue;

        u32 infoGbaPtr = RomReadU32(romPtrTableOffset + i * 4);
        if (infoGbaPtr < 0x08000000)
            continue;
        u32 infoOff = infoGbaPtr - 0x08000000;
        u32 imagesGbaPtr = RomReadU32(infoOff + 28);
        if (imagesGbaPtr < 0x08000000)
            continue;
        u32 imagesOff = imagesGbaPtr - 0x08000000;

        /* Count valid frames by matching size with existing C table */
        u32 frameCount = 0;
        while (frameCount < 32)
        {
            u32 fDataPtr = RomReadU32(imagesOff + frameCount * 8);
            u32 fSizeWord = RomReadU32(imagesOff + frameCount * 8 + 4);
            u16 fSize = (u16)(fSizeWord & 0xFFFF);
            if (fDataPtr < 0x08000000 || fSize == 0 || fSize != info->images[frameCount].size)
                break;
            frameCount++;
        }
        if (frameCount == 0)
            continue;

        struct SpriteFrameImage *newImages = (struct SpriteFrameImage *)malloc(frameCount * sizeof(struct SpriteFrameImage));
        if (!newImages)
            continue;
        for (u32 j = 0; j < frameCount; j++)
        {
            newImages[j].data = (const u8 *)RomPtr(RomReadU32(imagesOff + j * 8));
            newImages[j].size = info->images[j].size;
        }
        sOverworldInfos[i] = *info;
        sOverworldInfos[i].images = newImages;
        gObjectEventGraphicsInfoPointers[i] = &sOverworldInfos[i];
    }
}

struct Wallpaper
{
    const u32 *tiles;
    const u32 *tilemap;
    const u16 *palettes;
};

static void PatchWallpapers(u32 romTableOffset, u32 count)
{
    extern struct Wallpaper sWallpapers[];
    if (romTableOffset == 0)
        return;

    for (u32 i = 0; i < count; i++)
    {
        const void *tiles   = RomPtr(RomReadU32(romTableOffset + i * 12));
        const void *tilemap = RomPtr(RomReadU32(romTableOffset + i * 12 + 4));
        const void *pals    = RomPtr(RomReadU32(romTableOffset + i * 12 + 8));
        if (tiles)
            sWallpapers[i].tiles = (const u32 *)tiles;
        if (tilemap)
            sWallpapers[i].tilemap = (const u32 *)tilemap;
        if (pals)
            sWallpapers[i].palettes = (const u16 *)pals;
    }
}

static void PatchPokenav(void)
{
    static const struct { const void **dst; u32 off; } kPatches[] = {
        { (const void **)&gPokenavConditionCancel_Gfx, 0xDC9508 },
        { (const void **)&gPokenavConditionCancel_Pal, 0xDC94C8 },
        { (const void **)&gPokenavCondition_Gfx, 0xDC6548 },
        { (const void **)&gPokenavCondition_Pal, 0xDC6528 },
        { (const void **)&gPokenavCondition_Tilemap, 0xDC6DFC },
        { (const void **)&gPokenavHeader_Gfx, 0xDC7B80 },
        { (const void **)&gPokenavHeader_Pal, 0x60EA4C },
        { (const void **)&gPokenavHeader_Tilemap, 0xDC7D84 },
        { (const void **)&gPokenavLeftHeaderBeauty_Gfx, 0xDC7FA0 },
        { (const void **)&gPokenavLeftHeaderCondition_Gfx, 0xDC8208 },
        { (const void **)&gPokenavLeftHeaderCool_Gfx, 0xDC8E64 },
        { (const void **)&gPokenavLeftHeaderCute_Gfx, 0xDC838C },
        { (const void **)&gPokenavLeftHeaderHoennMap_Gfx, 0xDC87F8 },
        { (const void **)&gPokenavLeftHeaderMainMenu_Gfx, 0xDC84AC },
        { (const void **)&gPokenavLeftHeaderMatchCall_Gfx, 0xDC84AC },
        { (const void **)&gPokenavLeftHeaderParty_Gfx, 0xDC8F64 },
        { (const void **)&gPokenavLeftHeaderRibbons_Gfx, 0xDC8AA4 },
        { (const void **)&gPokenavLeftHeaderSearch_Gfx, 0xDC8C14 },
        { (const void **)&gPokenavLeftHeaderSmart_Gfx, 0xDC80DC },
        { (const void **)&gPokenavLeftHeaderTough_Gfx, 0xDC8D50 },
        { (const void **)&gPokenavLeftHeader_Pal, 0xDC7AC0 },
        { (const void **)&gPokenavMessageBox_Gfx, 0xDC90E0 },
        { (const void **)&gPokenavMessageBox_Pal, 0xDC90C0 },
        { (const void **)&gPokenavMessageBox_Tilemap, 0xDC9130 },
        { (const void **)&gPokenavOptions_Gfx, 0xDC70B8 },
        { (const void **)&gPokenavOptions_Pal, 0xDC7AC0 },
        { (const void **)&gPokenavOptions_Tilemap, 0xDC7070 },
        { (const void **)&gPokenavRibbonsSummaryBg_Gfx, 0xDDE030 },
        { (const void **)&gPokenavRibbonsSummaryBg_Pal, 0xDDE010 },
        { (const void **)&gPokenavRibbonsSummaryBg_Tilemap, 0xDDE12C },
    };
    for (u32 i = 0; i < ARRAY_COUNT(kPatches); i++)
        *kPatches[i].dst = sRomData + kPatches[i].off;

    extern struct CompressedSpriteSheet sMenuLeftHeaderSpriteSheet;
    sMenuLeftHeaderSpriteSheet.data = gPokenavLeftHeaderHoennMap_Gfx;

    extern struct CompressedSpriteSheet sMenuLeftHeaderSpriteSheets[];
    sMenuLeftHeaderSpriteSheets[0].data = gPokenavLeftHeaderMainMenu_Gfx;
    sMenuLeftHeaderSpriteSheets[1].data = gPokenavLeftHeaderCondition_Gfx;
    sMenuLeftHeaderSpriteSheets[2].data = gPokenavLeftHeaderRibbons_Gfx;
    sMenuLeftHeaderSpriteSheets[3].data = gPokenavLeftHeaderMatchCall_Gfx;
    sMenuLeftHeaderSpriteSheets[4].data = gPokenavLeftHeaderHoennMap_Gfx;
    sMenuLeftHeaderSpriteSheets[5].data = gPokenavLeftHeaderHoennMap_Gfx;

    struct CompressedSpriteSheetNoSize { const u32 *data; u32 tag; };
    extern struct CompressedSpriteSheetNoSize sPokenavSubMenuLeftHeaderSpriteSheets[];
    sPokenavSubMenuLeftHeaderSpriteSheets[0].data = gPokenavLeftHeaderMainMenu_Gfx;
    sPokenavSubMenuLeftHeaderSpriteSheets[1].data = gPokenavLeftHeaderCondition_Gfx;
    sPokenavSubMenuLeftHeaderSpriteSheets[2].data = gPokenavLeftHeaderCool_Gfx;
    sPokenavSubMenuLeftHeaderSpriteSheets[3].data = gPokenavLeftHeaderBeauty_Gfx;
    sPokenavSubMenuLeftHeaderSpriteSheets[4].data = gPokenavLeftHeaderCute_Gfx;
    sPokenavSubMenuLeftHeaderSpriteSheets[5].data = gPokenavLeftHeaderSmart_Gfx;
    sPokenavSubMenuLeftHeaderSpriteSheets[6].data = gPokenavLeftHeaderTough_Gfx;

    extern struct CompressedSpriteSheet sPokenavOptionsSpriteSheets[];
    sPokenavOptionsSpriteSheets[0].data = gPokenavOptions_Gfx;

    extern struct SpritePalette sPokenavOptionsSpritePalettes[];
    sPokenavOptionsSpritePalettes[0].data = &gPokenavOptions_Pal[0x00];
    sPokenavOptionsSpritePalettes[1].data = &gPokenavOptions_Pal[0x10];
    sPokenavOptionsSpritePalettes[2].data = &gPokenavOptions_Pal[0x20];
    sPokenavOptionsSpritePalettes[3].data = &gPokenavOptions_Pal[0x30];
    sPokenavOptionsSpritePalettes[4].data = &gPokenavOptions_Pal[0x40];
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

    /* Trainer & Item tables (BPEE ROM offsets) */
    PatchCompressedSheetTable(gTrainerFrontPicTable, 0x305654, TRAINER_FRONT_COUNT);
    PatchCompressedPaletteTable(gTrainerFrontPicPaletteTable, 0x30593C, TRAINER_FRONT_COUNT);
    PatchCompressedSheetTable(gTrainerBackPicTable, 0x305D4C, TRAINER_BACK_COUNT);
    PatchCompressedPaletteTable(gTrainerBackPicPaletteTable, 0x305D8C, TRAINER_BACK_COUNT);
    PatchItemIconTable(gItemIconTable, 0x614410, ITEM_ICON_COUNT);
    extern const u8 *gMonFootprintTable[];
    PatchCompressedSheetTable(gMonStillFrontPicTable, 0x301418, MON_SPRITE_TABLE_COUNT);
    PatchIconTable(gMonFootprintTable, 0x56E694, NUM_SPECIES);
    PatchObjectEventGraphics(0x505620, NUM_OBJ_EVENT_GFX);
    PatchMapLayouts(0x481DD4, MAP_LAYOUT_COUNT);
    PatchWallpapers(0x5775B8, 16);
    PatchPokenav();
    {
        const u8 *rom = Platform_GetRomData(NULL);
        extern struct SpritePalette gSpritePalette_Pokeball;
        extern void TrainerSee_InitRomGraphics(const u8 *rom);
        extern void FieldSpecials_InitRomGraphics(const u8 *rom);
        extern void FldeffMisc_InitRomGraphics(const u8 *rom);
        extern void FieldEffect_InitRomGraphics(const u8 *rom);
        extern void FieldEffectObjects_InitRomGraphics(const u8 *rom);
        extern void FldeffCut_InitRomGraphics(const u8 *rom);
        extern void Intro_InitRomGraphics(const u8 *rom);
        extern void Intro_InitSpriteTables(void);
        extern void IntroScene_InitRomGraphics(const u8 *rom);
        extern void IntroCreditsGraphics_InitRomGraphics(const u8 *rom);
        gSpritePalette_Pokeball.data = (const u16 *)(rom + 0x5C8ED4);
        TrainerSee_InitRomGraphics(rom);
        FieldSpecials_InitRomGraphics(rom);
        FldeffMisc_InitRomGraphics(rom);
        FieldEffect_InitRomGraphics(rom);
        FieldEffectObjects_InitRomGraphics(rom);
        FldeffCut_InitRomGraphics(rom);
        gIntroCopyright_Pal = (const u16 *)(rom + 0xDC3D54);
        gIntroCopyright_Gfx = (const u32 *)(rom + 0xDC3D74);
        gIntroCopyright_Tilemap = (const u32 *)(rom + 0xDC3FD4);
        Intro_InitRomGraphics(rom);
        IntroScene_InitRomGraphics(rom);
        IntroCreditsGraphics_InitRomGraphics(rom);
        Intro_InitSpriteTables();
    }
}
