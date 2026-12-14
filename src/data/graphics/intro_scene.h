const u16 *gIntroGameFreakTextFade_Pal = NULL; // game freak text blue fade
const u16 *gIntroPlayer_Pal = NULL;
const u16 (*gIntro3Bg_Pal)[16] = NULL;
const u16 *gIntroVolbeat_Pal = NULL;
const u16 *gIntroTorchic_Pal = NULL;
const u16 *gIntroManectric_Pal = NULL;
const u16 *gIntroFlygon_Pal = NULL;

const u32 *gIntroVolbeat_Gfx = NULL;
const u32 *gIntroTorchic_Gfx = NULL;
const u32 *gIntroManectric_Gfx = NULL;
const u32 *gIntroFlygon_Gfx = NULL;
const u32 *gIntroBrendan_Gfx = NULL;
const u32 *gIntroMay_Gfx = NULL;

const u32 *gIntroGroudon_Gfx = NULL;
const u32 *gIntroGroudon_Tilemap = NULL;

const u32 *gIntroKyogre_Gfx = NULL;
const u32 *gIntroKyogre_Tilemap = NULL;

const u32 *gIntroLegendBg_Gfx = NULL; // groudon/kyogre bg
const u32 *gIntroGroudonBg_Tilemap = NULL;
const u32 *gIntroKyogreBg_Tilemap = NULL;

const u32 *gIntroClouds_Gfx = NULL;
const u32 *gIntroCloudsLeft_Tilemap = NULL;
const u32 *gIntroCloudsRight_Tilemap = NULL;
const u32 *gIntroCloudsSun_Tilemap = NULL;

const u32 *gIntroLightning_Gfx = NULL;
const u16 *gIntroLightning_Pal = NULL;

const u32 *gIntroRayquaza_Gfx = NULL;
const u32 *gIntroRayquaza_Tilemap = NULL;

const u32 *gIntroUnused1_Tilemap = NULL;
const u32 *gIntroUnused2_Tilemap = NULL;

const u32 *gIntroRayquazaClouds_Gfx = NULL;
const u32 *gIntroRayquazaClouds_Tilemap = NULL;

const u32 *gIntroBubbles_Gfx = NULL;
const u16 *gIntroBubbles_Pal = NULL;

const u32 *gIntroFlygonSilhouette_Gfx = NULL;
const u32 *gIntroSparkle_Gfx = NULL;

void IntroScene_InitRomGraphics(const u8 *rom)
{
    gIntroGameFreakTextFade_Pal = (const u16 *)(rom + 0xD85C50);
    gIntroPlayer_Pal = (const u16 *)(rom + 0xD85CB0);
    gIntro3Bg_Pal = (const u16 (*)[16])(rom + 0xD85CD0);
    gIntroVolbeat_Pal = (const u16 *)(rom + 0xD85ED0);
    gIntroTorchic_Pal = (const u16 *)(rom + 0xD85EF0);
    gIntroManectric_Pal = (const u16 *)(rom + 0xD85F10);
    gIntroFlygon_Pal = (const u16 *)(rom + 0xD85F30);
    gIntroVolbeat_Gfx = (const u32 *)(rom + 0xD85F50);
    gIntroTorchic_Gfx = (const u32 *)(rom + 0xD86130);
    gIntroManectric_Gfx = (const u32 *)(rom + 0xD86550);
    gIntroFlygon_Gfx = (const u32 *)(rom + 0xD8702C);
    gIntroBrendan_Gfx = (const u32 *)(rom + 0xD87568);
    gIntroMay_Gfx = (const u32 *)(rom + 0xD87CA4);
    gIntroGroudon_Gfx = (const u32 *)(rom + 0xD88494);
    gIntroGroudon_Tilemap = (const u32 *)(rom + 0xD88D40);
    gIntroKyogre_Gfx = (const u32 *)(rom + 0xD89224);
    gIntroKyogre_Tilemap = (const u32 *)(rom + 0xD89ABC);
    gIntroLegendBg_Gfx = (const u32 *)(rom + 0xD89F7C);
    gIntroGroudonBg_Tilemap = (const u32 *)(rom + 0xD8A818);
    gIntroKyogreBg_Tilemap = (const u32 *)(rom + 0xD8A934);
    gIntroClouds_Gfx = (const u32 *)(rom + 0xD8AA54);
    gIntroCloudsLeft_Tilemap = (const u32 *)(rom + 0xD8B180);
    gIntroCloudsRight_Tilemap = (const u32 *)(rom + 0xD8B440);
    gIntroCloudsSun_Tilemap = (const u32 *)(rom + 0xD8B6E8);
    gIntroLightning_Gfx = (const u32 *)(rom + 0xD8B80C);
    gIntroLightning_Pal = (const u16 *)(rom + 0xD8BA54);
    gIntroRayquaza_Gfx = (const u32 *)(rom + 0xD8BA74);
    gIntroRayquaza_Tilemap = (const u32 *)(rom + 0xD8C16C);
    gIntroUnused1_Tilemap = (const u32 *)(rom + 0xD8C374);
    gIntroUnused2_Tilemap = (const u32 *)(rom + 0xD8C5C4);
    gIntroRayquazaClouds_Gfx = (const u32 *)(rom + 0xD8C838);
    gIntroRayquazaClouds_Tilemap = (const u32 *)(rom + 0xD8CCC8);
    gIntroBubbles_Gfx = (const u32 *)(rom + 0xD8CF44);
    gIntroBubbles_Pal = (const u16 *)(rom + 0xD8D110);
    gIntroFlygonSilhouette_Gfx = (const u32 *)(rom + 0xD8D130);
    gIntroSparkle_Gfx = (const u32 *)(rom + 0xD8D208);
}
