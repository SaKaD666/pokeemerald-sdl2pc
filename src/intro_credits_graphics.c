#include "global.h"
#include "malloc.h"
#include "platform/gfx.h"
#include "intro_credits_graphics.h"
#include "palette.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "task.h"
#include "main.h"
#include "graphics.h"
#include "constants/rgb.h"
#include "platform/framedraw.h"

/*
    The graphics here are used by both the second scene of the intro
    and the credit sequence, where the player bikes along a grassy path.

    These graphics are placed in graphics/intro/scene_2 to keep
    all of the intro graphics files together, though it includes
    the related graphics that are used only by the credits.
*/

#define TAG_BICYCLE 1001
#define TAG_BRENDAN 1002
#define TAG_MAY     1003
#define TAG_FLYGON_LATIOS  1004
#define TAG_FLYGON_LATIAS  1005

// Used for the Clouds/Trees/Houses sprites that pass by in the background
#define TAG_MOVING_SCENERY 2000

struct IntroCreditsSpriteMetadata
{
    u8 animNum:4;
    u8 shape:2;
    u8 size:2;
    u8 x;
    u8 y;
    u8 subpriority;
    u16 xOff;
};

static const u16 *sGrass_Pal = NULL;
static const u16 *sGrassSunset_Pal = NULL;
static const u16 *sGrassNight_Pal = NULL;
static const u32 *sGrass_Gfx = NULL;
static const u32 *sGrass_Tilemap = NULL;
static const u16 *sCloudsBg_Pal = NULL;
static const u16 *sCloudsBgSunset_Pal = NULL;
static const u32 *sCloudsBg_Gfx = NULL;
static const u32 *sCloudsBg_Tilemap = NULL;
static const u16 *sClouds_Pal = NULL;
static const u16 *sCloudsSunset_Pal = NULL;
static const u32 *sClouds_Gfx = NULL;
static const u16 *sTrees_Pal = NULL;
static const u16 *sTreesSunset_Pal = NULL;
static const u32 *sTrees_Gfx = NULL;
static const u32 *sTrees_Tilemap = NULL;
static const u16 *sTreesSmall_Pal = NULL;
static const u32 *sTreesSmall_Gfx = NULL;
static const u16 *sHouses_Pal = NULL;
static const u32 *sHouses_Gfx = NULL;
static const u16 *sHouseSilhouette_Pal = NULL;
static const u32 *sHouses_Tilemap = NULL;
static const u32 *sHouseSilhouette_Gfx = NULL;
static const u16 *sBrendanCredits_Pal = NULL;
static const u32 *sBrendanCredits_Gfx = NULL;
static const u16 *sMayCredits_Pal = NULL;
static const u16 sUnused[0xF0]            = {0};
static const u32 *sMayCredits_Gfx = NULL;
static const u32 *sBicycle_Gfx = NULL;
static const u16 *sLatios_Pal = NULL;
static const u32 *sLatios_Gfx = NULL;
static const u16 *sLatias_Pal = NULL;
static const u32 *sLatias_Gfx = NULL;

static void SpriteCB_MovingScenery(struct Sprite *sprite);
static void SpriteCB_Player(struct Sprite *sprite);
static void SpriteCB_Bicycle(struct Sprite *sprite);
static void SpriteCB_FlygonLeftHalf(struct Sprite *sprite);

static const struct SpriteTemplate sSpriteTemplate_MovingScenery =
{
    .tileTag = TAG_MOVING_SCENERY,
    .paletteTag = TAG_NONE,
    .oam = &gDummyOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_MovingScenery
};

static struct CompressedSpriteSheet sSpriteSheet_Clouds[] =
{
    {
        .data = NULL,
        .size = 0x400,
        .tag = TAG_MOVING_SCENERY
    },
    {}
};

static const union AnimCmd sAnim_Cloud_Largest[] =
{
    ANIMCMD_FRAME( 0, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Cloud_Large[] =
{
    ANIMCMD_FRAME(16, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Cloud_Small[] =
{
    ANIMCMD_FRAME(20, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Cloud_Smallest[] =
{
    ANIMCMD_FRAME(22, 30),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Clouds[] =
{
    sAnim_Cloud_Largest,
    sAnim_Cloud_Large,
    sAnim_Cloud_Small,
    sAnim_Cloud_Smallest
};

static const struct IntroCreditsSpriteMetadata sSpriteMetadata_Clouds[] =
{
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 72,
        .y = 32,
        .subpriority = 100,
        .xOff = 0xc00
    },
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 158,
        .y = 32,
        .subpriority = 100,
        .xOff = 0xc00
    },
    {
        .animNum = 1,
        .shape = SPRITE_SHAPE(16x16),
        .size = SPRITE_SIZE(16x16),
        .x = 192,
        .y = 40,
        .subpriority = 101,
        .xOff = 0x800
    },
    {
        .animNum = 1,
        .shape = SPRITE_SHAPE(16x16),
        .size = SPRITE_SIZE(16x16),
        .x = 56,
        .y = 40,
        .subpriority = 101,
        .xOff = 0x800
    },
    {
        .animNum = 2,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .x = 100,
        .y = 44,
        .subpriority = 102,
        .xOff = 0x400
    },
    {
        .animNum = 2,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .x = 152,
        .y = 44,
        .subpriority = 102,
        .xOff = 0x400
    },
    {
        .animNum = 3,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .x = 8,
        .y = 46,
        .subpriority = 103,
        .xOff = 0x100
    },
    {
        .animNum = 3,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .x = 56,
        .y = 46,
        .subpriority = 103,
        .xOff = 0x100
    },
    {
        .animNum = 3,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .x = 240,
        .y = 46,
        .subpriority = 103,
        .xOff = 0x100
    },
};

static struct CompressedSpriteSheet sSpriteSheet_TreesSmall[] =
{
    {
        .data = NULL,
        .size = 0x400,
        .tag = TAG_MOVING_SCENERY
    },
    {}
};

static const union AnimCmd sAnim_Trees_0[] =
{
    ANIMCMD_FRAME( 0, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Trees_1[] =
{
    ANIMCMD_FRAME(16, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Trees_2[] =
{
    ANIMCMD_FRAME(24, 30),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Trees[] =
{
    sAnim_Trees_0,
    sAnim_Trees_1,
    sAnim_Trees_2
};

static const struct IntroCreditsSpriteMetadata sSpriteMetadata_Trees[] =
{
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 16,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x2000,
    },
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 80,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x2000,
    },
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 144,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x2000,
    },
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 208,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x2000,
    },
    {
        .animNum = 1,
        .shape = SPRITE_SHAPE(16x32),
        .size = SPRITE_SIZE(16x32),
        .x = 40,
        .y = 88,
        .subpriority = 101,
        .xOff = 0x1000,
    },
    {
        .animNum = 1,
        .shape = SPRITE_SHAPE(16x32),
        .size = SPRITE_SIZE(16x32),
        .x = 104,
        .y = 88,
        .subpriority = 101,
        .xOff = 0x1000,
    },
    {
        .animNum = 1,
        .shape = SPRITE_SHAPE(16x32),
        .size = SPRITE_SIZE(16x32),
        .x = 168,
        .y = 88,
        .subpriority = 101,
        .xOff = 0x1000,
    },
    {
        .animNum = 1,
        .shape = SPRITE_SHAPE(16x32),
        .size = SPRITE_SIZE(16x32),
        .x = 232,
        .y = 88,
        .subpriority = 101,
        .xOff = 0x1000,
    },
    {
        .animNum = 2,
        .shape = SPRITE_SHAPE(16x32),
        .size = SPRITE_SIZE(16x32),
        .x = 56,
        .y = 88,
        .subpriority = 102,
        .xOff = 0x800,
    },
    {
        .animNum = 2,
        .shape = SPRITE_SHAPE(16x32),
        .size = SPRITE_SIZE(16x32),
        .x = 120,
        .y = 88,
        .subpriority = 102,
        .xOff = 0x800,
    },
    {
        .animNum = 2,
        .shape = SPRITE_SHAPE(16x32),
        .size = SPRITE_SIZE(16x32),
        .x = 184,
        .y = 88,
        .subpriority = 102,
        .xOff = 0x800,
    },
    {
        .animNum = 2,
        .shape = SPRITE_SHAPE(16x32),
        .size = SPRITE_SIZE(16x32),
        .x = 248,
        .y = 88,
        .subpriority = 102,
        .xOff = 0x800,
    }
};

static struct CompressedSpriteSheet sSpriteSheet_HouseSilhouette[] =
{
    {
        .data = NULL,
        .size = 0x400,
        .tag = TAG_MOVING_SCENERY
    },
    {}
};

static const union AnimCmd sAnim_HouseSilhouette[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_HouseSilhouette[] =
{
    sAnim_HouseSilhouette
};

static const struct IntroCreditsSpriteMetadata sSpriteMetadata_HouseSilhouette[] =
{
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 24,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x1000,
    },
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 64,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x1000,
    },
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 104,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x1000,
    },
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 144,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x1000,
    },
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 184,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x1000,
    },
    {
        .animNum = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .x = 224,
        .y = 88,
        .subpriority = 100,
        .xOff = 0x1000,
    }
};

static const struct OamData sOamData_Player =
{
    .y = DISPLAY_HEIGHT,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 1
};

static const union AnimCmd sAnim_Player[] =
{
    ANIMCMD_FRAME(  0, 8),
    ANIMCMD_FRAME( 64, 8),
    ANIMCMD_FRAME(128, 8),
    ANIMCMD_FRAME(192, 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sAnims_Player[] =
{
    sAnim_Player
};

static const struct SpriteTemplate sSpriteTemplate_Brendan =
{
    .tileTag = TAG_BRENDAN,
    .paletteTag = TAG_BRENDAN,
    .oam = &sOamData_Player,
    .anims = sAnims_Player,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Player
};

static const struct SpriteTemplate sSpriteTemplate_May =
{
    .tileTag = TAG_MAY,
    .paletteTag = TAG_MAY,
    .oam = &sOamData_Player,
    .anims = sAnims_Player,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Player
};

static const struct OamData sOamData_Bicycle =
{
    .y = DISPLAY_HEIGHT,
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .priority = 1
};

static const union AnimCmd sAnim_Bicycle[] =
{
    ANIMCMD_FRAME(  0, 8),
    ANIMCMD_FRAME( 32, 8),
    ANIMCMD_FRAME( 64, 8),
    ANIMCMD_FRAME( 96, 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sAnims_Bicycle[] =
{
    sAnim_Bicycle
};

static const struct SpriteTemplate sSpriteTemplate_BrendanBicycle =
{
    .tileTag = TAG_BICYCLE,
    .paletteTag = TAG_BRENDAN,
    .oam = &sOamData_Bicycle,
    .anims = sAnims_Bicycle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Bicycle
};

static const struct SpriteTemplate sSpriteTemplate_MayBicycle =
{
    .tileTag = TAG_BICYCLE,
    .paletteTag = TAG_MAY,
    .oam = &sOamData_Bicycle,
    .anims = sAnims_Bicycle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Bicycle
};

static const struct OamData sOamData_Flygon =
{
    .y = DISPLAY_HEIGHT,
    .shape = SPRITE_SHAPE(64x64),
    .size = SPRITE_SIZE(64x64),
    .priority = 1
};

static const union AnimCmd sAnim_FlygonLeft[] =
{
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_END
};

static const union AnimCmd sAnim_FlygonRight[] =
{
    ANIMCMD_FRAME(64, 16),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Flygon[] =
{
    sAnim_FlygonLeft,
    sAnim_FlygonRight
};

static const struct SpriteTemplate sSpriteTemplate_FlygonLatios =
{
    .tileTag = TAG_FLYGON_LATIOS,
    .paletteTag = TAG_FLYGON_LATIOS,
    .oam = &sOamData_Flygon,
    .anims = sAnims_Flygon,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_FlygonLeftHalf
};

static const struct SpriteTemplate sSpriteTemplate_FlygonLatias =
{
    .tileTag = TAG_FLYGON_LATIAS,
    .paletteTag = TAG_FLYGON_LATIAS,
    .oam = &sOamData_Flygon,
    .anims = sAnims_Flygon,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_FlygonLeftHalf
};

struct CompressedSpriteSheet gSpriteSheet_IntroBrendan[] =
{
    {
        .data = NULL,
        .size = 0x2000,
        .tag = TAG_BRENDAN
    },
    {}
};

struct CompressedSpriteSheet gSpriteSheet_IntroMay[] =
{
    {
        .data = NULL,
        .size = 0x2000,
        .tag = TAG_MAY
    },
    {}
};

struct CompressedSpriteSheet gSpriteSheet_IntroBicycle[] =
{
    {
        .data = NULL,
        .size = 0x1000,
        .tag = TAG_BICYCLE
    },
    {}
};

// In RS these were Latios/Latias. In Emerald both are replaced with Flygon and now only 1 is used
static struct CompressedSpriteSheet sSpriteSheet_IntroFlygon_Unused[] =
{
    {
        .data = NULL,
        .size = 0x1000,
        .tag = TAG_FLYGON_LATIOS
    },
    {}
};

struct CompressedSpriteSheet gSpriteSheet_IntroFlygon[] =
{
    {
        .data = NULL,
        .size = 0x1000,
        .tag = TAG_FLYGON_LATIAS
    },
    {}
};

struct SpritePalette gSpritePalettes_IntroPlayerFlygon[] =
{
    { .data = NULL, .tag = TAG_BRENDAN },
    { .data = NULL, .tag = TAG_MAY },
    { .data = NULL, .tag = TAG_FLYGON_LATIOS },
    { .data = NULL, .tag = TAG_FLYGON_LATIAS },
    {}
};

struct CompressedSpriteSheet gSpriteSheet_CreditsBrendan[] =
{
    {
        .data = NULL,
        .size = 0x3800,
        .tag = TAG_BRENDAN
    },
    {}
};

struct CompressedSpriteSheet gSpriteSheet_CreditsMay[] =
{
    {
        .data = NULL,
        .size = 0x3800,
        .tag = TAG_MAY
    },
    {}
};

struct CompressedSpriteSheet gSpriteSheet_CreditsBicycle[] =
{
    {
        .data = NULL,
        .size = 0x1000,
        .tag = TAG_BICYCLE
    },
    {}
};

// Unused
static struct CompressedSpriteSheet sSpriteSheet_Latios[] =
{
    {
        .data = NULL,
        .size = 0x1000,
        .tag = TAG_FLYGON_LATIOS
    },
    {}
};

// Unused
static struct CompressedSpriteSheet sSpriteSheet_Latias[] =
{
    {
        .data = NULL,
        .size = 0x1000,
        .tag = TAG_FLYGON_LATIAS
    },
    {}
};

struct SpritePalette gSpritePalettes_Credits[] =
{
    { .data = NULL, .tag = TAG_BRENDAN },
    { .data = NULL,     .tag = TAG_MAY },
    { .data = NULL,         .tag = TAG_FLYGON_LATIOS },
    { .data = NULL,         .tag = TAG_FLYGON_LATIAS },
    {}
};

struct CompressedSpriteSheet gSpriteSheet_CreditsRivalBrendan[] =
{
    {
        .data = NULL,
        .size = 0x2000,
        .tag = TAG_BRENDAN
    },
    {}
};

struct CompressedSpriteSheet gSpriteSheet_CreditsRivalMay[] =
{
    {
        .data = NULL,
        .size = 0x2000,
        .tag = TAG_MAY
    },
    {}
};

EWRAM_DATA u16 gIntroCredits_MovingSceneryVBase = 0;
EWRAM_DATA s16 gIntroCredits_MovingSceneryVOffset = 0;
EWRAM_DATA s16 gIntroCredits_MovingSceneryState = 0;

static void CreateCloudSprites(void);
static void CreateTreeSprites(void);
static void CreateHouseSprites(void);
static void Task_BicycleBgAnimation(u8);

#ifdef PLATFORM_SDL2
static GfxHandle sIntroCreditsTiles[4];
static GfxHandle sIntroCreditsMaps[4];

static void DestroyIntroCreditsLayer(u8 bg, GfxHandle keepTileset)
{
    u8 i;
    GfxHandle ts = sIntroCreditsTiles[bg];
    if (ts != GFX_HANDLE_INVALID && ts != keepTileset)
    {
        bool8 shared = FALSE;
        for (i = 0; i < 4; i++)
        {
            if (i != bg && sIntroCreditsTiles[i] == ts)
            {
                shared = TRUE;
                break;
            }
        }
        if (!shared)
            Gfx_DestroyTileSheet(ts);
    }
    sIntroCreditsTiles[bg] = GFX_HANDLE_INVALID;
    if (sIntroCreditsMaps[bg] != GFX_HANDLE_INVALID)
    {
        Gfx_DestroyTilemap(sIntroCreditsMaps[bg]);
        sIntroCreditsMaps[bg] = GFX_HANDLE_INVALID;
    }
}

static GfxHandle CreateIntroCreditsTileSheet(const u32 *tilesGfx)
{
    u32 tilesSize = (*(const u32 *)tilesGfx) >> 8;
    u32 tileCount = (tilesSize + 31u) / 32u;
    void *tilesBuf = Alloc(tilesSize);
    GfxHandle tileset = Gfx_CreateTileSheet(GFX_ARENA_SCENE, tileCount, 4u, NULL);

    if (tileset != GFX_HANDLE_INVALID)
    {
        u8 *ptr = Gfx_GetSheetPtr(tileset);
        if (ptr != NULL)
            memset(ptr, 0, tileCount * 32u);
        if (tilesBuf != NULL)
        {
            LZ77UnCompWram(tilesGfx, tilesBuf);
            Gfx_UpdateTileSheet(tileset, 0, tilesBuf, tilesSize);
        }
    }
    if (tilesBuf != NULL)
        Free(tilesBuf);
    return tileset;
}

static void SetIntroCreditsBgLayerSlice(u8 bg, GfxHandle tileset, const u32 *tilemapGfx, u32 sliceOffset, u8 priority)
{
    u32 mapSize = (*(const u32 *)tilemapGfx) >> 8;
    GfxHandle tilemap;
    struct GfxLayerDesc desc = {0};

    DestroyIntroCreditsLayer(bg, tileset);
    tilemap = Gfx_CreateTilemapBytes(GFX_ARENA_SCENE, BG_SCREEN_SIZE);
    if (tilemap != GFX_HANDLE_INVALID)
    {
        u8 *ptr = Gfx_GetTilemapPtr(tilemap);
        if (ptr != NULL)
            memset(ptr, 0, BG_SCREEN_SIZE);
        if (sliceOffset < mapSize)
        {
            void *mapBuf = Alloc(mapSize);
            if (mapBuf != NULL)
            {
                u32 copyBytes = mapSize - sliceOffset;
                if (copyBytes > BG_SCREEN_SIZE)
                    copyBytes = BG_SCREEN_SIZE;
                LZ77UnCompWram(tilemapGfx, mapBuf);
                Gfx_UpdateTilemap(tilemap, 0, (const u8 *)mapBuf + sliceOffset, copyBytes);
                Free(mapBuf);
            }
        }
    }

    sIntroCreditsTiles[bg] = tileset;
    sIntroCreditsMaps[bg] = tilemap;
    desc.tileset = tileset;
    desc.tilemap = tilemap;
    desc.priority = priority;
    desc.colorMode = 0;
    desc.enabled = TRUE;
    Gfx_SetLayer(bg, &desc);
}

static void SetIntroCreditsBg2And3(const u32 *tilesGfx, const u32 *tilemapGfx)
{
    GfxHandle tileset = CreateIntroCreditsTileSheet(tilesGfx);
    SetIntroCreditsBgLayerSlice(3, tileset, tilemapGfx, 0u, 3);
    SetIntroCreditsBgLayerSlice(2, tileset, tilemapGfx, BG_SCREEN_SIZE, 2);
}
#endif

void LoadIntroPart2Graphics(u8 scenery)
{
#ifdef PLATFORM_SDL2
    SetIntroCreditsBgLayerSlice(1, CreateIntroCreditsTileSheet(sGrass_Gfx), sGrass_Tilemap, 0u, 1);
#else
    Gfx_LoadBgTilesCompressed(1, sGrass_Gfx);
    Gfx_LoadBgTilemapCompressed(15, sGrass_Tilemap);
#endif
    LoadPalette(&sGrass_Pal, BG_PLTT_ID(15), sizeof(sGrass_Pal));
    switch (scenery)
    {
    case 0:
    default:
        // Never reached, only called with an argument of 1
        // Clouds are never used in this part of the intro
#ifdef PLATFORM_SDL2
        SetIntroCreditsBg2And3(sCloudsBg_Gfx, sCloudsBg_Tilemap);
#else
        Gfx_LoadBgTilesCompressed(0, sCloudsBg_Gfx);
        Gfx_LoadBgTilemapCompressed(6, sCloudsBg_Tilemap);
#endif
        LoadPalette(&sCloudsBg_Pal, BG_PLTT_ID(0), sizeof(sCloudsBg_Pal));
        LoadCompressedSpriteSheet(sSpriteSheet_Clouds);
        LoadPalette(&sClouds_Pal, OBJ_PLTT_ID(0), sizeof(sClouds_Pal));
        CreateCloudSprites();
        break;
    case 1:
#ifdef PLATFORM_SDL2
        SetIntroCreditsBg2And3(sTrees_Gfx, sTrees_Tilemap);
#else
        Gfx_LoadBgTilesCompressed(0, sTrees_Gfx);
        Gfx_LoadBgTilemapCompressed(6, sTrees_Tilemap);
#endif
        LoadPalette(&sTrees_Pal, BG_PLTT_ID(0), sizeof(sTrees_Pal));
        LoadCompressedSpriteSheet(sSpriteSheet_TreesSmall);
        LoadPalette(&sTreesSmall_Pal, OBJ_PLTT_ID(0), sizeof(sTreesSmall_Pal));
        CreateTreeSprites();
        break;
    }
    gIntroCredits_MovingSceneryState = INTROCRED_SCENERY_NORMAL;
    gReservedSpritePaletteCount = 8;
}

// Note: This is only called with scenery=1.
void SetIntroPart2BgCnt(u8 scenery)
{
    switch (scenery)
    {
    default:
    case 0:
        SetGpuReg(REG_OFFSET_BG3CNT, BGCNT_PRIORITY(3)
                                   | BGCNT_CHARBASE(0)
                                   | BGCNT_16COLOR
                                   | BGCNT_SCREENBASE(6)
                                   | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(2)
                                   | BGCNT_CHARBASE(0)
                                   | BGCNT_16COLOR
                                   | BGCNT_SCREENBASE(7)
                                   | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1)
                                   | BGCNT_CHARBASE(1)
                                   | BGCNT_16COLOR
                                   | BGCNT_SCREENBASE(15)
                                   | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0
                                    | DISPCNT_OBJ_1D_MAP
                                    | DISPCNT_BG1_ON
                                    | DISPCNT_BG2_ON
                                    | DISPCNT_BG3_ON
                                    | DISPCNT_OBJ_ON);
        break;
    case 1:
        SetGpuReg(REG_OFFSET_BG3CNT, BGCNT_PRIORITY(3)
                                   | BGCNT_CHARBASE(0)
                                   | BGCNT_16COLOR
                                   | BGCNT_SCREENBASE(6)
                                   | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(2)
                                   | BGCNT_CHARBASE(0)
                                   | BGCNT_16COLOR
                                   | BGCNT_SCREENBASE(7)
                                   | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1)
                                   | BGCNT_CHARBASE(1)
                                   | BGCNT_16COLOR
                                   | BGCNT_SCREENBASE(15)
                                   | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0
                                    | DISPCNT_OBJ_1D_MAP
                                    | DISPCNT_BG1_ON
                                    | DISPCNT_BG2_ON
                                    | DISPCNT_BG3_ON
                                    | DISPCNT_OBJ_ON);
        break;
    case 2:
        SetGpuReg(REG_OFFSET_BG3CNT, BGCNT_PRIORITY(3)
                                   | BGCNT_CHARBASE(0)
                                   | BGCNT_16COLOR
                                   | BGCNT_SCREENBASE(6)
                                   | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(2)
                                   | BGCNT_CHARBASE(0)
                                   | BGCNT_16COLOR
                                   | BGCNT_SCREENBASE(7)
                                   | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1)
                                   | BGCNT_CHARBASE(1)
                                   | BGCNT_16COLOR
                                   | BGCNT_SCREENBASE(15)
                                   | BGCNT_TXT256x256);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0
                                    | DISPCNT_OBJ_1D_MAP
                                    | DISPCNT_BG1_ON
                                    | DISPCNT_BG2_ON
                                    | DISPCNT_BG3_ON
                                    | DISPCNT_OBJ_ON);
        break;
    }
}

void LoadCreditsSceneGraphics(u8 scene)
{
#ifdef PLATFORM_SDL2
    SetIntroCreditsBgLayerSlice(1, CreateIntroCreditsTileSheet(sGrass_Gfx), sGrass_Tilemap, 0u, 1);
#else
    Gfx_LoadBgTilesCompressed(1, sGrass_Gfx);
    Gfx_LoadBgTilemapCompressed(15, sGrass_Tilemap);
#endif
    switch (scene)
    {
    case SCENE_OCEAN_MORNING:
    default:
        LoadPalette(&sGrass_Pal, BG_PLTT_ID(15), sizeof(sGrass_Pal));
#ifdef PLATFORM_SDL2
        SetIntroCreditsBg2And3(sCloudsBg_Gfx, sCloudsBg_Tilemap);
#else
        Gfx_LoadBgTilesCompressed(0, sCloudsBg_Gfx);
        Gfx_LoadBgTilemapCompressed(6, sCloudsBg_Tilemap);
#endif
        LoadPalette(&sCloudsBg_Pal, BG_PLTT_ID(0), sizeof(sCloudsBg_Pal));
        LoadCompressedSpriteSheet(sSpriteSheet_Clouds);
#ifndef PLATFORM_SDL2
        LZ77UnCompVram(sClouds_Gfx, (void *)OBJ_VRAM0);
#endif
        LoadPalette(&sClouds_Pal, OBJ_PLTT_ID(0), sizeof(sClouds_Pal));
        CreateCloudSprites();
        break;
    case SCENE_OCEAN_SUNSET:
        LoadPalette(&sGrassSunset_Pal, BG_PLTT_ID(15), sizeof(sGrassSunset_Pal));
#ifdef PLATFORM_SDL2
        SetIntroCreditsBg2And3(sCloudsBg_Gfx, sCloudsBg_Tilemap);
#else
        Gfx_LoadBgTilesCompressed(0, sCloudsBg_Gfx);
        Gfx_LoadBgTilemapCompressed(6, sCloudsBg_Tilemap);
#endif
        LoadPalette(&sCloudsBgSunset_Pal, BG_PLTT_ID(0), sizeof(sCloudsBgSunset_Pal));
        LoadCompressedSpriteSheet(sSpriteSheet_Clouds);
#ifndef PLATFORM_SDL2
        LZ77UnCompVram(sClouds_Gfx, (void *)OBJ_VRAM0);
#endif
        LoadPalette(&sCloudsSunset_Pal, OBJ_PLTT_ID(0), sizeof(sCloudsSunset_Pal));
        CreateCloudSprites();
        break;
    case SCENE_FOREST_RIVAL_ARRIVE:
    case SCENE_FOREST_CATCH_RIVAL:
        LoadPalette(&sGrassSunset_Pal, BG_PLTT_ID(15), sizeof(sGrassSunset_Pal));
#ifdef PLATFORM_SDL2
        SetIntroCreditsBg2And3(sTrees_Gfx, sTrees_Tilemap);
#else
        Gfx_LoadBgTilesCompressed(0, sTrees_Gfx);
        Gfx_LoadBgTilemapCompressed(6, sTrees_Tilemap);
#endif
        LoadPalette(&sTreesSunset_Pal, BG_PLTT_ID(0), sizeof(sTreesSunset_Pal));
        LoadCompressedSpriteSheet(sSpriteSheet_TreesSmall);
        LoadPalette(&sTreesSunset_Pal, OBJ_PLTT_ID(0), sizeof(sTreesSunset_Pal));
        CreateTreeSprites();
        break;
    case SCENE_CITY_NIGHT:
        LoadPalette(&sGrassNight_Pal, BG_PLTT_ID(15), sizeof(sGrassNight_Pal));
#ifdef PLATFORM_SDL2
        SetIntroCreditsBg2And3(sHouses_Gfx, sHouses_Tilemap);
#else
        Gfx_LoadBgTilesCompressed(0, sHouses_Gfx);
        Gfx_LoadBgTilemapCompressed(6, sHouses_Tilemap);
#endif
        LoadPalette(&sHouses_Pal, BG_PLTT_ID(0), sizeof(sHouses_Pal));
        LoadCompressedSpriteSheet(sSpriteSheet_HouseSilhouette);
        LoadPalette(&sHouseSilhouette_Pal, OBJ_PLTT_ID(0), sizeof(sHouseSilhouette_Pal));
        CreateHouseSprites();
        break;
    }
    gReservedSpritePaletteCount = 8;
    gIntroCredits_MovingSceneryState = INTROCRED_SCENERY_NORMAL;
}

void SetCreditsSceneBgCnt(u8 scene)
{
    SetGpuReg(REG_OFFSET_BG3CNT, BGCNT_PRIORITY(3)
                               | BGCNT_CHARBASE(0)
                               | BGCNT_16COLOR
                               | BGCNT_SCREENBASE(6)
                               | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(2)
                               | BGCNT_CHARBASE(0)
                               | BGCNT_16COLOR
                               | BGCNT_SCREENBASE(7)
                               | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1)
                               | BGCNT_CHARBASE(1)
                               | BGCNT_16COLOR
                               | BGCNT_SCREENBASE(15)
                               | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0
                                | DISPCNT_OBJ_1D_MAP
                                | DISPCNT_BG_ALL_ON
                                | DISPCNT_OBJ_ON);
}

#define tMode     data[0] // Can be 0-2, but only != 0 matters. Determines vertical movement for bg2
#define tBg1Speed data[1]
#define tBg1PosHi data[2]
#define tBg1PosLo data[3]
#define tBg2Speed data[4]
#define tBg2PosHi data[5]
#define tBg2PosLo data[6]
#define tBg3Speed data[7]
#define tBg3PosHi data[8]
#define tBg3PosLo data[9]

// Create task that manages the moving backgrounds during the bicycle ride
u8 CreateBicycleBgAnimationTask(u8 mode, u16 bg1Speed, u16 bg2Speed, u16 bg3Speed)
{
    u8 taskId = CreateTask(Task_BicycleBgAnimation, 0);

    gTasks[taskId].tMode = mode;
    gTasks[taskId].tBg1Speed = bg1Speed;
    gTasks[taskId].tBg1PosHi = 0;
    gTasks[taskId].tBg1PosLo = 0;
    gTasks[taskId].tBg2Speed = bg2Speed;
    gTasks[taskId].tBg2PosHi = 0;
    gTasks[taskId].tBg2PosLo = 0;
    gTasks[taskId].tBg3Speed = bg3Speed;
    gTasks[taskId].tBg3PosHi = 8;
    gTasks[taskId].tBg3PosLo = 0;
    Task_BicycleBgAnimation(taskId);
    return taskId;
}

static void Task_BicycleBgAnimation(u8 taskId)
{
    s16 bg1Speed;
    s16 bg2Speed;
    s16 bg3Speed;
    s32 offset;

    // Move BG1
    bg1Speed = gTasks[taskId].tBg1Speed;
    if (bg1Speed != 0)
    {
        offset = (gTasks[taskId].tBg1PosHi << 16) + (u16)gTasks[taskId].tBg1PosLo;
        offset -= (u16)bg1Speed << 4;
        gTasks[taskId].tBg1PosHi = offset >> 16;
        gTasks[taskId].tBg1PosLo = offset;
        SetGpuReg(REG_OFFSET_BG1HOFS, gTasks[taskId].tBg1PosHi);
        SetGpuReg(REG_OFFSET_BG1VOFS, gIntroCredits_MovingSceneryVBase + gIntroCredits_MovingSceneryVOffset);
    }

    // Move BG2
    bg2Speed = gTasks[taskId].tBg2Speed;
    if (bg2Speed != 0)
    {
        offset = (gTasks[taskId].tBg2PosHi << 16) + (u16)gTasks[taskId].tBg2PosLo;
        offset -= (u16)bg2Speed << 4;
        gTasks[taskId].tBg2PosHi = offset >> 16;
        gTasks[taskId].tBg2PosLo = offset;
        SetGpuReg(REG_OFFSET_BG2HOFS, gTasks[taskId].tBg2PosHi);
        if (gTasks[taskId].tMode != 0)
            SetGpuReg(REG_OFFSET_BG2VOFS, gIntroCredits_MovingSceneryVBase + gIntroCredits_MovingSceneryVOffset);
        else
            SetGpuReg(REG_OFFSET_BG2VOFS, gIntroCredits_MovingSceneryVBase);
    }

    // Move BG3
    bg3Speed = gTasks[taskId].tBg3Speed;
    if (bg3Speed != 0)
    {
        offset = (gTasks[taskId].tBg3PosHi << 16) + (u16)gTasks[taskId].tBg3PosLo;
        offset -= (u16)bg3Speed << 4;
        gTasks[taskId].tBg3PosHi = offset >> 16;
        gTasks[taskId].tBg3PosLo = offset;
        SetGpuReg(REG_OFFSET_BG3HOFS, gTasks[taskId].tBg3PosHi);
        SetGpuReg(REG_OFFSET_BG3VOFS, gIntroCredits_MovingSceneryVBase);
    }
}

void CycleSceneryPalette(u8 mode)
{
    u16 x;
    u16 y;
    switch (mode)
    {
        case 0:
        default:
            if (gMain.vblankCounter1 & 3 || gPaletteFade.active)
                break;
            if (gMain.vblankCounter1 & 4)
            {
                x = gPlttBufferUnfaded[BG_PLTT_ID(0) + 9];
                y = gPlttBufferUnfaded[BG_PLTT_ID(0) + 10];
            }
            else
            {
                x = gPlttBufferUnfaded[BG_PLTT_ID(0) + 10];
                y = gPlttBufferUnfaded[BG_PLTT_ID(0) + 9];
            }
            LoadPalette(&x, BG_PLTT_ID(0) + 9, sizeof(x));
            LoadPalette(&y, BG_PLTT_ID(0) + 10, sizeof(y));
            break;
        case 2:
            if (gMain.vblankCounter1 & 3 || gPaletteFade.active)
                break;
            if (gMain.vblankCounter1 & 4)
            {
                x = RGB(7, 9, 15);
                y = RGB(21, 20, 0);
            }
            else
            {
                x = RGB(28, 24, 0);
                y = RGB(7, 9, 15);
            }
            LoadPalette(&x, BG_PLTT_ID(0) + 12, sizeof(x));
            LoadPalette(&y, BG_PLTT_ID(0) + 13, sizeof(y));
            break;
        case 1:
            break;
    }
}

#define tHasVerticalMove data[0]
#define tXOffset         data[1]
#define tXPos            data[2]

static void SpriteCB_MovingScenery(struct Sprite *sprite)
{
    s32 x;
    s16 state = gIntroCredits_MovingSceneryState;

    if (state != INTROCRED_SCENERY_FROZEN)
    {
        switch (state)
        {
        default: // INTROCRED_SCENERY_DESTROY
            DestroySprite(sprite);
            break;
        case INTROCRED_SCENERY_NORMAL:
            x = ((sprite->x << 16) | (u16)sprite->tXPos) + (u16)sprite->tXOffset;
            sprite->x = x >> 16;
            sprite->tXPos = x;
            if (!IsFrameViewGbaSize())
            {
                if (sprite->x > DISPLAY_WIDTH + 16)
                    sprite->x = -32;
            }
            else
            if (sprite->x > 255)
                sprite->x = -32;
            if (sprite->tHasVerticalMove)
                sprite->y2 = -(gIntroCredits_MovingSceneryVBase + gIntroCredits_MovingSceneryVOffset);
            else
                sprite->y2 = -gIntroCredits_MovingSceneryVBase;
            break;
        }
    }
}

static void CreateMovingScenerySprites(bool8 hasVerticalMove, const struct IntroCreditsSpriteMetadata *metadata, const union AnimCmd *const *anims, u8 numSprites)
{
    u8 i;

    for(i = 0; i < numSprites; i++)
    {
        s16 x = metadata[i].x;
        if (!IsFrameViewGbaSize())
            x = (x * DISPLAY_WIDTH) / 256;
        u8 sprite = CreateSprite(&sSpriteTemplate_MovingScenery, x, metadata[i].y, metadata[i].subpriority);
        CalcCenterToCornerVec(&gSprites[sprite], metadata[i].shape, metadata[i].size, ST_OAM_AFFINE_OFF);
        gSprites[sprite].oam.priority = 3;
        gSprites[sprite].oam.shape = metadata[i].shape;
        gSprites[sprite].oam.size = metadata[i].size;
        SetSpritePaletteHandle(&gSprites[sprite], 0);
        gSprites[sprite].anims = anims;
        StartSpriteAnim(&gSprites[sprite], metadata[i].animNum);
        gSprites[sprite].tHasVerticalMove = hasVerticalMove;
        gSprites[sprite].tXOffset = metadata[i].xOff;
        gSprites[sprite].tXPos = 0;
    }
}

#undef tHasVerticalMove
#undef tXOffset
#undef tXPos

static void CreateCloudSprites(void)
{
    CreateMovingScenerySprites(FALSE, sSpriteMetadata_Clouds, sAnims_Clouds, 9);
}

static void CreateTreeSprites(void)
{
    CreateMovingScenerySprites(TRUE, sSpriteMetadata_Trees, sAnims_Trees, 12);
}

static void CreateHouseSprites(void)
{
    CreateMovingScenerySprites(TRUE, sSpriteMetadata_HouseSilhouette, sAnims_HouseSilhouette, 6);
}

static void SpriteCB_Player(struct Sprite *sprite)
{
}

#define sPlayerSpriteId data[0]

static void SpriteCB_Bicycle(struct Sprite *sprite)
{
    sprite->invisible = gSprites[sprite->sPlayerSpriteId].invisible;
    sprite->x = gSprites[sprite->sPlayerSpriteId].x;
    sprite->y = gSprites[sprite->sPlayerSpriteId].y + 8;
    sprite->x2 = gSprites[sprite->sPlayerSpriteId].x2;
    sprite->y2 = gSprites[sprite->sPlayerSpriteId].y2;
}

u8 CreateIntroBrendanSprite(s16 x, s16 y)
{
    u8 playerSpriteId = CreateSprite(&sSpriteTemplate_Brendan, x, y, 2);
    u8 bicycleSpriteId = CreateSprite(&sSpriteTemplate_BrendanBicycle, x, y + 8, 3);
    gSprites[bicycleSpriteId].sPlayerSpriteId = playerSpriteId;
    return playerSpriteId;
}

u8 CreateIntroMaySprite(s16 x, s16 y)
{
    u8 playerSpriteId = CreateSprite(&sSpriteTemplate_May, x, y, 2);
    u8 bicycleSpriteId = CreateSprite(&sSpriteTemplate_MayBicycle, x, y + 8, 3);
    gSprites[bicycleSpriteId].sPlayerSpriteId = playerSpriteId;
    return playerSpriteId;
}

#undef sPlayerSpriteId

static void SpriteCB_FlygonLeftHalf(struct Sprite *sprite)
{
}

#define sLeftSpriteId data[0]

static void SpriteCB_FlygonRightHalf(struct Sprite *sprite)
{
    sprite->invisible = gSprites[sprite->sLeftSpriteId].invisible;
    sprite->y = gSprites[sprite->sLeftSpriteId].y;
    sprite->x2 = gSprites[sprite->sLeftSpriteId].x2;
    sprite->y2 = gSprites[sprite->sLeftSpriteId].y2;
}

// In RS these were for Latios/Latias. In Emerald both are replaced with Flygon and now only 1 is used
static u8 UNUSED CreateIntroFlygonSprite_Unused(s16 x, s16 y)
{
    u8 leftSpriteId = CreateSprite(&sSpriteTemplate_FlygonLatios, x - 32, y, 5);
    u8 rightSpriteId = CreateSprite(&sSpriteTemplate_FlygonLatios, x + 32, y, 6);
    gSprites[rightSpriteId].sLeftSpriteId = leftSpriteId;
    StartSpriteAnim(&gSprites[rightSpriteId], 1);
    gSprites[rightSpriteId].callback = &SpriteCB_FlygonRightHalf;
    return leftSpriteId;
}


u8 CreateIntroFlygonSprite(s16 x, s16 y)
{
    u8 leftSpriteId = CreateSprite(&sSpriteTemplate_FlygonLatias, x - 32, y, 5);
    u8 rightSpriteId = CreateSprite(&sSpriteTemplate_FlygonLatias, x + 32, y, 6);
    gSprites[rightSpriteId].sLeftSpriteId = leftSpriteId;
    StartSpriteAnim(&gSprites[rightSpriteId], 1);
    gSprites[rightSpriteId].callback = &SpriteCB_FlygonRightHalf;
    return leftSpriteId;
}

#undef sLeftSpriteId

void IntroCreditsGraphics_InitRomGraphics(const u8 *rom)
{
    gSpriteSheet_IntroBrendan[0].data = gIntroBrendan_Gfx;
    gSpriteSheet_IntroMay[0].data = gIntroMay_Gfx;
    sSpriteSheet_IntroFlygon_Unused[0].data = gIntroFlygon_Gfx;
    gSpriteSheet_IntroFlygon[0].data = gIntroFlygon_Gfx;
    gSpritePalettes_IntroPlayerFlygon[0].data = gIntroPlayer_Pal;
    gSpritePalettes_IntroPlayerFlygon[1].data = gIntroPlayer_Pal;
    gSpritePalettes_IntroPlayerFlygon[2].data = gIntroFlygon_Pal;
    gSpritePalettes_IntroPlayerFlygon[3].data = gIntroFlygon_Pal;
    sGrass_Pal = (const u16 *)(rom + 0x5F06E0);
    sGrassSunset_Pal = (const u16 *)(rom + 0x5F0700);
    sGrassNight_Pal = (const u16 *)(rom + 0x5F0720);
    sGrass_Gfx = (const u32 *)(rom + 0x5F0740);
    sGrass_Tilemap = (const u32 *)(rom + 0x5F0BC0);
    sCloudsBg_Pal = (const u16 *)(rom + 0x5F0CFC);
    sCloudsBgSunset_Pal = (const u16 *)(rom + 0x5F0D5C);
    sCloudsBg_Gfx = (const u32 *)(rom + 0x5F0DBC);
    sCloudsBg_Tilemap = (const u32 *)(rom + 0x5F1398);
    sClouds_Pal = (const u16 *)(rom + 0x5F1668);
    sCloudsSunset_Pal = (const u16 *)(rom + 0x5F1688);
    sClouds_Gfx = (const u32 *)(rom + 0x5F16A8);
    sTrees_Pal = (const u16 *)(rom + 0x5F17E4);
    sTreesSunset_Pal = (const u16 *)(rom + 0x5F1804);
    sTrees_Gfx = (const u32 *)(rom + 0x5F1824);
    sTrees_Tilemap = (const u32 *)(rom + 0x5F1EAC);
    sTreesSmall_Pal = (const u16 *)(rom + 0x5F21B0);
    sTreesSmall_Gfx = (const u32 *)(rom + 0x5F21D0);
    sHouses_Pal = (const u16 *)(rom + 0x5F231C);
    sHouses_Gfx = (const u32 *)(rom + 0x5F235C);
    sHouseSilhouette_Pal = (const u16 *)(rom + 0x5F2548);
    sHouses_Tilemap = (const u32 *)(rom + 0x5F2568);
    sHouseSilhouette_Gfx = (const u32 *)(rom + 0x5F2814);
    sBrendanCredits_Pal = (const u16 *)(rom + 0x5F2898);
    sBrendanCredits_Gfx = (const u32 *)(rom + 0x5F28B8);
    sMayCredits_Pal = (const u16 *)(rom + 0x5F3470);
    sMayCredits_Gfx = (const u32 *)(rom + 0x5F3670);
    sBicycle_Gfx = (const u32 *)(rom + 0x5F4318);
    sLatios_Pal = (const u16 *)(rom + 0x5F4744);
    sLatios_Gfx = (const u32 *)(rom + 0x5F4764);
    sLatias_Pal = (const u16 *)(rom + 0x5F4C08);
    sLatias_Gfx = (const u32 *)(rom + 0x5F4C28);
    sSpriteSheet_Clouds[2].data = sClouds_Gfx;
    sSpriteSheet_TreesSmall[2].data = sTreesSmall_Gfx;
    sSpriteSheet_HouseSilhouette[2].data = sHouseSilhouette_Gfx;
    gSpriteSheet_IntroBicycle[0].data = sBicycle_Gfx;
    gSpriteSheet_CreditsBrendan[2].data = sBrendanCredits_Gfx;
    gSpriteSheet_CreditsMay[2].data = sMayCredits_Gfx;
    gSpriteSheet_CreditsBicycle[2].data = sBicycle_Gfx;
    sSpriteSheet_Latios[2].data = sLatios_Gfx;
    sSpriteSheet_Latias[2].data = sLatias_Gfx;
    gSpritePalettes_Credits[1].data = sBrendanCredits_Pal;
    gSpritePalettes_Credits[2].data = sMayCredits_Pal;
    gSpritePalettes_Credits[3].data = sLatios_Pal;
    gSpritePalettes_Credits[4].data = sLatias_Pal;
    gSpriteSheet_CreditsRivalBrendan[2].data = sBrendanCredits_Gfx;
    gSpriteSheet_CreditsRivalMay[2].data = sMayCredits_Gfx;
}
