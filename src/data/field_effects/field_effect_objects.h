struct SpritePalette gSpritePalette_GeneralFieldEffect0 = {NULL, FLDEFF_PAL_TAG_GENERAL_0};
struct SpritePalette gSpritePalette_GeneralFieldEffect1 = {NULL, FLDEFF_PAL_TAG_GENERAL_1};

static const union AnimCmd sAnim_Shadow[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_Shadow[] =
{
    sAnim_Shadow,
};

static struct SpriteFrameImage sPicTable_ShadowSmall[] = {
    {NULL, 32},
};

static struct SpriteFrameImage sPicTable_ShadowMedium[] = {
    {NULL, 64},
};

static struct SpriteFrameImage sPicTable_ShadowLarge[] = {
    {NULL, 128},
};

static struct SpriteFrameImage sPicTable_ShadowExtraLarge[] = {
    {NULL, 1024},
};

const struct SpriteTemplate gFieldEffectObjectTemplate_ShadowSmall = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_8x8,
    .anims = sAnimTable_Shadow,
    .images = sPicTable_ShadowSmall,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateShadowFieldEffect,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_ShadowMedium = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_16x8,
    .anims = sAnimTable_Shadow,
    .images = sPicTable_ShadowMedium,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateShadowFieldEffect,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_ShadowLarge = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_32x8,
    .anims = sAnimTable_Shadow,
    .images = sPicTable_ShadowLarge,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateShadowFieldEffect,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_ShadowExtraLarge = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_64x32,
    .anims = sAnimTable_Shadow,
    .images = sPicTable_ShadowExtraLarge,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateShadowFieldEffect,
};

static struct SpriteFrameImage sPicTable_TallGrass[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_TallGrass[] =
{
    ANIMCMD_FRAME(1, 10),
    ANIMCMD_FRAME(2, 10),
    ANIMCMD_FRAME(3, 10),
    ANIMCMD_FRAME(4, 10),
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_TallGrass[] =
{
    sAnim_TallGrass,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_TallGrass = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_TallGrass,
    .images = sPicTable_TallGrass,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateTallGrassFieldEffect,
};

static struct SpriteFrameImage sPicTable_Ripple[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_Ripple[] =
{
    ANIMCMD_FRAME(0, 12),
    ANIMCMD_FRAME(1, 9),
    ANIMCMD_FRAME(2, 9),
    ANIMCMD_FRAME(3, 9),
    ANIMCMD_FRAME(0, 9),
    ANIMCMD_FRAME(1, 9),
    ANIMCMD_FRAME(2, 11),
    ANIMCMD_FRAME(4, 11),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_Ripple[] =
{
    sAnim_Ripple,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_Ripple = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_Ripple,
    .images = sPicTable_Ripple,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = WaitFieldEffectSpriteAnim,
};

static struct SpriteFrameImage sPicTable_Ash[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_Ash[] =
{
    ANIMCMD_FRAME(0, 12),
    ANIMCMD_FRAME(1, 12),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 12),
    ANIMCMD_FRAME(4, 12),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_Ash[] =
{
    sAnim_Ash,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_Ash = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_Ash,
    .images = sPicTable_Ash,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateAshFieldEffect,
};

static struct SpriteFrameImage sPicTable_SurfBlob[] = {
    {NULL, 512},
    {NULL, 512},
    {NULL, 512},
};

static const union AnimCmd sSurfBlobAnim_FaceSouth[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sSurfBlobAnim_FaceNorth[] =
{
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sSurfBlobAnim_FaceWest[] =
{
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sSurfBlobAnim_FaceEast[] =
{
    ANIMCMD_FRAME(2, 1, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_SurfBlob[] =
{
    sSurfBlobAnim_FaceSouth,
    sSurfBlobAnim_FaceNorth,
    sSurfBlobAnim_FaceWest,
    sSurfBlobAnim_FaceEast,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_SurfBlob = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .anims = sAnimTable_SurfBlob,
    .images = sPicTable_SurfBlob,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateSurfBlobFieldEffect,
};

static struct SpriteFrameImage sPicTable_Arrow[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sArrowAnim_South[] =
{
    ANIMCMD_FRAME(3, 32),
    ANIMCMD_FRAME(7, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sArrowAnim_North[] =
{
    ANIMCMD_FRAME(0, 32),
    ANIMCMD_FRAME(4, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sArrowAnim_West[] =
{
    ANIMCMD_FRAME(1, 32),
    ANIMCMD_FRAME(5, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sArrowAnim_East[] =
{
    ANIMCMD_FRAME(2, 32),
    ANIMCMD_FRAME(6, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_Arrow[] =
{
    sArrowAnim_South,
    sArrowAnim_North,
    sArrowAnim_West,
    sArrowAnim_East,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_Arrow = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_Arrow,
    .images = sPicTable_Arrow,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static struct SpriteFrameImage sPicTable_GroundImpactDust[] = {
    {NULL, 64},
    {NULL, 64},
    {NULL, 64},
};

static const union AnimCmd sAnim_GroundImpactDust[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_GroundImpactDust[] =
{
    sAnim_GroundImpactDust,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_GroundImpactDust = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x8,
    .anims = sAnimTable_GroundImpactDust,
    .images = sPicTable_GroundImpactDust,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateJumpImpactEffect,
};

static struct SpriteFrameImage sPicTable_JumpTallGrass[] = {
    {NULL, 64},
    {NULL, 64},
    {NULL, 64},
    {NULL, 64},
};

static const union AnimCmd sAnim_JumpTallGrass[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_JumpTallGrass[] =
{
    sAnim_JumpTallGrass,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_JumpTallGrass = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x8,
    .anims = sAnimTable_JumpTallGrass,
    .images = sPicTable_JumpTallGrass,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateJumpImpactEffect,
};

static struct SpriteFrameImage sPicTable_SandFootprints[] = {
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sSandFootprintsAnim_South[] =
{
    ANIMCMD_FRAME(0, 1, .vFlip = TRUE),
    ANIMCMD_END,
};

static const union AnimCmd sSandFootprintsAnim_North[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

static const union AnimCmd sSandFootprintsAnim_West[] =
{
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END,
};

static const union AnimCmd sSandFootprintsAnim_East[] =
{
    ANIMCMD_FRAME(1, 1, .hFlip = TRUE),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_SandFootprints[] =
{
    sSandFootprintsAnim_South,
    sSandFootprintsAnim_South,
    sSandFootprintsAnim_North,
    sSandFootprintsAnim_West,
    sSandFootprintsAnim_East,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_SandFootprints = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_SandFootprints,
    .images = sPicTable_SandFootprints,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateFootprintsTireTracksFieldEffect,
};

static struct SpriteFrameImage sPicTable_DeepSandFootprints[] = {
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sDeepSandFootprintsAnim_South[] =
{
    ANIMCMD_FRAME(0, 1, .vFlip = TRUE),
    ANIMCMD_END,
};

static const union AnimCmd sDeepSandFootprintsAnim_North[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

static const union AnimCmd sDeepSandFootprintsAnim_West[] =
{
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END,
};

static const union AnimCmd sDeepSandFootprintsAnim_East[] =
{
    ANIMCMD_FRAME(1, 1, .hFlip = TRUE),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_DeepSandFootprints[] =
{
    sDeepSandFootprintsAnim_South,
    sDeepSandFootprintsAnim_South,
    sDeepSandFootprintsAnim_North,
    sDeepSandFootprintsAnim_West,
    sDeepSandFootprintsAnim_East,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_DeepSandFootprints = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_DeepSandFootprints,
    .images = sPicTable_DeepSandFootprints,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateFootprintsTireTracksFieldEffect,
};

static struct SpriteFrameImage sPicTable_BikeTireTracks[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sBikeTireTracksAnim_South[] =
{
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_END,
};

static const union AnimCmd sBikeTireTracksAnim_North[] =
{
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_END,
};

static const union AnimCmd sBikeTireTracksAnim_West[] =
{
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END,
};

static const union AnimCmd sBikeTireTracksAnim_East[] =
{
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END,
};

static const union AnimCmd sBikeTireTracksAnim_SECornerTurn[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

static const union AnimCmd sBikeTireTracksAnim_SWCornerTurn[] =
{
    ANIMCMD_FRAME(0, 1, .hFlip = TRUE),
    ANIMCMD_END,
};

static const union AnimCmd sBikeTireTracksAnim_NWCornerTurn[] =
{
    ANIMCMD_FRAME(3, 1, .hFlip = TRUE),
    ANIMCMD_END,
};

static const union AnimCmd sBikeTireTracksAnim_NECornerTurn[] =
{
    ANIMCMD_FRAME(3, 1),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_BikeTireTracks[] =
{
    sBikeTireTracksAnim_South,
    sBikeTireTracksAnim_South,
    sBikeTireTracksAnim_North,
    sBikeTireTracksAnim_West,
    sBikeTireTracksAnim_East,
    sBikeTireTracksAnim_SECornerTurn,
    sBikeTireTracksAnim_SWCornerTurn,
    sBikeTireTracksAnim_NWCornerTurn,
    sBikeTireTracksAnim_NECornerTurn,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_BikeTireTracks = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_BikeTireTracks,
    .images = sPicTable_BikeTireTracks,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateFootprintsTireTracksFieldEffect,
};

static struct SpriteFrameImage sPicTable_JumpBigSplash[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_JumpBigSplash[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_JumpBigSplash[] =
{
    sAnim_JumpBigSplash,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_JumpBigSplash = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_JumpBigSplash,
    .images = sPicTable_JumpBigSplash,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateJumpImpactEffect,
};

static struct SpriteFrameImage sPicTable_Splash[] = {
    {NULL, 64},
    {NULL, 64},
};

static const union AnimCmd sAnim_Splash_0[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_Splash_1[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_Splash[] =
{
    sAnim_Splash_0,
    sAnim_Splash_1,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_Splash = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x8,
    .anims = sAnimTable_Splash,
    .images = sPicTable_Splash,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateSplashFieldEffect,
};

static struct SpriteFrameImage sPicTable_JumpSmallSplash[] = {
    {NULL, 64},
    {NULL, 64},
    {NULL, 64},
};

static const union AnimCmd sAnim_JumpSmallSplash[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_JumpSmallSplash[] =
{
    sAnim_JumpSmallSplash,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_JumpSmallSplash = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x8,
    .anims = sAnimTable_JumpSmallSplash,
    .images = sPicTable_JumpSmallSplash,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateJumpImpactEffect,
};

static struct SpriteFrameImage sPicTable_LongGrass[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_LongGrass[] =
{
    ANIMCMD_FRAME(1, 3),
    ANIMCMD_FRAME(2, 3),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_LongGrass[] =
{
    sAnim_LongGrass,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_LongGrass = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_LongGrass,
    .images = sPicTable_LongGrass,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateLongGrassFieldEffect,
};

static struct SpriteFrameImage sPicTable_JumpLongGrass[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_JumpLongGrass[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(5, 8),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_JumpLongGrass[] =
{
    sAnim_JumpLongGrass,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_JumpLongGrass = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_JumpLongGrass,
    .images = sPicTable_JumpLongGrass,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateJumpImpactEffect,
};

static struct SpriteFrameImage sPicTable_UnusedGrass[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_UnusedGrass[] =
{
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_FRAME(7, 4),
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_JUMP(7),
};

static const union AnimCmd *const sAnimTable_UnusedGrass[] =
{
    sAnim_UnusedGrass,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_UnusedGrass = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_UnusedGrass,
    .images = sPicTable_UnusedGrass,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = WaitFieldEffectSpriteAnim,
};

static struct SpriteFrameImage sPicTable_UnusedGrass2[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_UnusedGrass2[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_UnusedGrass2[] =
{
    sAnim_UnusedGrass2,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_UnusedGrass2 = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_UnusedGrass2,
    .images = sPicTable_UnusedGrass2,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = WaitFieldEffectSpriteAnim,
};

static struct SpriteFrameImage sPicTable_UnusedSand[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_UnusedSand[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_UnusedSand[] =
{
    sAnim_UnusedSand,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_UnusedSand = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_UnusedSand,
    .images = sPicTable_UnusedSand,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = WaitFieldEffectSpriteAnim,
};

static struct SpriteFrameImage sPicTable_SandPile[] = {
    {NULL, 64},
    {NULL, 64},
    {NULL, 64},
};

static const union AnimCmd sAnim_SandPile[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_SandPile[] =
{
    sAnim_SandPile,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_SandPile = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x8,
    .anims = sAnimTable_SandPile,
    .images = sPicTable_SandPile,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateSandPileFieldEffect,
};

static struct SpriteFrameImage sPicTable_WaterSurfacing[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_WaterSurfacing[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_WaterSurfacing[] =
{
    sAnim_WaterSurfacing,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_WaterSurfacing = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_WaterSurfacing,
    .images = sPicTable_WaterSurfacing,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = WaitFieldEffectSpriteAnim,
};

static const union AffineAnimCmd sAffineAnim_ReflectionDistortion_0[] =
{
    AFFINEANIMCMD_FRAME(0xFF00, 0x100, -128, 0),
    AFFINEANIMCMD_FRAME(0x1, 0x0, 0, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_FRAME(0xFFFF, 0x0, 0, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_FRAME(0xFFFF, 0x0, 0, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_FRAME(0x1, 0x0, 0, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_JUMP(1),
};

static const union AffineAnimCmd sAffineAnim_ReflectionDistortion_1[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, -128, 0),
    AFFINEANIMCMD_FRAME(0xFFFF, 0x0, 0, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_FRAME(0x1, 0x0, 0, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_FRAME(0x1, 0x0, 0, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_FRAME(0xFFFF, 0x0, 0, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_JUMP(1),
};

static const union AffineAnimCmd *const sAffineAnims_ReflectionDistortion[] =
{
    sAffineAnim_ReflectionDistortion_0,
    sAffineAnim_ReflectionDistortion_1,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_ReflectionDistortion = {
    .tileTag = 0x0,
    .paletteTag = TAG_NONE,
    .oam = &gDummyOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffineAnims_ReflectionDistortion,
    .callback = SpriteCallbackDummy,
};

static struct SpriteFrameImage sPicTable_Sparkle[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_Sparkle[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(5, 8),
    ANIMCMD_LOOP(0),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_LOOP(3),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(5, 8),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_Sparkle[] =
{
    sAnim_Sparkle,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_Sparkle = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_Sparkle,
    .images = sPicTable_Sparkle,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = WaitFieldEffectSpriteAnim,
};

static struct SpriteFrameImage sPicTable_TreeDisguise[] = {
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
};

static const union AnimCmd sAnim_TreeDisguise[] =
{
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_TreeDisguiseReveal[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_TreeDisguise[] =
{
    sAnim_TreeDisguise,
    sAnim_TreeDisguiseReveal,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_TreeDisguise = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .anims = sAnimTable_TreeDisguise,
    .images = sPicTable_TreeDisguise,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateDisguiseFieldEffect,
};

static struct SpriteFrameImage sPicTable_MountainDisguise[] = {
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
};

static const union AnimCmd sAnim_MountainDisguise[] =
{
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MountainDisguiseReveal[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_MountainDisguise[] =
{
    sAnim_MountainDisguise,
    sAnim_MountainDisguiseReveal,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_MountainDisguise = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .anims = sAnimTable_MountainDisguise,
    .images = sPicTable_MountainDisguise,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateDisguiseFieldEffect,
};

static struct SpriteFrameImage sPicTable_SandDisguisePlaceholder[] = {
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
};

const struct SpriteTemplate gFieldEffectObjectTemplate_SandDisguisePlaceholder = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .anims = sAnimTable_TreeDisguise,
    .images = sPicTable_SandDisguisePlaceholder,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateDisguiseFieldEffect,
};

static struct SpriteFrameImage sPicTable_Bird[] = {
    {NULL, 512},
};

static const union AnimCmd sAnim_Bird[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_Bird[] =
{
    sAnim_Bird,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_Bird = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .anims = sAnimTable_Bird,
    .images = sPicTable_Bird,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static struct SpriteFrameImage sPicTable_ShortGrass[] = {
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_ShortGrass[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_ShortGrass[] =
{
    sAnim_ShortGrass,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_ShortGrass = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_ShortGrass,
    .images = sPicTable_ShortGrass,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateShortGrassFieldEffect,
};

static struct SpriteFrameImage sPicTable_HotSpringsWater[] = {
    {NULL, 128},
};

static const union AnimCmd sAnim_HotSpringsWater[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_HotSpringsWater[] =
{
    sAnim_HotSpringsWater,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_HotSpringsWater = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_1,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_HotSpringsWater,
    .images = sPicTable_HotSpringsWater,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateHotSpringsWaterFieldEffect,
};

static struct SpriteFrameImage sPicTable_AshPuff[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_AshPuff[] =
{
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_AshPuff[] =
{
    sAnim_AshPuff,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_AshPuff =
{
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_ASH,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_AshPuff,
    .images = sPicTable_AshPuff,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_AshPuff
};

struct SpritePalette gSpritePalette_Ash = {NULL, FLDEFF_PAL_TAG_ASH};

static struct SpriteFrameImage sPicTable_AshLaunch[] = {
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_AshLaunch[] =
{
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_AshLaunch[] =
{
    sAnim_AshLaunch,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_AshLaunch =
{
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_ASH,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_AshLaunch,
    .images = sPicTable_AshLaunch,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_AshLaunch
};

static struct SpriteFrameImage sPicTable_Bubbles[] = {
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
    {NULL, 256},
};

static const union AnimCmd sAnim_Bubbles[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_FRAME(7, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_Bubbles[] =
{
    sAnim_Bubbles,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_Bubbles = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x32,
    .anims = sAnimTable_Bubbles,
    .images = sPicTable_Bubbles,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateBubblesFieldEffect,
};

static struct SpriteFrameImage sPicTable_SmallSparkle[] = {
    {NULL, 128},
    {NULL, 128},
};

static const union AnimCmd sAnim_SmallSparkle[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_SmallSparkle[] =
{
    sAnim_SmallSparkle,
};

const struct SpriteTemplate gFieldEffectObjectTemplate_SmallSparkle = {
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_SMALL_SPARKLE,
    .oam = &gObjectEventBaseOam_16x16,
    .anims = sAnimTable_SmallSparkle,
    .images = sPicTable_SmallSparkle,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateSparkleFieldEffect,
};

struct SpritePalette gSpritePalette_SmallSparkle = {NULL, FLDEFF_PAL_TAG_SMALL_SPARKLE};

static const union AnimCmd sAnim_RayquazaSpotlightEffect[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_RayquazaSpotlightEffect[] = {
    sAnim_RayquazaSpotlightEffect,
};

static struct SpriteFrameImage sPicTable_RayquazaSpotlightEffect[] = {
    overworld_frame(gObjectEventPic_Rayquaza, 4, 4, 0),
};

const struct SpriteTemplate gFieldEffectObjectTemplate_Rayquaza = {
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .anims = sAnimTable_RayquazaSpotlightEffect,
    .images = sPicTable_RayquazaSpotlightEffect,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateRayquazaSpotlightEffect,
};

static const struct SpritePalette sSpritePalette_Unused = {gObjectEventPal_Npc3, FLDEFF_PAL_TAG_UNKNOWN};

void FieldEffectObjects_InitRomGraphics(const u8 *rom)
{
    gSpritePalette_GeneralFieldEffect0.data = (const u16 *)(rom + 0x4F77B8);
    gSpritePalette_GeneralFieldEffect1.data = (const u16 *)(rom + 0x4F77D8);
    sPicTable_ShadowSmall[0].data = rom + 0x4F6858;
    sPicTable_ShadowMedium[0].data = rom + 0x4F6878;
    sPicTable_ShadowLarge[0].data = rom + 0x4F68B8;
    sPicTable_ShadowExtraLarge[0].data = rom + 0x4F6938;
    sPicTable_TallGrass[0].data = rom + 0x4F8738 + 0;
    sPicTable_TallGrass[1].data = rom + 0x4F8738 + 128;
    sPicTable_TallGrass[2].data = rom + 0x4F8738 + 256;
    sPicTable_TallGrass[3].data = rom + 0x4F8738 + 384;
    sPicTable_TallGrass[4].data = rom + 0x4F8738 + 512;
    sPicTable_Ripple[0].data = rom + 0x4F6EB8 + 0;
    sPicTable_Ripple[1].data = rom + 0x4F6EB8 + 128;
    sPicTable_Ripple[2].data = rom + 0x4F6EB8 + 256;
    sPicTable_Ripple[3].data = rom + 0x4F6EB8 + 384;
    sPicTable_Ripple[4].data = rom + 0x4F6EB8 + 512;
    sPicTable_Ash[0].data = rom + 0x4F7138 + 0;
    sPicTable_Ash[1].data = rom + 0x4F7138 + 128;
    sPicTable_Ash[2].data = rom + 0x4F7138 + 256;
    sPicTable_Ash[3].data = rom + 0x4F7138 + 384;
    sPicTable_Ash[4].data = rom + 0x4F7138 + 512;
    sPicTable_SurfBlob[0].data = rom + 0x4F5418 + 0;
    sPicTable_SurfBlob[1].data = rom + 0x4F5418 + 512;
    sPicTable_SurfBlob[2].data = rom + 0x4F5418 + 1024;
    sPicTable_Arrow[0].data = rom + 0x4F73B8 + 0;
    sPicTable_Arrow[1].data = rom + 0x4F73B8 + 128;
    sPicTable_Arrow[2].data = rom + 0x4F73B8 + 256;
    sPicTable_Arrow[3].data = rom + 0x4F73B8 + 384;
    sPicTable_Arrow[4].data = rom + 0x4F73B8 + 512;
    sPicTable_Arrow[5].data = rom + 0x4F73B8 + 640;
    sPicTable_Arrow[6].data = rom + 0x4F73B8 + 768;
    sPicTable_Arrow[7].data = rom + 0x4F73B8 + 896;
    sPicTable_GroundImpactDust[0].data = rom + 0x4F77F8 + 0;
    sPicTable_GroundImpactDust[1].data = rom + 0x4F77F8 + 64;
    sPicTable_GroundImpactDust[2].data = rom + 0x4F77F8 + 128;
    sPicTable_JumpTallGrass[0].data = rom + 0x4F78B8 + 0;
    sPicTable_JumpTallGrass[1].data = rom + 0x4F78B8 + 64;
    sPicTable_JumpTallGrass[2].data = rom + 0x4F78B8 + 128;
    sPicTable_JumpTallGrass[3].data = rom + 0x4F78B8 + 192;
    sPicTable_SandFootprints[0].data = rom + 0x4F8AB8 + 0;
    sPicTable_SandFootprints[1].data = rom + 0x4F8AB8 + 128;
    sPicTable_DeepSandFootprints[0].data = rom + 0x4F8BB8 + 0;
    sPicTable_DeepSandFootprints[1].data = rom + 0x4F8BB8 + 128;
    sPicTable_BikeTireTracks[0].data = rom + 0x4F8CB8 + 0;
    sPicTable_BikeTireTracks[1].data = rom + 0x4F8CB8 + 128;
    sPicTable_BikeTireTracks[2].data = rom + 0x4F8CB8 + 256;
    sPicTable_BikeTireTracks[3].data = rom + 0x4F8CB8 + 384;
    sPicTable_JumpBigSplash[0].data = rom + 0x4F9178 + 0;
    sPicTable_JumpBigSplash[1].data = rom + 0x4F9178 + 128;
    sPicTable_JumpBigSplash[2].data = rom + 0x4F9178 + 256;
    sPicTable_JumpBigSplash[3].data = rom + 0x4F9178 + 384;
    sPicTable_Splash[0].data = rom + 0x4F9378 + 0;
    sPicTable_Splash[1].data = rom + 0x4F9378 + 64;
    sPicTable_JumpSmallSplash[0].data = rom + 0x4F93F8 + 0;
    sPicTable_JumpSmallSplash[1].data = rom + 0x4F93F8 + 64;
    sPicTable_JumpSmallSplash[2].data = rom + 0x4F93F8 + 128;
    sPicTable_LongGrass[0].data = rom + 0x4F8538 + 0;
    sPicTable_LongGrass[1].data = rom + 0x4F8538 + 128;
    sPicTable_LongGrass[2].data = rom + 0x4F8538 + 256;
    sPicTable_LongGrass[3].data = rom + 0x4F8538 + 384;
    sPicTable_JumpLongGrass[0].data = rom + 0x4F7BB8 + 0;
    sPicTable_JumpLongGrass[1].data = rom + 0x4F7BB8 + 128;
    sPicTable_JumpLongGrass[2].data = rom + 0x4F7BB8 + 256;
    sPicTable_JumpLongGrass[3].data = rom + 0x4F7BB8 + 384;
    sPicTable_JumpLongGrass[4].data = rom + 0x4F7BB8 + 512;
    sPicTable_JumpLongGrass[5].data = rom + 0x4F7BB8 + 768;
    sPicTable_UnusedGrass[0].data = rom + 0x4F7BB8 + 768;
    sPicTable_UnusedGrass[1].data = rom + 0x4F7F38 + 0;
    sPicTable_UnusedGrass[2].data = rom + 0x4F7F38 + 128;
    sPicTable_UnusedGrass[3].data = rom + 0x4F7F38 + 256;
    sPicTable_UnusedGrass[4].data = rom + 0x4F7F38 + 384;
    sPicTable_UnusedGrass[5].data = rom + 0x4F7F38 + 512;
    sPicTable_UnusedGrass[6].data = rom + 0x4F7F38 + 640;
    sPicTable_UnusedGrass[7].data = rom + 0x4F7F38 + 768;
    sPicTable_UnusedGrass[8].data = rom + 0x4F7F38 + 896;
    sPicTable_UnusedGrass2[0].data = rom + 0x4F8338 + 0;
    sPicTable_UnusedGrass2[1].data = rom + 0x4F8338 + 128;
    sPicTable_UnusedGrass2[2].data = rom + 0x4F8338 + 256;
    sPicTable_UnusedGrass2[3].data = rom + 0x4F8338 + 384;
    sPicTable_UnusedSand[0].data = rom + 0x4F8EB8 + 0;
    sPicTable_UnusedSand[1].data = rom + 0x4F8EB8 + 128;
    sPicTable_UnusedSand[2].data = rom + 0x4F8EB8 + 256;
    sPicTable_UnusedSand[3].data = rom + 0x4F8EB8 + 384;
    sPicTable_SandPile[0].data = rom + 0x4F90B8 + 0;
    sPicTable_SandPile[1].data = rom + 0x4F90B8 + 64;
    sPicTable_SandPile[2].data = rom + 0x4F90B8 + 128;
    sPicTable_WaterSurfacing[0].data = rom + 0x4F94B8 + 0;
    sPicTable_WaterSurfacing[1].data = rom + 0x4F94B8 + 128;
    sPicTable_WaterSurfacing[2].data = rom + 0x4F94B8 + 256;
    sPicTable_WaterSurfacing[3].data = rom + 0x4F94B8 + 384;
    sPicTable_Sparkle[0].data = rom + 0x4E9B98 + 0;
    sPicTable_Sparkle[1].data = rom + 0x4E9B98 + 128;
    sPicTable_Sparkle[2].data = rom + 0x4E9B98 + 256;
    sPicTable_Sparkle[3].data = rom + 0x4E9B98 + 384;
    sPicTable_Sparkle[4].data = rom + 0x4E9B98 + 512;
    sPicTable_Sparkle[5].data = rom + 0x4E9B98 + 640;
    sPicTable_TreeDisguise[0].data = rom + 0x4F9738 + 0;
    sPicTable_TreeDisguise[1].data = rom + 0x4F9738 + 256;
    sPicTable_TreeDisguise[2].data = rom + 0x4F9738 + 512;
    sPicTable_TreeDisguise[3].data = rom + 0x4F9738 + 768;
    sPicTable_TreeDisguise[4].data = rom + 0x4F9738 + 1024;
    sPicTable_TreeDisguise[5].data = rom + 0x4F9738 + 1280;
    sPicTable_TreeDisguise[6].data = rom + 0x4F9738 + 1536;
    sPicTable_MountainDisguise[0].data = rom + 0x4F9E38 + 0;
    sPicTable_MountainDisguise[1].data = rom + 0x4F9E38 + 256;
    sPicTable_MountainDisguise[2].data = rom + 0x4F9E38 + 512;
    sPicTable_MountainDisguise[3].data = rom + 0x4F9E38 + 768;
    sPicTable_MountainDisguise[4].data = rom + 0x4F9E38 + 1024;
    sPicTable_MountainDisguise[5].data = rom + 0x4F9E38 + 1280;
    sPicTable_MountainDisguise[6].data = rom + 0x4F9E38 + 1536;
    sPicTable_SandDisguisePlaceholder[0].data = rom + 0x4FA538 + 0;
    sPicTable_SandDisguisePlaceholder[1].data = rom + 0x4FA538 + 256;
    sPicTable_SandDisguisePlaceholder[2].data = rom + 0x4FA538 + 512;
    sPicTable_SandDisguisePlaceholder[3].data = rom + 0x4FA538 + 768;
    sPicTable_SandDisguisePlaceholder[4].data = rom + 0x4FA538 + 1024;
    sPicTable_SandDisguisePlaceholder[5].data = rom + 0x4FA538 + 1280;
    sPicTable_SandDisguisePlaceholder[6].data = rom + 0x4FA538 + 1536;
    sPicTable_Bird[0].data = rom + 0x4FBAF8;
    sPicTable_ShortGrass[0].data = rom + 0x4F89B8 + 0;
    sPicTable_ShortGrass[1].data = rom + 0x4F89B8 + 128;
    sPicTable_HotSpringsWater[0].data = rom + 0x4FAC38;
    sPicTable_AshPuff[0].data = rom + 0x4FACD8 + 0;
    sPicTable_AshPuff[1].data = rom + 0x4FACD8 + 128;
    sPicTable_AshPuff[2].data = rom + 0x4FACD8 + 256;
    sPicTable_AshPuff[3].data = rom + 0x4FACD8 + 384;
    sPicTable_AshPuff[4].data = rom + 0x4FACD8 + 512;
    gSpritePalette_Ash.data = (const u16 *)(rom + 0x4FACB8);
    sPicTable_AshLaunch[0].data = rom + 0x4FAF58 + 0;
    sPicTable_AshLaunch[1].data = rom + 0x4FAF58 + 128;
    sPicTable_AshLaunch[2].data = rom + 0x4FAF58 + 256;
    sPicTable_AshLaunch[3].data = rom + 0x4FAF58 + 384;
    sPicTable_AshLaunch[4].data = rom + 0x4FAF58 + 512;
    sPicTable_Bubbles[0].data = rom + 0x4FB1D8 + 0;
    sPicTable_Bubbles[1].data = rom + 0x4FB1D8 + 256;
    sPicTable_Bubbles[2].data = rom + 0x4FB1D8 + 512;
    sPicTable_Bubbles[3].data = rom + 0x4FB1D8 + 768;
    sPicTable_Bubbles[4].data = rom + 0x4FB1D8 + 1024;
    sPicTable_Bubbles[5].data = rom + 0x4FB1D8 + 1280;
    sPicTable_Bubbles[6].data = rom + 0x4FB1D8 + 1536;
    sPicTable_Bubbles[7].data = rom + 0x4FB1D8 + 1792;
    sPicTable_SmallSparkle[0].data = rom + 0x4FB9D8 + 0;
    sPicTable_SmallSparkle[1].data = rom + 0x4FB9D8 + 128;
    gSpritePalette_SmallSparkle.data = (const u16 *)(rom + 0x4FBAD8);
}
