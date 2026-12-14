#include "global.h"
#include "graphics.h"

const u32 gBattleTextboxTiles[] = INCGFX_U32("graphics/battle_interface/textbox.png", ".4bpp.lz");
const u32 gBattleTextboxPalette[] = INCGFX_U32("graphics/battle_interface/textbox.gbapal", ".lz");
const u32 gBattleTextboxTilemap[] = INCGFX_U32("graphics/battle_interface/textbox_map.bin", ".lz");

const u32 gMonStillFrontPic_CircledQuestionMark[] = INCGFX_U32("graphics/pokemon/question_mark/circled/front.png", ".4bpp.lz");
const u32 gMonBackPic_CircledQuestionMark[] = INCGFX_U32("graphics/pokemon/question_mark/circled/back.png", ".4bpp.lz");
const u32 gMonPalette_CircledQuestionMark[] = INCGFX_U32("graphics/pokemon/question_mark/circled/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CircledQuestionMark[] = INCGFX_U32("graphics/pokemon/question_mark/circled/shiny.pal", ".gbapal.lz");

const u32 gUnusedGfx_OldCharmap[] = INCGFX_U32("graphics/unused/old_charmap.png", ".4bpp.lz"); // japanese table and bunch of stuff
const u32 gUnusedTimemap_OldCharmap[] = INCGFX_U32("graphics/unused/old_charmap.bin", ".lz");
const u32 gUnusedPal_OldCharmap[] = INCGFX_U32("graphics/unused/old_charmap.png", ".gbapal.lz");

const u32 gSmokescreenImpactTiles[] = INCGFX_U32("graphics/battle_anims/sprites/smokescreen_impact.png", ".4bpp.lz");
const u32 gSmokescreenImpactPalette[] = INCGFX_U32("graphics/battle_anims/sprites/smokescreen_impact.png", ".gbapal.lz");

#include "data/graphics/pokeballs.h"

const u32 gBlankGfxCompressed[] = INCGFX_U32("graphics/interface/blank.png", ".4bpp.lz");

// Battle anims
const u32 gBattleAnimSpriteGfx_Bubble[] = INCGFX_U32("graphics/battle_anims/sprites/bubble.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Bone[] = INCGFX_U32("graphics/battle_anims/sprites/bone.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_AirWave[] = INCGFX_U32("graphics/battle_anims/sprites/air_wave.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Orb[] = INCGFX_U32("graphics/battle_anims/sprites/orb.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Sword[] = INCGFX_U32("graphics/battle_anims/sprites/sword.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Seed[] = INCGFX_U32("graphics/battle_anims/sprites/seed.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_RainDrops[] = INCGFX_U32("graphics/battle_anims/sprites/rain_drops.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Bone[] = INCGFX_U32("graphics/battle_anims/sprites/bone.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_AirWave[] = INCGFX_U32("graphics/battle_anims/sprites/air_wave.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Orb[] = INCGFX_U32("graphics/battle_anims/sprites/orb.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Sword[] = INCGFX_U32("graphics/battle_anims/sprites/sword.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Seed[] = INCGFX_U32("graphics/battle_anims/sprites/seed.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Needle[] = INCGFX_U32("graphics/battle_anims/sprites/needle.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Needle[] = INCGFX_U32("graphics/battle_anims/sprites/needle.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Explosion6[] = INCGFX_U32("graphics/battle_anims/sprites/explosion_6.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Explosion6[] = INCGFX_U32("graphics/battle_anims/sprites/explosion_6.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PinkOrb[] = INCGFX_U32("graphics/battle_anims/sprites/pink_orb.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PinkOrb[] = INCGFX_U32("graphics/battle_anims/sprites/pink_orb.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_IceCube[] = INCGFX_U32("graphics/battle_anims/sprites/ice_cube.pal", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_IceCube[] = INCGFX_U32("graphics/battle_anims/sprites/ice_cube.4bpp", ".lz");

const u32 gBattleAnimSpriteGfx_Gust[] = INCGFX_U32("graphics/battle_anims/sprites/gust.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Gust[] = INCGFX_U32("graphics/battle_anims/sprites/gust.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Spark2[] = INCGFX_U32("graphics/battle_anims/sprites/spark_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Spark2[] = INCGFX_U32("graphics/battle_anims/sprites/spark_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Orange[] = INCGFX_U32("graphics/battle_anims/sprites/orange.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Orange[] = INCGFX_U32("graphics/battle_anims/sprites/orange.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Spikes[] = INCGFX_U32("graphics/battle_anims/sprites/spikes.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Spikes[] = INCGFX_U32("graphics/battle_anims/sprites/spikes.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_YellowBall[] = INCGFX_U32("graphics/battle_anims/sprites/yellow_ball.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_YellowBall[] = INCGFX_U32("graphics/battle_anims/sprites/yellow_ball.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_TiedBag[] = INCGFX_U32("graphics/battle_anims/sprites/tied_bag.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_TiedBag[] = INCGFX_U32("graphics/battle_anims/sprites/tied_bag.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_BlackSmoke[] = INCGFX_U32("graphics/battle_anims/sprites/black_smoke.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_BlackSmoke[] = INCGFX_U32("graphics/battle_anims/sprites/black_smoke.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_BlackBall[] = INCGFX_U32("graphics/battle_anims/sprites/black_ball.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_BlackBall[] = INCGFX_U32("graphics/battle_anims/sprites/black_ball.pal", ".gbapal.lz");

const u32 gBattleAnimSpritePal_Glass[] = INCGFX_U32("graphics/battle_anims/sprites/glass.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Glass[] = INCGFX_U32("graphics/battle_anims/sprites/glass.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_HornHit[] = INCGFX_U32("graphics/battle_anims/sprites/horn_hit.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_HornHit[] = INCGFX_U32("graphics/battle_anims/sprites/horn_hit.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_BlueShards[] = INCGFX_U32("graphics/battle_anims/sprites/blue_shards.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_BlueShards[] = INCGFX_U32("graphics/battle_anims/sprites/blue_shards.png", ".4bpp.lz");

const u32 gBattleAnimUnusedPal_MusicNotes[] = INCGFX_U32("graphics/battle_anims/unused/music_notes.pal", ".gbapal.lz");
const u32 gBattleAnimUnusedGfx_MusicNotes[] = INCGFX_U32("graphics/battle_anims/unused/music_notes.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_Hit[] = INCGFX_U32("graphics/battle_anims/sprites/hit.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Hit[] = INCGFX_U32("graphics/battle_anims/sprites/hit.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_Hit2[] = INCGFX_U32("graphics/battle_anims/sprites/hit_2.pal", ".gbapal.lz");

const u32 gBattleAnimSpritePal_WavingHand[] = INCGFX_U32("graphics/battle_anims/sprites/waving_hand.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_WavingHand[] = INCGFX_U32("graphics/battle_anims/sprites/waving_hand.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_ClosingEye[] = INCGFX_U32("graphics/battle_anims/sprites/closing_eye.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_ClosingEye[] = INCGFX_U32("graphics/battle_anims/sprites/closing_eye.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_BlueStar[] = INCGFX_U32("graphics/battle_anims/sprites/blue_star.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_BlueStar[] = INCGFX_U32("graphics/battle_anims/sprites/blue_star.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_BubbleBurst[] = INCGFX_U32("graphics/battle_anims/sprites/bubble_burst.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_BubbleBurst[] = INCGFX_U32("graphics/battle_anims/sprites/bubble_burst.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_HitDuplicate[] = INCGFX_U32("graphics/battle_anims/sprites/hit_duplicate.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_HitDuplicate[] = INCGFX_U32("graphics/battle_anims/sprites/hit_duplicate.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_Leer[] = INCGFX_U32("graphics/battle_anims/sprites/leer.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Leer[] = INCGFX_U32("graphics/battle_anims/sprites/leer.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_BlueBurst[] = INCGFX_U32("graphics/battle_anims/sprites/blue_burst.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_BlueBurst[] = INCGFX_U32("graphics/battle_anims/sprites/blue_burst.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_SmallEmber[] = INCGFX_U32("graphics/battle_anims/sprites/small_ember.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SmallEmber[] = INCGFX_U32("graphics/battle_anims/sprites/small_ember.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_GraySmoke[] = INCGFX_U32("graphics/battle_anims/sprites/gray_smoke.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GraySmoke[] = INCGFX_U32("graphics/battle_anims/sprites/gray_smoke.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_Fire[] = INCGFX_U32("graphics/battle_anims/sprites/fire.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Fire[] = INCGFX_U32("graphics/battle_anims/sprites/fire.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_SpinningFire[] = INCGFX_U32("graphics/battle_anims/sprites/spinning_fire.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_FirePlume[] = INCGFX_U32("graphics/battle_anims/sprites/fire_plume.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_Lightning2[] = INCGFX_U32("graphics/battle_anims/sprites/lightning_2.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Lightning2[] = INCGFX_U32("graphics/battle_anims/sprites/lightning_2.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Lightning[] = INCGFX_U32("graphics/battle_anims/sprites/lightning.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_SpinningBall[] = INCGFX_U32("graphics/battle_anims/unused/spinning_ball.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SpinningBall[] = INCGFX_U32("graphics/battle_anims/unused/spinning_ball.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_SpinningBall2[] = INCGFX_U32("graphics/battle_anims/unused/spinning_ball_2.pal", ".gbapal.lz");

// old battle interface data, unused

const u32 gOldBattleInterfaceGfx[] = INCGFX_U32("graphics/unused/obi1.4bpp", ".lz");
const u32 gOldBattleInterfacePal_1_2_3[] = INCGFX_U32("graphics/unused/obi_palpak1.gbapal", ".lz"); // palettes 1-3
const u32 gOldBattleInterfacePal4[] = INCGFX_U32("graphics/unused/old_pal4.pal", ".gbapal.lz"); // 4 is by itself
const u32 gOldBattleInterfacePal_5_6_7[] = INCGFX_U32("graphics/unused/obi_palpak3.gbapal", ".lz"); // palettes 5-7
const u32 gOldBattleInterfaceGfx2[] = INCGFX_U32("graphics/unused/obi2.4bpp", ".lz");
const u32 gOldBattleInterfaceTilemap[] = INCGFX_U32("graphics/unused/old_battle_interface_tilemap.bin", ".lz");

const u32 gBattleAnimSpritePal_ClawSlash2[] = INCGFX_U32("graphics/battle_anims/sprites/claw_slash_2.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_ClawSlash[] = INCGFX_U32("graphics/battle_anims/sprites/claw_slash.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_ClawSlash2[] = INCGFX_U32("graphics/battle_anims/sprites/claw_slash_2.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_ClawSlash[] = INCGFX_U32("graphics/battle_anims/sprites/claw_slash.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Scratch3[] = INCGFX_U32("graphics/battle_anims/sprites/scratch_3.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Scratch2[] = INCGFX_U32("graphics/battle_anims/sprites/scratch_2.png", ".4bpp.lz");

const u32 gUnusedHpBar_Gfx[] = INCGFX_U32("graphics/battle_interface/hpbar_unused.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_BubbleBurst2[] = INCGFX_U32("graphics/battle_anims/sprites/bubble_burst_2.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_BubbleBurst2[] = INCGFX_U32("graphics/battle_anims/sprites/bubble_burst_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_IceChunk[] = INCGFX_U32("graphics/battle_anims/sprites/ice_chunk.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_IceChunk[] = INCGFX_U32("graphics/battle_anims/sprites/ice_chunk.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_Glass2[] = INCGFX_U32("graphics/battle_anims/sprites/glass_2.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Glass2[] = INCGFX_U32("graphics/battle_anims/sprites/glass_2.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_PinkHeart2[] = INCGFX_U32("graphics/battle_anims/sprites/pink_heart_2.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_PinkHeart2[] = INCGFX_U32("graphics/battle_anims/sprites/pink_heart_2.png", ".4bpp.lz");

const u32 gBattleInterfaceGfx_UnusedWindow1[] = INCGFX_U32("graphics/battle_interface/unused_window.png", ".4bpp.lz");
const u32 gBattleInterfacePal_UnusedWindow1[] = INCGFX_U32("graphics/battle_interface/unused_window.png", ".gbapal.lz");

const u32 gBattleInterfaceGfx_BattleBar[] = INCGFX_U32("graphics/battle_interface/battle_bar.4bpp", ".lz");

const u32 gBattleAnimSpriteGfx_SapDrip[] = INCGFX_U32("graphics/battle_anims/sprites/sap_drip.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SapDrip[] = INCGFX_U32("graphics/battle_anims/sprites/sap_drip.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_SapDrip2[] = INCGFX_U32("graphics/battle_anims/sprites/sap_drip_2.pal", ".gbapal.lz");

const u32 gBattleInterfaceGfx_UnusedWindow2[] = INCGFX_U32("graphics/battle_interface/unused_window2.png", ".4bpp.lz");
const u32 gBattleInterfaceGfx_UnusedWindow2Bar[] = INCGFX_U32("graphics/battle_interface/unused_window2bar.png", ".4bpp.lz", "-num_tiles 5 -Wnum_tiles");

const u32 gBattleAnimSpriteGfx_Sparkle1[] = INCGFX_U32("graphics/battle_anims/sprites/sparkle_1.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Sparkle1[] = INCGFX_U32("graphics/battle_anims/sprites/sparkle_1.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_Sparkle2[] = INCGFX_U32("graphics/battle_anims/sprites/sparkle_2.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_HumanoidFoot[] = INCGFX_U32("graphics/battle_anims/sprites/humanoid_foot.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_HumanoidFoot[] = INCGFX_U32("graphics/battle_anims/sprites/humanoid_foot.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_MonsterFoot[] = INCGFX_U32("graphics/battle_anims/sprites/monster_foot.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_HumanoidHand[] = INCGFX_U32("graphics/battle_anims/sprites/humanoid_hand.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_LineSketch[] = INCGFX_U32("graphics/battle_anims/unused/line_sketch.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_LineSketch[] = INCGFX_U32("graphics/battle_anims/unused/line_sketch.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_YellowUnk[] = INCGFX_U32("graphics/battle_anims/sprites/yellow_unk.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_YellowUnk[] = INCGFX_U32("graphics/battle_anims/sprites/yellow_unk.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SlamHit[] = INCGFX_U32("graphics/battle_anims/sprites/slam_hit.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SlamHit[] = INCGFX_U32("graphics/battle_anims/sprites/slam_hit.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_RedFist[] = INCGFX_U32("graphics/battle_anims/sprites/red_fist.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Ring[] = INCGFX_U32("graphics/battle_anims/sprites/ring.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Ring[] = INCGFX_U32("graphics/battle_anims/sprites/ring.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Rocks[] = INCGFX_U32("graphics/battle_anims/sprites/rocks.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Rocks[] = INCGFX_U32("graphics/battle_anims/sprites/rocks.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Z[] = INCGFX_U32("graphics/battle_anims/sprites/z.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Z[] = INCGFX_U32("graphics/battle_anims/sprites/z.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_YellowUnk2[] = INCGFX_U32("graphics/battle_anims/sprites/yellow_unk_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_YellowUnk2[] = INCGFX_U32("graphics/battle_anims/sprites/yellow_unk_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_AirSlash[] = INCGFX_U32("graphics/battle_anims/sprites/air_slash.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_AirSlash[] = INCGFX_U32("graphics/battle_anims/sprites/air_slash.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SpinningGreenOrbs[] = INCGFX_U32("graphics/battle_anims/sprites/spinning_green_orbs.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SpinningGreenOrbs[] = INCGFX_U32("graphics/battle_anims/sprites/spinning_green_orbs.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Leaf[] = INCGFX_U32("graphics/battle_anims/sprites/leaf.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Leaf[] = INCGFX_U32("graphics/battle_anims/sprites/leaf.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MetronomeSmallHand[] = INCGFX_U32("graphics/battle_anims/unused/metronome_hand_small.png", ".4bpp.lz"); // unused, was for metronome at one point

const u32 gBattleAnimSpritePal_Clapping[] = INCGFX_U32("graphics/battle_anims/sprites/clapping.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PoisonPowder[] = INCGFX_U32("graphics/battle_anims/sprites/poison_powder.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PoisonPowder[] = INCGFX_U32("graphics/battle_anims/sprites/poison_powder.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_BrownTriangle[] = INCGFX_U32("graphics/battle_anims/sprites/brown_triangle.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_BrownTriangle[] = INCGFX_U32("graphics/battle_anims/sprites/brown_triangle.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Sparkle3[] = INCGFX_U32("graphics/battle_anims/sprites/sparkle_3.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Sparkle3[] = INCGFX_U32("graphics/battle_anims/sprites/sparkle_3.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Sparkle4[] = INCGFX_U32("graphics/battle_anims/sprites/sparkle_4.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_MusicNotes[] = INCGFX_U32("graphics/battle_anims/sprites/music_notes.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MusicNotes[] = INCGFX_U32("graphics/battle_anims/sprites/music_notes.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Duck[] = INCGFX_U32("graphics/battle_anims/sprites/duck.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Duck[] = INCGFX_U32("graphics/battle_anims/sprites/duck.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Alert[] = INCGFX_U32("graphics/battle_anims/sprites/alert.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Alert[] = INCGFX_U32("graphics/battle_anims/sprites/alert.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Shock4[] = INCGFX_U32("graphics/battle_anims/sprites/shock_4.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Shock4[] = INCGFX_U32("graphics/battle_anims/sprites/shock_4.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Shock[] = INCGFX_U32("graphics/battle_anims/sprites/shock.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Bell2[] = INCGFX_U32("graphics/battle_anims/sprites/bell_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Bell2[] = INCGFX_U32("graphics/battle_anims/sprites/bell_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PinkGlove[] = INCGFX_U32("graphics/battle_anims/sprites/pink_glove.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PinkGlove[] = INCGFX_U32("graphics/battle_anims/sprites/pink_glove.png", ".gbapal.lz");

const u16 gBattleAnimUnused_Unknown1[] = INCBIN_U16("graphics/battle_anims/unused/unknown_1.bin");
const u16 gBattleAnimUnused_Unknown2[] = INCBIN_U16("graphics/battle_anims/unused/unknown_2.bin");
const u16 gBattleAnimUnused_Unknown3[] = INCBIN_U16("graphics/battle_anims/unused/unknown_3.bin");

const u32 gBattleAnimUnusedGfx_LineSketch2[] = INCGFX_U32("graphics/battle_anims/unused/line_sketch_2.png", ".8bpp.lz");
const u32 gBattleAnimUnusedPal_LineSketch2[] = INCGFX_U32("graphics/battle_anims/unused/line_sketch_2.pal", ".gbapal.lz");
const u32 gBattleAnimUnusedTilemap_LineSketch2[] = INCGFX_U32("graphics/battle_anims/unused/line_sketch_2.bin", ".lz");

const u32 gBattleAnimSpriteGfx_BlueLines[] = INCGFX_U32("graphics/battle_anims/sprites/blue_lines.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_BlueLines[] = INCGFX_U32("graphics/battle_anims/sprites/blue_lines.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_Impact3[] = INCGFX_U32("graphics/battle_anims/sprites/impact_3.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Impact2[] = INCGFX_U32("graphics/battle_anims/sprites/impact_2.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Reticle[] = INCGFX_U32("graphics/battle_anims/sprites/reticle.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Breath[] = INCGFX_U32("graphics/battle_anims/sprites/breath.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Snowball[] = INCGFX_U32("graphics/battle_anims/sprites/snowball.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Vine[] = INCGFX_U32("graphics/battle_anims/sprites/vine.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Sword2[] = INCGFX_U32("graphics/battle_anims/sprites/sword_2.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_RedTube[] = INCGFX_U32("graphics/battle_anims/sprites/red_tube.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Amnesia[] = INCGFX_U32("graphics/battle_anims/sprites/amnesia.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_String2[] = INCGFX_U32("graphics/battle_anims/sprites/string_2.png", ".gbapal.lz");

const u32 gBattleAnimUnused_Unknown4[] = INCGFX_U32("graphics/battle_anims/unused/unknown_4.bin", ".lz");

const u32 gBattleAnimSpritePal_Pencil2[] = INCGFX_U32("graphics/battle_anims/sprites/pencil_2.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Petal[] = INCGFX_U32("graphics/battle_anims/sprites/petal.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_BentSpoon[] = INCGFX_U32("graphics/battle_anims/sprites/bent_spoon.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_Coin[] = INCGFX_U32("graphics/battle_anims/sprites/coin.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_CrackedEgg[] = INCGFX_U32("graphics/battle_anims/sprites/cracked_egg.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_FreshEgg[] = INCGFX_U32("graphics/battle_anims/sprites/fresh_egg.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Impact3[] = INCGFX_U32("graphics/battle_anims/sprites/impact_3.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Impact2[] = INCGFX_U32("graphics/battle_anims/sprites/impact_2.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Reticle[] = INCGFX_U32("graphics/battle_anims/sprites/reticle.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Breath[] = INCGFX_U32("graphics/battle_anims/sprites/breath.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Snowball[] = INCGFX_U32("graphics/battle_anims/sprites/snowball.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Vine[] = INCGFX_U32("graphics/battle_anims/sprites/vine.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Sword2[] = INCGFX_U32("graphics/battle_anims/sprites/sword_2.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Clapping[] = INCGFX_U32("graphics/battle_anims/sprites/clapping.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_RedTube[] = INCGFX_U32("graphics/battle_anims/sprites/red_tube.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Amnesia[] = INCGFX_U32("graphics/battle_anims/sprites/amnesia.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_String2[] = INCGFX_U32("graphics/battle_anims/sprites/string_2.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Pencil2[] = INCGFX_U32("graphics/battle_anims/sprites/pencil_2.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Petal[] = INCGFX_U32("graphics/battle_anims/sprites/petal.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_BentSpoon[] = INCGFX_U32("graphics/battle_anims/sprites/bent_spoon.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Web[] = INCGFX_U32("graphics/battle_anims/sprites/web.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Coin[] = INCGFX_U32("graphics/battle_anims/sprites/coin.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_CrackedEgg[] = INCGFX_U32("graphics/battle_anims/sprites/cracked_egg.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_HatchedEgg[] = INCGFX_U32("graphics/battle_anims/sprites/hatched_egg.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_FreshEgg[] = INCGFX_U32("graphics/battle_anims/sprites/fresh_egg.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Fangs[] = INCGFX_U32("graphics/battle_anims/sprites/fangs.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Fangs[] = INCGFX_U32("graphics/battle_anims/sprites/fangs.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Explosion2[] = INCGFX_U32("graphics/battle_anims/sprites/explosion_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Explosion2[] = INCGFX_U32("graphics/battle_anims/sprites/explosion_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Explosion3[] = INCGFX_U32("graphics/battle_anims/sprites/explosion_3.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_WaterDroplet[] = INCGFX_U32("graphics/battle_anims/sprites/water_droplet.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_WaterDroplet[] = INCGFX_U32("graphics/battle_anims/sprites/water_droplet.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_WaterDroplet2[] = INCGFX_U32("graphics/battle_anims/sprites/water_droplet_2.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Seed2[] = INCGFX_U32("graphics/battle_anims/sprites/seed_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Seed2[] = INCGFX_U32("graphics/battle_anims/sprites/seed_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Sprout[] = INCGFX_U32("graphics/battle_anims/sprites/sprout.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_RedWand[] = INCGFX_U32("graphics/battle_anims/sprites/red_wand.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_RedWand[] = INCGFX_U32("graphics/battle_anims/sprites/red_wand.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PurpleGreenUnk[] = INCGFX_U32("graphics/battle_anims/sprites/purple_green_unk.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PurpleGreenUnk[] = INCGFX_U32("graphics/battle_anims/sprites/purple_green_unk.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_WaterColumn[] = INCGFX_U32("graphics/battle_anims/sprites/water_column.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_WaterColumn[] = INCGFX_U32("graphics/battle_anims/sprites/water_column.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MudUnk[] = INCGFX_U32("graphics/battle_anims/sprites/mud_unk.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MudUnk[] = INCGFX_U32("graphics/battle_anims/sprites/mud_unk.png", ".gbapal.lz");

const u32 gUnusedTilemap_BlueFrame[] = INCGFX_U32("graphics/unused/blue_frame.bin", ".lz"); // P1, P2, P3 and P4 tilemaps?
const u32 gUnusedTilemap_RedYellowGreenFrame[] = INCGFX_U32("graphics/unused/redyellowgreen_frame.bin", ".lz");
const u32 gUnusedGfx_ColorFrames[] = INCGFX_U32("graphics/unused/color_frames.png", ".4bpp.lz", "-num_tiles 353 -Wnum_tiles");
const u32 gUnusedPal_ColorFrames[] = INCGFX_U32("graphics/unused/color_frames.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_RainDrops[] = INCGFX_U32("graphics/battle_anims/sprites/rain_drops.png", ".4bpp.lz");

const u32 gBattleAnimUnusedGfx_WaterSplash[] = INCGFX_U32("graphics/battle_anims/unused/water_splash.png", ".8bpp.lz");
const u32 gBattleAnimUnusedTilemap_WaterSplash[] = INCGFX_U32("graphics/battle_anims/unused/water_splash.bin", ".lz");
const u32 gBattleAnimUnusedPal_WaterSplash[] = INCGFX_U32("graphics/battle_anims/unused/water_splash.png", ".gbapal.lz");

const u32 gUnusedGfx_BasicFrame[] = INCGFX_U32("graphics/unused/basic_frame.png", ".4bpp.lz");
const u32 gUnusedPal_BasicFrame[] = INCGFX_U32("graphics/unused/basic_frame.png", ".gbapal.lz");
const u32 gUnusedTilemap_BasicFrame[] = INCGFX_U32("graphics/unused/basic_frame.bin", ".lz");

// Battle Interface

const u16 gBattleInterface_BallStatusBarPal[] = INCGFX_U16("graphics/battle_interface/ball_status_bar.png", ".gbapal");

const u16 gBattleInterface_BallDisplayPal[] = INCGFX_U16("graphics/battle_interface/ball_display.png", ".gbapal");

const u8 gHealthboxElementsGfxTable[][32] = INCBIN_U8("graphics/battle_interface/hpbar.4bpp",
                                                  "graphics/battle_interface/expbar.4bpp",
                                                  "graphics/battle_interface/status.4bpp",
                                                  "graphics/battle_interface/misc.4bpp",
                                                  "graphics/battle_interface/hpbar_anim.4bpp",
                                                  "graphics/battle_interface/misc_frameend.4bpp",
                                                  "graphics/battle_interface/ball_display.4bpp",
                                                  "graphics/battle_interface/ball_caught_indicator.4bpp",
                                                  "graphics/battle_interface/status2.4bpp", // these three duplicate sets of graphics are for the opponent/partner Pokémon
                                                  "graphics/battle_interface/status3.4bpp",
                                                  "graphics/battle_interface/status4.4bpp",
                                                  "graphics/battle_interface/healthbox_doubles_frameend.4bpp",
                                                  "graphics/battle_interface/healthbox_doubles_frameend_bar.4bpp");
const u32 gBattleInterfaceGfx_UnusedWindow3[] = INCGFX_U32("graphics/battle_interface/unused_window3.png", ".4bpp.lz");
const u32 gBattleInterfaceGfx_UnusedWindow4[] = INCGFX_U32("graphics/battle_interface/unused_window4.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_FurySwipes[] = INCGFX_U32("graphics/battle_anims/sprites/fury_swipes.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_FurySwipes[] = INCGFX_U32("graphics/battle_anims/sprites/fury_swipes.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Vine2[] = INCGFX_U32("graphics/battle_anims/sprites/vine_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Vine2[] = INCGFX_U32("graphics/battle_anims/sprites/vine_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Teeth[] = INCGFX_U32("graphics/battle_anims/sprites/teeth.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Teeth[] = INCGFX_U32("graphics/battle_anims/sprites/teeth.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Bone2[] = INCGFX_U32("graphics/battle_anims/sprites/bone_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Bone2[] = INCGFX_U32("graphics/battle_anims/sprites/bone_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_WhiteBag[] = INCGFX_U32("graphics/battle_anims/sprites/white_bag.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_WhiteBag[] = INCGFX_U32("graphics/battle_anims/sprites/white_bag.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Unknown[] = INCGFX_U32("graphics/battle_anims/sprites/unknown.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Unknown[] = INCGFX_U32("graphics/battle_anims/sprites/unknown.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PurpleCoral[] = INCGFX_U32("graphics/battle_anims/sprites/purple_coral.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PurpleCoral[] = INCGFX_U32("graphics/battle_anims/sprites/purple_coral.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PurpleDroplet[] = INCGFX_U32("graphics/battle_anims/sprites/purple_droplet.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Shock2[] = INCGFX_U32("graphics/battle_anims/sprites/shock_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Shock2[] = INCGFX_U32("graphics/battle_anims/sprites/shock_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_ClosingEye2[] = INCGFX_U32("graphics/battle_anims/sprites/closing_eye_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_ClosingEye2[] = INCGFX_U32("graphics/battle_anims/sprites/closing_eye_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MetalBall[] = INCGFX_U32("graphics/battle_anims/sprites/metal_ball.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MetalBall[] = INCGFX_U32("graphics/battle_anims/sprites/metal_ball.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MonsterDoll[] = INCGFX_U32("graphics/battle_anims/sprites/monster_doll.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MonsterDoll[] = INCGFX_U32("graphics/battle_anims/sprites/monster_doll.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Whirlwind[] = INCGFX_U32("graphics/battle_anims/sprites/whirlwind.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Whirlwind[] = INCGFX_U32("graphics/battle_anims/sprites/whirlwind.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Whirlwind2[] = INCGFX_U32("graphics/battle_anims/sprites/whirlwind_2.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Explosion4[] = INCGFX_U32("graphics/battle_anims/sprites/explosion_4.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Explosion4[] = INCGFX_U32("graphics/battle_anims/sprites/explosion_4.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Explosion5[] = INCGFX_U32("graphics/battle_anims/sprites/explosion_5.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Tongue[] = INCGFX_U32("graphics/battle_anims/sprites/tongue.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Tongue[] = INCGFX_U32("graphics/battle_anims/sprites/tongue.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Smoke[] = INCGFX_U32("graphics/battle_anims/sprites/smoke.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Smoke[] = INCGFX_U32("graphics/battle_anims/sprites/smoke.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Smoke2[] = INCGFX_U32("graphics/battle_anims/sprites/smoke_2.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_BlueFlames[] = INCGFX_U32("graphics/battle_anims/sprites/blue_flames.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_BlueFlames[] = INCGFX_U32("graphics/battle_anims/sprites/blue_flames.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_BlueFlames2[] = INCGFX_U32("graphics/battle_anims/sprites/blue_flames_2.png", ".4bpp.lz");

// Contest
const u32 gJPContestGfx1[] = INCGFX_U32("graphics/contest/japanese/composite_1.4bpp", ".lz");
const u32 gJPContestPal[] = INCGFX_U32("graphics/contest/japanese/palette.pal", ".gbapal.lz");
const u32 gJPContestBgTilemap[] = INCGFX_U32("graphics/contest/japanese/bg.bin", ".lz");
const u32 gJPContestWindowsTilemap[] = INCGFX_U32("graphics/contest/japanese/windows.bin", ".lz");
const u32 gJPContestGfx2[] = INCGFX_U32("graphics/contest/japanese/composite_2.4bpp", ".lz");

const u32 gContestInterfaceAudiencePalette[] = INCGFX_U32("graphics/contest/interface.png", ".gbapal.lz");
const u32 gContestAudienceTilemap[] = INCGFX_U32("graphics/contest/audience.bin", ".lz");
const u32 gContestInterfaceTilemap[] = INCGFX_U32("graphics/contest/interface.bin", ".lz");
const u32 gJPContestInterfaceTilemap[] = INCGFX_U32("graphics/contest/japanese/interface.bin", ".lz");
const u32 gJPContestAudienceTilemap[] = INCGFX_U32("graphics/contest/japanese/audience.bin", ".lz");
const u32 gContestCurtainTilemap[] = INCGFX_U32("graphics/contest/curtain.bin", ".lz");

const u32 gContestInterfaceGfx[] = INCGFX_U32("graphics/contest/interface.png", ".4bpp.lz");
const u32 gContestAudienceGfx[] = INCGFX_U32("graphics/contest/audience.png", ".4bpp.lz");
const u32 gContestFaces_Gfx[] = INCGFX_U32("graphics/contest/faces.png", ".4bpp.lz");
const u32 gContestJudgeSymbolsGfx[] = INCGFX_U32("graphics/contest/judge_symbols.png", ".4bpp.lz");
const u32 gContestJudgeSymbolsPal[] = INCGFX_U32("graphics/contest/judge_symbols.png", ".gbapal.lz");
const u8 gContestSliderHeart_Gfx[] = INCGFX_U8("graphics/contest/slider_heart.png", ".4bpp");

// JP equivalent of the Applause meter
const u32 gJPContestVoltageGfx[] = INCGFX_U32("graphics/contest/japanese/voltage.png", ".4bpp.lz", "-num_tiles 36 -Wnum_tiles");
const u32 gJPContestVoltagePal[] = INCGFX_U32("graphics/contest/japanese/voltage.png", ".gbapal.lz");

// Contest results
const u32 gContestResults_Gfx[]                  = INCGFX_U32("graphics/contest/results_screen/tiles.png", ".4bpp.lz");
const u32 gContestResults_WinnerBanner_Tilemap[] = INCGFX_U32("graphics/contest/results_screen/winner_banner.bin", ".lz");
const u32 gContestResults_Interface_Tilemap[]    = INCGFX_U32("graphics/contest/results_screen/interface.bin", ".lz");
const u32 gContestResults_Bg_Tilemap[]           = INCGFX_U32("graphics/contest/results_screen/bg.bin", ".lz");
const u32 gContestResults_Pal[]                  = INCGFX_U32("graphics/contest/results_screen/tiles.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Impact[] = INCGFX_U32("graphics/battle_anims/sprites/impact.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Impact[] = INCGFX_U32("graphics/battle_anims/sprites/impact.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Particles[] = INCGFX_U32("graphics/battle_anims/sprites/particles.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_CircleImpact[] = INCGFX_U32("graphics/battle_anims/sprites/circle_impact.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_CircleImpact[] = INCGFX_U32("graphics/battle_anims/sprites/circle_impact.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Scratch[] = INCGFX_U32("graphics/battle_anims/sprites/scratch.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_SharpTeeth[] = INCGFX_U32("graphics/battle_anims/sprites/sharp_teeth.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SharpTeeth[] = INCGFX_U32("graphics/battle_anims/sprites/sharp_teeth.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Clamp[] = INCGFX_U32("graphics/battle_anims/sprites/clamp.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Cut[] = INCGFX_U32("graphics/battle_anims/sprites/cut.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_RainbowRings[] = INCGFX_U32("graphics/battle_anims/sprites/rainbow_rings.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_RainbowRings[] = INCGFX_U32("graphics/battle_anims/sprites/rainbow_rings.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_IceCrystals[] = INCGFX_U32("graphics/battle_anims/sprites/ice_crystals.4bpp", ".lz");
const u32 gBattleAnimSpritePal_IceCrystals[] = INCGFX_U32("graphics/battle_anims/sprites/ice_crystals.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_IceSpikes[] = INCGFX_U32("graphics/battle_anims/sprites/ice_spikes.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_OldBeatUp[] = INCGFX_U32("graphics/battle_anims/unused/old_beatup.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_OldBeatUp[] = INCGFX_U32("graphics/battle_anims/unused/old_beatup.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Orbs[] = INCGFX_U32("graphics/battle_anims/sprites/orbs.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Orbs[] = INCGFX_U32("graphics/battle_anims/sprites/orbs.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_WaterOrb[] = INCGFX_U32("graphics/battle_anims/sprites/water_orb.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_WaterImpact[] = INCGFX_U32("graphics/battle_anims/sprites/water_impact.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_WaterImpact[] = INCGFX_U32("graphics/battle_anims/sprites/water_impact.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_BrownOrb[] = INCGFX_U32("graphics/battle_anims/sprites/brown_orb.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MudSand[] = INCGFX_U32("graphics/battle_anims/sprites/mud_sand.4bpp", ".lz");
const u32 gBattleAnimSpritePal_MudSand[] = INCGFX_U32("graphics/battle_anims/sprites/mud_sand.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PoisonBubble[] = INCGFX_U32("graphics/battle_anims/sprites/poison_bubble.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PoisonBubble[] = INCGFX_U32("graphics/battle_anims/sprites/poison_bubble.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_ToxicBubble[] = INCGFX_U32("graphics/battle_anims/sprites/toxic_bubble.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_HornHit2[] = INCGFX_U32("graphics/battle_anims/sprites/horn_hit_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_HornHit2[] = INCGFX_U32("graphics/battle_anims/sprites/horn_hit_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_AirWave2[] = INCGFX_U32("graphics/battle_anims/sprites/air_wave_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_AirWave2[] = INCGFX_U32("graphics/battle_anims/sprites/air_wave_2.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SmallBubbles[] = INCGFX_U32("graphics/battle_anims/sprites/small_bubbles.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SmallBubbles[] = INCGFX_U32("graphics/battle_anims/sprites/small_bubbles.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_RoundShadow[] = INCGFX_U32("graphics/battle_anims/sprites/round_shadow.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_RoundShadow[] = INCGFX_U32("graphics/battle_anims/sprites/round_shadow.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Sunlight[] = INCGFX_U32("graphics/battle_anims/sprites/sunlight.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Sunlight[] = INCGFX_U32("graphics/battle_anims/sprites/sunlight.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Spore[] = INCGFX_U32("graphics/battle_anims/sprites/spore.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_Spore[] = INCGFX_U32("graphics/battle_anims/sprites/spore.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Flower[] = INCGFX_U32("graphics/battle_anims/sprites/flower.4bpp", ".lz");
const u32 gBattleAnimSpritePal_Flower[] = INCGFX_U32("graphics/battle_anims/sprites/flower.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_RazorLeaf[] = INCGFX_U32("graphics/battle_anims/sprites/razor_leaf.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_RazorLeaf[] = INCGFX_U32("graphics/battle_anims/sprites/razor_leaf.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MistCloud[] = INCGFX_U32("graphics/battle_anims/sprites/mist_cloud.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MistCloud[] = INCGFX_U32("graphics/battle_anims/sprites/mist_cloud.png", ".gbapal.lz");

const u32 gBattleAnimUnusedGfx_Lights[] = INCGFX_U32("graphics/battle_anims/unused/lights.png", ".4bpp.lz");
const u32 gBattleAnimUnusedPal_Lights[] = INCGFX_U32("graphics/battle_anims/unused/lights.png", ".gbapal.lz");
const u32 gBattleAnimUnusedTilemap_Lights[] = INCGFX_U32("graphics/battle_anims/unused/lights.bin", ".lz");

const u32 gBattleAnimSpriteGfx_WhirlwindLines[] = INCGFX_U32("graphics/battle_anims/sprites/whirlwind_lines.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_WhirlwindLines[] = INCGFX_U32("graphics/battle_anims/sprites/whirlwind_lines.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_GoldRing[] = INCGFX_U32("graphics/battle_anims/sprites/gold_ring.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GoldRing[] = INCGFX_U32("graphics/battle_anims/sprites/gold_ring.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_BlueRing2[] = INCGFX_U32("graphics/battle_anims/sprites/blue_ring_2.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_PurpleRing[] = INCGFX_U32("graphics/battle_anims/sprites/purple_ring.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_BlueRing[] = INCGFX_U32("graphics/battle_anims/sprites/blue_ring.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_GreenLightWall[] = INCGFX_U32("graphics/battle_anims/sprites/green_light_wall.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GreenLightWall[] = INCGFX_U32("graphics/battle_anims/sprites/green_light_wall.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_BlueLightWall[] = INCGFX_U32("graphics/battle_anims/sprites/blue_light_wall.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_RedLightWall[] = INCGFX_U32("graphics/battle_anims/sprites/red_light_wall.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_GrayLightWall[] = INCGFX_U32("graphics/battle_anims/sprites/gray_light_wall.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_OrangeLightWall[] = INCGFX_U32("graphics/battle_anims/sprites/orange_light_wall.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_BlackBall2[] = INCGFX_U32("graphics/battle_anims/sprites/black_ball_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_BlackBall2[] = INCGFX_U32("graphics/battle_anims/sprites/black_ball_2.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_PurpleGasCloud[] = INCGFX_U32("graphics/battle_anims/sprites/purple_gas_cloud.pal", ".gbapal.lz");

const u32 gContestJudgeGfx[] = INCGFX_U32("graphics/contest/judge.png", ".4bpp.lz");
const u32 gContest2Pal[] = INCGFX_U32("graphics/contest/judge.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Spark[] = INCGFX_U32("graphics/battle_anims/sprites/spark.4bpp", ".lz");
const u32 gBattleAnimSpritePal_Spark[] = INCGFX_U32("graphics/battle_anims/sprites/spark.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SparkH[] = INCGFX_U32("graphics/battle_anims/sprites/spark_h.png", ".4bpp.lz");

const u32 gBattleAnimBgImage_Dark[] = INCGFX_U32("graphics/battle_anims/backgrounds/dark.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Dark[] = INCGFX_U32("graphics/battle_anims/backgrounds/dark.png", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_Dark[] = INCGFX_U32("graphics/battle_anims/backgrounds/dark.bin", ".lz");

const u32 gMetalShineGfx[] = INCGFX_U32("graphics/battle_anims/masks/metal_shine.png", ".4bpp.lz");
const u32 gMetalShinePalette[] = INCGFX_U32("graphics/battle_anims/masks/metal_shine.png", ".gbapal.lz");
const u32 gMetalShineTilemap[] = INCGFX_U32("graphics/battle_anims/masks/metal_shine.bin", ".lz");

const u32 gUnusedGfx_Goosuto[] = INCGFX_U32("graphics/battle_anims/unused/goosuto.png", ".4bpp.lz"); // ghost
const u32 gUnusedPal_Goosuto[] = INCGFX_U32("graphics/battle_anims/unused/goosuto.png", ".gbapal.lz");
const u32 gUnusedTilemap_Goosuto[] = INCGFX_U32("graphics/battle_anims/unused/goosuto.bin", ".lz");

const u32 gBattleAnimSpriteGfx_YellowStar[] = INCGFX_U32("graphics/battle_anims/sprites/yellow_star.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_YellowStar[] = INCGFX_U32("graphics/battle_anims/sprites/yellow_star.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_LargeFreshEgg[] = INCGFX_U32("graphics/battle_anims/sprites/large_fresh_egg.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_LargeFreshEgg[] = INCGFX_U32("graphics/battle_anims/sprites/large_fresh_egg.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_ShadowBall[] = INCGFX_U32("graphics/battle_anims/sprites/shadow_ball.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_ShadowBall[] = INCGFX_U32("graphics/battle_anims/sprites/shadow_ball.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Lick[] = INCGFX_U32("graphics/battle_anims/sprites/lick.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Lick[] = INCGFX_U32("graphics/battle_anims/sprites/lick.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_VoidLines[] = INCGFX_U32("graphics/battle_anims/sprites/void_lines.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_VoidLines[] = INCGFX_U32("graphics/battle_anims/sprites/void_lines.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_String[] = INCGFX_U32("graphics/battle_anims/sprites/string.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_String[] = INCGFX_U32("graphics/battle_anims/sprites/string.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_WebThread[] = INCGFX_U32("graphics/battle_anims/sprites/web_thread.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_SpiderWeb[] = INCGFX_U32("graphics/battle_anims/sprites/spider_web.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Lightbulb[] = INCGFX_U32("graphics/battle_anims/sprites/lightbulb.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Lightbulb[] = INCGFX_U32("graphics/battle_anims/sprites/lightbulb.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Slash[] = INCGFX_U32("graphics/battle_anims/sprites/slash.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Slash[] = INCGFX_U32("graphics/battle_anims/sprites/slash.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_FocusEnergy[] = INCGFX_U32("graphics/battle_anims/sprites/focus_energy.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_FocusEnergy[] = INCGFX_U32("graphics/battle_anims/sprites/focus_energy.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SphereToCube[] = INCGFX_U32("graphics/battle_anims/sprites/sphere_to_cube.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SphereToCube[] = INCGFX_U32("graphics/battle_anims/sprites/sphere_to_cube.png", ".gbapal.lz");

const u32 gBattleAnimBgImage_Psychic[] = INCGFX_U32("graphics/battle_anims/backgrounds/psychic.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Psychic[] = INCGFX_U32("graphics/battle_anims/backgrounds/psychic.png", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_Psychic[] = INCGFX_U32("graphics/battle_anims/backgrounds/psychic_wide.bin", ".lz");

const u32 gBattleAnimSpriteGfx_Eye[] = INCGFX_U32("graphics/battle_anims/sprites/eye.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Eye[] = INCGFX_U32("graphics/battle_anims/sprites/eye.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Tendrils[] = INCGFX_U32("graphics/battle_anims/sprites/tendrils.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Tendrils[] = INCGFX_U32("graphics/battle_anims/sprites/tendrils.png", ".gbapal.lz");

const u32 gHealthboxSinglesPlayerGfx[] = INCGFX_U32("graphics/battle_interface/healthbox_singles_player.png", ".4bpp.lz", "-mwidth 8 -mheight 8");
const u32 gHealthboxSinglesOpponentGfx[] = INCGFX_U32("graphics/battle_interface/healthbox_singles_opponent.png", ".4bpp.lz", "-mwidth 8 -mheight 4");
const u32 gHealthboxDoublesPlayerGfx[] = INCGFX_U32("graphics/battle_interface/healthbox_doubles_player.png", ".4bpp.lz", "-mwidth 8 -mheight 4");
const u32 gHealthboxDoublesOpponentGfx[] = INCGFX_U32("graphics/battle_interface/healthbox_doubles_opponent.png", ".4bpp.lz", "-mwidth 8 -mheight 4");
const u32 gHealthboxSafariGfx[] = INCGFX_U32("graphics/battle_interface/healthbox_safari.png", ".4bpp.lz", "-mwidth 8 -mheight 8");

const u32 gUnusedGfx_Shadow[] = INCGFX_U32("graphics/unused/shadow.png", ".4bpp.lz");
const u32 gUnusedPal_Shadow[] = INCGFX_U32("graphics/unused/shadow.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_LockOn[] = INCGFX_U32("graphics/battle_anims/sprites/lock_on.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_LockOn[] = INCGFX_U32("graphics/battle_anims/sprites/lock_on.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_OpeningEye[] = INCGFX_U32("graphics/battle_anims/sprites/opening_eye.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_OpeningEye[] = INCGFX_U32("graphics/battle_anims/sprites/opening_eye.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_RoundWhiteHalo[] = INCGFX_U32("graphics/battle_anims/sprites/round_white_halo.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_RoundWhiteHalo[] = INCGFX_U32("graphics/battle_anims/sprites/round_white_halo.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_TealAlert[] = INCGFX_U32("graphics/battle_anims/sprites/teal_alert.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_TealAlert[] = INCGFX_U32("graphics/battle_anims/sprites/teal_alert.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_FangAttack[] = INCGFX_U32("graphics/battle_anims/sprites/fang_attack.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_FangAttack[] = INCGFX_U32("graphics/battle_anims/sprites/fang_attack.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PurpleHandOutline[] = INCGFX_U32("graphics/battle_anims/sprites/purple_hand_outline.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PurpleHandOutline[] = INCGFX_U32("graphics/battle_anims/sprites/purple_hand_outline.png", ".gbapal.lz");

const u32 gBattleAnimMaskImage_Curse[] = INCGFX_U32("graphics/battle_anims/masks/curse.png", ".4bpp.lz");
const u32 gBattleAnimMaskTilemap_Curse[] = INCGFX_U32("graphics/battle_anims/masks/curse.bin", ".lz");

const u32 gBattleAnimSpriteGfx_Pencil[] = INCGFX_U32("graphics/battle_anims/sprites/pencil.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Pencil[] = INCGFX_U32("graphics/battle_anims/sprites/pencil.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Spiral[] = INCGFX_U32("graphics/battle_anims/sprites/spiral.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Spiral[] = INCGFX_U32("graphics/battle_anims/sprites/spiral.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Moon[] = INCGFX_U32("graphics/battle_anims/sprites/moon.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Moon[] = INCGFX_U32("graphics/battle_anims/sprites/moon.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_GreenSparkle[] = INCGFX_U32("graphics/battle_anims/sprites/green_sparkle.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GreenSparkle[] = INCGFX_U32("graphics/battle_anims/sprites/green_sparkle.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SnoreZ[] = INCGFX_U32("graphics/battle_anims/sprites/snore_z.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SnoreZ[] = INCGFX_U32("graphics/battle_anims/sprites/snore_z.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Explosion[] = INCGFX_U32("graphics/battle_anims/sprites/explosion.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Explosion[] = INCGFX_U32("graphics/battle_anims/sprites/explosion.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Nail[] = INCGFX_U32("graphics/battle_anims/sprites/nail.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Nail[] = INCGFX_U32("graphics/battle_anims/sprites/nail.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_GhostlySpirit[] = INCGFX_U32("graphics/battle_anims/sprites/ghostly_spirit.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GhostlySpirit[] = INCGFX_U32("graphics/battle_anims/sprites/ghostly_spirit.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_WarmRock[] = INCGFX_U32("graphics/battle_anims/sprites/warm_rock.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_WarmRock[] = INCGFX_U32("graphics/battle_anims/sprites/warm_rock.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PunchImpact[] = INCGFX_U32("graphics/battle_anims/sprites/punch_impact.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PunchImpact[] = INCGFX_U32("graphics/battle_anims/sprites/punch_impact.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_BreakingEgg[] = INCGFX_U32("graphics/battle_anims/sprites/breaking_egg.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_BreakingEgg[] = INCGFX_U32("graphics/battle_anims/sprites/breaking_egg.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_ThinRing[] = INCGFX_U32("graphics/battle_anims/sprites/thin_ring.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_ThinRing[] = INCGFX_U32("graphics/battle_anims/sprites/thin_ring.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MusicNotes2[] = INCGFX_U32("graphics/battle_anims/sprites/music_notes_2.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MusicNotes2[] = INCGFX_U32("graphics/battle_anims/sprites/music_notes_2.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Bell[] = INCGFX_U32("graphics/battle_anims/sprites/bell.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Bell[] = INCGFX_U32("graphics/battle_anims/sprites/bell.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SpeedDust[] = INCGFX_U32("graphics/battle_anims/sprites/speed_dust.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SpeedDust[] = INCGFX_U32("graphics/battle_anims/sprites/speed_dust.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_TornMetal[] = INCGFX_U32("graphics/battle_anims/sprites/torn_metal.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_ThoughtBubble[] = INCGFX_U32("graphics/battle_anims/sprites/thought_bubble.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_ThoughtBubble[] = INCGFX_U32("graphics/battle_anims/sprites/thought_bubble.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Finger[] = INCGFX_U32("graphics/battle_anims/sprites/finger.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Finger[] = INCGFX_U32("graphics/battle_anims/sprites/finger.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MagentaHeart[] = INCGFX_U32("graphics/battle_anims/sprites/magenta_heart.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_PinkHeart[] = INCGFX_U32("graphics/battle_anims/sprites/pink_heart.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_MagentaHeart[] = INCGFX_U32("graphics/battle_anims/sprites/magenta_heart.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_RedHeart[] = INCGFX_U32("graphics/battle_anims/sprites/red_heart.pal", ".gbapal.lz");

const u32 gBattleAnimBgImage_Attract[] = INCGFX_U32("graphics/battle_anims/backgrounds/attract.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Attract[] = INCGFX_U32("graphics/battle_anims/backgrounds/attract.png", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_Attract[] = INCGFX_U32("graphics/battle_anims/backgrounds/attract_wide.bin", ".lz");

const u32 gBattleAnimSpriteGfx_RedOrb[] = INCGFX_U32("graphics/battle_anims/sprites/red_orb.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_RedOrb[] = INCGFX_U32("graphics/battle_anims/sprites/red_orb.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_CircleOfLight[] = INCGFX_U32("graphics/battle_anims/sprites/circle_of_light.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_ElectricOrbs[] = INCGFX_U32("graphics/battle_anims/sprites/electric_orbs.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Electricity[] = INCGFX_U32("graphics/battle_anims/sprites/electricity.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_ElectricOrbs[] = INCGFX_U32("graphics/battle_anims/sprites/electric_orbs.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Finger2[] = INCGFX_U32("graphics/battle_anims/sprites/finger_2.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_MovementWaves[] = INCGFX_U32("graphics/battle_anims/sprites/movement_waves.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MovementWaves[] = INCGFX_U32("graphics/battle_anims/sprites/movement_waves.png", ".gbapal.lz");

const u32 gBattleAnimBgPalette_ScaryFace[] = INCGFX_U32("graphics/battle_anims/backgrounds/scary_face.png", ".gbapal.lz");
const u32 gBattleAnimBgImage_ScaryFace[] = INCGFX_U32("graphics/battle_anims/backgrounds/scary_face.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_EyeSparkle[] = INCGFX_U32("graphics/battle_anims/sprites/eye_sparkle.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_EyeSparkle[] = INCGFX_U32("graphics/battle_anims/sprites/eye_sparkle.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Anger[] = INCGFX_U32("graphics/battle_anims/sprites/anger.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Anger[] = INCGFX_U32("graphics/battle_anims/sprites/anger.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Conversion[] = INCGFX_U32("graphics/battle_anims/sprites/conversion.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Conversion[] = INCGFX_U32("graphics/battle_anims/sprites/conversion.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_Angel[] = INCGFX_U32("graphics/battle_anims/sprites/angel.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Angel[] = INCGFX_U32("graphics/battle_anims/sprites/angel.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_Devil[] = INCGFX_U32("graphics/battle_anims/sprites/devil.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Devil[] = INCGFX_U32("graphics/battle_anims/sprites/devil.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Swipe[] = INCGFX_U32("graphics/battle_anims/sprites/swipe.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Swipe[] = INCGFX_U32("graphics/battle_anims/sprites/swipe.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_Roots[] = INCGFX_U32("graphics/battle_anims/sprites/roots.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Roots[] = INCGFX_U32("graphics/battle_anims/sprites/roots.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_ItemBag[] = INCGFX_U32("graphics/battle_anims/sprites/item_bag.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_ItemBag[] = INCGFX_U32("graphics/battle_anims/sprites/item_bag.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_TriAttackTriangle[] = INCGFX_U32("graphics/battle_anims/sprites/tri_attack_triangle.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_TriAttackTriangle[] = INCGFX_U32("graphics/battle_anims/sprites/tri_attack_triangle.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_LetterZ[] = INCGFX_U32("graphics/battle_anims/sprites/letter_z.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_LetterZ[] = INCGFX_U32("graphics/battle_anims/sprites/letter_z.png", ".4bpp.lz");

const u32 gBattleAnimBgPalette_Impact[] = INCGFX_U32("graphics/battle_anims/backgrounds/impact.png", ".gbapal.lz");
const u32 gBattleAnimBgImage_Impact[] = INCGFX_U32("graphics/battle_anims/backgrounds/impact.png", ".4bpp.lz");
const u32 gBattleAnimBgTilemap_ImpactOpponent[] = INCGFX_U32("graphics/battle_anims/backgrounds/impact_opponent_wide.bin", ".lz");

const u32 gBattleAnimBgTilemap_ImpactPlayer[] = INCGFX_U32("graphics/battle_anims/backgrounds/impact_player_wide.bin", ".lz");
const u32 gBattleAnimBgTilemap_ImpactContests[] = INCGFX_U32("graphics/battle_anims/backgrounds/impact_contests.bin", ".lz");

const u32 gBattleAnimSpriteGfx_JaggedMusicNote[] = INCGFX_U32("graphics/battle_anims/sprites/jagged_music_note.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_JaggedMusicNote[] = INCGFX_U32("graphics/battle_anims/sprites/jagged_music_note.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Spotlight[] = INCGFX_U32("graphics/battle_anims/sprites/spotlight.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Pokeball[] = INCGFX_U32("graphics/battle_anims/sprites/pokeball.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Pokeball[] = INCGFX_U32("graphics/battle_anims/sprites/pokeball.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_RapidSpin[] = INCGFX_U32("graphics/battle_anims/sprites/rapid_spin.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_RapidSpin[] = INCGFX_U32("graphics/battle_anims/sprites/rapid_spin.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MilkBottle[] = INCGFX_U32("graphics/battle_anims/sprites/milk_bottle.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MilkBottle[] = INCGFX_U32("graphics/battle_anims/sprites/milk_bottle.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_WispFire[] = INCGFX_U32("graphics/battle_anims/sprites/wisp_fire.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_WispOrb[] = INCGFX_U32("graphics/battle_anims/sprites/wisp_orb.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_WispOrb[] = INCGFX_U32("graphics/battle_anims/sprites/wisp_orb.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_GoldStars[] = INCGFX_U32("graphics/battle_anims/sprites/gold_stars.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GoldStars[] = INCGFX_U32("graphics/battle_anims/sprites/gold_stars.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_EclipsingOrb[] = INCGFX_U32("graphics/battle_anims/sprites/eclipsing_orb.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_EclipsingOrb[] = INCGFX_U32("graphics/battle_anims/sprites/eclipsing_orb.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PinkPetal[] = INCGFX_U32("graphics/battle_anims/sprites/pink_petal.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PinkPetal[] = INCGFX_U32("graphics/battle_anims/sprites/pink_petal.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_GrayOrb[] = INCGFX_U32("graphics/battle_anims/sprites/gray_orb.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GrayOrb[] = INCGFX_U32("graphics/battle_anims/sprites/gray_orb.png", ".gbapal.lz");

const u32 gBattleAnimSpritePal_BlueOrb[] = INCGFX_U32("graphics/battle_anims/sprites/blue_orb.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_RedOrb2[] = INCGFX_U32("graphics/battle_anims/sprites/red_orb_2.pal", ".gbapal.lz");

const u32 gBattleAnimBgImage_Drill[] = INCGFX_U32("graphics/battle_anims/backgrounds/drill.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Drill[] = INCGFX_U32("graphics/battle_anims/backgrounds/drill.png", ".gbapal.lz");

const u32 gBattleAnimBgPalette_Sky[] = INCGFX_U32("graphics/battle_anims/backgrounds/sky.pal", ".gbapal.lz");

const u32 gBattleAnimBgTilemap_Drill[] = INCGFX_U32("graphics/battle_anims/backgrounds/drill.bin", ".lz");
const u32 gBattleAnimBgTilemap_DrillContests[] = INCGFX_U32("graphics/battle_anims/backgrounds/drill_contests.bin", ".lz");

const u32 gBattleAnimBgImage_Aurora[] = INCGFX_U32("graphics/battle_anims/backgrounds/aurora.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Aurora[] = INCGFX_U32("graphics/battle_anims/backgrounds/aurora.png", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_Aurora[] = INCGFX_U32("graphics/battle_anims/backgrounds/aurora.bin", ".lz");

const u32 gBattleAnimBgTilemap_HighspeedOpponent[] = INCGFX_U32("graphics/battle_anims/backgrounds/highspeed_opponent.bin", ".lz");
const u32 gBattleAnimBgPalette_Highspeed[] = INCGFX_U32("graphics/battle_anims/backgrounds/highspeed.png", ".gbapal.lz");

const u32 gBattleAnimBgPalette_Bug[] = INCGFX_U32("graphics/battle_anims/backgrounds/bug.pal", ".gbapal.lz");

const u32 gBattleAnimBgImage_Highspeed[] = INCGFX_U32("graphics/battle_anims/backgrounds/highspeed.png", ".4bpp.lz");
const u32 gBattleAnimBgTilemap_HighspeedPlayer[] = INCGFX_U32("graphics/battle_anims/backgrounds/highspeed_player.bin", ".lz");

const u32 gBattleAnimMaskImage_LightBeam[] = INCGFX_U32("graphics/battle_anims/masks/light_beam.png", ".4bpp.lz");
const u32 gBattleAnimMaskPalette_LightBeam[] = INCGFX_U32("graphics/battle_anims/masks/light_beam.png", ".gbapal.lz");
const u32 gBattleAnimMaskTilemap_LightBeam[] = INCGFX_U32("graphics/battle_anims/masks/light_beam_wide.bin", ".lz");

const u32 gBattleAnimBgTilemap_GuillotineOpponent[] = INCGFX_U32("graphics/battle_anims/backgrounds/guillotine_opponent_wide.bin", ".lz");
const u32 gBattleAnimBgTilemap_GuillotinePlayer[] = INCGFX_U32("graphics/battle_anims/backgrounds/guillotine_player_wide.bin", ".lz");
const u32 gBattleAnimBgTilemap_GuillotineContests[] = INCGFX_U32("graphics/battle_anims/backgrounds/guillotine_contests.bin", ".lz");

const u32 gBattleAnimBgImage_Guillotine[] = INCGFX_U32("graphics/battle_anims/backgrounds/guillotine.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Guillotine[] = INCGFX_U32("graphics/battle_anims/backgrounds/guillotine.png", ".gbapal.lz");

const u32 gBattleAnimBgImage_Thunder[] = INCGFX_U32("graphics/battle_anims/backgrounds/thunder.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Thunder[] = INCGFX_U32("graphics/battle_anims/backgrounds/thunder.png", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_Thunder[] = INCGFX_U32("graphics/battle_anims/backgrounds/thunder.bin", ".lz");

const u32 gBattleAnimSpriteGfx_PainSplit[] = INCGFX_U32("graphics/battle_anims/sprites/pain_split.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PainSplit[] = INCGFX_U32("graphics/battle_anims/sprites/pain_split.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_HandsAndFeet[] = INCGFX_U32("graphics/battle_anims/sprites/hands_and_feet.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_HandsAndFeet[] = INCGFX_U32("graphics/battle_anims/sprites/hands_and_feet.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Confetti[] = INCGFX_U32("graphics/battle_anims/sprites/confetti.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Confetti[] = INCGFX_U32("graphics/battle_anims/sprites/confetti.png", ".gbapal.lz");

const u32 gSubstituteDollPal[] = INCGFX_U32("graphics/battle_anims/sprites/substitute.png", ".gbapal.lz");
const u32 gSubstituteDollFrontGfx[] = INCGFX_U32("graphics/battle_anims/sprites/substitute.png", ".4bpp.lz");
const u32 gSubstituteDollBackGfx[] = INCGFX_U32("graphics/battle_anims/sprites/substitute_back.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_GreenStar[] = INCGFX_U32("graphics/battle_anims/sprites/green_star.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GreenStar[] = INCGFX_U32("graphics/battle_anims/sprites/green_star.png", ".gbapal.lz");

const u32 gConfetti_Gfx[] = INCGFX_U32("graphics/misc/confetti.png", ".4bpp.lz");
const u32 gConfetti_Pal[] = INCGFX_U32("graphics/misc/confetti.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PinkCloud[] = INCGFX_U32("graphics/battle_anims/sprites/pink_cloud.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PinkCloud[] = INCGFX_U32("graphics/battle_anims/sprites/pink_cloud.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SweatDrop[] = INCGFX_U32("graphics/battle_anims/sprites/sweat_drop.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SweatDrop[] = INCGFX_U32("graphics/battle_anims/sprites/sweat_drop.png", ".gbapal.lz");

const u32 gStatAnim_Gfx[]              = INCGFX_U32("graphics/battle_anims/stat_change/tiles.png", ".4bpp.lz");
const u32 gStatAnim_Increase_Tilemap[] = INCGFX_U32("graphics/battle_anims/stat_change/increase.bin", ".lz");
const u32 gStatAnim_Decrease_Tilemap[] = INCGFX_U32("graphics/battle_anims/stat_change/decrease.bin", ".lz");
const u32 gStatAnim_Defense_Pal[]      = INCGFX_U32("graphics/battle_anims/stat_change/defense.pal", ".gbapal.lz");
const u32 gStatAnim_Attack_Pal[]       = INCGFX_U32("graphics/battle_anims/stat_change/attack.pal", ".gbapal.lz");
const u32 gStatAnim_Accuracy_Pal[]     = INCGFX_U32("graphics/battle_anims/stat_change/accuracy.pal", ".gbapal.lz");
const u32 gStatAnim_Speed_Pal[]        = INCGFX_U32("graphics/battle_anims/stat_change/speed.pal", ".gbapal.lz");
const u32 gStatAnim_Multiple_Pal[]     = INCGFX_U32("graphics/battle_anims/stat_change/multiple.pal", ".gbapal.lz");
const u32 gStatAnim_Evasion_Pal[]      = INCGFX_U32("graphics/battle_anims/stat_change/evasion.pal", ".gbapal.lz");
const u32 gStatAnim_SpAttack_Pal[]     = INCGFX_U32("graphics/battle_anims/stat_change/sp_attack.pal", ".gbapal.lz");
const u32 gStatAnim_SpDefense_Pal[]    = INCGFX_U32("graphics/battle_anims/stat_change/sp_defense.pal", ".gbapal.lz");

const u32 gCureBubblesGfx[] = INCGFX_U32("graphics/battle_anims/masks/cure_bubbles.png", ".4bpp.lz");
const u32 gCureBubblesPal[] = INCGFX_U32("graphics/battle_anims/masks/cure_bubbles.png", ".gbapal.lz");
const u32 gCureBubblesTilemap[] = INCGFX_U32("graphics/battle_anims/masks/cure_bubbles.bin", ".lz");

const u32 gBattleAnimSpritePal_PurpleScratch[] = INCGFX_U32("graphics/battle_anims/sprites/purple_scratch.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_PurpleScratch[] = INCGFX_U32("graphics/battle_anims/sprites/purple_scratch.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_PurpleSwipe[] = INCGFX_U32("graphics/battle_anims/sprites/purple_swipe.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_GuardRing[] = INCGFX_U32("graphics/battle_anims/sprites/guard_ring.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GuardRing[] = INCGFX_U32("graphics/battle_anims/sprites/guard_ring.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_TagHand[] = INCGFX_U32("graphics/battle_anims/sprites/tag_hand.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_NoiseLine[] = INCGFX_U32("graphics/battle_anims/sprites/noise_line.png", ".4bpp.lz");

const u32 UnusedLevelupAnimationGfx[] = INCGFX_U32("graphics/battle_anims/masks/unused_level_up.png", ".4bpp.lz", "-num_tiles 14 -Wnum_tiles");
const u32 UnusedLevelupAnimationTilemap[] = INCGFX_U32("graphics/battle_anims/masks/unused_level_up.bin", ".lz");

const u32 gBattleAnimSpriteGfx_SmallRedEye[] = INCGFX_U32("graphics/battle_anims/sprites/small_red_eye.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SmallRedEye[] = INCGFX_U32("graphics/battle_anims/sprites/small_red_eye.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_HollowOrb[] = INCGFX_U32("graphics/battle_anims/sprites/hollow_orb.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_HollowOrb[] = INCGFX_U32("graphics/battle_anims/sprites/hollow_orb.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_XSign[] = INCGFX_U32("graphics/battle_anims/sprites/x_sign.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_BluegreenOrb[] = INCGFX_U32("graphics/battle_anims/sprites/bluegreen_orb.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_BluegreenOrb[] = INCGFX_U32("graphics/battle_anims/sprites/bluegreen_orb.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PawPrint[] = INCGFX_U32("graphics/battle_anims/sprites/paw_print.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PawPrint[] = INCGFX_U32("graphics/battle_anims/sprites/paw_print.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_PurpleFlame[] = INCGFX_U32("graphics/battle_anims/sprites/purple_flame.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_PurpleFlame[] = INCGFX_U32("graphics/battle_anims/sprites/purple_flame.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_RedBall[] = INCGFX_U32("graphics/battle_anims/sprites/red_ball.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_RedBall[] = INCGFX_U32("graphics/battle_anims/sprites/red_ball.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SmellingsaltEffect[] = INCGFX_U32("graphics/battle_anims/sprites/smellingsalt_effect.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_SmellingsaltEffect[] = INCGFX_U32("graphics/battle_anims/sprites/smellingsalt_effect.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MagnifyingGlass[] = INCGFX_U32("graphics/battle_anims/sprites/magnifying_glass.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MagnifyingGlass[] = INCGFX_U32("graphics/battle_anims/sprites/magnifying_glass.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Meteor[] = INCGFX_U32("graphics/battle_anims/sprites/meteor.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Meteor[] = INCGFX_U32("graphics/battle_anims/sprites/meteor.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_FlatRock[] = INCGFX_U32("graphics/battle_anims/sprites/flat_rock.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_FlatRock[] = INCGFX_U32("graphics/battle_anims/sprites/flat_rock.png", ".gbapal.lz");

const u32 gBattleAnimUnusedPal_Unknown2[] = INCGFX_U32("graphics/battle_anims/unused/unknown_2.pal", ".gbapal.lz");

#include "data/graphics/pokemon.h"
#include "data/graphics/trainers.h"

const u8 gMonIcon_QuestionMark[] = INCGFX_U8("graphics/pokemon/question_mark/icon.png", ".4bpp");
const u8 gMonFootprint_QuestionMark[] = INCGFX_U8("graphics/pokemon/question_mark/footprint.png", ".1bpp");

const u32 gBattleVSFrame_Gfx[] = INCGFX_U32("graphics/battle_transitions/vs_frame.png", ".4bpp.lz", "-num_tiles 16 -Wnum_tiles");
const u32 gBattleVSFrame_Tilemap[] = INCGFX_U32("graphics/battle_transitions/vs_frame.bin", ".lz");
const u32 gBattleVSFrame_Pal[] = INCGFX_U32("graphics/battle_transitions/vs_frame.png", ".gbapal.lz");

const u32 gVsLettersGfx[] = INCGFX_U32("graphics/battle_transitions/vs.png", ".4bpp.lz");

#include "data/graphics/battle_environment.h"

// Battle Dome
const u32 gDomeTourneyTree_Gfx[] = INCGFX_U32("graphics/battle_frontier/tourney_tree.png", ".4bpp.lz");
const u32 gDomeTourneyLine_Gfx[] = INCGFX_U32("graphics/battle_frontier/tourney_line.png", ".4bpp.lz"); // the red glow mask for the tourney advancement lines
const u32 gDomeTourneyTree_Tilemap[] = INCGFX_U32("graphics/battle_frontier/tourney_tree.bin", ".lz");
const u32 gDomeTourneyLineDown_Tilemap[] = INCGFX_U32("graphics/battle_frontier/tourney_line_down_map.bin", ".lz");
const u32 gDomeTourneyLineUp_Tilemap[] = INCGFX_U32("graphics/battle_frontier/tourney_line_up_map.bin", ".lz");
const u32 gDomeTourneyInfoCard_Gfx[] = INCGFX_U32("graphics/battle_frontier/tourney_info_card.png", ".4bpp.lz");
const u32 gDomeTourneyInfoCard_Tilemap[] = INCGFX_U32("graphics/battle_frontier/tourney_info_card_tilemap.bin", ".lz");
const u32 gDomeTourneyInfoCardBg_Tilemap[] = INCGFX_U32("graphics/battle_frontier/tourney_info_card_bg.bin", ".lz");
const u32 gDomeTourneyTreeButtons_Gfx[] = INCGFX_U32("graphics/battle_frontier/tourney_buttons.png", ".4bpp.lz"); // exit/cancel and Poké Ball buttons
const u32 gDomeTourneyTree_Pal[] = INCGFX_U32("graphics/battle_frontier/tourney_tree.png", ".gbapal.lz");
const u32 gDomeTourneyTreeButtons_Pal[] = INCGFX_U32("graphics/battle_frontier/tourney_buttons.pal", ".gbapal.lz");
const u32 gDomeTourneyMatchCardBg_Pal[] = INCGFX_U32("graphics/battle_frontier/tourney_match_card_bg.pal", ".gbapal.lz");

const u32 gBattleArenaJudgmentSymbolsGfx[] = INCGFX_U32("graphics/battle_frontier/arena_judgment_symbols.png", ".4bpp.lz");
const u32 gBattleArenaJudgmentSymbolsPalette[] = INCGFX_U32("graphics/battle_frontier/arena_judgment_symbols.png", ".gbapal.lz");

const u32 gBattleWindowTextPalette[] = INCGFX_U32("graphics/battle_interface/text.pal", ".gbapal.lz");
const u16 gPPTextPalette[] = INCGFX_U16("graphics/battle_interface/text_pp.pal", ".gbapal");

const u16 gTilesetAnims_BattleDomePals0_0[] = INCGFX_U16("graphics/battle_frontier/dome_anim1.pal", ".gbapal");
const u16 gTilesetAnims_BattleDomePals0_1[] = INCGFX_U16("graphics/battle_frontier/dome_anim2.pal", ".gbapal");
const u16 gTilesetAnims_BattleDomePals0_2[] = INCGFX_U16("graphics/battle_frontier/dome_anim3.pal", ".gbapal");
const u16 gTilesetAnims_BattleDomePals0_3[] = INCGFX_U16("graphics/battle_frontier/dome_anim4.pal", ".gbapal");

static const u16 sUnused0[] = {0x13F, 0x119, 0x113, 0x10E};

const u16 gBattlePyramidFloor_Pal[][16] = INCGFX_U16("graphics/battle_frontier/pyramid_floor.pal", ".gbapal");

const u32 gMultiBattleIntroBg_Opponent_Tilemap[] = INCGFX_U32("graphics/battle_frontier/multi_battle_intro_bg_opponent.bin", ".lz");
const u32 gMultiBattleIntroBg_Player_Tilemap[] = INCGFX_U32("graphics/battle_frontier/multi_battle_intro_bg_player.bin", ".lz");

#include "data/graphics/intro_scene.h"

const u32 gBattleAnimSpriteGfx_FlyingDirt[] = INCGFX_U32("graphics/battle_anims/sprites/flying_dirt.png", ".4bpp.lz");

const u32 gBattleAnimBgTilemap_Sandstorm[] = INCGFX_U32("graphics/battle_anims/backgrounds/sandstorm_brew.bin", ".lz");
const u32 gBattleAnimBgImage_Sandstorm[] = INCGFX_U32("graphics/battle_anims/backgrounds/sandstorm_brew.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_FlyingDirt[] = INCGFX_U32("graphics/battle_anims/sprites/flying_dirt.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_MetalSoundWaves[] = INCGFX_U32("graphics/battle_anims/sprites/metal_sound_waves.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_MetalSoundWaves[] = INCGFX_U32("graphics/battle_anims/sprites/metal_sound_waves.png", ".gbapal.lz");

const u32 gBattleAnimBgImage_Ice[] = INCGFX_U32("graphics/battle_anims/backgrounds/ice.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Ice[] = INCGFX_U32("graphics/battle_anims/backgrounds/ice.png", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_Ice[] = INCGFX_U32("graphics/battle_anims/backgrounds/ice.bin", ".lz");

const u32 gBattleAnimSpriteGfx_IcicleSpear[] = INCGFX_U32("graphics/battle_anims/sprites/icicle_spear.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_IcicleSpear[] = INCGFX_U32("graphics/battle_anims/sprites/icicle_spear.png", ".gbapal.lz");

const u32 gContestNextTurnGfx[] = INCGFX_U32("graphics/contest/nextturn.png", ".4bpp.lz");
const u8 gContestNextTurnNumbersGfx[] = INCGFX_U8("graphics/contest/nextturn_numbers.png", ".4bpp");
const u8 gContestNextTurnRandomGfx[] = INCGFX_U8("graphics/contest/nextturn_random.png", ".4bpp");

const u32 gBattleAnimSpriteGfx_GlowyRedOrb[] = INCGFX_U32("graphics/battle_anims/sprites/glowy_red_orb.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GlowyRedOrb[] = INCGFX_U32("graphics/battle_anims/sprites/glowy_red_orb.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_GlowyGreenOrb[] = INCGFX_U32("graphics/battle_anims/sprites/glowy_green_orb.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_SleepPowder[] = INCGFX_U32("graphics/battle_anims/sprites/sleep_powder.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_StunSpore[] = INCGFX_U32("graphics/battle_anims/sprites/stun_spore.pal", ".gbapal.lz");

const u32 gContestApplauseGfx[] = INCGFX_U32("graphics/contest/applause.png", ".4bpp.lz");
const u8 gContestApplauseMeterGfx[] = INCGFX_U8("graphics/contest/applause_meter.png", ".4bpp");

const u16 gContestPal[] = INCGFX_U16("graphics/contest/nextturn.png", ".gbapal");

const u32 gBattleAnimSpriteGfx_Splash[] = INCGFX_U32("graphics/battle_anims/sprites/splash.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Splash[] = INCGFX_U32("graphics/battle_anims/sprites/splash.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_SweatBead[] = INCGFX_U32("graphics/battle_anims/sprites/sweat_bead.png", ".4bpp.lz");

const u32 gBattleAnimSpriteGfx_Pokeblock[] = INCGFX_U32("graphics/battle_anims/sprites/pokeblock.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Pokeblock[] = INCGFX_U32("graphics/battle_anims/sprites/pokeblock.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Gem1[] = INCGFX_U32("graphics/battle_anims/sprites/gem_1.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Gem2[] = INCGFX_U32("graphics/battle_anims/sprites/gem_2.png", ".4bpp.lz");
const u32 gBattleAnimSpriteGfx_Gem3[] = INCGFX_U32("graphics/battle_anims/sprites/gem_3.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_Gem1[] = INCGFX_U32("graphics/battle_anims/sprites/gem_1.png", ".gbapal.lz");

const u32 gBattleAnimBgImage_InAir[] = INCGFX_U32("graphics/battle_anims/backgrounds/in_air.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_InAir[] = INCGFX_U32("graphics/battle_anims/backgrounds/in_air.png", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_InAir[] = INCGFX_U32("graphics/battle_anims/backgrounds/in_air.bin", ".lz");

const u32 gBattleAnimSpriteGfx_Protect[] = INCGFX_U32("graphics/battle_anims/sprites/protect.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Protect[] = INCGFX_U32("graphics/battle_anims/sprites/protect.png", ".gbapal.lz");

const u32 gBattleAnimBackgroundImageMuddyWater_Pal[] = INCGFX_U32("graphics/battle_anims/backgrounds/water_muddy.pal", ".gbapal.lz");

const u32 gEnemyMonShadow_Gfx[] = INCGFX_U32("graphics/battle_interface/enemy_mon_shadow.png", ".4bpp.lz");

const u32 gBattleInterface_BallStatusBarGfx[] = INCGFX_U32("graphics/battle_interface/ball_status_bar.png", ".4bpp.lz");

const u8 gMonIcon_Egg[] = INCGFX_U8("graphics/pokemon/egg/icon.png", ".4bpp");

const u32 gBattleAnimBgImage_Ghost[] = INCGFX_U32("graphics/battle_anims/backgrounds/ghost.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Ghost[] = INCGFX_U32("graphics/battle_anims/backgrounds/ghost.png", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_Ghost[] = INCGFX_U32("graphics/battle_anims/backgrounds/ghost.bin", ".lz");

const u32 gBattleAnimSpritePal_WhipHit[] = INCGFX_U32("graphics/battle_anims/sprites/whip_hit.pal", ".gbapal.lz");

const u32 gBattleAnimBgPalette_SolarBeam[] = INCGFX_U32("graphics/battle_anims/backgrounds/solarbeam.pal", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_SolarBeam[] = INCGFX_U32("graphics/battle_anims/backgrounds/solarbeam.bin", ".lz"); // Unused

const u32 gBerryBlenderCenter_Gfx[] = INCGFX_U32("graphics/berry_blender/center.png", ".8bpp.lz");
const u32 gBerryBlenderOuter_Gfx[] = INCGFX_U32("graphics/berry_blender/outer.png", ".4bpp.lz");
const u32 gBerryBlenderOuter_Tilemap[] = INCGFX_U32("graphics/berry_blender/outer_map.bin", ".lz");

const u32 gBattleAnimBgPalette_Cosmic[] = INCGFX_U32("graphics/battle_anims/backgrounds/cosmic.png", ".gbapal.lz");
const u32 gBattleAnimBgImage_Cosmic[] = INCGFX_U32("graphics/battle_anims/backgrounds/cosmic.png", ".4bpp.lz");
const u32 gBattleAnimBgTilemap_Cosmic[] = INCGFX_U32("graphics/battle_anims/backgrounds/cosmic.bin", ".lz");

const u32 gBattleAnimSpritePal_SlamHit2[] = INCGFX_U32("graphics/battle_anims/sprites/slam_hit_2.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_SlamHit2[] = INCGFX_U32("graphics/battle_anims/sprites/slam_hit_2.png", ".4bpp.lz");

const u32 gBattleAnimFogTilemap[] = INCGFX_U32("graphics/battle_anims/backgrounds/fog.bin", ".lz");

const u32 gBattleAnimSpritePal_WeatherBall[] = INCGFX_U32("graphics/battle_anims/sprites/weather_ball.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_WeatherBall[] = INCGFX_U32("graphics/battle_anims/sprites/weather_ball.png", ".4bpp.lz");

const u32 gBattleAnimBgTilemap_ScaryFacePlayer[] = INCGFX_U32("graphics/battle_anims/backgrounds/scary_face_player_wide.bin", ".lz");
const u32 gBattleAnimBgTilemap_ScaryFaceOpponent[] = INCGFX_U32("graphics/battle_anims/backgrounds/scary_face_opponent_wide.bin", ".lz");
const u32 gBattleAnimBgTilemap_ScaryFaceContest[] = INCGFX_U32("graphics/battle_anims/backgrounds/scary_face_contest.bin", ".lz");

const u32 gBattleAnimSpriteGfx_Hail[] = INCGFX_U32("graphics/battle_anims/sprites/hail.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Hail[] = INCGFX_U32("graphics/battle_anims/sprites/hail.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_GreenSpike[] = INCGFX_U32("graphics/battle_anims/sprites/green_spike.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_GreenSpike[] = INCGFX_U32("graphics/battle_anims/sprites/green_spike.png", ".gbapal.lz");
const u32 gBattleAnimSpritePal_WhiteCircleOfLight[] = INCGFX_U32("graphics/battle_anims/sprites/white_circle_of_light.pal", ".gbapal.lz");
const u32 gBattleAnimSpritePal_GlowyBlueOrb[] = INCGFX_U32("graphics/battle_anims/sprites/glowy_blue_orb.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_Recycle[] = INCGFX_U32("graphics/battle_anims/sprites/recycle.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Recycle[] = INCGFX_U32("graphics/battle_anims/sprites/recycle.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_RedParticles[] = INCGFX_U32("graphics/battle_anims/sprites/red_particles.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_RedParticles[] = INCGFX_U32("graphics/battle_anims/sprites/red_particles.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_DirtMound[] = INCGFX_U32("graphics/battle_anims/sprites/dirt_mound.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_DirtMound[] = INCGFX_U32("graphics/battle_anims/sprites/dirt_mound.png", ".gbapal.lz");

const u32 gBattleAnimBgImage_Fissure[] = INCGFX_U32("graphics/battle_anims/backgrounds/fissure.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Fissure[] = INCGFX_U32("graphics/battle_anims/backgrounds/fissure.png", ".gbapal.lz");
const u32 gBattleAnimBgTilemap_Fissure[] = INCGFX_U32("graphics/battle_anims/backgrounds/fissure.bin", ".lz");

const u32 gBattleAnimSpriteGfx_Bird[] = INCGFX_U32("graphics/battle_anims/sprites/bird.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_Bird[] = INCGFX_U32("graphics/battle_anims/sprites/bird.png", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_CrossImpact[] = INCGFX_U32("graphics/battle_anims/sprites/cross_impact.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_CrossImpact[] = INCGFX_U32("graphics/battle_anims/sprites/cross_impact.png", ".gbapal.lz");

const u32 gBattleAnimBgImage_Surf[] = INCGFX_U32("graphics/battle_anims/backgrounds/water.png", ".4bpp.lz");
const u32 gBattleAnimBgPalette_Surf[] = INCGFX_U32("graphics/battle_anims/backgrounds/water.png", ".gbapal.lz");

const u32 gBattleAnimBgTilemap_SurfOpponent[] = INCGFX_U32("graphics/battle_anims/backgrounds/water_opponent.bin", ".lz");
const u32 gBattleAnimBgTilemap_SurfPlayer[] = INCGFX_U32("graphics/battle_anims/backgrounds/water_player.bin", ".lz");
const u32 gBattleAnimBgTilemap_SurfContest[] = INCGFX_U32("graphics/battle_anims/backgrounds/water_contest.bin", ".lz");

const u32 gBattleAnimSpritePal_Slash2[] = INCGFX_U32("graphics/battle_anims/sprites/slash_2.pal", ".gbapal.lz");

const u32 gBattleAnimSpriteGfx_WhiteShadow[] = INCGFX_U32("graphics/battle_anims/sprites/white_shadow.png", ".4bpp.lz");
const u32 gBattleAnimSpritePal_WhiteShadow[] = INCGFX_U32("graphics/battle_anims/sprites/white_shadow.png", ".gbapal.lz");

const u32 gPartyMenuBg_Gfx[] = INCGFX_U32("graphics/party_menu/bg.png", ".4bpp.lz", "-num_tiles 62 -Wnum_tiles");
const u32 gPartyMenuBg_Pal[] = INCGFX_U32("graphics/party_menu/bg.png", ".gbapal.lz");
const u32 gPartyMenuBg_Tilemap[] = INCGFX_U32("graphics/party_menu/bg.bin", ".lz");

const u32 gPartyMenuPokeball_Gfx[] = INCGFX_U32("graphics/party_menu/pokeball.png", ".4bpp.lz");
const u32 gPartyMenuPokeballSmall_Gfx[] = INCGFX_U32("graphics/party_menu/pokeball_small.png", ".4bpp.lz"); //unused
const u32 gPartyMenuPokeball_Pal[] = INCGFX_U32("graphics/party_menu/pokeball.png", ".gbapal.lz");

const u32 gStatusGfx_Icons[] = INCGFX_U32("graphics/interface/status_icons.png", ".4bpp.lz");
const u32 gStatusPal_Icons[] = INCGFX_U32("graphics/interface/status_icons.png", ".gbapal.lz");

const u32 gMoveTypes_Gfx[] = INCGFX_U32("graphics/types/move_types.4bpp", ".lz");
const u32 gMoveTypes_Pal[] = INCGFX_U32("graphics/types/move_types.gbapal", ".lz");

const u32 gSummaryMoveSelect_Gfx[] = INCGFX_U32("graphics/summary_screen/move_select.png", ".4bpp.lz");
const u32 gSummaryMoveSelect_Pal[] = INCGFX_U32("graphics/summary_screen/move_select.png", ".gbapal.lz");

const u32 gSummaryScreen_Gfx[]                = INCGFX_U32("graphics/summary_screen/tiles.png", ".4bpp.lz");
const u32 gSummaryScreen_Pal[]                = INCGFX_U32("graphics/summary_screen/tiles.png", ".gbapal.lz");
const u32 gSummaryPage_Info_Tilemap[]         = INCGFX_U32("graphics/summary_screen/page_info.bin", ".lz");
const u32 gSummaryPage_Skills_Tilemap[]       = INCGFX_U32("graphics/summary_screen/page_skills.bin", ".lz");
const u32 gSummaryPage_BattleMoves_Tilemap[]  = INCGFX_U32("graphics/summary_screen/page_battle_moves.bin", ".lz");
const u32 gSummaryPage_ContestMoves_Tilemap[] = INCGFX_U32("graphics/summary_screen/page_contest_moves.bin", ".lz");
const u32 gSummaryPage_InfoEgg_Tilemap[]      = INCGFX_U32("graphics/summary_screen/page_info_egg.bin", ".lz");

const u32 gBagMaleTiles[] = INCGFX_U32("graphics/bag/bag_male.png", ".4bpp.lz");
const u32 gBagFemaleTiles[] = INCGFX_U32("graphics/bag/bag_female.png", ".4bpp.lz");
const u32 gBagPalette[] = INCGFX_U32("graphics/bag/bag.pal", ".gbapal.lz");

const u32 gBagScreenMale_Pal[] = INCGFX_U32("graphics/bag/menu_male.pal", ".gbapal.lz");
const u32 gBagScreenFemale_Pal[] = INCGFX_U32("graphics/bag/menu_female.pal", ".gbapal.lz");

const u32 gBagScreen_Gfx[] = INCGFX_U32("graphics/bag/menu.png", ".4bpp.lz", "-num_tiles 53 -Wnum_tiles");
const u32 gBagScreen_GfxTileMap[] = INCGFX_U32("graphics/bag/menu.bin", ".lz");

const u32 gBattlePyramidBag_Gfx[]          = INCGFX_U32("graphics/bag/bag_pyramid.png", ".4bpp.lz");
const u32 gBattlePyramidBag_Pal[]          = INCGFX_U32("graphics/bag/bag_pyramid.pal", ".gbapal.lz"); // female palette is first and male is second.
const u32 gBattlePyramidBagTilemap[]       = INCGFX_U32("graphics/bag/menu_pyramid.bin", ".lz");
const u32 gBattlePyramidBagInterface_Pal[] = INCGFX_U32("graphics/bag/menu_pyramid.pal", ".gbapal.lz");

const u32 gSwapLineGfx[] = INCGFX_U32("graphics/interface/swap_line.png", ".4bpp.lz");
const u32 gSwapLinePal[] = INCGFX_U32("graphics/interface/swap_line.png", ".gbapal.lz");

const u32 gShopMenu_Gfx[] = INCGFX_U32("graphics/shop/menu.png", ".4bpp.lz");
const u32 gShopMenu_Pal[] = INCGFX_U32("graphics/shop/menu.png", ".gbapal.lz");
const u32 gShopMenu_Tilemap[] = INCGFX_U32("graphics/shop/menu.bin", ".lz");
const u32 gShopMenuMoney_Gfx[] = INCGFX_U32("graphics/shop/money.png", ".4bpp.lz");

// Pokeblock

const u32 gMenuPokeblock_Gfx[] = INCGFX_U32("graphics/pokeblock/menu.png", ".4bpp.lz");
const u32 gMenuPokeblock_Pal[] = INCGFX_U32("graphics/pokeblock/menu.pal", ".gbapal.lz");

const u32 gMenuPokeblockDevice_Gfx[] = INCGFX_U32("graphics/pokeblock/device.png", ".4bpp.lz");
const u32 gMenuPokeblockDevice_Pal[] = INCGFX_U32("graphics/pokeblock/device.png", ".gbapal.lz");

const u32 gMenuPokeblock_Tilemap[] = INCGFX_U32("graphics/pokeblock/menu.bin", ".lz");

const u32 gPokeblock_Gfx[] = INCGFX_U32("graphics/pokeblock/pokeblock.png", ".4bpp.lz");
const u32 gPokeblockRed_Pal[] = INCGFX_U32("graphics/pokeblock/red.pal", ".gbapal.lz");
const u32 gPokeblockBlue_Pal[] = INCGFX_U32("graphics/pokeblock/blue.pal", ".gbapal.lz");
const u32 gPokeblockPink_Pal[] = INCGFX_U32("graphics/pokeblock/pink.pal", ".gbapal.lz");
const u32 gPokeblockGreen_Pal[] = INCGFX_U32("graphics/pokeblock/green.pal", ".gbapal.lz");
const u32 gPokeblockYellow_Pal[] = INCGFX_U32("graphics/pokeblock/yellow.pal", ".gbapal.lz");
const u32 gPokeblockPurple_Pal[] = INCGFX_U32("graphics/pokeblock/purple.pal", ".gbapal.lz");
const u32 gPokeblockIndigo_Pal[] = INCGFX_U32("graphics/pokeblock/indigo.pal", ".gbapal.lz");
const u32 gPokeblockBrown_Pal[] = INCGFX_U32("graphics/pokeblock/brown.pal", ".gbapal.lz");
const u32 gPokeblockLiteBlue_Pal[] = INCGFX_U32("graphics/pokeblock/liteblue.pal", ".gbapal.lz");
const u32 gPokeblockOlive_Pal[] = INCGFX_U32("graphics/pokeblock/olive.pal", ".gbapal.lz");
const u32 gPokeblockGray_Pal[] = INCGFX_U32("graphics/pokeblock/gray.pal", ".gbapal.lz");
const u32 gPokeblockBlack_Pal[] = INCGFX_U32("graphics/pokeblock/black.pal", ".gbapal.lz");
const u32 gPokeblockWhite_Pal[] = INCGFX_U32("graphics/pokeblock/white.pal", ".gbapal.lz");
const u32 gPokeblockGold_Pal[] = INCGFX_U32("graphics/pokeblock/gold.pal", ".gbapal.lz");

const u32 gPokeblockFeedBg_Tilemap[] = INCGFX_U32("graphics/pokeblock/feeding_bg.bin", ".lz");

#include "data/graphics/berries.h"
#include "data/graphics/rayquaza_scene.h"
#include "data/graphics/items.h"
#include "data/graphics/decorations.h"

const u32 gBattleAnimSpritePal_Shock3[] = INCGFX_U32("graphics/battle_anims/sprites/shock_3.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Shock3[] = INCGFX_U32("graphics/battle_anims/sprites/shock_3.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_WhiteFeather[] = INCGFX_U32("graphics/battle_anims/sprites/white_feather.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_WhiteFeather[] = INCGFX_U32("graphics/battle_anims/sprites/white_feather.png", ".4bpp.lz");

const u32 gBattleAnimSpritePal_Sparkle6[] = INCGFX_U32("graphics/battle_anims/sprites/sparkle_6.png", ".gbapal.lz");
const u32 gBattleAnimSpriteGfx_Sparkle6[] = INCGFX_U32("graphics/battle_anims/sprites/sparkle_6.png", ".4bpp.lz");

const u16 gCableCarBg_Pal[]    = INCGFX_U16("graphics/cable_car/bg.png", ".gbapal");
const u16 gCableCar_Pal[]      = INCGFX_U16("graphics/cable_car/cable_car.png", ".gbapal");
const u32 gCableCarBg_Gfx[]    = INCGFX_U32("graphics/cable_car/bg.png", ".4bpp.lz");
const u32 gCableCar_Gfx[]      = INCGFX_U32("graphics/cable_car/cable_car.png", ".4bpp.lz");
const u32 gCableCarDoor_Gfx[]  = INCGFX_U32("graphics/cable_car/door.png", ".4bpp.lz");
const u32 gCableCarCable_Gfx[] = INCGFX_U32("graphics/cable_car/cable.png", ".4bpp.lz");

// Roulette
const u32 gRouletteMenu_Gfx[] = INCGFX_U32("graphics/roulette/window.png", ".4bpp.lz");
const u32 gRouletteWheel_Gfx[] = INCGFX_U32("graphics/roulette/wheel.png", ".8bpp.lz");
const u32 gRouletteCenter_Gfx[] = INCGFX_U32("graphics/roulette/center.png", ".4bpp.lz");
const u32 gRouletteHeaders_Gfx[] = INCGFX_U32("graphics/roulette/headers.png", ".4bpp.lz");
const u32 gRouletteCredit_Gfx[] = INCGFX_U32("graphics/roulette/credit.png", ".4bpp.lz");
const u32 gRouletteNumbers_Gfx[] = INCGFX_U32("graphics/roulette/numbers.png", ".4bpp.lz");
const u32 gRouletteMultiplier_Gfx[] = INCGFX_U32("graphics/roulette/multiplier.png", ".4bpp.lz");

#include "data/graphics/mail.h"

const u16 gFrontierFactoryMenu_Pal[] = INCGFX_U16("graphics/battle_frontier/factory_screen/menu.png", ".gbapal");
const u16 gFrontierFactoryMenu_Gfx[] = INCGFX_U16("graphics/battle_frontier/factory_screen/menu.png", ".4bpp");
const u16 gFrontierFactoryMenu_Tilemap[] = INCBIN_U16("graphics/battle_frontier/factory_screen/menu.bin");

const u32 gFrontierPassMedals_Gfx[] = INCGFX_U32("graphics/frontier_pass/medals.png", ".4bpp.lz");

const u16 gFrontierPassCursor_Pal[] = INCGFX_U16("graphics/frontier_pass/cursor.png", ".gbapal");

const u16 gFrontierPassMapCursor_Pal[] = INCGFX_U16("graphics/frontier_pass/map_cursor.png", ".gbapal");

const u16 gFrontierPassMedalsSilver_Pal[] = INCGFX_U16("graphics/frontier_pass/silver.pal", ".gbapal");
const u16 gFrontierPassMedalsGold_Pal[] = INCGFX_U16("graphics/frontier_pass/gold.pal", ".gbapal");

// Pokédex
const u16 gPokedexBgHoenn_Pal[] = INCGFX_U16("graphics/pokedex/bg_hoenn.pal", ".gbapal");
const u16 gPokedexSearchResults_Pal[] = INCGFX_U16("graphics/pokedex/search_results_bg.pal", ".gbapal");
const u16 gPokedexBgNational_Pal[] = INCGFX_U16("graphics/pokedex/bg_national.pal", ".gbapal");
const u32 gPokedexMenu_Gfx[] = INCGFX_U32("graphics/pokedex/menu.png", ".4bpp.lz");
const u32 gPokedexInterface_Gfx[] = INCGFX_U32("graphics/pokedex/interface.png", ".4bpp.lz");
const u32 gUnused_PokedexNoBall[] = INCGFX_U32("graphics/pokedex/noball_unused.png", ".4bpp.lz");
const u32 gPokedexStartMenuMain_Tilemap[] = INCGFX_U32("graphics/pokedex/start_menu_main.bin", ".lz");
const u32 gPokedexStartMenuSearchResults_Tilemap[] = INCGFX_U32("graphics/pokedex/start_menu_search_results.bin", ".lz");
const u32 gPokedexList_Tilemap[] = INCGFX_U32("graphics/pokedex/list.bin", ".lz");
const u32 gPokedexListUnderlay_Tilemap[] = INCGFX_U32("graphics/pokedex/list_underlay.bin", ".lz");
const u32 gPokedexSizeScreen_Tilemap[] = INCGFX_U32("graphics/pokedex/size_screen.bin", ".lz");
const u32 gPokedexScreenSelectBarMain_Tilemap[] = INCGFX_U32("graphics/pokedex/screen_select_bar_main.bin", ".lz");
const u32 gPokedexScreenSelectBarSubmenu_Tilemap[] = INCGFX_U32("graphics/pokedex/screen_select_bar_submenu.bin", ".lz");
const u32 gPokedexInfoScreen_Tilemap[] = INCGFX_U32("graphics/pokedex/info_screen.bin", ".lz");
const u32 gPokedexCryScreen_Tilemap[] = INCGFX_U32("graphics/pokedex/cry_screen.bin", ".lz");
const u16 gPokedexSearchMenu_Pal[] = INCGFX_U16("graphics/pokedex/search_menu.pal", ".gbapal");
const u32 gPokedexSearchMenu_Gfx[] = INCGFX_U32("graphics/pokedex/search_menu.png", ".4bpp.lz");
const u32 gPokedexSearchMenuNational_Tilemap[] = INCGFX_U32("graphics/pokedex/search_menu_national.bin", ".lz");
const u32 gPokedexSearchMenuHoenn_Tilemap[] = INCGFX_U32("graphics/pokedex/search_menu_hoenn.bin", ".lz");

const u16 gSummaryScreen_MoveEffect_Battle_Tilemap[] = INCBIN_U16("graphics/summary_screen/effect_battle.bin");
const u16 gSummaryScreen_MoveEffect_Contest_Tilemap[] = INCBIN_U16("graphics/summary_screen/effect_contest.bin");
const u16 gSummaryScreen_MoveEffect_Cancel_Tilemap[] = INCBIN_U16("graphics/summary_screen/effect_cancel.bin");

const u16 *gIntroCopyright_Pal = NULL;
const u32 *gIntroCopyright_Gfx = NULL;
const u32 *gIntroCopyright_Tilemap = NULL;

const u16 gPokedexAreaScreenAreaUnknown_Pal[] = INCGFX_U16("graphics/pokedex/area_unknown.png", ".gbapal");
const u32 gPokedexAreaScreenAreaUnknown_Gfx[] = INCGFX_U32("graphics/pokedex/area_unknown.png", ".4bpp.lz");

const u16 gMenuInfoElements1_Pal[] = INCGFX_U16("graphics/interface/menu_info1.pal", ".gbapal");
const u16 gMenuInfoElements2_Pal[] = INCGFX_U16("graphics/interface/menu_info2.pal", ".gbapal");
const u16 gMenuInfoElements3_Pal[] = INCGFX_U16("graphics/interface/menu_info3.pal", ".gbapal");
const u8 gMenuInfoElements_Gfx[] = INCGFX_U8("graphics/interface/menu_info.png", ".4bpp");

const u8 gBagMenuHMIcon_Gfx[] = INCGFX_U8("graphics/bag/hm.png", ".4bpp");

// contest results screen

const u16 gContestResultsTitle_Normal_Tilemap[] = INCBIN_U16("graphics/contest/results_screen/title_normal.bin");
const u16 gContestResultsTitle_Super_Tilemap[]  = INCBIN_U16("graphics/contest/results_screen/title_super.bin");
const u16 gContestResultsTitle_Hyper_Tilemap[]  = INCBIN_U16("graphics/contest/results_screen/title_hyper.bin");
const u16 gContestResultsTitle_Master_Tilemap[] = INCBIN_U16("graphics/contest/results_screen/title_master.bin");
const u16 gContestResultsTitle_Link_Tilemap[]   = INCBIN_U16("graphics/contest/results_screen/title_link.bin");
const u16 gContestResultsTitle_Cool_Tilemap[]   = INCBIN_U16("graphics/contest/results_screen/title_cool.bin");
const u16 gContestResultsTitle_Beauty_Tilemap[] = INCBIN_U16("graphics/contest/results_screen/title_beauty.bin");
const u16 gContestResultsTitle_Cute_Tilemap[]   = INCBIN_U16("graphics/contest/results_screen/title_cute.bin");
const u16 gContestResultsTitle_Smart_Tilemap[]  = INCBIN_U16("graphics/contest/results_screen/title_smart.bin");
const u16 gContestResultsTitle_Tough_Tilemap[]  = INCBIN_U16("graphics/contest/results_screen/title_tough.bin");
const u16 gContestResultsTitle_Tilemap[]        = INCBIN_U16("graphics/contest/results_screen/title.bin");

// PokéNav

const u16 *gPokenavCondition_Pal = NULL;
const u32 *gPokenavCondition_Gfx = NULL;
const u32 *gPokenavCondition_Tilemap = NULL;

const u16 *gPokenavOptions_Tilemap = NULL;
const u32 *gPokenavOptions_Gfx = NULL;
const u16 *gPokenavOptions_Pal = NULL;

const u16 *gPokenavHeader_Pal = NULL;
const u32 *gPokenavHeader_Gfx = NULL; // TODO: use width 9 and makefile rule for cleanliness, make wasnt behaving, didnt want to apply num_tiles to this
const u32 *gPokenavHeader_Tilemap = NULL;

const u16 *gPokenavLeftHeader_Pal = NULL;
const u32 *gPokenavLeftHeaderBeauty_Gfx = NULL;
const u32 *gPokenavLeftHeaderSmart_Gfx = NULL;
const u32 *gPokenavLeftHeaderCondition_Gfx = NULL;
const u32 *gPokenavLeftHeaderCute_Gfx = NULL;
const u32 *gPokenavLeftHeaderMatchCall_Gfx = NULL;
const u32 *gPokenavLeftHeaderMainMenu_Gfx = NULL;
const u32 *gPokenavLeftHeaderHoennMap_Gfx = NULL;
const u32 *gPokenavLeftHeaderRibbons_Gfx = NULL;
const u32 *gPokenavLeftHeaderSearch_Gfx = NULL;
const u32 *gPokenavLeftHeaderTough_Gfx = NULL;
const u32 *gPokenavLeftHeaderCool_Gfx = NULL;
const u32 *gPokenavLeftHeaderParty_Gfx = NULL;

const u16 *gPokenavMessageBox_Pal = NULL;
const u32 *gPokenavMessageBox_Gfx = NULL;
const u32 *gPokenavMessageBox_Tilemap = NULL;

const u16 gRegionMapCityZoomTiles_Pal[] = INCGFX_U16("graphics/pokenav/region_map/zoom_tiles.png", ".gbapal");
const u32 gRegionMapCityZoomText_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/city_zoom_text.png", ".4bpp.lz");

const u16 *gPokenavConditionCancel_Pal = NULL;
const u8 *gPokenavConditionCancel_Gfx = NULL;

const u16 gMonMarkingsMenu_Pal[] = INCGFX_U16("graphics/interface/mon_markings_menu.png", ".gbapal");
const u8 gMonMarkingsMenu_Gfx[] = INCGFX_U8("graphics/interface/mon_markings_menu.png", ".4bpp");

const u16 gBerryBlenderMiscPalette[] = INCGFX_U16("graphics/berry_blender/misc.pal", ".gbapal");
const u16 gBerryBlenderArrowPalette[] = INCGFX_U16("graphics/berry_blender/arrow.png", ".gbapal");
const u8 gBerryBlenderBetaArrow_Gfx[] = INCGFX_U8("graphics/berry_blender/arrow_old.png", ".4bpp"); //unused
const u8 gBerryBlenderScoreSymbols_Gfx[] = INCGFX_U8("graphics/berry_blender/score_symbols.png", ".4bpp");
const u8 gBerryBlenderParticles_Gfx[] = INCGFX_U8("graphics/berry_blender/particles.png", ".4bpp");
static const u8 sEmpty0[0x120] = {0};
const u8 gBerryBlenderCountdownNumbers_Gfx[] = INCGFX_U8("graphics/berry_blender/countdown_numbers.png", ".4bpp");
const u8 gBerryBlenderStart_Gfx[] = INCGFX_U8("graphics/berry_blender/start.png", ".4bpp");
static const u8 sEmpty1[0x200] = {0};
const u8 gBerryBlenderPlayerArrow_Gfx[] = INCGFX_U8("graphics/berry_blender/arrow.png", ".4bpp");
static const u8 sEmpty2[0x2C0] = {0};

const u16 gEasyChatRectangleCursor_Pal[] = INCGFX_U16("graphics/easy_chat/rectangle_cursor.png", ".gbapal");
const u32 gEasyChatRectangleCursor_Gfx[] = INCGFX_U32("graphics/easy_chat/rectangle_cursor.png", ".4bpp.lz");

const u16 gEasyChatButtonWindow_Pal[] = INCGFX_U16("graphics/easy_chat/button_window.png", ".gbapal");
const u32 gEasyChatButtonWindow_Gfx[] = INCGFX_U32("graphics/easy_chat/button_window.png", ".4bpp.lz");

const u32 gEasyChatMode_Gfx[] = INCGFX_U32("graphics/easy_chat/mode.png", ".4bpp.lz");
const u16 gEasyChatMode_Pal[] = INCGFX_U16("graphics/easy_chat/mode.png", ".gbapal");

const u32 gEasyChatWindow_Gfx[] = INCGFX_U32("graphics/easy_chat/window.png", ".4bpp.lz"); // uses mode pal
const u32 gEasyChatWindow_Tilemap[] = INCGFX_U32("graphics/easy_chat/window.bin", ".lz");

const u16 gWallClockMale_Pal[]      = INCGFX_U16("graphics/wallclock/male.pal", ".gbapal");
const u16 gWallClockFemale_Pal[]    = INCGFX_U16("graphics/wallclock/female.pal", ".gbapal");
const u32 gWallClock_Gfx[]          = INCGFX_U32("graphics/wallclock/clock.png", ".4bpp.lz");
const u32 gWallClockStart_Tilemap[] = INCGFX_U32("graphics/wallclock/clock_start.bin", ".lz");
const u32 gWallClockView_Tilemap[]  = INCGFX_U32("graphics/wallclock/clock_view.bin", ".lz");

const u16 gUsePokeblockCondition_Pal[] = INCGFX_U16("graphics/pokeblock/use_screen/condition.png", ".gbapal");
const u32 gUsePokeblockCondition_Gfx[] = INCGFX_U32("graphics/pokeblock/use_screen/condition.png", ".4bpp.lz");

const u16 gUsePokeblockUpDown_Pal[] = INCGFX_U16("graphics/pokeblock/use_screen/updown.png", ".gbapal");
const u8 gUsePokeblockUpDown_Gfx[] = INCGFX_U8("graphics/pokeblock/use_screen/updown.png", ".4bpp");

const u16 gUsePokeblockGraph_Pal[] = INCGFX_U16("graphics/pokeblock/use_screen/graph.png", ".gbapal");
const u32 gUsePokeblockGraph_Gfx[] = INCGFX_U32("graphics/pokeblock/use_screen/graph.png", ".4bpp.lz");

const u32 gUsePokeblockGraph_Tilemap[] = INCGFX_U32("graphics/pokeblock/use_screen/graph.bin", ".lz");
const u16 gUsePokeblockNatureWin_Pal[] = INCGFX_U16("graphics/pokeblock/use_screen/nature.pal", ".gbapal");

#include "data/graphics/slot_machine.h"

// trainer card

const u16 gHoennTrainerCardGreen_Pal[] = INCGFX_U16("graphics/trainer_card/green.pal", ".gbapal");
const u32 gHoennTrainerCard_Gfx[] = INCGFX_U32("graphics/trainer_card/tiles.png", ".4bpp.lz");
const u32 gHoennTrainerCardBg_Tilemap[] = INCGFX_U32("graphics/trainer_card/bg.bin", ".lz");
const u32 gHoennTrainerCardFront_Tilemap[] = INCGFX_U32("graphics/trainer_card/front.bin", ".lz");
const u32 gHoennTrainerCardBack_Tilemap[] = INCGFX_U32("graphics/trainer_card/back.bin", ".lz");
const u32 gHoennTrainerCardFrontLink_Tilemap[] = INCGFX_U32("graphics/trainer_card/front_link.bin", ".lz");

const u16 gKantoTrainerCardBlue_Pal[] = INCGFX_U16("graphics/trainer_card/frlg/blue.pal", ".gbapal");
const u32 gKantoTrainerCard_Gfx[] = INCGFX_U32("graphics/trainer_card/frlg/tiles.png", ".4bpp.lz");
const u32 gKantoTrainerCardBg_Tilemap[] = INCGFX_U32("graphics/trainer_card/frlg/bg.bin", ".lz");
const u32 gKantoTrainerCardFront_Tilemap[] = INCGFX_U32("graphics/trainer_card/frlg/front.bin", ".lz");
const u32 gKantoTrainerCardBack_Tilemap[] = INCGFX_U32("graphics/trainer_card/frlg/back.bin", ".lz");
const u32 gKantoTrainerCardFrontLink_Tilemap[] = INCGFX_U32("graphics/trainer_card/frlg/front_link.bin", ".lz");

// Pokémon storage system

const u32 gStorageSystemMenu_Gfx[] = INCGFX_U32("graphics/pokemon_storage/menu.png", ".4bpp.lz");
const u16 gStorageSystemPartyMenu_Pal[] = INCGFX_U16("graphics/pokemon_storage/party_menu.pal", ".gbapal");
const u32 gStorageSystemPartyMenu_Tilemap[] = INCGFX_U32("graphics/pokemon_storage/party_menu.bin", ".lz");

// naming screen

const u16 gNamingScreenMenu_Pal[6][16] =
{
    INCGFX_U16("graphics/naming_screen/menu.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/page_swap_upper.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/page_swap_lower.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/page_swap_others.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/buttons.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/cursor.pal", ".gbapal"),
};
const u32 gNamingScreenMenu_Gfx[]                = INCGFX_U32("graphics/naming_screen/menu.png", ".4bpp.lz");
const u32 gNamingScreenPageSwapFrame_Gfx[]       = INCGFX_U32("graphics/naming_screen/page_swap_frame.png", ".4bpp");
const u32 gNamingScreenBackButton_Gfx[]          = INCGFX_U32("graphics/naming_screen/back_button.png", ".4bpp");
const u32 gNamingScreenOKButton_Gfx[]            = INCGFX_U32("graphics/naming_screen/ok_button.png", ".4bpp");
const u32 gNamingScreenPageSwapUpper_Gfx[]       = INCGFX_U32("graphics/naming_screen/page_swap_upper.png", ".4bpp");
const u32 gNamingScreenPageSwapLower_Gfx[]       = INCGFX_U32("graphics/naming_screen/page_swap_lower.png", ".4bpp");
const u32 gNamingScreenPageSwapOthers_Gfx[]      = INCGFX_U32("graphics/naming_screen/page_swap_others.png", ".4bpp");
const u32 gNamingScreenCursor_Gfx[]              = INCGFX_U32("graphics/naming_screen/cursor.png", ".4bpp", "-num_tiles 5 -Wnum_tiles");
const u32 gNamingScreenCursorSquished_Gfx[]      = INCGFX_U32("graphics/naming_screen/cursor_squished.png", ".4bpp", "-num_tiles 5 -Wnum_tiles");
const u32 gNamingScreenCursorFilled_Gfx[]        = INCGFX_U32("graphics/naming_screen/cursor_filled.png", ".4bpp", "-num_tiles 5 -Wnum_tiles");
const u32 gNamingScreenPageSwapButton_Gfx[]      = INCGFX_U32("graphics/naming_screen/page_swap_button.png", ".4bpp");
const u32 gNamingScreenInputArrow_Gfx[]          = INCGFX_U32("graphics/naming_screen/input_arrow.png", ".4bpp");
const u32 gNamingScreenUnderscore_Gfx[]          = INCGFX_U32("graphics/naming_screen/underscore.png", ".4bpp");
const u32 gNamingScreenBackground_Tilemap[]      = INCGFX_U32("graphics/naming_screen/background.bin", ".lz");
const u32 gNamingScreenKeyboardUpper_Tilemap[]   = INCGFX_U32("graphics/naming_screen/keyboard_upper.bin", ".lz");
const u32 gNamingScreenKeyboardLower_Tilemap[]   = INCGFX_U32("graphics/naming_screen/keyboard_lower.bin", ".lz");
const u32 gNamingScreenKeyboardSymbols_Tilemap[] = INCGFX_U32("graphics/naming_screen/keyboard_symbols.bin", ".lz");

// union room chat
const u16 gUnionRoomChat_Background_Pal[] = INCGFX_U16("graphics/union_room_chat/background.png", ".gbapal");
const u32 gUnionRoomChat_Background_Gfx[] = INCGFX_U32("graphics/union_room_chat/background.png", ".4bpp.lz");
const u32 gUnionRoomChat_Background_Tilemap[] = INCGFX_U32("graphics/union_room_chat/background.bin", ".lz");
const u16 gUnionRoomChat_InputText_Pal[] = INCGFX_U16("graphics/union_room_chat/input_text.pal", ".gbapal");
const u16 gUnionRoomChat_Keyboard_Pal[] = INCGFX_U16("graphics/union_room_chat/keyboard.png", ".gbapal");
const u32 gUnionRoomChat_Keyboard_Gfx[] = INCGFX_U32("graphics/union_room_chat/keyboard.png", ".4bpp.lz");
const u32 gUnionRoomChat_Keyboard_Tilemap[] = INCGFX_U32("graphics/union_room_chat/keyboard.bin", ".lz");
const u32 gUnionRoomChat_RButtonLabels[] = INCGFX_U32("graphics/union_room_chat/r_button_labels.png", ".4bpp.lz");

const u16 gTilesetPalettes_General[][16] =
{
    INCGFX_U16("data/tilesets/primary/general/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_General_Summer[][16] =
{
    INCGFX_U16("data/tilesets/primary/general/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/summer/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/summer/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/summer/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/summer/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_General_Autumn[][16] =
{
    INCGFX_U16("data/tilesets/primary/general/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/autumn/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/autumn/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/autumn/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/autumn/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_General_Winter[][16] =
{
    INCGFX_U16("data/tilesets/primary/general/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/winter/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/winter/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/winter/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/winter/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_General[] = INCGFX_U32("data/tilesets/primary/general/tiles.png", ".4bpp.lz");

// trade/egg hatch

const u16 gTradeGba_Pal[] = INCGFX_U16("graphics/trade/gba.pal", ".gbapal");
const u16 gTradeGba2_Pal[] = INCGFX_U16("graphics/trade/gba_pal2.pal", ".gbapal");
const u8 gTradeGba_Gfx[] = INCGFX_U8("graphics/trade/gba.png", ".4bpp");

static const u16 sEmptyPal[16] = {0};

#include "data/graphics/berry_fix.h"

// Trade
const u16 gTradeMenu_Pal[] = INCGFX_U16("graphics/trade/menu.pal", ".gbapal");
const u16 gTradeCursor_Pal[] = INCGFX_U16("graphics/trade/cursor.pal", ".gbapal");
const u8 gTradeMenu_Gfx[] = INCGFX_U8("graphics/trade/menu.png", ".4bpp");
const u8 gTradeCursor_Gfx[] = INCGFX_U8("graphics/trade/cursor.png", ".4bpp");
const u16 gTradeUnused_Tilemap[] = INCBIN_U16("graphics/trade/unused.bin");
const u16 gTradeMenu_Tilemap[] = INCBIN_U16("graphics/trade/menu.bin");
const u16 gTradeMenuMonBox_Tilemap[] = INCBIN_U16("graphics/trade/menu_mon_box.bin");

const u16 gMessageBox_Pal[] = INCGFX_U16("graphics/text_window/message_box.png", ".gbapal");
const u8 gMessageBox_Gfx[] = INCGFX_U8("graphics/text_window/message_box.png", ".4bpp");

const u32 gWallpaperIcon_Cross[] = INCGFX_U32("graphics/pokemon_storage/wallpapers/icons/cross.png", ".4bpp.lz");
const u32 gWallpaperIcon_Bolt[] = INCGFX_U32("graphics/pokemon_storage/wallpapers/icons/bolt.png", ".4bpp.lz");
const u32 gWallpaperIcon_Plusle[] = INCGFX_U32("graphics/pokemon_storage/wallpapers/icons/plusle.png", ".4bpp.lz");

const u16 gWallpaperPalettes_Horizontal[][16] =
{
    INCGFX_U16("graphics/pokemon_storage/wallpapers/friends_frame2.png", ".gbapal"),
    INCGFX_U16("graphics/pokemon_storage/wallpapers/horizontal/bg.png", ".gbapal"),
};

const u32 gWallpaperTiles_Horizontal[] = INCGFX_U32("graphics/pokemon_storage/wallpapers/horizontal/tiles.4bpp", ".lz");
const u32 gWallpaperTilemap_Horizontal[] = INCGFX_U32("graphics/pokemon_storage/wallpapers/horizontal/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Ribbon[][16] =
{
    INCGFX_U16("graphics/pokemon_storage/wallpapers/ribbon/frame.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon_storage/wallpapers/ribbon/bg.png", ".gbapal"),
};

const u32 gWallpaperTiles_Ribbon[] = INCGFX_U32("graphics/pokemon_storage/wallpapers/ribbon/tiles.4bpp", ".lz");
const u32 gWallpaperTilemap_Ribbon[] = INCGFX_U32("graphics/pokemon_storage/wallpapers/ribbon/tilemap.bin", ".lz");

const u16 *gPokenavRibbonsSummaryBg_Pal = NULL;
const u32 *gPokenavRibbonsSummaryBg_Gfx = NULL;
const u32 *gPokenavRibbonsSummaryBg_Tilemap = NULL;

const u16 gMonIconPalettes[][16] =
{
    INCGFX_U16("graphics/pokemon/icon_palettes/icon_palette_0.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/icon_palettes/icon_palette_1.pal", ".gbapal"),
    INCGFX_U16("graphics/pokemon/icon_palettes/icon_palette_2.pal", ".gbapal"),
};

const u16 gTitleScreenBgPalettes[]         = INCBIN_U16("graphics/title_screen/pokemon_logo.gbapal",
                                                        "graphics/title_screen/rayquaza_and_clouds.gbapal");
const u16 gTitleScreenEmeraldVersionPal[]  = INCGFX_U16("graphics/title_screen/emerald_version.png", ".gbapal");
const u32 gTitleScreenCloudsTilemap[]      = INCGFX_U32("graphics/title_screen/clouds.bin", ".lz");
const u32 gTitleScreenPokemonLogoGfx[]     = INCGFX_U32("graphics/title_screen/pokemon_logo.png", ".8bpp.lz");
const u32 gTitleScreenEmeraldVersionGfx[]  = INCGFX_U32("graphics/title_screen/emerald_version.png", ".8bpp.lz", "-mwidth 8 -mheight 4");
const u16 gTitleScreenPressStartPal[]      = INCGFX_U16("graphics/title_screen/press_start.png", ".gbapal");
const u32 gTitleScreenPressStartGfx[]      = INCGFX_U32("graphics/title_screen/press_start.png", ".4bpp.lz", "-mwidth 4 -mheight 1 -num_tiles 48 -Wnum_tiles");
const u32 gTitleScreenPokemonLogoTilemap[] = INCGFX_U32("graphics/title_screen/pokemon_logo.bin", ".lz");

const u16 gFrontierPassBg_Pal[][16]                      = INCGFX_U16("graphics/frontier_pass/bg.png", ".gbapal"); // 8 x 16
const u32 gFrontierPassBg_Gfx[]                          = INCGFX_U32("graphics/frontier_pass/bg.png", ".4bpp.lz");
const u32 gFrontierPassMapAndCard_Gfx[]                  = INCGFX_U32("graphics/frontier_pass/map_and_card.png", ".8bpp.lz");
const u32 gFrontierPassBg_Tilemap[]                      = INCGFX_U32("graphics/frontier_pass/bg.bin", ".lz");
const u32 gFrontierPassCancelButton_Tilemap[]            = INCBIN_U32("graphics/frontier_pass/cancel.bin");
const u32 gFrontierPassCancelButtonHighlighted_Tilemap[] = INCBIN_U32("graphics/frontier_pass/cancel_highlighted.bin");

// Berry Crush
const u16 gBerryCrush_Crusher_Pal[] = INCGFX_U16("graphics/berry_crush/crusher.png", ".gbapal");
const u32 gBerryCrush_Crusher_Gfx[] = INCGFX_U32("graphics/berry_crush/crusher.png", ".4bpp.lz");
const u32 gBerryCrush_TextWindows_Tilemap[] = INCGFX_U32("graphics/berry_crush/text_windows.bin", ".lz");
const u16 gCategoryIcons_Pal[] = INCGFX_U16("graphics/interface/category_icons.png", ".gbapal");
const u32 gCategoryIcons_Gfx[] = INCGFX_U32("graphics/interface/category_icons.png", ".4bpp.lz");

// random garbage at the end.
static const u8 sEmpty3[0x54BAC] = {0};
static const u8 sUnused1[]       = {0x0D, 0x00, 0x58, 0x02};
static const u8 sEmpty4[0x1145]  = {0};
static const u8 sUnused2[]       = {0x02};
static const u8 sEmpty5[0x3242]  = {0};
static const u8 sUnused3[]       = {0x40};
static const u8 sEmpty6[0x13]    = {0};

const u32 gMonFrontPic_TURTWIG[] = INCGFX_U32("graphics/pokemon/turtwig/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TURTWIG[] = INCGFX_U32("graphics/pokemon/turtwig/back.png", ".4bpp.lz");
const u32 gMonPalette_TURTWIG[] = INCGFX_U32("graphics/pokemon/turtwig/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TURTWIG[] = INCGFX_U32("graphics/pokemon/turtwig/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TURTWIG[] = INCGFX_U8("graphics/pokemon/turtwig/icon.png", ".4bpp");
const u32 gMonFrontPic_GROTLE[] = INCGFX_U32("graphics/pokemon/grotle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GROTLE[] = INCGFX_U32("graphics/pokemon/grotle/back.png", ".4bpp.lz");
const u32 gMonPalette_GROTLE[] = INCGFX_U32("graphics/pokemon/grotle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GROTLE[] = INCGFX_U32("graphics/pokemon/grotle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GROTLE[] = INCGFX_U8("graphics/pokemon/grotle/icon.png", ".4bpp");
const u32 gMonFrontPic_TORTERRA[] = INCGFX_U32("graphics/pokemon/torterra/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TORTERRA[] = INCGFX_U32("graphics/pokemon/torterra/back.png", ".4bpp.lz");
const u32 gMonPalette_TORTERRA[] = INCGFX_U32("graphics/pokemon/torterra/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TORTERRA[] = INCGFX_U32("graphics/pokemon/torterra/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TORTERRA[] = INCGFX_U8("graphics/pokemon/torterra/icon.png", ".4bpp");
const u32 gMonFrontPic_CHIMCHAR[] = INCGFX_U32("graphics/pokemon/chimchar/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHIMCHAR[] = INCGFX_U32("graphics/pokemon/chimchar/back.png", ".4bpp.lz");
const u32 gMonPalette_CHIMCHAR[] = INCGFX_U32("graphics/pokemon/chimchar/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHIMCHAR[] = INCGFX_U32("graphics/pokemon/chimchar/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHIMCHAR[] = INCGFX_U8("graphics/pokemon/chimchar/icon.png", ".4bpp");
const u32 gMonFrontPic_MONFERNO[] = INCGFX_U32("graphics/pokemon/monferno/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MONFERNO[] = INCGFX_U32("graphics/pokemon/monferno/back.png", ".4bpp.lz");
const u32 gMonPalette_MONFERNO[] = INCGFX_U32("graphics/pokemon/monferno/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MONFERNO[] = INCGFX_U32("graphics/pokemon/monferno/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MONFERNO[] = INCGFX_U8("graphics/pokemon/monferno/icon.png", ".4bpp");
const u32 gMonFrontPic_INFERNAPE[] = INCGFX_U32("graphics/pokemon/infernape/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_INFERNAPE[] = INCGFX_U32("graphics/pokemon/infernape/back.png", ".4bpp.lz");
const u32 gMonPalette_INFERNAPE[] = INCGFX_U32("graphics/pokemon/infernape/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_INFERNAPE[] = INCGFX_U32("graphics/pokemon/infernape/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_INFERNAPE[] = INCGFX_U8("graphics/pokemon/infernape/icon.png", ".4bpp");
const u32 gMonFrontPic_PIPLUP[] = INCGFX_U32("graphics/pokemon/piplup/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PIPLUP[] = INCGFX_U32("graphics/pokemon/piplup/back.png", ".4bpp.lz");
const u32 gMonPalette_PIPLUP[] = INCGFX_U32("graphics/pokemon/piplup/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PIPLUP[] = INCGFX_U32("graphics/pokemon/piplup/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PIPLUP[] = INCGFX_U8("graphics/pokemon/piplup/icon.png", ".4bpp");
const u32 gMonFrontPic_PRINPLUP[] = INCGFX_U32("graphics/pokemon/prinplup/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PRINPLUP[] = INCGFX_U32("graphics/pokemon/prinplup/back.png", ".4bpp.lz");
const u32 gMonPalette_PRINPLUP[] = INCGFX_U32("graphics/pokemon/prinplup/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PRINPLUP[] = INCGFX_U32("graphics/pokemon/prinplup/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PRINPLUP[] = INCGFX_U8("graphics/pokemon/prinplup/icon.png", ".4bpp");
const u32 gMonFrontPic_EMPOLEON[] = INCGFX_U32("graphics/pokemon/empoleon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_EMPOLEON[] = INCGFX_U32("graphics/pokemon/empoleon/back.png", ".4bpp.lz");
const u32 gMonPalette_EMPOLEON[] = INCGFX_U32("graphics/pokemon/empoleon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_EMPOLEON[] = INCGFX_U32("graphics/pokemon/empoleon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_EMPOLEON[] = INCGFX_U8("graphics/pokemon/empoleon/icon.png", ".4bpp");
const u32 gMonFrontPic_STARLY[] = INCGFX_U32("graphics/pokemon/starly/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_STARLY[] = INCGFX_U32("graphics/pokemon/starly/back.png", ".4bpp.lz");
const u32 gMonPalette_STARLY[] = INCGFX_U32("graphics/pokemon/starly/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STARLY[] = INCGFX_U32("graphics/pokemon/starly/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STARLY[] = INCGFX_U8("graphics/pokemon/starly/icon.png", ".4bpp");
const u32 gMonFrontPic_STARAVIA[] = INCGFX_U32("graphics/pokemon/staravia/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_STARAVIA[] = INCGFX_U32("graphics/pokemon/staravia/back.png", ".4bpp.lz");
const u32 gMonPalette_STARAVIA[] = INCGFX_U32("graphics/pokemon/staravia/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STARAVIA[] = INCGFX_U32("graphics/pokemon/staravia/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STARAVIA[] = INCGFX_U8("graphics/pokemon/staravia/icon.png", ".4bpp");
const u32 gMonFrontPic_STARAPTOR[] = INCGFX_U32("graphics/pokemon/staraptor/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_STARAPTOR[] = INCGFX_U32("graphics/pokemon/staraptor/back.png", ".4bpp.lz");
const u32 gMonPalette_STARAPTOR[] = INCGFX_U32("graphics/pokemon/staraptor/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STARAPTOR[] = INCGFX_U32("graphics/pokemon/staraptor/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STARAPTOR[] = INCGFX_U8("graphics/pokemon/staraptor/icon.png", ".4bpp");
const u32 gMonFrontPic_BIDOOF[] = INCGFX_U32("graphics/pokemon/bidoof/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BIDOOF[] = INCGFX_U32("graphics/pokemon/bidoof/back.png", ".4bpp.lz");
const u32 gMonPalette_BIDOOF[] = INCGFX_U32("graphics/pokemon/bidoof/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BIDOOF[] = INCGFX_U32("graphics/pokemon/bidoof/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BIDOOF[] = INCGFX_U8("graphics/pokemon/bidoof/icon.png", ".4bpp");
const u32 gMonFrontPic_BIBAREL[] = INCGFX_U32("graphics/pokemon/bibarel/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BIBAREL[] = INCGFX_U32("graphics/pokemon/bibarel/back.png", ".4bpp.lz");
const u32 gMonPalette_BIBAREL[] = INCGFX_U32("graphics/pokemon/bibarel/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BIBAREL[] = INCGFX_U32("graphics/pokemon/bibarel/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BIBAREL[] = INCGFX_U8("graphics/pokemon/bibarel/icon.png", ".4bpp");
const u32 gMonFrontPic_KRICKETOT[] = INCGFX_U32("graphics/pokemon/kricketot/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KRICKETOT[] = INCGFX_U32("graphics/pokemon/kricketot/back.png", ".4bpp.lz");
const u32 gMonPalette_KRICKETOT[] = INCGFX_U32("graphics/pokemon/kricketot/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KRICKETOT[] = INCGFX_U32("graphics/pokemon/kricketot/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KRICKETOT[] = INCGFX_U8("graphics/pokemon/kricketot/icon.png", ".4bpp");
const u32 gMonFrontPic_KRICKETUNE[] = INCGFX_U32("graphics/pokemon/kricketune/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KRICKETUNE[] = INCGFX_U32("graphics/pokemon/kricketune/back.png", ".4bpp.lz");
const u32 gMonPalette_KRICKETUNE[] = INCGFX_U32("graphics/pokemon/kricketune/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KRICKETUNE[] = INCGFX_U32("graphics/pokemon/kricketune/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KRICKETUNE[] = INCGFX_U8("graphics/pokemon/kricketune/icon.png", ".4bpp");
const u32 gMonFrontPic_SHINX[] = INCGFX_U32("graphics/pokemon/shinx/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SHINX[] = INCGFX_U32("graphics/pokemon/shinx/back.png", ".4bpp.lz");
const u32 gMonPalette_SHINX[] = INCGFX_U32("graphics/pokemon/shinx/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SHINX[] = INCGFX_U32("graphics/pokemon/shinx/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SHINX[] = INCGFX_U8("graphics/pokemon/shinx/icon.png", ".4bpp");
const u32 gMonFrontPic_LUXIO[] = INCGFX_U32("graphics/pokemon/luxio/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LUXIO[] = INCGFX_U32("graphics/pokemon/luxio/back.png", ".4bpp.lz");
const u32 gMonPalette_LUXIO[] = INCGFX_U32("graphics/pokemon/luxio/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LUXIO[] = INCGFX_U32("graphics/pokemon/luxio/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LUXIO[] = INCGFX_U8("graphics/pokemon/luxio/icon.png", ".4bpp");
const u32 gMonFrontPic_LUXRAY[] = INCGFX_U32("graphics/pokemon/luxray/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LUXRAY[] = INCGFX_U32("graphics/pokemon/luxray/back.png", ".4bpp.lz");
const u32 gMonPalette_LUXRAY[] = INCGFX_U32("graphics/pokemon/luxray/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LUXRAY[] = INCGFX_U32("graphics/pokemon/luxray/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LUXRAY[] = INCGFX_U8("graphics/pokemon/luxray/icon.png", ".4bpp");
const u32 gMonFrontPic_BUDEW[] = INCGFX_U32("graphics/pokemon/budew/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BUDEW[] = INCGFX_U32("graphics/pokemon/budew/back.png", ".4bpp.lz");
const u32 gMonPalette_BUDEW[] = INCGFX_U32("graphics/pokemon/budew/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BUDEW[] = INCGFX_U32("graphics/pokemon/budew/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BUDEW[] = INCGFX_U8("graphics/pokemon/budew/icon.png", ".4bpp");
const u32 gMonFrontPic_ROSERADE[] = INCGFX_U32("graphics/pokemon/roserade/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ROSERADE[] = INCGFX_U32("graphics/pokemon/roserade/back.png", ".4bpp.lz");
const u32 gMonPalette_ROSERADE[] = INCGFX_U32("graphics/pokemon/roserade/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ROSERADE[] = INCGFX_U32("graphics/pokemon/roserade/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ROSERADE[] = INCGFX_U8("graphics/pokemon/roserade/icon.png", ".4bpp");
const u32 gMonFrontPic_CRANIDOS[] = INCGFX_U32("graphics/pokemon/cranidos/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CRANIDOS[] = INCGFX_U32("graphics/pokemon/cranidos/back.png", ".4bpp.lz");
const u32 gMonPalette_CRANIDOS[] = INCGFX_U32("graphics/pokemon/cranidos/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CRANIDOS[] = INCGFX_U32("graphics/pokemon/cranidos/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CRANIDOS[] = INCGFX_U8("graphics/pokemon/cranidos/icon.png", ".4bpp");
const u32 gMonFrontPic_RAMPARDOS[] = INCGFX_U32("graphics/pokemon/rampardos/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_RAMPARDOS[] = INCGFX_U32("graphics/pokemon/rampardos/back.png", ".4bpp.lz");
const u32 gMonPalette_RAMPARDOS[] = INCGFX_U32("graphics/pokemon/rampardos/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RAMPARDOS[] = INCGFX_U32("graphics/pokemon/rampardos/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RAMPARDOS[] = INCGFX_U8("graphics/pokemon/rampardos/icon.png", ".4bpp");
const u32 gMonFrontPic_SHIELDON[] = INCGFX_U32("graphics/pokemon/shieldon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SHIELDON[] = INCGFX_U32("graphics/pokemon/shieldon/back.png", ".4bpp.lz");
const u32 gMonPalette_SHIELDON[] = INCGFX_U32("graphics/pokemon/shieldon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SHIELDON[] = INCGFX_U32("graphics/pokemon/shieldon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SHIELDON[] = INCGFX_U8("graphics/pokemon/shieldon/icon.png", ".4bpp");
const u32 gMonFrontPic_BASTIODON[] = INCGFX_U32("graphics/pokemon/bastiodon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BASTIODON[] = INCGFX_U32("graphics/pokemon/bastiodon/back.png", ".4bpp.lz");
const u32 gMonPalette_BASTIODON[] = INCGFX_U32("graphics/pokemon/bastiodon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BASTIODON[] = INCGFX_U32("graphics/pokemon/bastiodon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BASTIODON[] = INCGFX_U8("graphics/pokemon/bastiodon/icon.png", ".4bpp");
const u32 gMonFrontPic_BURMY[] = INCGFX_U32("graphics/pokemon/burmy/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BURMY[] = INCGFX_U32("graphics/pokemon/burmy/back.png", ".4bpp.lz");
const u32 gMonPalette_BURMY[] = INCGFX_U32("graphics/pokemon/burmy/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BURMY[] = INCGFX_U32("graphics/pokemon/burmy/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BURMY[] = INCGFX_U8("graphics/pokemon/burmy/icon.png", ".4bpp");
const u32 gMonFrontPic_WORMADAM[] = INCGFX_U32("graphics/pokemon/wormadam/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_WORMADAM[] = INCGFX_U32("graphics/pokemon/wormadam/back.png", ".4bpp.lz");
const u32 gMonPalette_WORMADAM[] = INCGFX_U32("graphics/pokemon/wormadam/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WORMADAM[] = INCGFX_U32("graphics/pokemon/wormadam/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WORMADAM[] = INCGFX_U8("graphics/pokemon/wormadam/icon.png", ".4bpp");
const u32 gMonFrontPic_MOTHIM[] = INCGFX_U32("graphics/pokemon/mothim/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MOTHIM[] = INCGFX_U32("graphics/pokemon/mothim/back.png", ".4bpp.lz");
const u32 gMonPalette_MOTHIM[] = INCGFX_U32("graphics/pokemon/mothim/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MOTHIM[] = INCGFX_U32("graphics/pokemon/mothim/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MOTHIM[] = INCGFX_U8("graphics/pokemon/mothim/icon.png", ".4bpp");
const u32 gMonFrontPic_COMBEE[] = INCGFX_U32("graphics/pokemon/combee/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_COMBEE[] = INCGFX_U32("graphics/pokemon/combee/back.png", ".4bpp.lz");
const u32 gMonPalette_COMBEE[] = INCGFX_U32("graphics/pokemon/combee/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_COMBEE[] = INCGFX_U32("graphics/pokemon/combee/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_COMBEE[] = INCGFX_U8("graphics/pokemon/combee/icon.png", ".4bpp");
const u32 gMonFrontPic_VESPIQUEN[] = INCGFX_U32("graphics/pokemon/vespiquen/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VESPIQUEN[] = INCGFX_U32("graphics/pokemon/vespiquen/back.png", ".4bpp.lz");
const u32 gMonPalette_VESPIQUEN[] = INCGFX_U32("graphics/pokemon/vespiquen/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VESPIQUEN[] = INCGFX_U32("graphics/pokemon/vespiquen/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VESPIQUEN[] = INCGFX_U8("graphics/pokemon/vespiquen/icon.png", ".4bpp");
const u32 gMonFrontPic_PACHIRISU[] = INCGFX_U32("graphics/pokemon/pachirisu/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PACHIRISU[] = INCGFX_U32("graphics/pokemon/pachirisu/back.png", ".4bpp.lz");
const u32 gMonPalette_PACHIRISU[] = INCGFX_U32("graphics/pokemon/pachirisu/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PACHIRISU[] = INCGFX_U32("graphics/pokemon/pachirisu/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PACHIRISU[] = INCGFX_U8("graphics/pokemon/pachirisu/icon.png", ".4bpp");
const u32 gMonFrontPic_BUIZEL[] = INCGFX_U32("graphics/pokemon/buizel/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BUIZEL[] = INCGFX_U32("graphics/pokemon/buizel/back.png", ".4bpp.lz");
const u32 gMonPalette_BUIZEL[] = INCGFX_U32("graphics/pokemon/buizel/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BUIZEL[] = INCGFX_U32("graphics/pokemon/buizel/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BUIZEL[] = INCGFX_U8("graphics/pokemon/buizel/icon.png", ".4bpp");
const u32 gMonFrontPic_FLOATZEL[] = INCGFX_U32("graphics/pokemon/floatzel/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FLOATZEL[] = INCGFX_U32("graphics/pokemon/floatzel/back.png", ".4bpp.lz");
const u32 gMonPalette_FLOATZEL[] = INCGFX_U32("graphics/pokemon/floatzel/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLOATZEL[] = INCGFX_U32("graphics/pokemon/floatzel/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLOATZEL[] = INCGFX_U8("graphics/pokemon/floatzel/icon.png", ".4bpp");
const u32 gMonFrontPic_CHERUBI[] = INCGFX_U32("graphics/pokemon/cherubi/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHERUBI[] = INCGFX_U32("graphics/pokemon/cherubi/back.png", ".4bpp.lz");
const u32 gMonPalette_CHERUBI[] = INCGFX_U32("graphics/pokemon/cherubi/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHERUBI[] = INCGFX_U32("graphics/pokemon/cherubi/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHERUBI[] = INCGFX_U8("graphics/pokemon/cherubi/icon.png", ".4bpp");
const u32 gMonFrontPic_CHERRIM[] = INCGFX_U32("graphics/pokemon/cherrim/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHERRIM[] = INCGFX_U32("graphics/pokemon/cherrim/back.png", ".4bpp.lz");
const u32 gMonPalette_CHERRIM[] = INCGFX_U32("graphics/pokemon/cherrim/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHERRIM[] = INCGFX_U32("graphics/pokemon/cherrim/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHERRIM[] = INCGFX_U8("graphics/pokemon/cherrim/icon.png", ".4bpp");
const u32 gMonFrontPic_SHELLOS[] = INCGFX_U32("graphics/pokemon/shellos/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SHELLOS[] = INCGFX_U32("graphics/pokemon/shellos/back.png", ".4bpp.lz");
const u32 gMonPalette_SHELLOS[] = INCGFX_U32("graphics/pokemon/shellos/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SHELLOS[] = INCGFX_U32("graphics/pokemon/shellos/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SHELLOS[] = INCGFX_U8("graphics/pokemon/shellos/icon.png", ".4bpp");
const u32 gMonFrontPic_GASTRODON[] = INCGFX_U32("graphics/pokemon/gastrodon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GASTRODON[] = INCGFX_U32("graphics/pokemon/gastrodon/back.png", ".4bpp.lz");
const u32 gMonPalette_GASTRODON[] = INCGFX_U32("graphics/pokemon/gastrodon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GASTRODON[] = INCGFX_U32("graphics/pokemon/gastrodon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GASTRODON[] = INCGFX_U8("graphics/pokemon/gastrodon/icon.png", ".4bpp");
const u32 gMonFrontPic_AMBIPOM[] = INCGFX_U32("graphics/pokemon/ambipom/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AMBIPOM[] = INCGFX_U32("graphics/pokemon/ambipom/back.png", ".4bpp.lz");
const u32 gMonPalette_AMBIPOM[] = INCGFX_U32("graphics/pokemon/ambipom/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AMBIPOM[] = INCGFX_U32("graphics/pokemon/ambipom/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AMBIPOM[] = INCGFX_U8("graphics/pokemon/ambipom/icon.png", ".4bpp");
const u32 gMonFrontPic_DRIFLOON[] = INCGFX_U32("graphics/pokemon/drifloon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DRIFLOON[] = INCGFX_U32("graphics/pokemon/drifloon/back.png", ".4bpp.lz");
const u32 gMonPalette_DRIFLOON[] = INCGFX_U32("graphics/pokemon/drifloon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRIFLOON[] = INCGFX_U32("graphics/pokemon/drifloon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRIFLOON[] = INCGFX_U8("graphics/pokemon/drifloon/icon.png", ".4bpp");
const u32 gMonFrontPic_DRIFBLIM[] = INCGFX_U32("graphics/pokemon/drifblim/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DRIFBLIM[] = INCGFX_U32("graphics/pokemon/drifblim/back.png", ".4bpp.lz");
const u32 gMonPalette_DRIFBLIM[] = INCGFX_U32("graphics/pokemon/drifblim/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRIFBLIM[] = INCGFX_U32("graphics/pokemon/drifblim/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRIFBLIM[] = INCGFX_U8("graphics/pokemon/drifblim/icon.png", ".4bpp");
const u32 gMonFrontPic_BUNEARY[] = INCGFX_U32("graphics/pokemon/buneary/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BUNEARY[] = INCGFX_U32("graphics/pokemon/buneary/back.png", ".4bpp.lz");
const u32 gMonPalette_BUNEARY[] = INCGFX_U32("graphics/pokemon/buneary/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BUNEARY[] = INCGFX_U32("graphics/pokemon/buneary/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BUNEARY[] = INCGFX_U8("graphics/pokemon/buneary/icon.png", ".4bpp");
const u32 gMonFrontPic_LOPUNNY[] = INCGFX_U32("graphics/pokemon/lopunny/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LOPUNNY[] = INCGFX_U32("graphics/pokemon/lopunny/back.png", ".4bpp.lz");
const u32 gMonPalette_LOPUNNY[] = INCGFX_U32("graphics/pokemon/lopunny/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LOPUNNY[] = INCGFX_U32("graphics/pokemon/lopunny/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LOPUNNY[] = INCGFX_U8("graphics/pokemon/lopunny/icon.png", ".4bpp");
const u32 gMonFrontPic_MISMAGIUS[] = INCGFX_U32("graphics/pokemon/mismagius/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MISMAGIUS[] = INCGFX_U32("graphics/pokemon/mismagius/back.png", ".4bpp.lz");
const u32 gMonPalette_MISMAGIUS[] = INCGFX_U32("graphics/pokemon/mismagius/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MISMAGIUS[] = INCGFX_U32("graphics/pokemon/mismagius/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MISMAGIUS[] = INCGFX_U8("graphics/pokemon/mismagius/icon.png", ".4bpp");
const u32 gMonFrontPic_HONCHKROW[] = INCGFX_U32("graphics/pokemon/honchkrow/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HONCHKROW[] = INCGFX_U32("graphics/pokemon/honchkrow/back.png", ".4bpp.lz");
const u32 gMonPalette_HONCHKROW[] = INCGFX_U32("graphics/pokemon/honchkrow/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HONCHKROW[] = INCGFX_U32("graphics/pokemon/honchkrow/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HONCHKROW[] = INCGFX_U8("graphics/pokemon/honchkrow/icon.png", ".4bpp");
const u32 gMonFrontPic_GLAMEOW[] = INCGFX_U32("graphics/pokemon/glameow/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GLAMEOW[] = INCGFX_U32("graphics/pokemon/glameow/back.png", ".4bpp.lz");
const u32 gMonPalette_GLAMEOW[] = INCGFX_U32("graphics/pokemon/glameow/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GLAMEOW[] = INCGFX_U32("graphics/pokemon/glameow/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GLAMEOW[] = INCGFX_U8("graphics/pokemon/glameow/icon.png", ".4bpp");
const u32 gMonFrontPic_PURUGLY[] = INCGFX_U32("graphics/pokemon/purugly/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PURUGLY[] = INCGFX_U32("graphics/pokemon/purugly/back.png", ".4bpp.lz");
const u32 gMonPalette_PURUGLY[] = INCGFX_U32("graphics/pokemon/purugly/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PURUGLY[] = INCGFX_U32("graphics/pokemon/purugly/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PURUGLY[] = INCGFX_U8("graphics/pokemon/purugly/icon.png", ".4bpp");
const u32 gMonFrontPic_CHINGLING[] = INCGFX_U32("graphics/pokemon/chingling/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHINGLING[] = INCGFX_U32("graphics/pokemon/chingling/back.png", ".4bpp.lz");
const u32 gMonPalette_CHINGLING[] = INCGFX_U32("graphics/pokemon/chingling/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHINGLING[] = INCGFX_U32("graphics/pokemon/chingling/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHINGLING[] = INCGFX_U8("graphics/pokemon/chingling/icon.png", ".4bpp");
const u32 gMonFrontPic_STUNKY[] = INCGFX_U32("graphics/pokemon/stunky/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_STUNKY[] = INCGFX_U32("graphics/pokemon/stunky/back.png", ".4bpp.lz");
const u32 gMonPalette_STUNKY[] = INCGFX_U32("graphics/pokemon/stunky/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STUNKY[] = INCGFX_U32("graphics/pokemon/stunky/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STUNKY[] = INCGFX_U8("graphics/pokemon/stunky/icon.png", ".4bpp");
const u32 gMonFrontPic_SKUNTANK[] = INCGFX_U32("graphics/pokemon/skuntank/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SKUNTANK[] = INCGFX_U32("graphics/pokemon/skuntank/back.png", ".4bpp.lz");
const u32 gMonPalette_SKUNTANK[] = INCGFX_U32("graphics/pokemon/skuntank/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SKUNTANK[] = INCGFX_U32("graphics/pokemon/skuntank/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SKUNTANK[] = INCGFX_U8("graphics/pokemon/skuntank/icon.png", ".4bpp");
const u32 gMonFrontPic_BRONZOR[] = INCGFX_U32("graphics/pokemon/bronzor/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BRONZOR[] = INCGFX_U32("graphics/pokemon/bronzor/back.png", ".4bpp.lz");
const u32 gMonPalette_BRONZOR[] = INCGFX_U32("graphics/pokemon/bronzor/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BRONZOR[] = INCGFX_U32("graphics/pokemon/bronzor/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BRONZOR[] = INCGFX_U8("graphics/pokemon/bronzor/icon.png", ".4bpp");
const u32 gMonFrontPic_BRONZONG[] = INCGFX_U32("graphics/pokemon/bronzong/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BRONZONG[] = INCGFX_U32("graphics/pokemon/bronzong/back.png", ".4bpp.lz");
const u32 gMonPalette_BRONZONG[] = INCGFX_U32("graphics/pokemon/bronzong/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BRONZONG[] = INCGFX_U32("graphics/pokemon/bronzong/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BRONZONG[] = INCGFX_U8("graphics/pokemon/bronzong/icon.png", ".4bpp");
const u32 gMonFrontPic_BONSLY[] = INCGFX_U32("graphics/pokemon/bonsly/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BONSLY[] = INCGFX_U32("graphics/pokemon/bonsly/back.png", ".4bpp.lz");
const u32 gMonPalette_BONSLY[] = INCGFX_U32("graphics/pokemon/bonsly/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BONSLY[] = INCGFX_U32("graphics/pokemon/bonsly/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BONSLY[] = INCGFX_U8("graphics/pokemon/bonsly/icon.png", ".4bpp");
const u32 gMonFrontPic_MIME_JR[] = INCGFX_U32("graphics/pokemon/mime_jr/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MIME_JR[] = INCGFX_U32("graphics/pokemon/mime_jr/back.png", ".4bpp.lz");
const u32 gMonPalette_MIME_JR[] = INCGFX_U32("graphics/pokemon/mime_jr/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MIME_JR[] = INCGFX_U32("graphics/pokemon/mime_jr/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MIME_JR[] = INCGFX_U8("graphics/pokemon/mime_jr/icon.png", ".4bpp");
const u32 gMonFrontPic_HAPPINY[] = INCGFX_U32("graphics/pokemon/happiny/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HAPPINY[] = INCGFX_U32("graphics/pokemon/happiny/back.png", ".4bpp.lz");
const u32 gMonPalette_HAPPINY[] = INCGFX_U32("graphics/pokemon/happiny/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HAPPINY[] = INCGFX_U32("graphics/pokemon/happiny/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HAPPINY[] = INCGFX_U8("graphics/pokemon/happiny/icon.png", ".4bpp");
const u32 gMonFrontPic_CHATOT[] = INCGFX_U32("graphics/pokemon/chatot/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHATOT[] = INCGFX_U32("graphics/pokemon/chatot/back.png", ".4bpp.lz");
const u32 gMonPalette_CHATOT[] = INCGFX_U32("graphics/pokemon/chatot/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHATOT[] = INCGFX_U32("graphics/pokemon/chatot/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHATOT[] = INCGFX_U8("graphics/pokemon/chatot/icon.png", ".4bpp");
const u32 gMonFrontPic_SPIRITOMB[] = INCGFX_U32("graphics/pokemon/spiritomb/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SPIRITOMB[] = INCGFX_U32("graphics/pokemon/spiritomb/back.png", ".4bpp.lz");
const u32 gMonPalette_SPIRITOMB[] = INCGFX_U32("graphics/pokemon/spiritomb/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SPIRITOMB[] = INCGFX_U32("graphics/pokemon/spiritomb/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SPIRITOMB[] = INCGFX_U8("graphics/pokemon/spiritomb/icon.png", ".4bpp");
const u32 gMonFrontPic_GIBLE[] = INCGFX_U32("graphics/pokemon/gible/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GIBLE[] = INCGFX_U32("graphics/pokemon/gible/back.png", ".4bpp.lz");
const u32 gMonPalette_GIBLE[] = INCGFX_U32("graphics/pokemon/gible/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GIBLE[] = INCGFX_U32("graphics/pokemon/gible/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GIBLE[] = INCGFX_U8("graphics/pokemon/gible/icon.png", ".4bpp");
const u32 gMonFrontPic_GABITE[] = INCGFX_U32("graphics/pokemon/gabite/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GABITE[] = INCGFX_U32("graphics/pokemon/gabite/back.png", ".4bpp.lz");
const u32 gMonPalette_GABITE[] = INCGFX_U32("graphics/pokemon/gabite/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GABITE[] = INCGFX_U32("graphics/pokemon/gabite/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GABITE[] = INCGFX_U8("graphics/pokemon/gabite/icon.png", ".4bpp");
const u32 gMonFrontPic_GARCHOMP[] = INCGFX_U32("graphics/pokemon/garchomp/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GARCHOMP[] = INCGFX_U32("graphics/pokemon/garchomp/back.png", ".4bpp.lz");
const u32 gMonPalette_GARCHOMP[] = INCGFX_U32("graphics/pokemon/garchomp/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GARCHOMP[] = INCGFX_U32("graphics/pokemon/garchomp/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GARCHOMP[] = INCGFX_U8("graphics/pokemon/garchomp/icon.png", ".4bpp");
const u32 gMonFrontPic_MUNCHLAX[] = INCGFX_U32("graphics/pokemon/munchlax/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MUNCHLAX[] = INCGFX_U32("graphics/pokemon/munchlax/back.png", ".4bpp.lz");
const u32 gMonPalette_MUNCHLAX[] = INCGFX_U32("graphics/pokemon/munchlax/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MUNCHLAX[] = INCGFX_U32("graphics/pokemon/munchlax/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MUNCHLAX[] = INCGFX_U8("graphics/pokemon/munchlax/icon.png", ".4bpp");
const u32 gMonFrontPic_RIOLU[] = INCGFX_U32("graphics/pokemon/riolu/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_RIOLU[] = INCGFX_U32("graphics/pokemon/riolu/back.png", ".4bpp.lz");
const u32 gMonPalette_RIOLU[] = INCGFX_U32("graphics/pokemon/riolu/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RIOLU[] = INCGFX_U32("graphics/pokemon/riolu/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RIOLU[] = INCGFX_U8("graphics/pokemon/riolu/icon.png", ".4bpp");
const u32 gMonFrontPic_LUCARIO[] = INCGFX_U32("graphics/pokemon/lucario/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LUCARIO[] = INCGFX_U32("graphics/pokemon/lucario/back.png", ".4bpp.lz");
const u32 gMonPalette_LUCARIO[] = INCGFX_U32("graphics/pokemon/lucario/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LUCARIO[] = INCGFX_U32("graphics/pokemon/lucario/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LUCARIO[] = INCGFX_U8("graphics/pokemon/lucario/icon.png", ".4bpp");
const u32 gMonFrontPic_HIPPOPOTAS[] = INCGFX_U32("graphics/pokemon/hippopotas/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HIPPOPOTAS[] = INCGFX_U32("graphics/pokemon/hippopotas/back.png", ".4bpp.lz");
const u32 gMonPalette_HIPPOPOTAS[] = INCGFX_U32("graphics/pokemon/hippopotas/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HIPPOPOTAS[] = INCGFX_U32("graphics/pokemon/hippopotas/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HIPPOPOTAS[] = INCGFX_U8("graphics/pokemon/hippopotas/icon.png", ".4bpp");
const u32 gMonFrontPic_HIPPOWDON[] = INCGFX_U32("graphics/pokemon/hippowdon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HIPPOWDON[] = INCGFX_U32("graphics/pokemon/hippowdon/back.png", ".4bpp.lz");
const u32 gMonPalette_HIPPOWDON[] = INCGFX_U32("graphics/pokemon/hippowdon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HIPPOWDON[] = INCGFX_U32("graphics/pokemon/hippowdon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HIPPOWDON[] = INCGFX_U8("graphics/pokemon/hippowdon/icon.png", ".4bpp");
const u32 gMonFrontPic_SKORUPI[] = INCGFX_U32("graphics/pokemon/skorupi/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SKORUPI[] = INCGFX_U32("graphics/pokemon/skorupi/back.png", ".4bpp.lz");
const u32 gMonPalette_SKORUPI[] = INCGFX_U32("graphics/pokemon/skorupi/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SKORUPI[] = INCGFX_U32("graphics/pokemon/skorupi/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SKORUPI[] = INCGFX_U8("graphics/pokemon/skorupi/icon.png", ".4bpp");
const u32 gMonFrontPic_DRAPION[] = INCGFX_U32("graphics/pokemon/drapion/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DRAPION[] = INCGFX_U32("graphics/pokemon/drapion/back.png", ".4bpp.lz");
const u32 gMonPalette_DRAPION[] = INCGFX_U32("graphics/pokemon/drapion/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRAPION[] = INCGFX_U32("graphics/pokemon/drapion/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRAPION[] = INCGFX_U8("graphics/pokemon/drapion/icon.png", ".4bpp");
const u32 gMonFrontPic_CROAGUNK[] = INCGFX_U32("graphics/pokemon/croagunk/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CROAGUNK[] = INCGFX_U32("graphics/pokemon/croagunk/back.png", ".4bpp.lz");
const u32 gMonPalette_CROAGUNK[] = INCGFX_U32("graphics/pokemon/croagunk/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CROAGUNK[] = INCGFX_U32("graphics/pokemon/croagunk/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CROAGUNK[] = INCGFX_U8("graphics/pokemon/croagunk/icon.png", ".4bpp");
const u32 gMonFrontPic_TOXICROAK[] = INCGFX_U32("graphics/pokemon/toxicroak/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TOXICROAK[] = INCGFX_U32("graphics/pokemon/toxicroak/back.png", ".4bpp.lz");
const u32 gMonPalette_TOXICROAK[] = INCGFX_U32("graphics/pokemon/toxicroak/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TOXICROAK[] = INCGFX_U32("graphics/pokemon/toxicroak/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TOXICROAK[] = INCGFX_U8("graphics/pokemon/toxicroak/icon.png", ".4bpp");
const u32 gMonFrontPic_CARNIVINE[] = INCGFX_U32("graphics/pokemon/carnivine/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CARNIVINE[] = INCGFX_U32("graphics/pokemon/carnivine/back.png", ".4bpp.lz");
const u32 gMonPalette_CARNIVINE[] = INCGFX_U32("graphics/pokemon/carnivine/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CARNIVINE[] = INCGFX_U32("graphics/pokemon/carnivine/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CARNIVINE[] = INCGFX_U8("graphics/pokemon/carnivine/icon.png", ".4bpp");
const u32 gMonFrontPic_FINNEON[] = INCGFX_U32("graphics/pokemon/finneon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FINNEON[] = INCGFX_U32("graphics/pokemon/finneon/back.png", ".4bpp.lz");
const u32 gMonPalette_FINNEON[] = INCGFX_U32("graphics/pokemon/finneon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FINNEON[] = INCGFX_U32("graphics/pokemon/finneon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FINNEON[] = INCGFX_U8("graphics/pokemon/finneon/icon.png", ".4bpp");
const u32 gMonFrontPic_LUMINEON[] = INCGFX_U32("graphics/pokemon/lumineon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LUMINEON[] = INCGFX_U32("graphics/pokemon/lumineon/back.png", ".4bpp.lz");
const u32 gMonPalette_LUMINEON[] = INCGFX_U32("graphics/pokemon/lumineon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LUMINEON[] = INCGFX_U32("graphics/pokemon/lumineon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LUMINEON[] = INCGFX_U8("graphics/pokemon/lumineon/icon.png", ".4bpp");
const u32 gMonFrontPic_MANTYKE[] = INCGFX_U32("graphics/pokemon/mantyke/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MANTYKE[] = INCGFX_U32("graphics/pokemon/mantyke/back.png", ".4bpp.lz");
const u32 gMonPalette_MANTYKE[] = INCGFX_U32("graphics/pokemon/mantyke/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MANTYKE[] = INCGFX_U32("graphics/pokemon/mantyke/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MANTYKE[] = INCGFX_U8("graphics/pokemon/mantyke/icon.png", ".4bpp");
const u32 gMonFrontPic_SNOVER[] = INCGFX_U32("graphics/pokemon/snover/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SNOVER[] = INCGFX_U32("graphics/pokemon/snover/back.png", ".4bpp.lz");
const u32 gMonPalette_SNOVER[] = INCGFX_U32("graphics/pokemon/snover/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SNOVER[] = INCGFX_U32("graphics/pokemon/snover/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SNOVER[] = INCGFX_U8("graphics/pokemon/snover/icon.png", ".4bpp");
const u32 gMonFrontPic_ABOMASNOW[] = INCGFX_U32("graphics/pokemon/abomasnow/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ABOMASNOW[] = INCGFX_U32("graphics/pokemon/abomasnow/back.png", ".4bpp.lz");
const u32 gMonPalette_ABOMASNOW[] = INCGFX_U32("graphics/pokemon/abomasnow/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ABOMASNOW[] = INCGFX_U32("graphics/pokemon/abomasnow/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ABOMASNOW[] = INCGFX_U8("graphics/pokemon/abomasnow/icon.png", ".4bpp");
const u32 gMonFrontPic_WEAVILE[] = INCGFX_U32("graphics/pokemon/weavile/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_WEAVILE[] = INCGFX_U32("graphics/pokemon/weavile/back.png", ".4bpp.lz");
const u32 gMonPalette_WEAVILE[] = INCGFX_U32("graphics/pokemon/weavile/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WEAVILE[] = INCGFX_U32("graphics/pokemon/weavile/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WEAVILE[] = INCGFX_U8("graphics/pokemon/weavile/icon.png", ".4bpp");
const u32 gMonFrontPic_MAGNEZONE[] = INCGFX_U32("graphics/pokemon/magnezone/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MAGNEZONE[] = INCGFX_U32("graphics/pokemon/magnezone/back.png", ".4bpp.lz");
const u32 gMonPalette_MAGNEZONE[] = INCGFX_U32("graphics/pokemon/magnezone/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MAGNEZONE[] = INCGFX_U32("graphics/pokemon/magnezone/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MAGNEZONE[] = INCGFX_U8("graphics/pokemon/magnezone/icon.png", ".4bpp");
const u32 gMonFrontPic_LICKILICKY[] = INCGFX_U32("graphics/pokemon/lickilicky/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LICKILICKY[] = INCGFX_U32("graphics/pokemon/lickilicky/back.png", ".4bpp.lz");
const u32 gMonPalette_LICKILICKY[] = INCGFX_U32("graphics/pokemon/lickilicky/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LICKILICKY[] = INCGFX_U32("graphics/pokemon/lickilicky/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LICKILICKY[] = INCGFX_U8("graphics/pokemon/lickilicky/icon.png", ".4bpp");
const u32 gMonFrontPic_RHYPERIOR[] = INCGFX_U32("graphics/pokemon/rhyperior/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_RHYPERIOR[] = INCGFX_U32("graphics/pokemon/rhyperior/back.png", ".4bpp.lz");
const u32 gMonPalette_RHYPERIOR[] = INCGFX_U32("graphics/pokemon/rhyperior/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RHYPERIOR[] = INCGFX_U32("graphics/pokemon/rhyperior/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RHYPERIOR[] = INCGFX_U8("graphics/pokemon/rhyperior/icon.png", ".4bpp");
const u32 gMonFrontPic_TANGROWTH[] = INCGFX_U32("graphics/pokemon/tangrowth/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TANGROWTH[] = INCGFX_U32("graphics/pokemon/tangrowth/back.png", ".4bpp.lz");
const u32 gMonPalette_TANGROWTH[] = INCGFX_U32("graphics/pokemon/tangrowth/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TANGROWTH[] = INCGFX_U32("graphics/pokemon/tangrowth/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TANGROWTH[] = INCGFX_U8("graphics/pokemon/tangrowth/icon.png", ".4bpp");
const u32 gMonFrontPic_ELECTIVIRE[] = INCGFX_U32("graphics/pokemon/electivire/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ELECTIVIRE[] = INCGFX_U32("graphics/pokemon/electivire/back.png", ".4bpp.lz");
const u32 gMonPalette_ELECTIVIRE[] = INCGFX_U32("graphics/pokemon/electivire/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ELECTIVIRE[] = INCGFX_U32("graphics/pokemon/electivire/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ELECTIVIRE[] = INCGFX_U8("graphics/pokemon/electivire/icon.png", ".4bpp");
const u32 gMonFrontPic_MAGMORTAR[] = INCGFX_U32("graphics/pokemon/magmortar/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MAGMORTAR[] = INCGFX_U32("graphics/pokemon/magmortar/back.png", ".4bpp.lz");
const u32 gMonPalette_MAGMORTAR[] = INCGFX_U32("graphics/pokemon/magmortar/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MAGMORTAR[] = INCGFX_U32("graphics/pokemon/magmortar/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MAGMORTAR[] = INCGFX_U8("graphics/pokemon/magmortar/icon.png", ".4bpp");
const u32 gMonFrontPic_TOGEKISS[] = INCGFX_U32("graphics/pokemon/togekiss/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TOGEKISS[] = INCGFX_U32("graphics/pokemon/togekiss/back.png", ".4bpp.lz");
const u32 gMonPalette_TOGEKISS[] = INCGFX_U32("graphics/pokemon/togekiss/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TOGEKISS[] = INCGFX_U32("graphics/pokemon/togekiss/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TOGEKISS[] = INCGFX_U8("graphics/pokemon/togekiss/icon.png", ".4bpp");
const u32 gMonFrontPic_YANMEGA[] = INCGFX_U32("graphics/pokemon/yanmega/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_YANMEGA[] = INCGFX_U32("graphics/pokemon/yanmega/back.png", ".4bpp.lz");
const u32 gMonPalette_YANMEGA[] = INCGFX_U32("graphics/pokemon/yanmega/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_YANMEGA[] = INCGFX_U32("graphics/pokemon/yanmega/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_YANMEGA[] = INCGFX_U8("graphics/pokemon/yanmega/icon.png", ".4bpp");
const u32 gMonFrontPic_LEAFEON[] = INCGFX_U32("graphics/pokemon/leafeon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LEAFEON[] = INCGFX_U32("graphics/pokemon/leafeon/back.png", ".4bpp.lz");
const u32 gMonPalette_LEAFEON[] = INCGFX_U32("graphics/pokemon/leafeon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LEAFEON[] = INCGFX_U32("graphics/pokemon/leafeon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LEAFEON[] = INCGFX_U8("graphics/pokemon/leafeon/icon.png", ".4bpp");
const u32 gMonFrontPic_GLACEON[] = INCGFX_U32("graphics/pokemon/glaceon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GLACEON[] = INCGFX_U32("graphics/pokemon/glaceon/back.png", ".4bpp.lz");
const u32 gMonPalette_GLACEON[] = INCGFX_U32("graphics/pokemon/glaceon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GLACEON[] = INCGFX_U32("graphics/pokemon/glaceon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GLACEON[] = INCGFX_U8("graphics/pokemon/glaceon/icon.png", ".4bpp");
const u32 gMonFrontPic_GLISCOR[] = INCGFX_U32("graphics/pokemon/gliscor/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GLISCOR[] = INCGFX_U32("graphics/pokemon/gliscor/back.png", ".4bpp.lz");
const u32 gMonPalette_GLISCOR[] = INCGFX_U32("graphics/pokemon/gliscor/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GLISCOR[] = INCGFX_U32("graphics/pokemon/gliscor/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GLISCOR[] = INCGFX_U8("graphics/pokemon/gliscor/icon.png", ".4bpp");
const u32 gMonFrontPic_MAMOSWINE[] = INCGFX_U32("graphics/pokemon/mamoswine/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MAMOSWINE[] = INCGFX_U32("graphics/pokemon/mamoswine/back.png", ".4bpp.lz");
const u32 gMonPalette_MAMOSWINE[] = INCGFX_U32("graphics/pokemon/mamoswine/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MAMOSWINE[] = INCGFX_U32("graphics/pokemon/mamoswine/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MAMOSWINE[] = INCGFX_U8("graphics/pokemon/mamoswine/icon.png", ".4bpp");
const u32 gMonFrontPic_PORYGON_Z[] = INCGFX_U32("graphics/pokemon/porygon_z/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PORYGON_Z[] = INCGFX_U32("graphics/pokemon/porygon_z/back.png", ".4bpp.lz");
const u32 gMonPalette_PORYGON_Z[] = INCGFX_U32("graphics/pokemon/porygon_z/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PORYGON_Z[] = INCGFX_U32("graphics/pokemon/porygon_z/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PORYGON_Z[] = INCGFX_U8("graphics/pokemon/porygon_z/icon.png", ".4bpp");
const u32 gMonFrontPic_GALLADE[] = INCGFX_U32("graphics/pokemon/gallade/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GALLADE[] = INCGFX_U32("graphics/pokemon/gallade/back.png", ".4bpp.lz");
const u32 gMonPalette_GALLADE[] = INCGFX_U32("graphics/pokemon/gallade/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GALLADE[] = INCGFX_U32("graphics/pokemon/gallade/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GALLADE[] = INCGFX_U8("graphics/pokemon/gallade/icon.png", ".4bpp");
const u32 gMonFrontPic_PROBOPASS[] = INCGFX_U32("graphics/pokemon/probopass/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PROBOPASS[] = INCGFX_U32("graphics/pokemon/probopass/back.png", ".4bpp.lz");
const u32 gMonPalette_PROBOPASS[] = INCGFX_U32("graphics/pokemon/probopass/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PROBOPASS[] = INCGFX_U32("graphics/pokemon/probopass/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PROBOPASS[] = INCGFX_U8("graphics/pokemon/probopass/icon.png", ".4bpp");
const u32 gMonFrontPic_DUSKNOIR[] = INCGFX_U32("graphics/pokemon/dusknoir/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DUSKNOIR[] = INCGFX_U32("graphics/pokemon/dusknoir/back.png", ".4bpp.lz");
const u32 gMonPalette_DUSKNOIR[] = INCGFX_U32("graphics/pokemon/dusknoir/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DUSKNOIR[] = INCGFX_U32("graphics/pokemon/dusknoir/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DUSKNOIR[] = INCGFX_U8("graphics/pokemon/dusknoir/icon.png", ".4bpp");
const u32 gMonFrontPic_FROSLASS[] = INCGFX_U32("graphics/pokemon/froslass/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FROSLASS[] = INCGFX_U32("graphics/pokemon/froslass/back.png", ".4bpp.lz");
const u32 gMonPalette_FROSLASS[] = INCGFX_U32("graphics/pokemon/froslass/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FROSLASS[] = INCGFX_U32("graphics/pokemon/froslass/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FROSLASS[] = INCGFX_U8("graphics/pokemon/froslass/icon.png", ".4bpp");
const u32 gMonFrontPic_ROTOM[] = INCGFX_U32("graphics/pokemon/rotom/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ROTOM[] = INCGFX_U32("graphics/pokemon/rotom/back.png", ".4bpp.lz");
const u32 gMonPalette_ROTOM[] = INCGFX_U32("graphics/pokemon/rotom/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ROTOM[] = INCGFX_U32("graphics/pokemon/rotom/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ROTOM[] = INCGFX_U8("graphics/pokemon/rotom/icon.png", ".4bpp");
const u32 gMonFrontPic_UXIE[] = INCGFX_U32("graphics/pokemon/uxie/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_UXIE[] = INCGFX_U32("graphics/pokemon/uxie/back.png", ".4bpp.lz");
const u32 gMonPalette_UXIE[] = INCGFX_U32("graphics/pokemon/uxie/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_UXIE[] = INCGFX_U32("graphics/pokemon/uxie/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_UXIE[] = INCGFX_U8("graphics/pokemon/uxie/icon.png", ".4bpp");
const u32 gMonFrontPic_MESPRIT[] = INCGFX_U32("graphics/pokemon/mesprit/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MESPRIT[] = INCGFX_U32("graphics/pokemon/mesprit/back.png", ".4bpp.lz");
const u32 gMonPalette_MESPRIT[] = INCGFX_U32("graphics/pokemon/mesprit/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MESPRIT[] = INCGFX_U32("graphics/pokemon/mesprit/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MESPRIT[] = INCGFX_U8("graphics/pokemon/mesprit/icon.png", ".4bpp");
const u32 gMonFrontPic_AZELF[] = INCGFX_U32("graphics/pokemon/azelf/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AZELF[] = INCGFX_U32("graphics/pokemon/azelf/back.png", ".4bpp.lz");
const u32 gMonPalette_AZELF[] = INCGFX_U32("graphics/pokemon/azelf/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AZELF[] = INCGFX_U32("graphics/pokemon/azelf/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AZELF[] = INCGFX_U8("graphics/pokemon/azelf/icon.png", ".4bpp");
const u32 gMonFrontPic_DIALGA[] = INCGFX_U32("graphics/pokemon/dialga/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DIALGA[] = INCGFX_U32("graphics/pokemon/dialga/back.png", ".4bpp.lz");
const u32 gMonPalette_DIALGA[] = INCGFX_U32("graphics/pokemon/dialga/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DIALGA[] = INCGFX_U32("graphics/pokemon/dialga/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DIALGA[] = INCGFX_U8("graphics/pokemon/dialga/icon.png", ".4bpp");
const u32 gMonFrontPic_PALKIA[] = INCGFX_U32("graphics/pokemon/palkia/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PALKIA[] = INCGFX_U32("graphics/pokemon/palkia/back.png", ".4bpp.lz");
const u32 gMonPalette_PALKIA[] = INCGFX_U32("graphics/pokemon/palkia/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PALKIA[] = INCGFX_U32("graphics/pokemon/palkia/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PALKIA[] = INCGFX_U8("graphics/pokemon/palkia/icon.png", ".4bpp");
const u32 gMonFrontPic_HEATRAN[] = INCGFX_U32("graphics/pokemon/heatran/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HEATRAN[] = INCGFX_U32("graphics/pokemon/heatran/back.png", ".4bpp.lz");
const u32 gMonPalette_HEATRAN[] = INCGFX_U32("graphics/pokemon/heatran/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HEATRAN[] = INCGFX_U32("graphics/pokemon/heatran/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HEATRAN[] = INCGFX_U8("graphics/pokemon/heatran/icon.png", ".4bpp");
const u32 gMonFrontPic_REGIGIGAS[] = INCGFX_U32("graphics/pokemon/regigigas/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_REGIGIGAS[] = INCGFX_U32("graphics/pokemon/regigigas/back.png", ".4bpp.lz");
const u32 gMonPalette_REGIGIGAS[] = INCGFX_U32("graphics/pokemon/regigigas/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_REGIGIGAS[] = INCGFX_U32("graphics/pokemon/regigigas/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_REGIGIGAS[] = INCGFX_U8("graphics/pokemon/regigigas/icon.png", ".4bpp");
const u32 gMonFrontPic_GIRATINA[] = INCGFX_U32("graphics/pokemon/giratina/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GIRATINA[] = INCGFX_U32("graphics/pokemon/giratina/back.png", ".4bpp.lz");
const u32 gMonPalette_GIRATINA[] = INCGFX_U32("graphics/pokemon/giratina/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GIRATINA[] = INCGFX_U32("graphics/pokemon/giratina/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GIRATINA[] = INCGFX_U8("graphics/pokemon/giratina/icon.png", ".4bpp");
const u32 gMonFrontPic_CRESSELIA[] = INCGFX_U32("graphics/pokemon/cresselia/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CRESSELIA[] = INCGFX_U32("graphics/pokemon/cresselia/back.png", ".4bpp.lz");
const u32 gMonPalette_CRESSELIA[] = INCGFX_U32("graphics/pokemon/cresselia/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CRESSELIA[] = INCGFX_U32("graphics/pokemon/cresselia/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CRESSELIA[] = INCGFX_U8("graphics/pokemon/cresselia/icon.png", ".4bpp");
const u32 gMonFrontPic_PHIONE[] = INCGFX_U32("graphics/pokemon/phione/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PHIONE[] = INCGFX_U32("graphics/pokemon/phione/back.png", ".4bpp.lz");
const u32 gMonPalette_PHIONE[] = INCGFX_U32("graphics/pokemon/phione/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PHIONE[] = INCGFX_U32("graphics/pokemon/phione/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PHIONE[] = INCGFX_U8("graphics/pokemon/phione/icon.png", ".4bpp");
const u32 gMonFrontPic_MANAPHY[] = INCGFX_U32("graphics/pokemon/manaphy/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MANAPHY[] = INCGFX_U32("graphics/pokemon/manaphy/back.png", ".4bpp.lz");
const u32 gMonPalette_MANAPHY[] = INCGFX_U32("graphics/pokemon/manaphy/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MANAPHY[] = INCGFX_U32("graphics/pokemon/manaphy/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MANAPHY[] = INCGFX_U8("graphics/pokemon/manaphy/icon.png", ".4bpp");
const u32 gMonFrontPic_DARKRAI[] = INCGFX_U32("graphics/pokemon/darkrai/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DARKRAI[] = INCGFX_U32("graphics/pokemon/darkrai/back.png", ".4bpp.lz");
const u32 gMonPalette_DARKRAI[] = INCGFX_U32("graphics/pokemon/darkrai/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DARKRAI[] = INCGFX_U32("graphics/pokemon/darkrai/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DARKRAI[] = INCGFX_U8("graphics/pokemon/darkrai/icon.png", ".4bpp");
const u32 gMonFrontPic_SHAYMIN[] = INCGFX_U32("graphics/pokemon/shaymin/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SHAYMIN[] = INCGFX_U32("graphics/pokemon/shaymin/back.png", ".4bpp.lz");
const u32 gMonPalette_SHAYMIN[] = INCGFX_U32("graphics/pokemon/shaymin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SHAYMIN[] = INCGFX_U32("graphics/pokemon/shaymin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SHAYMIN[] = INCGFX_U8("graphics/pokemon/shaymin/icon.png", ".4bpp");
const u32 gMonFrontPic_ARCEUS[] = INCGFX_U32("graphics/pokemon/arceus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ARCEUS[] = INCGFX_U32("graphics/pokemon/arceus/back.png", ".4bpp.lz");
const u32 gMonPalette_ARCEUS[] = INCGFX_U32("graphics/pokemon/arceus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARCEUS[] = INCGFX_U32("graphics/pokemon/arceus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARCEUS[] = INCGFX_U8("graphics/pokemon/arceus/icon.png", ".4bpp");
const u32 gMonFrontPic_VICTINI[] = INCGFX_U32("graphics/pokemon/victini/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VICTINI[] = INCGFX_U32("graphics/pokemon/victini/back.png", ".4bpp.lz");
const u32 gMonPalette_VICTINI[] = INCGFX_U32("graphics/pokemon/victini/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VICTINI[] = INCGFX_U32("graphics/pokemon/victini/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VICTINI[] = INCGFX_U8("graphics/pokemon/victini/icon.png", ".4bpp");
const u32 gMonFrontPic_SNIVY[] = INCGFX_U32("graphics/pokemon/snivy/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SNIVY[] = INCGFX_U32("graphics/pokemon/snivy/back.png", ".4bpp.lz");
const u32 gMonPalette_SNIVY[] = INCGFX_U32("graphics/pokemon/snivy/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SNIVY[] = INCGFX_U32("graphics/pokemon/snivy/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SNIVY[] = INCGFX_U8("graphics/pokemon/snivy/icon.png", ".4bpp");
const u32 gMonFrontPic_SERVINE[] = INCGFX_U32("graphics/pokemon/servine/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SERVINE[] = INCGFX_U32("graphics/pokemon/servine/back.png", ".4bpp.lz");
const u32 gMonPalette_SERVINE[] = INCGFX_U32("graphics/pokemon/servine/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SERVINE[] = INCGFX_U32("graphics/pokemon/servine/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SERVINE[] = INCGFX_U8("graphics/pokemon/servine/icon.png", ".4bpp");
const u32 gMonFrontPic_SERPERIOR[] = INCGFX_U32("graphics/pokemon/serperior/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SERPERIOR[] = INCGFX_U32("graphics/pokemon/serperior/back.png", ".4bpp.lz");
const u32 gMonPalette_SERPERIOR[] = INCGFX_U32("graphics/pokemon/serperior/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SERPERIOR[] = INCGFX_U32("graphics/pokemon/serperior/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SERPERIOR[] = INCGFX_U8("graphics/pokemon/serperior/icon.png", ".4bpp");
const u32 gMonFrontPic_TEPIG[] = INCGFX_U32("graphics/pokemon/tepig/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TEPIG[] = INCGFX_U32("graphics/pokemon/tepig/back.png", ".4bpp.lz");
const u32 gMonPalette_TEPIG[] = INCGFX_U32("graphics/pokemon/tepig/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TEPIG[] = INCGFX_U32("graphics/pokemon/tepig/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TEPIG[] = INCGFX_U8("graphics/pokemon/tepig/icon.png", ".4bpp");
const u32 gMonFrontPic_PIGNITE[] = INCGFX_U32("graphics/pokemon/pignite/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PIGNITE[] = INCGFX_U32("graphics/pokemon/pignite/back.png", ".4bpp.lz");
const u32 gMonPalette_PIGNITE[] = INCGFX_U32("graphics/pokemon/pignite/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PIGNITE[] = INCGFX_U32("graphics/pokemon/pignite/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PIGNITE[] = INCGFX_U8("graphics/pokemon/pignite/icon.png", ".4bpp");
const u32 gMonFrontPic_EMBOAR[] = INCGFX_U32("graphics/pokemon/emboar/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_EMBOAR[] = INCGFX_U32("graphics/pokemon/emboar/back.png", ".4bpp.lz");
const u32 gMonPalette_EMBOAR[] = INCGFX_U32("graphics/pokemon/emboar/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_EMBOAR[] = INCGFX_U32("graphics/pokemon/emboar/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_EMBOAR[] = INCGFX_U8("graphics/pokemon/emboar/icon.png", ".4bpp");
const u32 gMonFrontPic_OSHAWOTT[] = INCGFX_U32("graphics/pokemon/oshawott/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_OSHAWOTT[] = INCGFX_U32("graphics/pokemon/oshawott/back.png", ".4bpp.lz");
const u32 gMonPalette_OSHAWOTT[] = INCGFX_U32("graphics/pokemon/oshawott/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_OSHAWOTT[] = INCGFX_U32("graphics/pokemon/oshawott/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_OSHAWOTT[] = INCGFX_U8("graphics/pokemon/oshawott/icon.png", ".4bpp");
const u32 gMonFrontPic_DEWOTT[] = INCGFX_U32("graphics/pokemon/dewott/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DEWOTT[] = INCGFX_U32("graphics/pokemon/dewott/back.png", ".4bpp.lz");
const u32 gMonPalette_DEWOTT[] = INCGFX_U32("graphics/pokemon/dewott/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DEWOTT[] = INCGFX_U32("graphics/pokemon/dewott/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DEWOTT[] = INCGFX_U8("graphics/pokemon/dewott/icon.png", ".4bpp");
const u32 gMonFrontPic_SAMUROTT[] = INCGFX_U32("graphics/pokemon/samurott/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SAMUROTT[] = INCGFX_U32("graphics/pokemon/samurott/back.png", ".4bpp.lz");
const u32 gMonPalette_SAMUROTT[] = INCGFX_U32("graphics/pokemon/samurott/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SAMUROTT[] = INCGFX_U32("graphics/pokemon/samurott/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SAMUROTT[] = INCGFX_U8("graphics/pokemon/samurott/icon.png", ".4bpp");
const u32 gMonFrontPic_PATRAT[] = INCGFX_U32("graphics/pokemon/patrat/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PATRAT[] = INCGFX_U32("graphics/pokemon/patrat/back.png", ".4bpp.lz");
const u32 gMonPalette_PATRAT[] = INCGFX_U32("graphics/pokemon/patrat/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PATRAT[] = INCGFX_U32("graphics/pokemon/patrat/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PATRAT[] = INCGFX_U8("graphics/pokemon/patrat/icon.png", ".4bpp");
const u32 gMonFrontPic_WATCHOG[] = INCGFX_U32("graphics/pokemon/watchog/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_WATCHOG[] = INCGFX_U32("graphics/pokemon/watchog/back.png", ".4bpp.lz");
const u32 gMonPalette_WATCHOG[] = INCGFX_U32("graphics/pokemon/watchog/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WATCHOG[] = INCGFX_U32("graphics/pokemon/watchog/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WATCHOG[] = INCGFX_U8("graphics/pokemon/watchog/icon.png", ".4bpp");
const u32 gMonFrontPic_LILLIPUP[] = INCGFX_U32("graphics/pokemon/lillipup/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LILLIPUP[] = INCGFX_U32("graphics/pokemon/lillipup/back.png", ".4bpp.lz");
const u32 gMonPalette_LILLIPUP[] = INCGFX_U32("graphics/pokemon/lillipup/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LILLIPUP[] = INCGFX_U32("graphics/pokemon/lillipup/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LILLIPUP[] = INCGFX_U8("graphics/pokemon/lillipup/icon.png", ".4bpp");
const u32 gMonFrontPic_HERDIER[] = INCGFX_U32("graphics/pokemon/herdier/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HERDIER[] = INCGFX_U32("graphics/pokemon/herdier/back.png", ".4bpp.lz");
const u32 gMonPalette_HERDIER[] = INCGFX_U32("graphics/pokemon/herdier/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HERDIER[] = INCGFX_U32("graphics/pokemon/herdier/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HERDIER[] = INCGFX_U8("graphics/pokemon/herdier/icon.png", ".4bpp");
const u32 gMonFrontPic_STOUTLAND[] = INCGFX_U32("graphics/pokemon/stoutland/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_STOUTLAND[] = INCGFX_U32("graphics/pokemon/stoutland/back.png", ".4bpp.lz");
const u32 gMonPalette_STOUTLAND[] = INCGFX_U32("graphics/pokemon/stoutland/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STOUTLAND[] = INCGFX_U32("graphics/pokemon/stoutland/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STOUTLAND[] = INCGFX_U8("graphics/pokemon/stoutland/icon.png", ".4bpp");
const u32 gMonFrontPic_PURRLOIN[] = INCGFX_U32("graphics/pokemon/purrloin/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PURRLOIN[] = INCGFX_U32("graphics/pokemon/purrloin/back.png", ".4bpp.lz");
const u32 gMonPalette_PURRLOIN[] = INCGFX_U32("graphics/pokemon/purrloin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PURRLOIN[] = INCGFX_U32("graphics/pokemon/purrloin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PURRLOIN[] = INCGFX_U8("graphics/pokemon/purrloin/icon.png", ".4bpp");
const u32 gMonFrontPic_LIEPARD[] = INCGFX_U32("graphics/pokemon/liepard/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LIEPARD[] = INCGFX_U32("graphics/pokemon/liepard/back.png", ".4bpp.lz");
const u32 gMonPalette_LIEPARD[] = INCGFX_U32("graphics/pokemon/liepard/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LIEPARD[] = INCGFX_U32("graphics/pokemon/liepard/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LIEPARD[] = INCGFX_U8("graphics/pokemon/liepard/icon.png", ".4bpp");
const u32 gMonFrontPic_PANSAGE[] = INCGFX_U32("graphics/pokemon/pansage/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PANSAGE[] = INCGFX_U32("graphics/pokemon/pansage/back.png", ".4bpp.lz");
const u32 gMonPalette_PANSAGE[] = INCGFX_U32("graphics/pokemon/pansage/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PANSAGE[] = INCGFX_U32("graphics/pokemon/pansage/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PANSAGE[] = INCGFX_U8("graphics/pokemon/pansage/icon.png", ".4bpp");
const u32 gMonFrontPic_SIMISAGE[] = INCGFX_U32("graphics/pokemon/simisage/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SIMISAGE[] = INCGFX_U32("graphics/pokemon/simisage/back.png", ".4bpp.lz");
const u32 gMonPalette_SIMISAGE[] = INCGFX_U32("graphics/pokemon/simisage/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SIMISAGE[] = INCGFX_U32("graphics/pokemon/simisage/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SIMISAGE[] = INCGFX_U8("graphics/pokemon/simisage/icon.png", ".4bpp");
const u32 gMonFrontPic_PANSEAR[] = INCGFX_U32("graphics/pokemon/pansear/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PANSEAR[] = INCGFX_U32("graphics/pokemon/pansear/back.png", ".4bpp.lz");
const u32 gMonPalette_PANSEAR[] = INCGFX_U32("graphics/pokemon/pansear/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PANSEAR[] = INCGFX_U32("graphics/pokemon/pansear/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PANSEAR[] = INCGFX_U8("graphics/pokemon/pansear/icon.png", ".4bpp");
const u32 gMonFrontPic_SIMISEAR[] = INCGFX_U32("graphics/pokemon/simisear/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SIMISEAR[] = INCGFX_U32("graphics/pokemon/simisear/back.png", ".4bpp.lz");
const u32 gMonPalette_SIMISEAR[] = INCGFX_U32("graphics/pokemon/simisear/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SIMISEAR[] = INCGFX_U32("graphics/pokemon/simisear/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SIMISEAR[] = INCGFX_U8("graphics/pokemon/simisear/icon.png", ".4bpp");
const u32 gMonFrontPic_PANPOUR[] = INCGFX_U32("graphics/pokemon/panpour/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PANPOUR[] = INCGFX_U32("graphics/pokemon/panpour/back.png", ".4bpp.lz");
const u32 gMonPalette_PANPOUR[] = INCGFX_U32("graphics/pokemon/panpour/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PANPOUR[] = INCGFX_U32("graphics/pokemon/panpour/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PANPOUR[] = INCGFX_U8("graphics/pokemon/panpour/icon.png", ".4bpp");
const u32 gMonFrontPic_SIMIPOUR[] = INCGFX_U32("graphics/pokemon/simipour/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SIMIPOUR[] = INCGFX_U32("graphics/pokemon/simipour/back.png", ".4bpp.lz");
const u32 gMonPalette_SIMIPOUR[] = INCGFX_U32("graphics/pokemon/simipour/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SIMIPOUR[] = INCGFX_U32("graphics/pokemon/simipour/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SIMIPOUR[] = INCGFX_U8("graphics/pokemon/simipour/icon.png", ".4bpp");
const u32 gMonFrontPic_MUNNA[] = INCGFX_U32("graphics/pokemon/munna/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MUNNA[] = INCGFX_U32("graphics/pokemon/munna/back.png", ".4bpp.lz");
const u32 gMonPalette_MUNNA[] = INCGFX_U32("graphics/pokemon/munna/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MUNNA[] = INCGFX_U32("graphics/pokemon/munna/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MUNNA[] = INCGFX_U8("graphics/pokemon/munna/icon.png", ".4bpp");
const u32 gMonFrontPic_MUSHARNA[] = INCGFX_U32("graphics/pokemon/musharna/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MUSHARNA[] = INCGFX_U32("graphics/pokemon/musharna/back.png", ".4bpp.lz");
const u32 gMonPalette_MUSHARNA[] = INCGFX_U32("graphics/pokemon/musharna/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MUSHARNA[] = INCGFX_U32("graphics/pokemon/musharna/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MUSHARNA[] = INCGFX_U8("graphics/pokemon/musharna/icon.png", ".4bpp");
const u32 gMonFrontPic_PIDOVE[] = INCGFX_U32("graphics/pokemon/pidove/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PIDOVE[] = INCGFX_U32("graphics/pokemon/pidove/back.png", ".4bpp.lz");
const u32 gMonPalette_PIDOVE[] = INCGFX_U32("graphics/pokemon/pidove/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PIDOVE[] = INCGFX_U32("graphics/pokemon/pidove/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PIDOVE[] = INCGFX_U8("graphics/pokemon/pidove/icon.png", ".4bpp");
const u32 gMonFrontPic_TRANQUILL[] = INCGFX_U32("graphics/pokemon/tranquill/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TRANQUILL[] = INCGFX_U32("graphics/pokemon/tranquill/back.png", ".4bpp.lz");
const u32 gMonPalette_TRANQUILL[] = INCGFX_U32("graphics/pokemon/tranquill/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TRANQUILL[] = INCGFX_U32("graphics/pokemon/tranquill/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TRANQUILL[] = INCGFX_U8("graphics/pokemon/tranquill/icon.png", ".4bpp");
const u32 gMonFrontPic_UNFEZANT[] = INCGFX_U32("graphics/pokemon/unfezant/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_UNFEZANT[] = INCGFX_U32("graphics/pokemon/unfezant/back.png", ".4bpp.lz");
const u32 gMonPalette_UNFEZANT[] = INCGFX_U32("graphics/pokemon/unfezant/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_UNFEZANT[] = INCGFX_U32("graphics/pokemon/unfezant/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_UNFEZANT[] = INCGFX_U8("graphics/pokemon/unfezant/icon.png", ".4bpp");
const u32 gMonFrontPic_BLITZLE[] = INCGFX_U32("graphics/pokemon/blitzle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BLITZLE[] = INCGFX_U32("graphics/pokemon/blitzle/back.png", ".4bpp.lz");
const u32 gMonPalette_BLITZLE[] = INCGFX_U32("graphics/pokemon/blitzle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BLITZLE[] = INCGFX_U32("graphics/pokemon/blitzle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BLITZLE[] = INCGFX_U8("graphics/pokemon/blitzle/icon.png", ".4bpp");
const u32 gMonFrontPic_ZEBSTRIKA[] = INCGFX_U32("graphics/pokemon/zebstrika/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ZEBSTRIKA[] = INCGFX_U32("graphics/pokemon/zebstrika/back.png", ".4bpp.lz");
const u32 gMonPalette_ZEBSTRIKA[] = INCGFX_U32("graphics/pokemon/zebstrika/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZEBSTRIKA[] = INCGFX_U32("graphics/pokemon/zebstrika/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZEBSTRIKA[] = INCGFX_U8("graphics/pokemon/zebstrika/icon.png", ".4bpp");
const u32 gMonFrontPic_ROGGENROLA[] = INCGFX_U32("graphics/pokemon/roggenrola/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ROGGENROLA[] = INCGFX_U32("graphics/pokemon/roggenrola/back.png", ".4bpp.lz");
const u32 gMonPalette_ROGGENROLA[] = INCGFX_U32("graphics/pokemon/roggenrola/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ROGGENROLA[] = INCGFX_U32("graphics/pokemon/roggenrola/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ROGGENROLA[] = INCGFX_U8("graphics/pokemon/roggenrola/icon.png", ".4bpp");
const u32 gMonFrontPic_BOLDORE[] = INCGFX_U32("graphics/pokemon/boldore/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BOLDORE[] = INCGFX_U32("graphics/pokemon/boldore/back.png", ".4bpp.lz");
const u32 gMonPalette_BOLDORE[] = INCGFX_U32("graphics/pokemon/boldore/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BOLDORE[] = INCGFX_U32("graphics/pokemon/boldore/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BOLDORE[] = INCGFX_U8("graphics/pokemon/boldore/icon.png", ".4bpp");
const u32 gMonFrontPic_GIGALITH[] = INCGFX_U32("graphics/pokemon/gigalith/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GIGALITH[] = INCGFX_U32("graphics/pokemon/gigalith/back.png", ".4bpp.lz");
const u32 gMonPalette_GIGALITH[] = INCGFX_U32("graphics/pokemon/gigalith/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GIGALITH[] = INCGFX_U32("graphics/pokemon/gigalith/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GIGALITH[] = INCGFX_U8("graphics/pokemon/gigalith/icon.png", ".4bpp");
const u32 gMonFrontPic_WOOBAT[] = INCGFX_U32("graphics/pokemon/woobat/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_WOOBAT[] = INCGFX_U32("graphics/pokemon/woobat/back.png", ".4bpp.lz");
const u32 gMonPalette_WOOBAT[] = INCGFX_U32("graphics/pokemon/woobat/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WOOBAT[] = INCGFX_U32("graphics/pokemon/woobat/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WOOBAT[] = INCGFX_U8("graphics/pokemon/woobat/icon.png", ".4bpp");
const u32 gMonFrontPic_SWOOBAT[] = INCGFX_U32("graphics/pokemon/swoobat/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SWOOBAT[] = INCGFX_U32("graphics/pokemon/swoobat/back.png", ".4bpp.lz");
const u32 gMonPalette_SWOOBAT[] = INCGFX_U32("graphics/pokemon/swoobat/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SWOOBAT[] = INCGFX_U32("graphics/pokemon/swoobat/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SWOOBAT[] = INCGFX_U8("graphics/pokemon/swoobat/icon.png", ".4bpp");
const u32 gMonFrontPic_DRILBUR[] = INCGFX_U32("graphics/pokemon/drilbur/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DRILBUR[] = INCGFX_U32("graphics/pokemon/drilbur/back.png", ".4bpp.lz");
const u32 gMonPalette_DRILBUR[] = INCGFX_U32("graphics/pokemon/drilbur/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRILBUR[] = INCGFX_U32("graphics/pokemon/drilbur/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRILBUR[] = INCGFX_U8("graphics/pokemon/drilbur/icon.png", ".4bpp");
const u32 gMonFrontPic_EXCADRILL[] = INCGFX_U32("graphics/pokemon/excadrill/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_EXCADRILL[] = INCGFX_U32("graphics/pokemon/excadrill/back.png", ".4bpp.lz");
const u32 gMonPalette_EXCADRILL[] = INCGFX_U32("graphics/pokemon/excadrill/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_EXCADRILL[] = INCGFX_U32("graphics/pokemon/excadrill/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_EXCADRILL[] = INCGFX_U8("graphics/pokemon/excadrill/icon.png", ".4bpp");
const u32 gMonFrontPic_AUDINO[] = INCGFX_U32("graphics/pokemon/audino/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AUDINO[] = INCGFX_U32("graphics/pokemon/audino/back.png", ".4bpp.lz");
const u32 gMonPalette_AUDINO[] = INCGFX_U32("graphics/pokemon/audino/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AUDINO[] = INCGFX_U32("graphics/pokemon/audino/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AUDINO[] = INCGFX_U8("graphics/pokemon/audino/icon.png", ".4bpp");
const u32 gMonFrontPic_TIMBURR[] = INCGFX_U32("graphics/pokemon/timburr/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TIMBURR[] = INCGFX_U32("graphics/pokemon/timburr/back.png", ".4bpp.lz");
const u32 gMonPalette_TIMBURR[] = INCGFX_U32("graphics/pokemon/timburr/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TIMBURR[] = INCGFX_U32("graphics/pokemon/timburr/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TIMBURR[] = INCGFX_U8("graphics/pokemon/timburr/icon.png", ".4bpp");
const u32 gMonFrontPic_GURDURR[] = INCGFX_U32("graphics/pokemon/gurdurr/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GURDURR[] = INCGFX_U32("graphics/pokemon/gurdurr/back.png", ".4bpp.lz");
const u32 gMonPalette_GURDURR[] = INCGFX_U32("graphics/pokemon/gurdurr/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GURDURR[] = INCGFX_U32("graphics/pokemon/gurdurr/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GURDURR[] = INCGFX_U8("graphics/pokemon/gurdurr/icon.png", ".4bpp");
const u32 gMonFrontPic_CONKELDURR[] = INCGFX_U32("graphics/pokemon/conkeldurr/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CONKELDURR[] = INCGFX_U32("graphics/pokemon/conkeldurr/back.png", ".4bpp.lz");
const u32 gMonPalette_CONKELDURR[] = INCGFX_U32("graphics/pokemon/conkeldurr/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CONKELDURR[] = INCGFX_U32("graphics/pokemon/conkeldurr/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CONKELDURR[] = INCGFX_U8("graphics/pokemon/conkeldurr/icon.png", ".4bpp");
const u32 gMonFrontPic_TYMPOLE[] = INCGFX_U32("graphics/pokemon/tympole/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TYMPOLE[] = INCGFX_U32("graphics/pokemon/tympole/back.png", ".4bpp.lz");
const u32 gMonPalette_TYMPOLE[] = INCGFX_U32("graphics/pokemon/tympole/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TYMPOLE[] = INCGFX_U32("graphics/pokemon/tympole/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TYMPOLE[] = INCGFX_U8("graphics/pokemon/tympole/icon.png", ".4bpp");
const u32 gMonFrontPic_PALPITOAD[] = INCGFX_U32("graphics/pokemon/palpitoad/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PALPITOAD[] = INCGFX_U32("graphics/pokemon/palpitoad/back.png", ".4bpp.lz");
const u32 gMonPalette_PALPITOAD[] = INCGFX_U32("graphics/pokemon/palpitoad/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PALPITOAD[] = INCGFX_U32("graphics/pokemon/palpitoad/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PALPITOAD[] = INCGFX_U8("graphics/pokemon/palpitoad/icon.png", ".4bpp");
const u32 gMonFrontPic_SEISMITOAD[] = INCGFX_U32("graphics/pokemon/seismitoad/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SEISMITOAD[] = INCGFX_U32("graphics/pokemon/seismitoad/back.png", ".4bpp.lz");
const u32 gMonPalette_SEISMITOAD[] = INCGFX_U32("graphics/pokemon/seismitoad/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SEISMITOAD[] = INCGFX_U32("graphics/pokemon/seismitoad/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SEISMITOAD[] = INCGFX_U8("graphics/pokemon/seismitoad/icon.png", ".4bpp");
const u32 gMonFrontPic_THROH[] = INCGFX_U32("graphics/pokemon/throh/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_THROH[] = INCGFX_U32("graphics/pokemon/throh/back.png", ".4bpp.lz");
const u32 gMonPalette_THROH[] = INCGFX_U32("graphics/pokemon/throh/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_THROH[] = INCGFX_U32("graphics/pokemon/throh/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_THROH[] = INCGFX_U8("graphics/pokemon/throh/icon.png", ".4bpp");
const u32 gMonFrontPic_SAWK[] = INCGFX_U32("graphics/pokemon/sawk/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SAWK[] = INCGFX_U32("graphics/pokemon/sawk/back.png", ".4bpp.lz");
const u32 gMonPalette_SAWK[] = INCGFX_U32("graphics/pokemon/sawk/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SAWK[] = INCGFX_U32("graphics/pokemon/sawk/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SAWK[] = INCGFX_U8("graphics/pokemon/sawk/icon.png", ".4bpp");
const u32 gMonFrontPic_SEWADDLE[] = INCGFX_U32("graphics/pokemon/sewaddle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SEWADDLE[] = INCGFX_U32("graphics/pokemon/sewaddle/back.png", ".4bpp.lz");
const u32 gMonPalette_SEWADDLE[] = INCGFX_U32("graphics/pokemon/sewaddle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SEWADDLE[] = INCGFX_U32("graphics/pokemon/sewaddle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SEWADDLE[] = INCGFX_U8("graphics/pokemon/sewaddle/icon.png", ".4bpp");
const u32 gMonFrontPic_SWADLOON[] = INCGFX_U32("graphics/pokemon/swadloon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SWADLOON[] = INCGFX_U32("graphics/pokemon/swadloon/back.png", ".4bpp.lz");
const u32 gMonPalette_SWADLOON[] = INCGFX_U32("graphics/pokemon/swadloon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SWADLOON[] = INCGFX_U32("graphics/pokemon/swadloon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SWADLOON[] = INCGFX_U8("graphics/pokemon/swadloon/icon.png", ".4bpp");
const u32 gMonFrontPic_LEAVANNY[] = INCGFX_U32("graphics/pokemon/leavanny/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LEAVANNY[] = INCGFX_U32("graphics/pokemon/leavanny/back.png", ".4bpp.lz");
const u32 gMonPalette_LEAVANNY[] = INCGFX_U32("graphics/pokemon/leavanny/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LEAVANNY[] = INCGFX_U32("graphics/pokemon/leavanny/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LEAVANNY[] = INCGFX_U8("graphics/pokemon/leavanny/icon.png", ".4bpp");
const u32 gMonFrontPic_VENIPEDE[] = INCGFX_U32("graphics/pokemon/venipede/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VENIPEDE[] = INCGFX_U32("graphics/pokemon/venipede/back.png", ".4bpp.lz");
const u32 gMonPalette_VENIPEDE[] = INCGFX_U32("graphics/pokemon/venipede/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VENIPEDE[] = INCGFX_U32("graphics/pokemon/venipede/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VENIPEDE[] = INCGFX_U8("graphics/pokemon/venipede/icon.png", ".4bpp");
const u32 gMonFrontPic_WHIRLIPEDE[] = INCGFX_U32("graphics/pokemon/whirlipede/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_WHIRLIPEDE[] = INCGFX_U32("graphics/pokemon/whirlipede/back.png", ".4bpp.lz");
const u32 gMonPalette_WHIRLIPEDE[] = INCGFX_U32("graphics/pokemon/whirlipede/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WHIRLIPEDE[] = INCGFX_U32("graphics/pokemon/whirlipede/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WHIRLIPEDE[] = INCGFX_U8("graphics/pokemon/whirlipede/icon.png", ".4bpp");
const u32 gMonFrontPic_SCOLIPEDE[] = INCGFX_U32("graphics/pokemon/scolipede/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SCOLIPEDE[] = INCGFX_U32("graphics/pokemon/scolipede/back.png", ".4bpp.lz");
const u32 gMonPalette_SCOLIPEDE[] = INCGFX_U32("graphics/pokemon/scolipede/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SCOLIPEDE[] = INCGFX_U32("graphics/pokemon/scolipede/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SCOLIPEDE[] = INCGFX_U8("graphics/pokemon/scolipede/icon.png", ".4bpp");
const u32 gMonFrontPic_COTTONEE[] = INCGFX_U32("graphics/pokemon/cottonee/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_COTTONEE[] = INCGFX_U32("graphics/pokemon/cottonee/back.png", ".4bpp.lz");
const u32 gMonPalette_COTTONEE[] = INCGFX_U32("graphics/pokemon/cottonee/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_COTTONEE[] = INCGFX_U32("graphics/pokemon/cottonee/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_COTTONEE[] = INCGFX_U8("graphics/pokemon/cottonee/icon.png", ".4bpp");
const u32 gMonFrontPic_WHIMSICOTT[] = INCGFX_U32("graphics/pokemon/whimsicott/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_WHIMSICOTT[] = INCGFX_U32("graphics/pokemon/whimsicott/back.png", ".4bpp.lz");
const u32 gMonPalette_WHIMSICOTT[] = INCGFX_U32("graphics/pokemon/whimsicott/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WHIMSICOTT[] = INCGFX_U32("graphics/pokemon/whimsicott/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WHIMSICOTT[] = INCGFX_U8("graphics/pokemon/whimsicott/icon.png", ".4bpp");
const u32 gMonFrontPic_PETILIL[] = INCGFX_U32("graphics/pokemon/petilil/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PETILIL[] = INCGFX_U32("graphics/pokemon/petilil/back.png", ".4bpp.lz");
const u32 gMonPalette_PETILIL[] = INCGFX_U32("graphics/pokemon/petilil/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PETILIL[] = INCGFX_U32("graphics/pokemon/petilil/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PETILIL[] = INCGFX_U8("graphics/pokemon/petilil/icon.png", ".4bpp");
const u32 gMonFrontPic_LILLIGANT[] = INCGFX_U32("graphics/pokemon/lilligant/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LILLIGANT[] = INCGFX_U32("graphics/pokemon/lilligant/back.png", ".4bpp.lz");
const u32 gMonPalette_LILLIGANT[] = INCGFX_U32("graphics/pokemon/lilligant/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LILLIGANT[] = INCGFX_U32("graphics/pokemon/lilligant/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LILLIGANT[] = INCGFX_U8("graphics/pokemon/lilligant/icon.png", ".4bpp");
const u32 gMonFrontPic_BASCULIN[] = INCGFX_U32("graphics/pokemon/basculin/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BASCULIN[] = INCGFX_U32("graphics/pokemon/basculin/back.png", ".4bpp.lz");
const u32 gMonPalette_BASCULIN[] = INCGFX_U32("graphics/pokemon/basculin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BASCULIN[] = INCGFX_U32("graphics/pokemon/basculin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BASCULIN[] = INCGFX_U8("graphics/pokemon/basculin/icon.png", ".4bpp");
const u32 gMonFrontPic_SANDILE[] = INCGFX_U32("graphics/pokemon/sandile/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SANDILE[] = INCGFX_U32("graphics/pokemon/sandile/back.png", ".4bpp.lz");
const u32 gMonPalette_SANDILE[] = INCGFX_U32("graphics/pokemon/sandile/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SANDILE[] = INCGFX_U32("graphics/pokemon/sandile/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SANDILE[] = INCGFX_U8("graphics/pokemon/sandile/icon.png", ".4bpp");
const u32 gMonFrontPic_KROKOROK[] = INCGFX_U32("graphics/pokemon/krokorok/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KROKOROK[] = INCGFX_U32("graphics/pokemon/krokorok/back.png", ".4bpp.lz");
const u32 gMonPalette_KROKOROK[] = INCGFX_U32("graphics/pokemon/krokorok/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KROKOROK[] = INCGFX_U32("graphics/pokemon/krokorok/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KROKOROK[] = INCGFX_U8("graphics/pokemon/krokorok/icon.png", ".4bpp");
const u32 gMonFrontPic_KROOKODILE[] = INCGFX_U32("graphics/pokemon/krookodile/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KROOKODILE[] = INCGFX_U32("graphics/pokemon/krookodile/back.png", ".4bpp.lz");
const u32 gMonPalette_KROOKODILE[] = INCGFX_U32("graphics/pokemon/krookodile/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KROOKODILE[] = INCGFX_U32("graphics/pokemon/krookodile/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KROOKODILE[] = INCGFX_U8("graphics/pokemon/krookodile/icon.png", ".4bpp");
const u32 gMonFrontPic_DARUMAKA[] = INCGFX_U32("graphics/pokemon/darumaka/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DARUMAKA[] = INCGFX_U32("graphics/pokemon/darumaka/back.png", ".4bpp.lz");
const u32 gMonPalette_DARUMAKA[] = INCGFX_U32("graphics/pokemon/darumaka/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DARUMAKA[] = INCGFX_U32("graphics/pokemon/darumaka/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DARUMAKA[] = INCGFX_U8("graphics/pokemon/darumaka/icon.png", ".4bpp");
const u32 gMonFrontPic_DARMANITAN[] = INCGFX_U32("graphics/pokemon/darmanitan/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DARMANITAN[] = INCGFX_U32("graphics/pokemon/darmanitan/back.png", ".4bpp.lz");
const u32 gMonPalette_DARMANITAN[] = INCGFX_U32("graphics/pokemon/darmanitan/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DARMANITAN[] = INCGFX_U32("graphics/pokemon/darmanitan/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DARMANITAN[] = INCGFX_U8("graphics/pokemon/darmanitan/icon.png", ".4bpp");
const u32 gMonFrontPic_MARACTUS[] = INCGFX_U32("graphics/pokemon/maractus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MARACTUS[] = INCGFX_U32("graphics/pokemon/maractus/back.png", ".4bpp.lz");
const u32 gMonPalette_MARACTUS[] = INCGFX_U32("graphics/pokemon/maractus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MARACTUS[] = INCGFX_U32("graphics/pokemon/maractus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MARACTUS[] = INCGFX_U8("graphics/pokemon/maractus/icon.png", ".4bpp");
const u32 gMonFrontPic_DWEBBLE[] = INCGFX_U32("graphics/pokemon/dwebble/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DWEBBLE[] = INCGFX_U32("graphics/pokemon/dwebble/back.png", ".4bpp.lz");
const u32 gMonPalette_DWEBBLE[] = INCGFX_U32("graphics/pokemon/dwebble/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DWEBBLE[] = INCGFX_U32("graphics/pokemon/dwebble/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DWEBBLE[] = INCGFX_U8("graphics/pokemon/dwebble/icon.png", ".4bpp");
const u32 gMonFrontPic_CRUSTLE[] = INCGFX_U32("graphics/pokemon/crustle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CRUSTLE[] = INCGFX_U32("graphics/pokemon/crustle/back.png", ".4bpp.lz");
const u32 gMonPalette_CRUSTLE[] = INCGFX_U32("graphics/pokemon/crustle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CRUSTLE[] = INCGFX_U32("graphics/pokemon/crustle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CRUSTLE[] = INCGFX_U8("graphics/pokemon/crustle/icon.png", ".4bpp");
const u32 gMonFrontPic_SCRAGGY[] = INCGFX_U32("graphics/pokemon/scraggy/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SCRAGGY[] = INCGFX_U32("graphics/pokemon/scraggy/back.png", ".4bpp.lz");
const u32 gMonPalette_SCRAGGY[] = INCGFX_U32("graphics/pokemon/scraggy/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SCRAGGY[] = INCGFX_U32("graphics/pokemon/scraggy/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SCRAGGY[] = INCGFX_U8("graphics/pokemon/scraggy/icon.png", ".4bpp");
const u32 gMonFrontPic_SCRAFTY[] = INCGFX_U32("graphics/pokemon/scrafty/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SCRAFTY[] = INCGFX_U32("graphics/pokemon/scrafty/back.png", ".4bpp.lz");
const u32 gMonPalette_SCRAFTY[] = INCGFX_U32("graphics/pokemon/scrafty/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SCRAFTY[] = INCGFX_U32("graphics/pokemon/scrafty/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SCRAFTY[] = INCGFX_U8("graphics/pokemon/scrafty/icon.png", ".4bpp");
const u32 gMonFrontPic_SIGILYPH[] = INCGFX_U32("graphics/pokemon/sigilyph/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SIGILYPH[] = INCGFX_U32("graphics/pokemon/sigilyph/back.png", ".4bpp.lz");
const u32 gMonPalette_SIGILYPH[] = INCGFX_U32("graphics/pokemon/sigilyph/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SIGILYPH[] = INCGFX_U32("graphics/pokemon/sigilyph/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SIGILYPH[] = INCGFX_U8("graphics/pokemon/sigilyph/icon.png", ".4bpp");
const u32 gMonFrontPic_YAMASK[] = INCGFX_U32("graphics/pokemon/yamask/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_YAMASK[] = INCGFX_U32("graphics/pokemon/yamask/back.png", ".4bpp.lz");
const u32 gMonPalette_YAMASK[] = INCGFX_U32("graphics/pokemon/yamask/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_YAMASK[] = INCGFX_U32("graphics/pokemon/yamask/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_YAMASK[] = INCGFX_U8("graphics/pokemon/yamask/icon.png", ".4bpp");
const u32 gMonFrontPic_COFAGRIGUS[] = INCGFX_U32("graphics/pokemon/cofagrigus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_COFAGRIGUS[] = INCGFX_U32("graphics/pokemon/cofagrigus/back.png", ".4bpp.lz");
const u32 gMonPalette_COFAGRIGUS[] = INCGFX_U32("graphics/pokemon/cofagrigus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_COFAGRIGUS[] = INCGFX_U32("graphics/pokemon/cofagrigus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_COFAGRIGUS[] = INCGFX_U8("graphics/pokemon/cofagrigus/icon.png", ".4bpp");
const u32 gMonFrontPic_TIRTOUGA[] = INCGFX_U32("graphics/pokemon/tirtouga/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TIRTOUGA[] = INCGFX_U32("graphics/pokemon/tirtouga/back.png", ".4bpp.lz");
const u32 gMonPalette_TIRTOUGA[] = INCGFX_U32("graphics/pokemon/tirtouga/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TIRTOUGA[] = INCGFX_U32("graphics/pokemon/tirtouga/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TIRTOUGA[] = INCGFX_U8("graphics/pokemon/tirtouga/icon.png", ".4bpp");
const u32 gMonFrontPic_CARRACOSTA[] = INCGFX_U32("graphics/pokemon/carracosta/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CARRACOSTA[] = INCGFX_U32("graphics/pokemon/carracosta/back.png", ".4bpp.lz");
const u32 gMonPalette_CARRACOSTA[] = INCGFX_U32("graphics/pokemon/carracosta/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CARRACOSTA[] = INCGFX_U32("graphics/pokemon/carracosta/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CARRACOSTA[] = INCGFX_U8("graphics/pokemon/carracosta/icon.png", ".4bpp");
const u32 gMonFrontPic_ARCHEN[] = INCGFX_U32("graphics/pokemon/archen/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ARCHEN[] = INCGFX_U32("graphics/pokemon/archen/back.png", ".4bpp.lz");
const u32 gMonPalette_ARCHEN[] = INCGFX_U32("graphics/pokemon/archen/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARCHEN[] = INCGFX_U32("graphics/pokemon/archen/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARCHEN[] = INCGFX_U8("graphics/pokemon/archen/icon.png", ".4bpp");
const u32 gMonFrontPic_ARCHEOPS[] = INCGFX_U32("graphics/pokemon/archeops/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ARCHEOPS[] = INCGFX_U32("graphics/pokemon/archeops/back.png", ".4bpp.lz");
const u32 gMonPalette_ARCHEOPS[] = INCGFX_U32("graphics/pokemon/archeops/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARCHEOPS[] = INCGFX_U32("graphics/pokemon/archeops/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARCHEOPS[] = INCGFX_U8("graphics/pokemon/archeops/icon.png", ".4bpp");
const u32 gMonFrontPic_TRUBBISH[] = INCGFX_U32("graphics/pokemon/trubbish/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TRUBBISH[] = INCGFX_U32("graphics/pokemon/trubbish/back.png", ".4bpp.lz");
const u32 gMonPalette_TRUBBISH[] = INCGFX_U32("graphics/pokemon/trubbish/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TRUBBISH[] = INCGFX_U32("graphics/pokemon/trubbish/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TRUBBISH[] = INCGFX_U8("graphics/pokemon/trubbish/icon.png", ".4bpp");
const u32 gMonFrontPic_GARBODOR[] = INCGFX_U32("graphics/pokemon/garbodor/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GARBODOR[] = INCGFX_U32("graphics/pokemon/garbodor/back.png", ".4bpp.lz");
const u32 gMonPalette_GARBODOR[] = INCGFX_U32("graphics/pokemon/garbodor/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GARBODOR[] = INCGFX_U32("graphics/pokemon/garbodor/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GARBODOR[] = INCGFX_U8("graphics/pokemon/garbodor/icon.png", ".4bpp");
const u32 gMonFrontPic_ZORUA[] = INCGFX_U32("graphics/pokemon/zorua/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ZORUA[] = INCGFX_U32("graphics/pokemon/zorua/back.png", ".4bpp.lz");
const u32 gMonPalette_ZORUA[] = INCGFX_U32("graphics/pokemon/zorua/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZORUA[] = INCGFX_U32("graphics/pokemon/zorua/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZORUA[] = INCGFX_U8("graphics/pokemon/zorua/icon.png", ".4bpp");
const u32 gMonFrontPic_ZOROARK[] = INCGFX_U32("graphics/pokemon/zoroark/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ZOROARK[] = INCGFX_U32("graphics/pokemon/zoroark/back.png", ".4bpp.lz");
const u32 gMonPalette_ZOROARK[] = INCGFX_U32("graphics/pokemon/zoroark/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZOROARK[] = INCGFX_U32("graphics/pokemon/zoroark/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZOROARK[] = INCGFX_U8("graphics/pokemon/zoroark/icon.png", ".4bpp");
const u32 gMonFrontPic_MINCCINO[] = INCGFX_U32("graphics/pokemon/minccino/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MINCCINO[] = INCGFX_U32("graphics/pokemon/minccino/back.png", ".4bpp.lz");
const u32 gMonPalette_MINCCINO[] = INCGFX_U32("graphics/pokemon/minccino/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MINCCINO[] = INCGFX_U32("graphics/pokemon/minccino/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MINCCINO[] = INCGFX_U8("graphics/pokemon/minccino/icon.png", ".4bpp");
const u32 gMonFrontPic_CINCCINO[] = INCGFX_U32("graphics/pokemon/cinccino/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CINCCINO[] = INCGFX_U32("graphics/pokemon/cinccino/back.png", ".4bpp.lz");
const u32 gMonPalette_CINCCINO[] = INCGFX_U32("graphics/pokemon/cinccino/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CINCCINO[] = INCGFX_U32("graphics/pokemon/cinccino/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CINCCINO[] = INCGFX_U8("graphics/pokemon/cinccino/icon.png", ".4bpp");
const u32 gMonFrontPic_GOTHITA[] = INCGFX_U32("graphics/pokemon/gothita/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOTHITA[] = INCGFX_U32("graphics/pokemon/gothita/back.png", ".4bpp.lz");
const u32 gMonPalette_GOTHITA[] = INCGFX_U32("graphics/pokemon/gothita/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOTHITA[] = INCGFX_U32("graphics/pokemon/gothita/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOTHITA[] = INCGFX_U8("graphics/pokemon/gothita/icon.png", ".4bpp");
const u32 gMonFrontPic_GOTHORITA[] = INCGFX_U32("graphics/pokemon/gothorita/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOTHORITA[] = INCGFX_U32("graphics/pokemon/gothorita/back.png", ".4bpp.lz");
const u32 gMonPalette_GOTHORITA[] = INCGFX_U32("graphics/pokemon/gothorita/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOTHORITA[] = INCGFX_U32("graphics/pokemon/gothorita/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOTHORITA[] = INCGFX_U8("graphics/pokemon/gothorita/icon.png", ".4bpp");
const u32 gMonFrontPic_GOTHITELLE[] = INCGFX_U32("graphics/pokemon/gothitelle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOTHITELLE[] = INCGFX_U32("graphics/pokemon/gothitelle/back.png", ".4bpp.lz");
const u32 gMonPalette_GOTHITELLE[] = INCGFX_U32("graphics/pokemon/gothitelle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOTHITELLE[] = INCGFX_U32("graphics/pokemon/gothitelle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOTHITELLE[] = INCGFX_U8("graphics/pokemon/gothitelle/icon.png", ".4bpp");
const u32 gMonFrontPic_SOLOSIS[] = INCGFX_U32("graphics/pokemon/solosis/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SOLOSIS[] = INCGFX_U32("graphics/pokemon/solosis/back.png", ".4bpp.lz");
const u32 gMonPalette_SOLOSIS[] = INCGFX_U32("graphics/pokemon/solosis/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SOLOSIS[] = INCGFX_U32("graphics/pokemon/solosis/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SOLOSIS[] = INCGFX_U8("graphics/pokemon/solosis/icon.png", ".4bpp");
const u32 gMonFrontPic_DUOSION[] = INCGFX_U32("graphics/pokemon/duosion/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DUOSION[] = INCGFX_U32("graphics/pokemon/duosion/back.png", ".4bpp.lz");
const u32 gMonPalette_DUOSION[] = INCGFX_U32("graphics/pokemon/duosion/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DUOSION[] = INCGFX_U32("graphics/pokemon/duosion/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DUOSION[] = INCGFX_U8("graphics/pokemon/duosion/icon.png", ".4bpp");
const u32 gMonFrontPic_REUNICLUS[] = INCGFX_U32("graphics/pokemon/reuniclus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_REUNICLUS[] = INCGFX_U32("graphics/pokemon/reuniclus/back.png", ".4bpp.lz");
const u32 gMonPalette_REUNICLUS[] = INCGFX_U32("graphics/pokemon/reuniclus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_REUNICLUS[] = INCGFX_U32("graphics/pokemon/reuniclus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_REUNICLUS[] = INCGFX_U8("graphics/pokemon/reuniclus/icon.png", ".4bpp");
const u32 gMonFrontPic_DUCKLETT[] = INCGFX_U32("graphics/pokemon/ducklett/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DUCKLETT[] = INCGFX_U32("graphics/pokemon/ducklett/back.png", ".4bpp.lz");
const u32 gMonPalette_DUCKLETT[] = INCGFX_U32("graphics/pokemon/ducklett/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DUCKLETT[] = INCGFX_U32("graphics/pokemon/ducklett/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DUCKLETT[] = INCGFX_U8("graphics/pokemon/ducklett/icon.png", ".4bpp");
const u32 gMonFrontPic_SWANNA[] = INCGFX_U32("graphics/pokemon/swanna/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SWANNA[] = INCGFX_U32("graphics/pokemon/swanna/back.png", ".4bpp.lz");
const u32 gMonPalette_SWANNA[] = INCGFX_U32("graphics/pokemon/swanna/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SWANNA[] = INCGFX_U32("graphics/pokemon/swanna/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SWANNA[] = INCGFX_U8("graphics/pokemon/swanna/icon.png", ".4bpp");
const u32 gMonFrontPic_VANILLITE[] = INCGFX_U32("graphics/pokemon/vanillite/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VANILLITE[] = INCGFX_U32("graphics/pokemon/vanillite/back.png", ".4bpp.lz");
const u32 gMonPalette_VANILLITE[] = INCGFX_U32("graphics/pokemon/vanillite/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VANILLITE[] = INCGFX_U32("graphics/pokemon/vanillite/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VANILLITE[] = INCGFX_U8("graphics/pokemon/vanillite/icon.png", ".4bpp");
const u32 gMonFrontPic_VANILLISH[] = INCGFX_U32("graphics/pokemon/vanillish/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VANILLISH[] = INCGFX_U32("graphics/pokemon/vanillish/back.png", ".4bpp.lz");
const u32 gMonPalette_VANILLISH[] = INCGFX_U32("graphics/pokemon/vanillish/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VANILLISH[] = INCGFX_U32("graphics/pokemon/vanillish/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VANILLISH[] = INCGFX_U8("graphics/pokemon/vanillish/icon.png", ".4bpp");
const u32 gMonFrontPic_VANILLUXE[] = INCGFX_U32("graphics/pokemon/vanilluxe/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VANILLUXE[] = INCGFX_U32("graphics/pokemon/vanilluxe/back.png", ".4bpp.lz");
const u32 gMonPalette_VANILLUXE[] = INCGFX_U32("graphics/pokemon/vanilluxe/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VANILLUXE[] = INCGFX_U32("graphics/pokemon/vanilluxe/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VANILLUXE[] = INCGFX_U8("graphics/pokemon/vanilluxe/icon.png", ".4bpp");
const u32 gMonFrontPic_DEERLING[] = INCGFX_U32("graphics/pokemon/deerling/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DEERLING[] = INCGFX_U32("graphics/pokemon/deerling/back.png", ".4bpp.lz");
const u32 gMonPalette_DEERLING[] = INCGFX_U32("graphics/pokemon/deerling/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DEERLING[] = INCGFX_U32("graphics/pokemon/deerling/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DEERLING[] = INCGFX_U8("graphics/pokemon/deerling/icon.png", ".4bpp");
const u32 gMonFrontPic_SAWSBUCK[] = INCGFX_U32("graphics/pokemon/sawsbuck/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SAWSBUCK[] = INCGFX_U32("graphics/pokemon/sawsbuck/back.png", ".4bpp.lz");
const u32 gMonPalette_SAWSBUCK[] = INCGFX_U32("graphics/pokemon/sawsbuck/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SAWSBUCK[] = INCGFX_U32("graphics/pokemon/sawsbuck/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SAWSBUCK[] = INCGFX_U8("graphics/pokemon/sawsbuck/icon.png", ".4bpp");
const u32 gMonFrontPic_EMOLGA[] = INCGFX_U32("graphics/pokemon/emolga/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_EMOLGA[] = INCGFX_U32("graphics/pokemon/emolga/back.png", ".4bpp.lz");
const u32 gMonPalette_EMOLGA[] = INCGFX_U32("graphics/pokemon/emolga/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_EMOLGA[] = INCGFX_U32("graphics/pokemon/emolga/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_EMOLGA[] = INCGFX_U8("graphics/pokemon/emolga/icon.png", ".4bpp");
const u32 gMonFrontPic_KARRABLAST[] = INCGFX_U32("graphics/pokemon/karrablast/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KARRABLAST[] = INCGFX_U32("graphics/pokemon/karrablast/back.png", ".4bpp.lz");
const u32 gMonPalette_KARRABLAST[] = INCGFX_U32("graphics/pokemon/karrablast/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KARRABLAST[] = INCGFX_U32("graphics/pokemon/karrablast/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KARRABLAST[] = INCGFX_U8("graphics/pokemon/karrablast/icon.png", ".4bpp");
const u32 gMonFrontPic_ESCAVALIER[] = INCGFX_U32("graphics/pokemon/escavalier/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ESCAVALIER[] = INCGFX_U32("graphics/pokemon/escavalier/back.png", ".4bpp.lz");
const u32 gMonPalette_ESCAVALIER[] = INCGFX_U32("graphics/pokemon/escavalier/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ESCAVALIER[] = INCGFX_U32("graphics/pokemon/escavalier/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ESCAVALIER[] = INCGFX_U8("graphics/pokemon/escavalier/icon.png", ".4bpp");
const u32 gMonFrontPic_FOONGUS[] = INCGFX_U32("graphics/pokemon/foongus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FOONGUS[] = INCGFX_U32("graphics/pokemon/foongus/back.png", ".4bpp.lz");
const u32 gMonPalette_FOONGUS[] = INCGFX_U32("graphics/pokemon/foongus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FOONGUS[] = INCGFX_U32("graphics/pokemon/foongus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FOONGUS[] = INCGFX_U8("graphics/pokemon/foongus/icon.png", ".4bpp");
const u32 gMonFrontPic_AMOONGUSS[] = INCGFX_U32("graphics/pokemon/amoonguss/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AMOONGUSS[] = INCGFX_U32("graphics/pokemon/amoonguss/back.png", ".4bpp.lz");
const u32 gMonPalette_AMOONGUSS[] = INCGFX_U32("graphics/pokemon/amoonguss/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AMOONGUSS[] = INCGFX_U32("graphics/pokemon/amoonguss/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AMOONGUSS[] = INCGFX_U8("graphics/pokemon/amoonguss/icon.png", ".4bpp");
const u32 gMonFrontPic_FRILLISH[] = INCGFX_U32("graphics/pokemon/frillish/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FRILLISH[] = INCGFX_U32("graphics/pokemon/frillish/back.png", ".4bpp.lz");
const u32 gMonPalette_FRILLISH[] = INCGFX_U32("graphics/pokemon/frillish/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FRILLISH[] = INCGFX_U32("graphics/pokemon/frillish/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FRILLISH[] = INCGFX_U8("graphics/pokemon/frillish/icon.png", ".4bpp");
const u32 gMonFrontPic_JELLICENT[] = INCGFX_U32("graphics/pokemon/jellicent/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_JELLICENT[] = INCGFX_U32("graphics/pokemon/jellicent/back.png", ".4bpp.lz");
const u32 gMonPalette_JELLICENT[] = INCGFX_U32("graphics/pokemon/jellicent/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_JELLICENT[] = INCGFX_U32("graphics/pokemon/jellicent/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_JELLICENT[] = INCGFX_U8("graphics/pokemon/jellicent/icon.png", ".4bpp");
const u32 gMonFrontPic_ALOMOMOLA[] = INCGFX_U32("graphics/pokemon/alomomola/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ALOMOMOLA[] = INCGFX_U32("graphics/pokemon/alomomola/back.png", ".4bpp.lz");
const u32 gMonPalette_ALOMOMOLA[] = INCGFX_U32("graphics/pokemon/alomomola/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ALOMOMOLA[] = INCGFX_U32("graphics/pokemon/alomomola/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ALOMOMOLA[] = INCGFX_U8("graphics/pokemon/alomomola/icon.png", ".4bpp");
const u32 gMonFrontPic_JOLTIK[] = INCGFX_U32("graphics/pokemon/joltik/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_JOLTIK[] = INCGFX_U32("graphics/pokemon/joltik/back.png", ".4bpp.lz");
const u32 gMonPalette_JOLTIK[] = INCGFX_U32("graphics/pokemon/joltik/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_JOLTIK[] = INCGFX_U32("graphics/pokemon/joltik/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_JOLTIK[] = INCGFX_U8("graphics/pokemon/joltik/icon.png", ".4bpp");
const u32 gMonFrontPic_GALVANTULA[] = INCGFX_U32("graphics/pokemon/galvantula/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GALVANTULA[] = INCGFX_U32("graphics/pokemon/galvantula/back.png", ".4bpp.lz");
const u32 gMonPalette_GALVANTULA[] = INCGFX_U32("graphics/pokemon/galvantula/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GALVANTULA[] = INCGFX_U32("graphics/pokemon/galvantula/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GALVANTULA[] = INCGFX_U8("graphics/pokemon/galvantula/icon.png", ".4bpp");
const u32 gMonFrontPic_FERROSEED[] = INCGFX_U32("graphics/pokemon/ferroseed/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FERROSEED[] = INCGFX_U32("graphics/pokemon/ferroseed/back.png", ".4bpp.lz");
const u32 gMonPalette_FERROSEED[] = INCGFX_U32("graphics/pokemon/ferroseed/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FERROSEED[] = INCGFX_U32("graphics/pokemon/ferroseed/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FERROSEED[] = INCGFX_U8("graphics/pokemon/ferroseed/icon.png", ".4bpp");
const u32 gMonFrontPic_FERROTHORN[] = INCGFX_U32("graphics/pokemon/ferrothorn/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FERROTHORN[] = INCGFX_U32("graphics/pokemon/ferrothorn/back.png", ".4bpp.lz");
const u32 gMonPalette_FERROTHORN[] = INCGFX_U32("graphics/pokemon/ferrothorn/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FERROTHORN[] = INCGFX_U32("graphics/pokemon/ferrothorn/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FERROTHORN[] = INCGFX_U8("graphics/pokemon/ferrothorn/icon.png", ".4bpp");
const u32 gMonFrontPic_KLINK[] = INCGFX_U32("graphics/pokemon/klink/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KLINK[] = INCGFX_U32("graphics/pokemon/klink/back.png", ".4bpp.lz");
const u32 gMonPalette_KLINK[] = INCGFX_U32("graphics/pokemon/klink/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KLINK[] = INCGFX_U32("graphics/pokemon/klink/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KLINK[] = INCGFX_U8("graphics/pokemon/klink/icon.png", ".4bpp");
const u32 gMonFrontPic_KLANG[] = INCGFX_U32("graphics/pokemon/klang/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KLANG[] = INCGFX_U32("graphics/pokemon/klang/back.png", ".4bpp.lz");
const u32 gMonPalette_KLANG[] = INCGFX_U32("graphics/pokemon/klang/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KLANG[] = INCGFX_U32("graphics/pokemon/klang/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KLANG[] = INCGFX_U8("graphics/pokemon/klang/icon.png", ".4bpp");
const u32 gMonFrontPic_KLINKLANG[] = INCGFX_U32("graphics/pokemon/klinklang/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KLINKLANG[] = INCGFX_U32("graphics/pokemon/klinklang/back.png", ".4bpp.lz");
const u32 gMonPalette_KLINKLANG[] = INCGFX_U32("graphics/pokemon/klinklang/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KLINKLANG[] = INCGFX_U32("graphics/pokemon/klinklang/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KLINKLANG[] = INCGFX_U8("graphics/pokemon/klinklang/icon.png", ".4bpp");
const u32 gMonFrontPic_TYNAMO[] = INCGFX_U32("graphics/pokemon/tynamo/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TYNAMO[] = INCGFX_U32("graphics/pokemon/tynamo/back.png", ".4bpp.lz");
const u32 gMonPalette_TYNAMO[] = INCGFX_U32("graphics/pokemon/tynamo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TYNAMO[] = INCGFX_U32("graphics/pokemon/tynamo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TYNAMO[] = INCGFX_U8("graphics/pokemon/tynamo/icon.png", ".4bpp");
const u32 gMonFrontPic_EELEKTRIK[] = INCGFX_U32("graphics/pokemon/eelektrik/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_EELEKTRIK[] = INCGFX_U32("graphics/pokemon/eelektrik/back.png", ".4bpp.lz");
const u32 gMonPalette_EELEKTRIK[] = INCGFX_U32("graphics/pokemon/eelektrik/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_EELEKTRIK[] = INCGFX_U32("graphics/pokemon/eelektrik/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_EELEKTRIK[] = INCGFX_U8("graphics/pokemon/eelektrik/icon.png", ".4bpp");
const u32 gMonFrontPic_EELEKTROSS[] = INCGFX_U32("graphics/pokemon/eelektross/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_EELEKTROSS[] = INCGFX_U32("graphics/pokemon/eelektross/back.png", ".4bpp.lz");
const u32 gMonPalette_EELEKTROSS[] = INCGFX_U32("graphics/pokemon/eelektross/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_EELEKTROSS[] = INCGFX_U32("graphics/pokemon/eelektross/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_EELEKTROSS[] = INCGFX_U8("graphics/pokemon/eelektross/icon.png", ".4bpp");
const u32 gMonFrontPic_ELGYEM[] = INCGFX_U32("graphics/pokemon/elgyem/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ELGYEM[] = INCGFX_U32("graphics/pokemon/elgyem/back.png", ".4bpp.lz");
const u32 gMonPalette_ELGYEM[] = INCGFX_U32("graphics/pokemon/elgyem/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ELGYEM[] = INCGFX_U32("graphics/pokemon/elgyem/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ELGYEM[] = INCGFX_U8("graphics/pokemon/elgyem/icon.png", ".4bpp");
const u32 gMonFrontPic_BEHEEYEM[] = INCGFX_U32("graphics/pokemon/beheeyem/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BEHEEYEM[] = INCGFX_U32("graphics/pokemon/beheeyem/back.png", ".4bpp.lz");
const u32 gMonPalette_BEHEEYEM[] = INCGFX_U32("graphics/pokemon/beheeyem/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BEHEEYEM[] = INCGFX_U32("graphics/pokemon/beheeyem/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BEHEEYEM[] = INCGFX_U8("graphics/pokemon/beheeyem/icon.png", ".4bpp");
const u32 gMonFrontPic_LITWICK[] = INCGFX_U32("graphics/pokemon/litwick/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LITWICK[] = INCGFX_U32("graphics/pokemon/litwick/back.png", ".4bpp.lz");
const u32 gMonPalette_LITWICK[] = INCGFX_U32("graphics/pokemon/litwick/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LITWICK[] = INCGFX_U32("graphics/pokemon/litwick/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LITWICK[] = INCGFX_U8("graphics/pokemon/litwick/icon.png", ".4bpp");
const u32 gMonFrontPic_LAMPENT[] = INCGFX_U32("graphics/pokemon/lampent/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LAMPENT[] = INCGFX_U32("graphics/pokemon/lampent/back.png", ".4bpp.lz");
const u32 gMonPalette_LAMPENT[] = INCGFX_U32("graphics/pokemon/lampent/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LAMPENT[] = INCGFX_U32("graphics/pokemon/lampent/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LAMPENT[] = INCGFX_U8("graphics/pokemon/lampent/icon.png", ".4bpp");
const u32 gMonFrontPic_CHANDELURE[] = INCGFX_U32("graphics/pokemon/chandelure/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHANDELURE[] = INCGFX_U32("graphics/pokemon/chandelure/back.png", ".4bpp.lz");
const u32 gMonPalette_CHANDELURE[] = INCGFX_U32("graphics/pokemon/chandelure/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHANDELURE[] = INCGFX_U32("graphics/pokemon/chandelure/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHANDELURE[] = INCGFX_U8("graphics/pokemon/chandelure/icon.png", ".4bpp");
const u32 gMonFrontPic_AXEW[] = INCGFX_U32("graphics/pokemon/axew/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AXEW[] = INCGFX_U32("graphics/pokemon/axew/back.png", ".4bpp.lz");
const u32 gMonPalette_AXEW[] = INCGFX_U32("graphics/pokemon/axew/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AXEW[] = INCGFX_U32("graphics/pokemon/axew/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AXEW[] = INCGFX_U8("graphics/pokemon/axew/icon.png", ".4bpp");
const u32 gMonFrontPic_FRAXURE[] = INCGFX_U32("graphics/pokemon/fraxure/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FRAXURE[] = INCGFX_U32("graphics/pokemon/fraxure/back.png", ".4bpp.lz");
const u32 gMonPalette_FRAXURE[] = INCGFX_U32("graphics/pokemon/fraxure/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FRAXURE[] = INCGFX_U32("graphics/pokemon/fraxure/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FRAXURE[] = INCGFX_U8("graphics/pokemon/fraxure/icon.png", ".4bpp");
const u32 gMonFrontPic_HAXORUS[] = INCGFX_U32("graphics/pokemon/haxorus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HAXORUS[] = INCGFX_U32("graphics/pokemon/haxorus/back.png", ".4bpp.lz");
const u32 gMonPalette_HAXORUS[] = INCGFX_U32("graphics/pokemon/haxorus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HAXORUS[] = INCGFX_U32("graphics/pokemon/haxorus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HAXORUS[] = INCGFX_U8("graphics/pokemon/haxorus/icon.png", ".4bpp");
const u32 gMonFrontPic_CUBCHOO[] = INCGFX_U32("graphics/pokemon/cubchoo/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CUBCHOO[] = INCGFX_U32("graphics/pokemon/cubchoo/back.png", ".4bpp.lz");
const u32 gMonPalette_CUBCHOO[] = INCGFX_U32("graphics/pokemon/cubchoo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CUBCHOO[] = INCGFX_U32("graphics/pokemon/cubchoo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CUBCHOO[] = INCGFX_U8("graphics/pokemon/cubchoo/icon.png", ".4bpp");
const u32 gMonFrontPic_BEARTIC[] = INCGFX_U32("graphics/pokemon/beartic/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BEARTIC[] = INCGFX_U32("graphics/pokemon/beartic/back.png", ".4bpp.lz");
const u32 gMonPalette_BEARTIC[] = INCGFX_U32("graphics/pokemon/beartic/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BEARTIC[] = INCGFX_U32("graphics/pokemon/beartic/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BEARTIC[] = INCGFX_U8("graphics/pokemon/beartic/icon.png", ".4bpp");
const u32 gMonFrontPic_CRYOGONAL[] = INCGFX_U32("graphics/pokemon/cryogonal/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CRYOGONAL[] = INCGFX_U32("graphics/pokemon/cryogonal/back.png", ".4bpp.lz");
const u32 gMonPalette_CRYOGONAL[] = INCGFX_U32("graphics/pokemon/cryogonal/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CRYOGONAL[] = INCGFX_U32("graphics/pokemon/cryogonal/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CRYOGONAL[] = INCGFX_U8("graphics/pokemon/cryogonal/icon.png", ".4bpp");
const u32 gMonFrontPic_SHELMET[] = INCGFX_U32("graphics/pokemon/shelmet/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SHELMET[] = INCGFX_U32("graphics/pokemon/shelmet/back.png", ".4bpp.lz");
const u32 gMonPalette_SHELMET[] = INCGFX_U32("graphics/pokemon/shelmet/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SHELMET[] = INCGFX_U32("graphics/pokemon/shelmet/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SHELMET[] = INCGFX_U8("graphics/pokemon/shelmet/icon.png", ".4bpp");
const u32 gMonFrontPic_ACCELGOR[] = INCGFX_U32("graphics/pokemon/accelgor/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ACCELGOR[] = INCGFX_U32("graphics/pokemon/accelgor/back.png", ".4bpp.lz");
const u32 gMonPalette_ACCELGOR[] = INCGFX_U32("graphics/pokemon/accelgor/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ACCELGOR[] = INCGFX_U32("graphics/pokemon/accelgor/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ACCELGOR[] = INCGFX_U8("graphics/pokemon/accelgor/icon.png", ".4bpp");
const u32 gMonFrontPic_STUNFISK[] = INCGFX_U32("graphics/pokemon/stunfisk/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_STUNFISK[] = INCGFX_U32("graphics/pokemon/stunfisk/back.png", ".4bpp.lz");
const u32 gMonPalette_STUNFISK[] = INCGFX_U32("graphics/pokemon/stunfisk/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STUNFISK[] = INCGFX_U32("graphics/pokemon/stunfisk/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STUNFISK[] = INCGFX_U8("graphics/pokemon/stunfisk/icon.png", ".4bpp");
const u32 gMonFrontPic_MIENFOO[] = INCGFX_U32("graphics/pokemon/mienfoo/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MIENFOO[] = INCGFX_U32("graphics/pokemon/mienfoo/back.png", ".4bpp.lz");
const u32 gMonPalette_MIENFOO[] = INCGFX_U32("graphics/pokemon/mienfoo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MIENFOO[] = INCGFX_U32("graphics/pokemon/mienfoo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MIENFOO[] = INCGFX_U8("graphics/pokemon/mienfoo/icon.png", ".4bpp");
const u32 gMonFrontPic_MIENSHAO[] = INCGFX_U32("graphics/pokemon/mienshao/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MIENSHAO[] = INCGFX_U32("graphics/pokemon/mienshao/back.png", ".4bpp.lz");
const u32 gMonPalette_MIENSHAO[] = INCGFX_U32("graphics/pokemon/mienshao/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MIENSHAO[] = INCGFX_U32("graphics/pokemon/mienshao/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MIENSHAO[] = INCGFX_U8("graphics/pokemon/mienshao/icon.png", ".4bpp");
const u32 gMonFrontPic_DRUDDIGON[] = INCGFX_U32("graphics/pokemon/druddigon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DRUDDIGON[] = INCGFX_U32("graphics/pokemon/druddigon/back.png", ".4bpp.lz");
const u32 gMonPalette_DRUDDIGON[] = INCGFX_U32("graphics/pokemon/druddigon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRUDDIGON[] = INCGFX_U32("graphics/pokemon/druddigon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRUDDIGON[] = INCGFX_U8("graphics/pokemon/druddigon/icon.png", ".4bpp");
const u32 gMonFrontPic_GOLETT[] = INCGFX_U32("graphics/pokemon/golett/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOLETT[] = INCGFX_U32("graphics/pokemon/golett/back.png", ".4bpp.lz");
const u32 gMonPalette_GOLETT[] = INCGFX_U32("graphics/pokemon/golett/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOLETT[] = INCGFX_U32("graphics/pokemon/golett/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOLETT[] = INCGFX_U8("graphics/pokemon/golett/icon.png", ".4bpp");
const u32 gMonFrontPic_GOLURK[] = INCGFX_U32("graphics/pokemon/golurk/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOLURK[] = INCGFX_U32("graphics/pokemon/golurk/back.png", ".4bpp.lz");
const u32 gMonPalette_GOLURK[] = INCGFX_U32("graphics/pokemon/golurk/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOLURK[] = INCGFX_U32("graphics/pokemon/golurk/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOLURK[] = INCGFX_U8("graphics/pokemon/golurk/icon.png", ".4bpp");
const u32 gMonFrontPic_PAWNIARD[] = INCGFX_U32("graphics/pokemon/pawniard/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PAWNIARD[] = INCGFX_U32("graphics/pokemon/pawniard/back.png", ".4bpp.lz");
const u32 gMonPalette_PAWNIARD[] = INCGFX_U32("graphics/pokemon/pawniard/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PAWNIARD[] = INCGFX_U32("graphics/pokemon/pawniard/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PAWNIARD[] = INCGFX_U8("graphics/pokemon/pawniard/icon.png", ".4bpp");
const u32 gMonFrontPic_BISHARP[] = INCGFX_U32("graphics/pokemon/bisharp/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BISHARP[] = INCGFX_U32("graphics/pokemon/bisharp/back.png", ".4bpp.lz");
const u32 gMonPalette_BISHARP[] = INCGFX_U32("graphics/pokemon/bisharp/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BISHARP[] = INCGFX_U32("graphics/pokemon/bisharp/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BISHARP[] = INCGFX_U8("graphics/pokemon/bisharp/icon.png", ".4bpp");
const u32 gMonFrontPic_BOUFFALANT[] = INCGFX_U32("graphics/pokemon/bouffalant/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BOUFFALANT[] = INCGFX_U32("graphics/pokemon/bouffalant/back.png", ".4bpp.lz");
const u32 gMonPalette_BOUFFALANT[] = INCGFX_U32("graphics/pokemon/bouffalant/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BOUFFALANT[] = INCGFX_U32("graphics/pokemon/bouffalant/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BOUFFALANT[] = INCGFX_U8("graphics/pokemon/bouffalant/icon.png", ".4bpp");
const u32 gMonFrontPic_RUFFLET[] = INCGFX_U32("graphics/pokemon/rufflet/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_RUFFLET[] = INCGFX_U32("graphics/pokemon/rufflet/back.png", ".4bpp.lz");
const u32 gMonPalette_RUFFLET[] = INCGFX_U32("graphics/pokemon/rufflet/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RUFFLET[] = INCGFX_U32("graphics/pokemon/rufflet/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RUFFLET[] = INCGFX_U8("graphics/pokemon/rufflet/icon.png", ".4bpp");
const u32 gMonFrontPic_BRAVIARY[] = INCGFX_U32("graphics/pokemon/braviary/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BRAVIARY[] = INCGFX_U32("graphics/pokemon/braviary/back.png", ".4bpp.lz");
const u32 gMonPalette_BRAVIARY[] = INCGFX_U32("graphics/pokemon/braviary/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BRAVIARY[] = INCGFX_U32("graphics/pokemon/braviary/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BRAVIARY[] = INCGFX_U8("graphics/pokemon/braviary/icon.png", ".4bpp");
const u32 gMonFrontPic_VULLABY[] = INCGFX_U32("graphics/pokemon/vullaby/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VULLABY[] = INCGFX_U32("graphics/pokemon/vullaby/back.png", ".4bpp.lz");
const u32 gMonPalette_VULLABY[] = INCGFX_U32("graphics/pokemon/vullaby/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VULLABY[] = INCGFX_U32("graphics/pokemon/vullaby/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VULLABY[] = INCGFX_U8("graphics/pokemon/vullaby/icon.png", ".4bpp");
const u32 gMonFrontPic_MANDIBUZZ[] = INCGFX_U32("graphics/pokemon/mandibuzz/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MANDIBUZZ[] = INCGFX_U32("graphics/pokemon/mandibuzz/back.png", ".4bpp.lz");
const u32 gMonPalette_MANDIBUZZ[] = INCGFX_U32("graphics/pokemon/mandibuzz/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MANDIBUZZ[] = INCGFX_U32("graphics/pokemon/mandibuzz/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MANDIBUZZ[] = INCGFX_U8("graphics/pokemon/mandibuzz/icon.png", ".4bpp");
const u32 gMonFrontPic_HEATMOR[] = INCGFX_U32("graphics/pokemon/heatmor/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HEATMOR[] = INCGFX_U32("graphics/pokemon/heatmor/back.png", ".4bpp.lz");
const u32 gMonPalette_HEATMOR[] = INCGFX_U32("graphics/pokemon/heatmor/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HEATMOR[] = INCGFX_U32("graphics/pokemon/heatmor/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HEATMOR[] = INCGFX_U8("graphics/pokemon/heatmor/icon.png", ".4bpp");
const u32 gMonFrontPic_DURANT[] = INCGFX_U32("graphics/pokemon/durant/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DURANT[] = INCGFX_U32("graphics/pokemon/durant/back.png", ".4bpp.lz");
const u32 gMonPalette_DURANT[] = INCGFX_U32("graphics/pokemon/durant/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DURANT[] = INCGFX_U32("graphics/pokemon/durant/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DURANT[] = INCGFX_U8("graphics/pokemon/durant/icon.png", ".4bpp");
const u32 gMonFrontPic_DEINO[] = INCGFX_U32("graphics/pokemon/deino/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DEINO[] = INCGFX_U32("graphics/pokemon/deino/back.png", ".4bpp.lz");
const u32 gMonPalette_DEINO[] = INCGFX_U32("graphics/pokemon/deino/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DEINO[] = INCGFX_U32("graphics/pokemon/deino/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DEINO[] = INCGFX_U8("graphics/pokemon/deino/icon.png", ".4bpp");
const u32 gMonFrontPic_ZWEILOUS[] = INCGFX_U32("graphics/pokemon/zweilous/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ZWEILOUS[] = INCGFX_U32("graphics/pokemon/zweilous/back.png", ".4bpp.lz");
const u32 gMonPalette_ZWEILOUS[] = INCGFX_U32("graphics/pokemon/zweilous/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZWEILOUS[] = INCGFX_U32("graphics/pokemon/zweilous/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZWEILOUS[] = INCGFX_U8("graphics/pokemon/zweilous/icon.png", ".4bpp");
const u32 gMonFrontPic_HYDREIGON[] = INCGFX_U32("graphics/pokemon/hydreigon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HYDREIGON[] = INCGFX_U32("graphics/pokemon/hydreigon/back.png", ".4bpp.lz");
const u32 gMonPalette_HYDREIGON[] = INCGFX_U32("graphics/pokemon/hydreigon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HYDREIGON[] = INCGFX_U32("graphics/pokemon/hydreigon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HYDREIGON[] = INCGFX_U8("graphics/pokemon/hydreigon/icon.png", ".4bpp");
const u32 gMonFrontPic_LARVESTA[] = INCGFX_U32("graphics/pokemon/larvesta/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LARVESTA[] = INCGFX_U32("graphics/pokemon/larvesta/back.png", ".4bpp.lz");
const u32 gMonPalette_LARVESTA[] = INCGFX_U32("graphics/pokemon/larvesta/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LARVESTA[] = INCGFX_U32("graphics/pokemon/larvesta/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LARVESTA[] = INCGFX_U8("graphics/pokemon/larvesta/icon.png", ".4bpp");
const u32 gMonFrontPic_VOLCARONA[] = INCGFX_U32("graphics/pokemon/volcarona/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VOLCARONA[] = INCGFX_U32("graphics/pokemon/volcarona/back.png", ".4bpp.lz");
const u32 gMonPalette_VOLCARONA[] = INCGFX_U32("graphics/pokemon/volcarona/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VOLCARONA[] = INCGFX_U32("graphics/pokemon/volcarona/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VOLCARONA[] = INCGFX_U8("graphics/pokemon/volcarona/icon.png", ".4bpp");
const u32 gMonFrontPic_COBALION[] = INCGFX_U32("graphics/pokemon/cobalion/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_COBALION[] = INCGFX_U32("graphics/pokemon/cobalion/back.png", ".4bpp.lz");
const u32 gMonPalette_COBALION[] = INCGFX_U32("graphics/pokemon/cobalion/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_COBALION[] = INCGFX_U32("graphics/pokemon/cobalion/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_COBALION[] = INCGFX_U8("graphics/pokemon/cobalion/icon.png", ".4bpp");
const u32 gMonFrontPic_TERRAKION[] = INCGFX_U32("graphics/pokemon/terrakion/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TERRAKION[] = INCGFX_U32("graphics/pokemon/terrakion/back.png", ".4bpp.lz");
const u32 gMonPalette_TERRAKION[] = INCGFX_U32("graphics/pokemon/terrakion/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TERRAKION[] = INCGFX_U32("graphics/pokemon/terrakion/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TERRAKION[] = INCGFX_U8("graphics/pokemon/terrakion/icon.png", ".4bpp");
const u32 gMonFrontPic_VIRIZION[] = INCGFX_U32("graphics/pokemon/virizion/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VIRIZION[] = INCGFX_U32("graphics/pokemon/virizion/back.png", ".4bpp.lz");
const u32 gMonPalette_VIRIZION[] = INCGFX_U32("graphics/pokemon/virizion/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VIRIZION[] = INCGFX_U32("graphics/pokemon/virizion/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VIRIZION[] = INCGFX_U8("graphics/pokemon/virizion/icon.png", ".4bpp");
const u32 gMonFrontPic_TORNADUS[] = INCGFX_U32("graphics/pokemon/tornadus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TORNADUS[] = INCGFX_U32("graphics/pokemon/tornadus/back.png", ".4bpp.lz");
const u32 gMonPalette_TORNADUS[] = INCGFX_U32("graphics/pokemon/tornadus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TORNADUS[] = INCGFX_U32("graphics/pokemon/tornadus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TORNADUS[] = INCGFX_U8("graphics/pokemon/tornadus/icon.png", ".4bpp");
const u32 gMonFrontPic_THUNDURUS[] = INCGFX_U32("graphics/pokemon/thundurus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_THUNDURUS[] = INCGFX_U32("graphics/pokemon/thundurus/back.png", ".4bpp.lz");
const u32 gMonPalette_THUNDURUS[] = INCGFX_U32("graphics/pokemon/thundurus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_THUNDURUS[] = INCGFX_U32("graphics/pokemon/thundurus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_THUNDURUS[] = INCGFX_U8("graphics/pokemon/thundurus/icon.png", ".4bpp");
const u32 gMonFrontPic_RESHIRAM[] = INCGFX_U32("graphics/pokemon/reshiram/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_RESHIRAM[] = INCGFX_U32("graphics/pokemon/reshiram/back.png", ".4bpp.lz");
const u32 gMonPalette_RESHIRAM[] = INCGFX_U32("graphics/pokemon/reshiram/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RESHIRAM[] = INCGFX_U32("graphics/pokemon/reshiram/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RESHIRAM[] = INCGFX_U8("graphics/pokemon/reshiram/icon.png", ".4bpp");
const u32 gMonFrontPic_ZEKROM[] = INCGFX_U32("graphics/pokemon/zekrom/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ZEKROM[] = INCGFX_U32("graphics/pokemon/zekrom/back.png", ".4bpp.lz");
const u32 gMonPalette_ZEKROM[] = INCGFX_U32("graphics/pokemon/zekrom/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZEKROM[] = INCGFX_U32("graphics/pokemon/zekrom/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZEKROM[] = INCGFX_U8("graphics/pokemon/zekrom/icon.png", ".4bpp");
const u32 gMonFrontPic_LANDORUS[] = INCGFX_U32("graphics/pokemon/landorus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LANDORUS[] = INCGFX_U32("graphics/pokemon/landorus/back.png", ".4bpp.lz");
const u32 gMonPalette_LANDORUS[] = INCGFX_U32("graphics/pokemon/landorus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LANDORUS[] = INCGFX_U32("graphics/pokemon/landorus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LANDORUS[] = INCGFX_U8("graphics/pokemon/landorus/icon.png", ".4bpp");
const u32 gMonFrontPic_KYUREM[] = INCGFX_U32("graphics/pokemon/kyurem/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KYUREM[] = INCGFX_U32("graphics/pokemon/kyurem/back.png", ".4bpp.lz");
const u32 gMonPalette_KYUREM[] = INCGFX_U32("graphics/pokemon/kyurem/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KYUREM[] = INCGFX_U32("graphics/pokemon/kyurem/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KYUREM[] = INCGFX_U8("graphics/pokemon/kyurem/icon.png", ".4bpp");
const u32 gMonFrontPic_KELDEO[] = INCGFX_U32("graphics/pokemon/keldeo/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KELDEO[] = INCGFX_U32("graphics/pokemon/keldeo/back.png", ".4bpp.lz");
const u32 gMonPalette_KELDEO[] = INCGFX_U32("graphics/pokemon/keldeo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KELDEO[] = INCGFX_U32("graphics/pokemon/keldeo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KELDEO[] = INCGFX_U8("graphics/pokemon/keldeo/icon.png", ".4bpp");
const u32 gMonFrontPic_MELOETTA[] = INCGFX_U32("graphics/pokemon/meloetta/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MELOETTA[] = INCGFX_U32("graphics/pokemon/meloetta/back.png", ".4bpp.lz");
const u32 gMonPalette_MELOETTA[] = INCGFX_U32("graphics/pokemon/meloetta/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MELOETTA[] = INCGFX_U32("graphics/pokemon/meloetta/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MELOETTA[] = INCGFX_U8("graphics/pokemon/meloetta/icon.png", ".4bpp");
const u32 gMonFrontPic_GENESECT[] = INCGFX_U32("graphics/pokemon/genesect/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GENESECT[] = INCGFX_U32("graphics/pokemon/genesect/back.png", ".4bpp.lz");
const u32 gMonPalette_GENESECT[] = INCGFX_U32("graphics/pokemon/genesect/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GENESECT[] = INCGFX_U32("graphics/pokemon/genesect/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GENESECT[] = INCGFX_U8("graphics/pokemon/genesect/icon.png", ".4bpp");
const u32 gMonFrontPic_CHESPIN[] = INCGFX_U32("graphics/pokemon/chespin/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHESPIN[] = INCGFX_U32("graphics/pokemon/chespin/back.png", ".4bpp.lz");
const u32 gMonPalette_CHESPIN[] = INCGFX_U32("graphics/pokemon/chespin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHESPIN[] = INCGFX_U32("graphics/pokemon/chespin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHESPIN[] = INCGFX_U8("graphics/pokemon/chespin/icon.png", ".4bpp");
const u32 gMonFrontPic_QUILLADIN[] = INCGFX_U32("graphics/pokemon/quilladin/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_QUILLADIN[] = INCGFX_U32("graphics/pokemon/quilladin/back.png", ".4bpp.lz");
const u32 gMonPalette_QUILLADIN[] = INCGFX_U32("graphics/pokemon/quilladin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_QUILLADIN[] = INCGFX_U32("graphics/pokemon/quilladin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_QUILLADIN[] = INCGFX_U8("graphics/pokemon/quilladin/icon.png", ".4bpp");
const u32 gMonFrontPic_CHESNAUGHT[] = INCGFX_U32("graphics/pokemon/chesnaught/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHESNAUGHT[] = INCGFX_U32("graphics/pokemon/chesnaught/back.png", ".4bpp.lz");
const u32 gMonPalette_CHESNAUGHT[] = INCGFX_U32("graphics/pokemon/chesnaught/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHESNAUGHT[] = INCGFX_U32("graphics/pokemon/chesnaught/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHESNAUGHT[] = INCGFX_U8("graphics/pokemon/chesnaught/icon.png", ".4bpp");
const u32 gMonFrontPic_FENNEKIN[] = INCGFX_U32("graphics/pokemon/fennekin/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FENNEKIN[] = INCGFX_U32("graphics/pokemon/fennekin/back.png", ".4bpp.lz");
const u32 gMonPalette_FENNEKIN[] = INCGFX_U32("graphics/pokemon/fennekin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FENNEKIN[] = INCGFX_U32("graphics/pokemon/fennekin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FENNEKIN[] = INCGFX_U8("graphics/pokemon/fennekin/icon.png", ".4bpp");
const u32 gMonFrontPic_BRAIXEN[] = INCGFX_U32("graphics/pokemon/braixen/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BRAIXEN[] = INCGFX_U32("graphics/pokemon/braixen/back.png", ".4bpp.lz");
const u32 gMonPalette_BRAIXEN[] = INCGFX_U32("graphics/pokemon/braixen/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BRAIXEN[] = INCGFX_U32("graphics/pokemon/braixen/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BRAIXEN[] = INCGFX_U8("graphics/pokemon/braixen/icon.png", ".4bpp");
const u32 gMonFrontPic_DELPHOX[] = INCGFX_U32("graphics/pokemon/delphox/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DELPHOX[] = INCGFX_U32("graphics/pokemon/delphox/back.png", ".4bpp.lz");
const u32 gMonPalette_DELPHOX[] = INCGFX_U32("graphics/pokemon/delphox/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DELPHOX[] = INCGFX_U32("graphics/pokemon/delphox/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DELPHOX[] = INCGFX_U8("graphics/pokemon/delphox/icon.png", ".4bpp");
const u32 gMonFrontPic_FROAKIE[] = INCGFX_U32("graphics/pokemon/froakie/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FROAKIE[] = INCGFX_U32("graphics/pokemon/froakie/back.png", ".4bpp.lz");
const u32 gMonPalette_FROAKIE[] = INCGFX_U32("graphics/pokemon/froakie/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FROAKIE[] = INCGFX_U32("graphics/pokemon/froakie/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FROAKIE[] = INCGFX_U8("graphics/pokemon/froakie/icon.png", ".4bpp");
const u32 gMonFrontPic_FROGADIER[] = INCGFX_U32("graphics/pokemon/frogadier/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FROGADIER[] = INCGFX_U32("graphics/pokemon/frogadier/back.png", ".4bpp.lz");
const u32 gMonPalette_FROGADIER[] = INCGFX_U32("graphics/pokemon/frogadier/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FROGADIER[] = INCGFX_U32("graphics/pokemon/frogadier/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FROGADIER[] = INCGFX_U8("graphics/pokemon/frogadier/icon.png", ".4bpp");
const u32 gMonFrontPic_GRENINJA[] = INCGFX_U32("graphics/pokemon/greninja/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GRENINJA[] = INCGFX_U32("graphics/pokemon/greninja/back.png", ".4bpp.lz");
const u32 gMonPalette_GRENINJA[] = INCGFX_U32("graphics/pokemon/greninja/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GRENINJA[] = INCGFX_U32("graphics/pokemon/greninja/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GRENINJA[] = INCGFX_U8("graphics/pokemon/greninja/icon.png", ".4bpp");
const u32 gMonFrontPic_BUNNELBY[] = INCGFX_U32("graphics/pokemon/bunnelby/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BUNNELBY[] = INCGFX_U32("graphics/pokemon/bunnelby/back.png", ".4bpp.lz");
const u32 gMonPalette_BUNNELBY[] = INCGFX_U32("graphics/pokemon/bunnelby/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BUNNELBY[] = INCGFX_U32("graphics/pokemon/bunnelby/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BUNNELBY[] = INCGFX_U8("graphics/pokemon/bunnelby/icon.png", ".4bpp");
const u32 gMonFrontPic_DIGGERSBY[] = INCGFX_U32("graphics/pokemon/diggersby/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DIGGERSBY[] = INCGFX_U32("graphics/pokemon/diggersby/back.png", ".4bpp.lz");
const u32 gMonPalette_DIGGERSBY[] = INCGFX_U32("graphics/pokemon/diggersby/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DIGGERSBY[] = INCGFX_U32("graphics/pokemon/diggersby/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DIGGERSBY[] = INCGFX_U8("graphics/pokemon/diggersby/icon.png", ".4bpp");
const u32 gMonFrontPic_FLETCHLING[] = INCGFX_U32("graphics/pokemon/fletchling/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FLETCHLING[] = INCGFX_U32("graphics/pokemon/fletchling/back.png", ".4bpp.lz");
const u32 gMonPalette_FLETCHLING[] = INCGFX_U32("graphics/pokemon/fletchling/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLETCHLING[] = INCGFX_U32("graphics/pokemon/fletchling/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLETCHLING[] = INCGFX_U8("graphics/pokemon/fletchling/icon.png", ".4bpp");
const u32 gMonFrontPic_FLETCHINDER[] = INCGFX_U32("graphics/pokemon/fletchinder/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FLETCHINDER[] = INCGFX_U32("graphics/pokemon/fletchinder/back.png", ".4bpp.lz");
const u32 gMonPalette_FLETCHINDER[] = INCGFX_U32("graphics/pokemon/fletchinder/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLETCHINDER[] = INCGFX_U32("graphics/pokemon/fletchinder/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLETCHINDER[] = INCGFX_U8("graphics/pokemon/fletchinder/icon.png", ".4bpp");
const u32 gMonFrontPic_TALONFLAME[] = INCGFX_U32("graphics/pokemon/talonflame/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TALONFLAME[] = INCGFX_U32("graphics/pokemon/talonflame/back.png", ".4bpp.lz");
const u32 gMonPalette_TALONFLAME[] = INCGFX_U32("graphics/pokemon/talonflame/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TALONFLAME[] = INCGFX_U32("graphics/pokemon/talonflame/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TALONFLAME[] = INCGFX_U8("graphics/pokemon/talonflame/icon.png", ".4bpp");
const u32 gMonFrontPic_SCATTERBUG[] = INCGFX_U32("graphics/pokemon/scatterbug/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SCATTERBUG[] = INCGFX_U32("graphics/pokemon/scatterbug/back.png", ".4bpp.lz");
const u32 gMonPalette_SCATTERBUG[] = INCGFX_U32("graphics/pokemon/scatterbug/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SCATTERBUG[] = INCGFX_U32("graphics/pokemon/scatterbug/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SCATTERBUG[] = INCGFX_U8("graphics/pokemon/scatterbug/icon.png", ".4bpp");
const u32 gMonFrontPic_SPEWPA[] = INCGFX_U32("graphics/pokemon/spewpa/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SPEWPA[] = INCGFX_U32("graphics/pokemon/spewpa/back.png", ".4bpp.lz");
const u32 gMonPalette_SPEWPA[] = INCGFX_U32("graphics/pokemon/spewpa/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SPEWPA[] = INCGFX_U32("graphics/pokemon/spewpa/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SPEWPA[] = INCGFX_U8("graphics/pokemon/spewpa/icon.png", ".4bpp");
const u32 gMonFrontPic_VIVILLON[] = INCGFX_U32("graphics/pokemon/vivillon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VIVILLON[] = INCGFX_U32("graphics/pokemon/vivillon/back.png", ".4bpp.lz");
const u32 gMonPalette_VIVILLON[] = INCGFX_U32("graphics/pokemon/vivillon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VIVILLON[] = INCGFX_U32("graphics/pokemon/vivillon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VIVILLON[] = INCGFX_U8("graphics/pokemon/vivillon/icon.png", ".4bpp");
const u32 gMonFrontPic_LITLEO[] = INCGFX_U32("graphics/pokemon/litleo/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LITLEO[] = INCGFX_U32("graphics/pokemon/litleo/back.png", ".4bpp.lz");
const u32 gMonPalette_LITLEO[] = INCGFX_U32("graphics/pokemon/litleo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LITLEO[] = INCGFX_U32("graphics/pokemon/litleo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LITLEO[] = INCGFX_U8("graphics/pokemon/litleo/icon.png", ".4bpp");
const u32 gMonFrontPic_PYROAR[] = INCGFX_U32("graphics/pokemon/pyroar/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PYROAR[] = INCGFX_U32("graphics/pokemon/pyroar/back.png", ".4bpp.lz");
const u32 gMonPalette_PYROAR[] = INCGFX_U32("graphics/pokemon/pyroar/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PYROAR[] = INCGFX_U32("graphics/pokemon/pyroar/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PYROAR[] = INCGFX_U8("graphics/pokemon/pyroar/icon.png", ".4bpp");
const u32 gMonFrontPic_FLABEBE[] = INCGFX_U32("graphics/pokemon/flabebe/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FLABEBE[] = INCGFX_U32("graphics/pokemon/flabebe/back.png", ".4bpp.lz");
const u32 gMonPalette_FLABEBE[] = INCGFX_U32("graphics/pokemon/flabebe/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLABEBE[] = INCGFX_U32("graphics/pokemon/flabebe/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLABEBE[] = INCGFX_U8("graphics/pokemon/flabebe/icon.png", ".4bpp");
const u32 gMonFrontPic_FLOETTE[] = INCGFX_U32("graphics/pokemon/floette/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FLOETTE[] = INCGFX_U32("graphics/pokemon/floette/back.png", ".4bpp.lz");
const u32 gMonPalette_FLOETTE[] = INCGFX_U32("graphics/pokemon/floette/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLOETTE[] = INCGFX_U32("graphics/pokemon/floette/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLOETTE[] = INCGFX_U8("graphics/pokemon/floette/icon.png", ".4bpp");
const u32 gMonFrontPic_FLORGES[] = INCGFX_U32("graphics/pokemon/florges/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FLORGES[] = INCGFX_U32("graphics/pokemon/florges/back.png", ".4bpp.lz");
const u32 gMonPalette_FLORGES[] = INCGFX_U32("graphics/pokemon/florges/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLORGES[] = INCGFX_U32("graphics/pokemon/florges/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLORGES[] = INCGFX_U8("graphics/pokemon/florges/icon.png", ".4bpp");
const u32 gMonFrontPic_SKIDDO[] = INCGFX_U32("graphics/pokemon/skiddo/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SKIDDO[] = INCGFX_U32("graphics/pokemon/skiddo/back.png", ".4bpp.lz");
const u32 gMonPalette_SKIDDO[] = INCGFX_U32("graphics/pokemon/skiddo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SKIDDO[] = INCGFX_U32("graphics/pokemon/skiddo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SKIDDO[] = INCGFX_U8("graphics/pokemon/skiddo/icon.png", ".4bpp");
const u32 gMonFrontPic_GOGOAT[] = INCGFX_U32("graphics/pokemon/gogoat/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOGOAT[] = INCGFX_U32("graphics/pokemon/gogoat/back.png", ".4bpp.lz");
const u32 gMonPalette_GOGOAT[] = INCGFX_U32("graphics/pokemon/gogoat/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOGOAT[] = INCGFX_U32("graphics/pokemon/gogoat/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOGOAT[] = INCGFX_U8("graphics/pokemon/gogoat/icon.png", ".4bpp");
const u32 gMonFrontPic_PANCHAM[] = INCGFX_U32("graphics/pokemon/pancham/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PANCHAM[] = INCGFX_U32("graphics/pokemon/pancham/back.png", ".4bpp.lz");
const u32 gMonPalette_PANCHAM[] = INCGFX_U32("graphics/pokemon/pancham/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PANCHAM[] = INCGFX_U32("graphics/pokemon/pancham/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PANCHAM[] = INCGFX_U8("graphics/pokemon/pancham/icon.png", ".4bpp");
const u32 gMonFrontPic_PANGORO[] = INCGFX_U32("graphics/pokemon/pangoro/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PANGORO[] = INCGFX_U32("graphics/pokemon/pangoro/back.png", ".4bpp.lz");
const u32 gMonPalette_PANGORO[] = INCGFX_U32("graphics/pokemon/pangoro/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PANGORO[] = INCGFX_U32("graphics/pokemon/pangoro/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PANGORO[] = INCGFX_U8("graphics/pokemon/pangoro/icon.png", ".4bpp");
const u32 gMonFrontPic_FURFROU[] = INCGFX_U32("graphics/pokemon/furfrou/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FURFROU[] = INCGFX_U32("graphics/pokemon/furfrou/back.png", ".4bpp.lz");
const u32 gMonPalette_FURFROU[] = INCGFX_U32("graphics/pokemon/furfrou/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FURFROU[] = INCGFX_U32("graphics/pokemon/furfrou/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FURFROU[] = INCGFX_U8("graphics/pokemon/furfrou/icon.png", ".4bpp");
const u32 gMonFrontPic_ESPURR[] = INCGFX_U32("graphics/pokemon/espurr/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ESPURR[] = INCGFX_U32("graphics/pokemon/espurr/back.png", ".4bpp.lz");
const u32 gMonPalette_ESPURR[] = INCGFX_U32("graphics/pokemon/espurr/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ESPURR[] = INCGFX_U32("graphics/pokemon/espurr/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ESPURR[] = INCGFX_U8("graphics/pokemon/espurr/icon.png", ".4bpp");
const u32 gMonFrontPic_MEOWSTIC[] = INCGFX_U32("graphics/pokemon/meowstic/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MEOWSTIC[] = INCGFX_U32("graphics/pokemon/meowstic/back.png", ".4bpp.lz");
const u32 gMonPalette_MEOWSTIC[] = INCGFX_U32("graphics/pokemon/meowstic/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MEOWSTIC[] = INCGFX_U32("graphics/pokemon/meowstic/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MEOWSTIC[] = INCGFX_U8("graphics/pokemon/meowstic/icon.png", ".4bpp");
const u32 gMonFrontPic_HONEDGE[] = INCGFX_U32("graphics/pokemon/honedge/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HONEDGE[] = INCGFX_U32("graphics/pokemon/honedge/back.png", ".4bpp.lz");
const u32 gMonPalette_HONEDGE[] = INCGFX_U32("graphics/pokemon/honedge/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HONEDGE[] = INCGFX_U32("graphics/pokemon/honedge/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HONEDGE[] = INCGFX_U8("graphics/pokemon/honedge/icon.png", ".4bpp");
const u32 gMonFrontPic_DOUBLADE[] = INCGFX_U32("graphics/pokemon/doublade/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DOUBLADE[] = INCGFX_U32("graphics/pokemon/doublade/back.png", ".4bpp.lz");
const u32 gMonPalette_DOUBLADE[] = INCGFX_U32("graphics/pokemon/doublade/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DOUBLADE[] = INCGFX_U32("graphics/pokemon/doublade/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DOUBLADE[] = INCGFX_U8("graphics/pokemon/doublade/icon.png", ".4bpp");
const u32 gMonFrontPic_AEGISLASH[] = INCGFX_U32("graphics/pokemon/aegislash/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AEGISLASH[] = INCGFX_U32("graphics/pokemon/aegislash/back.png", ".4bpp.lz");
const u32 gMonPalette_AEGISLASH[] = INCGFX_U32("graphics/pokemon/aegislash/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AEGISLASH[] = INCGFX_U32("graphics/pokemon/aegislash/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AEGISLASH[] = INCGFX_U8("graphics/pokemon/aegislash/icon.png", ".4bpp");
const u32 gMonFrontPic_SPRITZEE[] = INCGFX_U32("graphics/pokemon/spritzee/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SPRITZEE[] = INCGFX_U32("graphics/pokemon/spritzee/back.png", ".4bpp.lz");
const u32 gMonPalette_SPRITZEE[] = INCGFX_U32("graphics/pokemon/spritzee/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SPRITZEE[] = INCGFX_U32("graphics/pokemon/spritzee/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SPRITZEE[] = INCGFX_U8("graphics/pokemon/spritzee/icon.png", ".4bpp");
const u32 gMonFrontPic_AROMATISSE[] = INCGFX_U32("graphics/pokemon/aromatisse/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AROMATISSE[] = INCGFX_U32("graphics/pokemon/aromatisse/back.png", ".4bpp.lz");
const u32 gMonPalette_AROMATISSE[] = INCGFX_U32("graphics/pokemon/aromatisse/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AROMATISSE[] = INCGFX_U32("graphics/pokemon/aromatisse/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AROMATISSE[] = INCGFX_U8("graphics/pokemon/aromatisse/icon.png", ".4bpp");
const u32 gMonFrontPic_SWIRLIX[] = INCGFX_U32("graphics/pokemon/swirlix/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SWIRLIX[] = INCGFX_U32("graphics/pokemon/swirlix/back.png", ".4bpp.lz");
const u32 gMonPalette_SWIRLIX[] = INCGFX_U32("graphics/pokemon/swirlix/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SWIRLIX[] = INCGFX_U32("graphics/pokemon/swirlix/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SWIRLIX[] = INCGFX_U8("graphics/pokemon/swirlix/icon.png", ".4bpp");
const u32 gMonFrontPic_SLURPUFF[] = INCGFX_U32("graphics/pokemon/slurpuff/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SLURPUFF[] = INCGFX_U32("graphics/pokemon/slurpuff/back.png", ".4bpp.lz");
const u32 gMonPalette_SLURPUFF[] = INCGFX_U32("graphics/pokemon/slurpuff/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SLURPUFF[] = INCGFX_U32("graphics/pokemon/slurpuff/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SLURPUFF[] = INCGFX_U8("graphics/pokemon/slurpuff/icon.png", ".4bpp");
const u32 gMonFrontPic_INKAY[] = INCGFX_U32("graphics/pokemon/inkay/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_INKAY[] = INCGFX_U32("graphics/pokemon/inkay/back.png", ".4bpp.lz");
const u32 gMonPalette_INKAY[] = INCGFX_U32("graphics/pokemon/inkay/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_INKAY[] = INCGFX_U32("graphics/pokemon/inkay/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_INKAY[] = INCGFX_U8("graphics/pokemon/inkay/icon.png", ".4bpp");
const u32 gMonFrontPic_MALAMAR[] = INCGFX_U32("graphics/pokemon/malamar/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MALAMAR[] = INCGFX_U32("graphics/pokemon/malamar/back.png", ".4bpp.lz");
const u32 gMonPalette_MALAMAR[] = INCGFX_U32("graphics/pokemon/malamar/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MALAMAR[] = INCGFX_U32("graphics/pokemon/malamar/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MALAMAR[] = INCGFX_U8("graphics/pokemon/malamar/icon.png", ".4bpp");
const u32 gMonFrontPic_BINACLE[] = INCGFX_U32("graphics/pokemon/binacle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BINACLE[] = INCGFX_U32("graphics/pokemon/binacle/back.png", ".4bpp.lz");
const u32 gMonPalette_BINACLE[] = INCGFX_U32("graphics/pokemon/binacle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BINACLE[] = INCGFX_U32("graphics/pokemon/binacle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BINACLE[] = INCGFX_U8("graphics/pokemon/binacle/icon.png", ".4bpp");
const u32 gMonFrontPic_BARBARACLE[] = INCGFX_U32("graphics/pokemon/barbaracle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BARBARACLE[] = INCGFX_U32("graphics/pokemon/barbaracle/back.png", ".4bpp.lz");
const u32 gMonPalette_BARBARACLE[] = INCGFX_U32("graphics/pokemon/barbaracle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BARBARACLE[] = INCGFX_U32("graphics/pokemon/barbaracle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BARBARACLE[] = INCGFX_U8("graphics/pokemon/barbaracle/icon.png", ".4bpp");
const u32 gMonFrontPic_SKRELP[] = INCGFX_U32("graphics/pokemon/skrelp/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SKRELP[] = INCGFX_U32("graphics/pokemon/skrelp/back.png", ".4bpp.lz");
const u32 gMonPalette_SKRELP[] = INCGFX_U32("graphics/pokemon/skrelp/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SKRELP[] = INCGFX_U32("graphics/pokemon/skrelp/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SKRELP[] = INCGFX_U8("graphics/pokemon/skrelp/icon.png", ".4bpp");
const u32 gMonFrontPic_DRAGALGE[] = INCGFX_U32("graphics/pokemon/dragalge/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DRAGALGE[] = INCGFX_U32("graphics/pokemon/dragalge/back.png", ".4bpp.lz");
const u32 gMonPalette_DRAGALGE[] = INCGFX_U32("graphics/pokemon/dragalge/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRAGALGE[] = INCGFX_U32("graphics/pokemon/dragalge/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRAGALGE[] = INCGFX_U8("graphics/pokemon/dragalge/icon.png", ".4bpp");
const u32 gMonFrontPic_CLAUNCHER[] = INCGFX_U32("graphics/pokemon/clauncher/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CLAUNCHER[] = INCGFX_U32("graphics/pokemon/clauncher/back.png", ".4bpp.lz");
const u32 gMonPalette_CLAUNCHER[] = INCGFX_U32("graphics/pokemon/clauncher/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CLAUNCHER[] = INCGFX_U32("graphics/pokemon/clauncher/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CLAUNCHER[] = INCGFX_U8("graphics/pokemon/clauncher/icon.png", ".4bpp");
const u32 gMonFrontPic_CLAWITZER[] = INCGFX_U32("graphics/pokemon/clawitzer/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CLAWITZER[] = INCGFX_U32("graphics/pokemon/clawitzer/back.png", ".4bpp.lz");
const u32 gMonPalette_CLAWITZER[] = INCGFX_U32("graphics/pokemon/clawitzer/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CLAWITZER[] = INCGFX_U32("graphics/pokemon/clawitzer/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CLAWITZER[] = INCGFX_U8("graphics/pokemon/clawitzer/icon.png", ".4bpp");
const u32 gMonFrontPic_HELIOPTILE[] = INCGFX_U32("graphics/pokemon/helioptile/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HELIOPTILE[] = INCGFX_U32("graphics/pokemon/helioptile/back.png", ".4bpp.lz");
const u32 gMonPalette_HELIOPTILE[] = INCGFX_U32("graphics/pokemon/helioptile/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HELIOPTILE[] = INCGFX_U32("graphics/pokemon/helioptile/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HELIOPTILE[] = INCGFX_U8("graphics/pokemon/helioptile/icon.png", ".4bpp");
const u32 gMonFrontPic_HELIOLISK[] = INCGFX_U32("graphics/pokemon/heliolisk/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HELIOLISK[] = INCGFX_U32("graphics/pokemon/heliolisk/back.png", ".4bpp.lz");
const u32 gMonPalette_HELIOLISK[] = INCGFX_U32("graphics/pokemon/heliolisk/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HELIOLISK[] = INCGFX_U32("graphics/pokemon/heliolisk/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HELIOLISK[] = INCGFX_U8("graphics/pokemon/heliolisk/icon.png", ".4bpp");
const u32 gMonFrontPic_TYRUNT[] = INCGFX_U32("graphics/pokemon/tyrunt/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TYRUNT[] = INCGFX_U32("graphics/pokemon/tyrunt/back.png", ".4bpp.lz");
const u32 gMonPalette_TYRUNT[] = INCGFX_U32("graphics/pokemon/tyrunt/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TYRUNT[] = INCGFX_U32("graphics/pokemon/tyrunt/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TYRUNT[] = INCGFX_U8("graphics/pokemon/tyrunt/icon.png", ".4bpp");
const u32 gMonFrontPic_TYRANTRUM[] = INCGFX_U32("graphics/pokemon/tyrantrum/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TYRANTRUM[] = INCGFX_U32("graphics/pokemon/tyrantrum/back.png", ".4bpp.lz");
const u32 gMonPalette_TYRANTRUM[] = INCGFX_U32("graphics/pokemon/tyrantrum/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TYRANTRUM[] = INCGFX_U32("graphics/pokemon/tyrantrum/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TYRANTRUM[] = INCGFX_U8("graphics/pokemon/tyrantrum/icon.png", ".4bpp");
const u32 gMonFrontPic_AMAURA[] = INCGFX_U32("graphics/pokemon/amaura/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AMAURA[] = INCGFX_U32("graphics/pokemon/amaura/back.png", ".4bpp.lz");
const u32 gMonPalette_AMAURA[] = INCGFX_U32("graphics/pokemon/amaura/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AMAURA[] = INCGFX_U32("graphics/pokemon/amaura/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AMAURA[] = INCGFX_U8("graphics/pokemon/amaura/icon.png", ".4bpp");
const u32 gMonFrontPic_AURORUS[] = INCGFX_U32("graphics/pokemon/aurorus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AURORUS[] = INCGFX_U32("graphics/pokemon/aurorus/back.png", ".4bpp.lz");
const u32 gMonPalette_AURORUS[] = INCGFX_U32("graphics/pokemon/aurorus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AURORUS[] = INCGFX_U32("graphics/pokemon/aurorus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AURORUS[] = INCGFX_U8("graphics/pokemon/aurorus/icon.png", ".4bpp");
const u32 gMonFrontPic_SYLVEON[] = INCGFX_U32("graphics/pokemon/sylveon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SYLVEON[] = INCGFX_U32("graphics/pokemon/sylveon/back.png", ".4bpp.lz");
const u32 gMonPalette_SYLVEON[] = INCGFX_U32("graphics/pokemon/sylveon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SYLVEON[] = INCGFX_U32("graphics/pokemon/sylveon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SYLVEON[] = INCGFX_U8("graphics/pokemon/sylveon/icon.png", ".4bpp");
const u32 gMonFrontPic_HAWLUCHA[] = INCGFX_U32("graphics/pokemon/hawlucha/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HAWLUCHA[] = INCGFX_U32("graphics/pokemon/hawlucha/back.png", ".4bpp.lz");
const u32 gMonPalette_HAWLUCHA[] = INCGFX_U32("graphics/pokemon/hawlucha/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HAWLUCHA[] = INCGFX_U32("graphics/pokemon/hawlucha/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HAWLUCHA[] = INCGFX_U8("graphics/pokemon/hawlucha/icon.png", ".4bpp");
const u32 gMonFrontPic_DEDENNE[] = INCGFX_U32("graphics/pokemon/dedenne/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DEDENNE[] = INCGFX_U32("graphics/pokemon/dedenne/back.png", ".4bpp.lz");
const u32 gMonPalette_DEDENNE[] = INCGFX_U32("graphics/pokemon/dedenne/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DEDENNE[] = INCGFX_U32("graphics/pokemon/dedenne/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DEDENNE[] = INCGFX_U8("graphics/pokemon/dedenne/icon.png", ".4bpp");
const u32 gMonFrontPic_CARBINK[] = INCGFX_U32("graphics/pokemon/carbink/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CARBINK[] = INCGFX_U32("graphics/pokemon/carbink/back.png", ".4bpp.lz");
const u32 gMonPalette_CARBINK[] = INCGFX_U32("graphics/pokemon/carbink/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CARBINK[] = INCGFX_U32("graphics/pokemon/carbink/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CARBINK[] = INCGFX_U8("graphics/pokemon/carbink/icon.png", ".4bpp");
const u32 gMonFrontPic_GOOMY[] = INCGFX_U32("graphics/pokemon/goomy/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOOMY[] = INCGFX_U32("graphics/pokemon/goomy/back.png", ".4bpp.lz");
const u32 gMonPalette_GOOMY[] = INCGFX_U32("graphics/pokemon/goomy/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOOMY[] = INCGFX_U32("graphics/pokemon/goomy/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOOMY[] = INCGFX_U8("graphics/pokemon/goomy/icon.png", ".4bpp");
const u32 gMonFrontPic_SLIGGOO[] = INCGFX_U32("graphics/pokemon/sliggoo/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SLIGGOO[] = INCGFX_U32("graphics/pokemon/sliggoo/back.png", ".4bpp.lz");
const u32 gMonPalette_SLIGGOO[] = INCGFX_U32("graphics/pokemon/sliggoo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SLIGGOO[] = INCGFX_U32("graphics/pokemon/sliggoo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SLIGGOO[] = INCGFX_U8("graphics/pokemon/sliggoo/icon.png", ".4bpp");
const u32 gMonFrontPic_GOODRA[] = INCGFX_U32("graphics/pokemon/goodra/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOODRA[] = INCGFX_U32("graphics/pokemon/goodra/back.png", ".4bpp.lz");
const u32 gMonPalette_GOODRA[] = INCGFX_U32("graphics/pokemon/goodra/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOODRA[] = INCGFX_U32("graphics/pokemon/goodra/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOODRA[] = INCGFX_U8("graphics/pokemon/goodra/icon.png", ".4bpp");
const u32 gMonFrontPic_KLEFKI[] = INCGFX_U32("graphics/pokemon/klefki/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KLEFKI[] = INCGFX_U32("graphics/pokemon/klefki/back.png", ".4bpp.lz");
const u32 gMonPalette_KLEFKI[] = INCGFX_U32("graphics/pokemon/klefki/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KLEFKI[] = INCGFX_U32("graphics/pokemon/klefki/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KLEFKI[] = INCGFX_U8("graphics/pokemon/klefki/icon.png", ".4bpp");
const u32 gMonFrontPic_PHANTUMP[] = INCGFX_U32("graphics/pokemon/phantump/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PHANTUMP[] = INCGFX_U32("graphics/pokemon/phantump/back.png", ".4bpp.lz");
const u32 gMonPalette_PHANTUMP[] = INCGFX_U32("graphics/pokemon/phantump/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PHANTUMP[] = INCGFX_U32("graphics/pokemon/phantump/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PHANTUMP[] = INCGFX_U8("graphics/pokemon/phantump/icon.png", ".4bpp");
const u32 gMonFrontPic_TREVENANT[] = INCGFX_U32("graphics/pokemon/trevenant/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TREVENANT[] = INCGFX_U32("graphics/pokemon/trevenant/back.png", ".4bpp.lz");
const u32 gMonPalette_TREVENANT[] = INCGFX_U32("graphics/pokemon/trevenant/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TREVENANT[] = INCGFX_U32("graphics/pokemon/trevenant/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TREVENANT[] = INCGFX_U8("graphics/pokemon/trevenant/icon.png", ".4bpp");
const u32 gMonFrontPic_PUMPKABOO[] = INCGFX_U32("graphics/pokemon/pumpkaboo/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PUMPKABOO[] = INCGFX_U32("graphics/pokemon/pumpkaboo/back.png", ".4bpp.lz");
const u32 gMonPalette_PUMPKABOO[] = INCGFX_U32("graphics/pokemon/pumpkaboo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PUMPKABOO[] = INCGFX_U32("graphics/pokemon/pumpkaboo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PUMPKABOO[] = INCGFX_U8("graphics/pokemon/pumpkaboo/icon.png", ".4bpp");
const u32 gMonFrontPic_GOURGEIST[] = INCGFX_U32("graphics/pokemon/gourgeist/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOURGEIST[] = INCGFX_U32("graphics/pokemon/gourgeist/back.png", ".4bpp.lz");
const u32 gMonPalette_GOURGEIST[] = INCGFX_U32("graphics/pokemon/gourgeist/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOURGEIST[] = INCGFX_U32("graphics/pokemon/gourgeist/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOURGEIST[] = INCGFX_U8("graphics/pokemon/gourgeist/icon.png", ".4bpp");
const u32 gMonFrontPic_BERGMITE[] = INCGFX_U32("graphics/pokemon/bergmite/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BERGMITE[] = INCGFX_U32("graphics/pokemon/bergmite/back.png", ".4bpp.lz");
const u32 gMonPalette_BERGMITE[] = INCGFX_U32("graphics/pokemon/bergmite/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BERGMITE[] = INCGFX_U32("graphics/pokemon/bergmite/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BERGMITE[] = INCGFX_U8("graphics/pokemon/bergmite/icon.png", ".4bpp");
const u32 gMonFrontPic_AVALUGG[] = INCGFX_U32("graphics/pokemon/avalugg/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_AVALUGG[] = INCGFX_U32("graphics/pokemon/avalugg/back.png", ".4bpp.lz");
const u32 gMonPalette_AVALUGG[] = INCGFX_U32("graphics/pokemon/avalugg/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_AVALUGG[] = INCGFX_U32("graphics/pokemon/avalugg/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_AVALUGG[] = INCGFX_U8("graphics/pokemon/avalugg/icon.png", ".4bpp");
const u32 gMonFrontPic_NOIBAT[] = INCGFX_U32("graphics/pokemon/noibat/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_NOIBAT[] = INCGFX_U32("graphics/pokemon/noibat/back.png", ".4bpp.lz");
const u32 gMonPalette_NOIBAT[] = INCGFX_U32("graphics/pokemon/noibat/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_NOIBAT[] = INCGFX_U32("graphics/pokemon/noibat/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_NOIBAT[] = INCGFX_U8("graphics/pokemon/noibat/icon.png", ".4bpp");
const u32 gMonFrontPic_NOIVERN[] = INCGFX_U32("graphics/pokemon/noivern/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_NOIVERN[] = INCGFX_U32("graphics/pokemon/noivern/back.png", ".4bpp.lz");
const u32 gMonPalette_NOIVERN[] = INCGFX_U32("graphics/pokemon/noivern/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_NOIVERN[] = INCGFX_U32("graphics/pokemon/noivern/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_NOIVERN[] = INCGFX_U8("graphics/pokemon/noivern/icon.png", ".4bpp");
const u32 gMonFrontPic_XERNEAS[] = INCGFX_U32("graphics/pokemon/xerneas/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_XERNEAS[] = INCGFX_U32("graphics/pokemon/xerneas/back.png", ".4bpp.lz");
const u32 gMonPalette_XERNEAS[] = INCGFX_U32("graphics/pokemon/xerneas/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_XERNEAS[] = INCGFX_U32("graphics/pokemon/xerneas/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_XERNEAS[] = INCGFX_U8("graphics/pokemon/xerneas/icon.png", ".4bpp");
const u32 gMonFrontPic_YVELTAL[] = INCGFX_U32("graphics/pokemon/yveltal/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_YVELTAL[] = INCGFX_U32("graphics/pokemon/yveltal/back.png", ".4bpp.lz");
const u32 gMonPalette_YVELTAL[] = INCGFX_U32("graphics/pokemon/yveltal/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_YVELTAL[] = INCGFX_U32("graphics/pokemon/yveltal/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_YVELTAL[] = INCGFX_U8("graphics/pokemon/yveltal/icon.png", ".4bpp");
const u32 gMonFrontPic_ZYGARDE[] = INCGFX_U32("graphics/pokemon/zygarde/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ZYGARDE[] = INCGFX_U32("graphics/pokemon/zygarde/back.png", ".4bpp.lz");
const u32 gMonPalette_ZYGARDE[] = INCGFX_U32("graphics/pokemon/zygarde/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZYGARDE[] = INCGFX_U32("graphics/pokemon/zygarde/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZYGARDE[] = INCGFX_U8("graphics/pokemon/zygarde/icon.png", ".4bpp");
const u32 gMonFrontPic_DIANCIE[] = INCGFX_U32("graphics/pokemon/diancie/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DIANCIE[] = INCGFX_U32("graphics/pokemon/diancie/back.png", ".4bpp.lz");
const u32 gMonPalette_DIANCIE[] = INCGFX_U32("graphics/pokemon/diancie/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DIANCIE[] = INCGFX_U32("graphics/pokemon/diancie/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DIANCIE[] = INCGFX_U8("graphics/pokemon/diancie/icon.png", ".4bpp");
const u32 gMonFrontPic_HOOPA[] = INCGFX_U32("graphics/pokemon/hoopa/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HOOPA[] = INCGFX_U32("graphics/pokemon/hoopa/back.png", ".4bpp.lz");
const u32 gMonPalette_HOOPA[] = INCGFX_U32("graphics/pokemon/hoopa/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HOOPA[] = INCGFX_U32("graphics/pokemon/hoopa/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HOOPA[] = INCGFX_U8("graphics/pokemon/hoopa/icon.png", ".4bpp");
const u32 gMonFrontPic_VOLCANION[] = INCGFX_U32("graphics/pokemon/volcanion/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VOLCANION[] = INCGFX_U32("graphics/pokemon/volcanion/back.png", ".4bpp.lz");
const u32 gMonPalette_VOLCANION[] = INCGFX_U32("graphics/pokemon/volcanion/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VOLCANION[] = INCGFX_U32("graphics/pokemon/volcanion/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VOLCANION[] = INCGFX_U8("graphics/pokemon/volcanion/icon.png", ".4bpp");
const u32 gMonFrontPic_ROWLET[] = INCGFX_U32("graphics/pokemon/rowlet/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ROWLET[] = INCGFX_U32("graphics/pokemon/rowlet/back.png", ".4bpp.lz");
const u32 gMonPalette_ROWLET[] = INCGFX_U32("graphics/pokemon/rowlet/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ROWLET[] = INCGFX_U32("graphics/pokemon/rowlet/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ROWLET[] = INCGFX_U8("graphics/pokemon/rowlet/icon.png", ".4bpp");
const u32 gMonFrontPic_DARTRIX[] = INCGFX_U32("graphics/pokemon/dartrix/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DARTRIX[] = INCGFX_U32("graphics/pokemon/dartrix/back.png", ".4bpp.lz");
const u32 gMonPalette_DARTRIX[] = INCGFX_U32("graphics/pokemon/dartrix/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DARTRIX[] = INCGFX_U32("graphics/pokemon/dartrix/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DARTRIX[] = INCGFX_U8("graphics/pokemon/dartrix/icon.png", ".4bpp");
const u32 gMonFrontPic_DECIDUEYE[] = INCGFX_U32("graphics/pokemon/decidueye/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DECIDUEYE[] = INCGFX_U32("graphics/pokemon/decidueye/back.png", ".4bpp.lz");
const u32 gMonPalette_DECIDUEYE[] = INCGFX_U32("graphics/pokemon/decidueye/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DECIDUEYE[] = INCGFX_U32("graphics/pokemon/decidueye/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DECIDUEYE[] = INCGFX_U8("graphics/pokemon/decidueye/icon.png", ".4bpp");
const u32 gMonFrontPic_LITTEN[] = INCGFX_U32("graphics/pokemon/litten/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LITTEN[] = INCGFX_U32("graphics/pokemon/litten/back.png", ".4bpp.lz");
const u32 gMonPalette_LITTEN[] = INCGFX_U32("graphics/pokemon/litten/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LITTEN[] = INCGFX_U32("graphics/pokemon/litten/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LITTEN[] = INCGFX_U8("graphics/pokemon/litten/icon.png", ".4bpp");
const u32 gMonFrontPic_TORRACAT[] = INCGFX_U32("graphics/pokemon/torracat/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TORRACAT[] = INCGFX_U32("graphics/pokemon/torracat/back.png", ".4bpp.lz");
const u32 gMonPalette_TORRACAT[] = INCGFX_U32("graphics/pokemon/torracat/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TORRACAT[] = INCGFX_U32("graphics/pokemon/torracat/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TORRACAT[] = INCGFX_U8("graphics/pokemon/torracat/icon.png", ".4bpp");
const u32 gMonFrontPic_INCINEROAR[] = INCGFX_U32("graphics/pokemon/incineroar/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_INCINEROAR[] = INCGFX_U32("graphics/pokemon/incineroar/back.png", ".4bpp.lz");
const u32 gMonPalette_INCINEROAR[] = INCGFX_U32("graphics/pokemon/incineroar/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_INCINEROAR[] = INCGFX_U32("graphics/pokemon/incineroar/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_INCINEROAR[] = INCGFX_U8("graphics/pokemon/incineroar/icon.png", ".4bpp");
const u32 gMonFrontPic_POPPLIO[] = INCGFX_U32("graphics/pokemon/popplio/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_POPPLIO[] = INCGFX_U32("graphics/pokemon/popplio/back.png", ".4bpp.lz");
const u32 gMonPalette_POPPLIO[] = INCGFX_U32("graphics/pokemon/popplio/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_POPPLIO[] = INCGFX_U32("graphics/pokemon/popplio/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_POPPLIO[] = INCGFX_U8("graphics/pokemon/popplio/icon.png", ".4bpp");
const u32 gMonFrontPic_BRIONNE[] = INCGFX_U32("graphics/pokemon/brionne/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BRIONNE[] = INCGFX_U32("graphics/pokemon/brionne/back.png", ".4bpp.lz");
const u32 gMonPalette_BRIONNE[] = INCGFX_U32("graphics/pokemon/brionne/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BRIONNE[] = INCGFX_U32("graphics/pokemon/brionne/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BRIONNE[] = INCGFX_U8("graphics/pokemon/brionne/icon.png", ".4bpp");
const u32 gMonFrontPic_PRIMARINA[] = INCGFX_U32("graphics/pokemon/primarina/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PRIMARINA[] = INCGFX_U32("graphics/pokemon/primarina/back.png", ".4bpp.lz");
const u32 gMonPalette_PRIMARINA[] = INCGFX_U32("graphics/pokemon/primarina/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PRIMARINA[] = INCGFX_U32("graphics/pokemon/primarina/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PRIMARINA[] = INCGFX_U8("graphics/pokemon/primarina/icon.png", ".4bpp");
const u32 gMonFrontPic_PIKIPEK[] = INCGFX_U32("graphics/pokemon/pikipek/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PIKIPEK[] = INCGFX_U32("graphics/pokemon/pikipek/back.png", ".4bpp.lz");
const u32 gMonPalette_PIKIPEK[] = INCGFX_U32("graphics/pokemon/pikipek/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PIKIPEK[] = INCGFX_U32("graphics/pokemon/pikipek/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PIKIPEK[] = INCGFX_U8("graphics/pokemon/pikipek/icon.png", ".4bpp");
const u32 gMonFrontPic_TRUMBEAK[] = INCGFX_U32("graphics/pokemon/trumbeak/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TRUMBEAK[] = INCGFX_U32("graphics/pokemon/trumbeak/back.png", ".4bpp.lz");
const u32 gMonPalette_TRUMBEAK[] = INCGFX_U32("graphics/pokemon/trumbeak/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TRUMBEAK[] = INCGFX_U32("graphics/pokemon/trumbeak/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TRUMBEAK[] = INCGFX_U8("graphics/pokemon/trumbeak/icon.png", ".4bpp");
const u32 gMonFrontPic_TOUCANNON[] = INCGFX_U32("graphics/pokemon/toucannon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TOUCANNON[] = INCGFX_U32("graphics/pokemon/toucannon/back.png", ".4bpp.lz");
const u32 gMonPalette_TOUCANNON[] = INCGFX_U32("graphics/pokemon/toucannon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TOUCANNON[] = INCGFX_U32("graphics/pokemon/toucannon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TOUCANNON[] = INCGFX_U8("graphics/pokemon/toucannon/icon.png", ".4bpp");
const u32 gMonFrontPic_YUNGOOS[] = INCGFX_U32("graphics/pokemon/yungoos/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_YUNGOOS[] = INCGFX_U32("graphics/pokemon/yungoos/back.png", ".4bpp.lz");
const u32 gMonPalette_YUNGOOS[] = INCGFX_U32("graphics/pokemon/yungoos/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_YUNGOOS[] = INCGFX_U32("graphics/pokemon/yungoos/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_YUNGOOS[] = INCGFX_U8("graphics/pokemon/yungoos/icon.png", ".4bpp");
const u32 gMonFrontPic_GUMSHOOS[] = INCGFX_U32("graphics/pokemon/gumshoos/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GUMSHOOS[] = INCGFX_U32("graphics/pokemon/gumshoos/back.png", ".4bpp.lz");
const u32 gMonPalette_GUMSHOOS[] = INCGFX_U32("graphics/pokemon/gumshoos/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GUMSHOOS[] = INCGFX_U32("graphics/pokemon/gumshoos/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GUMSHOOS[] = INCGFX_U8("graphics/pokemon/gumshoos/icon.png", ".4bpp");
const u32 gMonFrontPic_GRUBBIN[] = INCGFX_U32("graphics/pokemon/grubbin/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GRUBBIN[] = INCGFX_U32("graphics/pokemon/grubbin/back.png", ".4bpp.lz");
const u32 gMonPalette_GRUBBIN[] = INCGFX_U32("graphics/pokemon/grubbin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GRUBBIN[] = INCGFX_U32("graphics/pokemon/grubbin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GRUBBIN[] = INCGFX_U8("graphics/pokemon/grubbin/icon.png", ".4bpp");
const u32 gMonFrontPic_CHARJABUG[] = INCGFX_U32("graphics/pokemon/charjabug/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHARJABUG[] = INCGFX_U32("graphics/pokemon/charjabug/back.png", ".4bpp.lz");
const u32 gMonPalette_CHARJABUG[] = INCGFX_U32("graphics/pokemon/charjabug/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHARJABUG[] = INCGFX_U32("graphics/pokemon/charjabug/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHARJABUG[] = INCGFX_U8("graphics/pokemon/charjabug/icon.png", ".4bpp");
const u32 gMonFrontPic_VIKAVOLT[] = INCGFX_U32("graphics/pokemon/vikavolt/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_VIKAVOLT[] = INCGFX_U32("graphics/pokemon/vikavolt/back.png", ".4bpp.lz");
const u32 gMonPalette_VIKAVOLT[] = INCGFX_U32("graphics/pokemon/vikavolt/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VIKAVOLT[] = INCGFX_U32("graphics/pokemon/vikavolt/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VIKAVOLT[] = INCGFX_U8("graphics/pokemon/vikavolt/icon.png", ".4bpp");
const u32 gMonFrontPic_CRABRAWLER[] = INCGFX_U32("graphics/pokemon/crabrawler/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CRABRAWLER[] = INCGFX_U32("graphics/pokemon/crabrawler/back.png", ".4bpp.lz");
const u32 gMonPalette_CRABRAWLER[] = INCGFX_U32("graphics/pokemon/crabrawler/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CRABRAWLER[] = INCGFX_U32("graphics/pokemon/crabrawler/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CRABRAWLER[] = INCGFX_U8("graphics/pokemon/crabrawler/icon.png", ".4bpp");
const u32 gMonFrontPic_CRABOMINABLE[] = INCGFX_U32("graphics/pokemon/crabominable/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CRABOMINABLE[] = INCGFX_U32("graphics/pokemon/crabominable/back.png", ".4bpp.lz");
const u32 gMonPalette_CRABOMINABLE[] = INCGFX_U32("graphics/pokemon/crabominable/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CRABOMINABLE[] = INCGFX_U32("graphics/pokemon/crabominable/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CRABOMINABLE[] = INCGFX_U8("graphics/pokemon/crabominable/icon.png", ".4bpp");
const u32 gMonFrontPic_ORICORIO[] = INCGFX_U32("graphics/pokemon/oricorio/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ORICORIO[] = INCGFX_U32("graphics/pokemon/oricorio/back.png", ".4bpp.lz");
const u32 gMonPalette_ORICORIO[] = INCGFX_U32("graphics/pokemon/oricorio/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ORICORIO[] = INCGFX_U32("graphics/pokemon/oricorio/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ORICORIO[] = INCGFX_U8("graphics/pokemon/oricorio/icon.png", ".4bpp");
const u32 gMonFrontPic_CUTIEFLY[] = INCGFX_U32("graphics/pokemon/cutiefly/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CUTIEFLY[] = INCGFX_U32("graphics/pokemon/cutiefly/back.png", ".4bpp.lz");
const u32 gMonPalette_CUTIEFLY[] = INCGFX_U32("graphics/pokemon/cutiefly/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CUTIEFLY[] = INCGFX_U32("graphics/pokemon/cutiefly/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CUTIEFLY[] = INCGFX_U8("graphics/pokemon/cutiefly/icon.png", ".4bpp");
const u32 gMonFrontPic_RIBOMBEE[] = INCGFX_U32("graphics/pokemon/ribombee/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_RIBOMBEE[] = INCGFX_U32("graphics/pokemon/ribombee/back.png", ".4bpp.lz");
const u32 gMonPalette_RIBOMBEE[] = INCGFX_U32("graphics/pokemon/ribombee/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RIBOMBEE[] = INCGFX_U32("graphics/pokemon/ribombee/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RIBOMBEE[] = INCGFX_U8("graphics/pokemon/ribombee/icon.png", ".4bpp");
const u32 gMonFrontPic_ROCKRUFF[] = INCGFX_U32("graphics/pokemon/rockruff/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ROCKRUFF[] = INCGFX_U32("graphics/pokemon/rockruff/back.png", ".4bpp.lz");
const u32 gMonPalette_ROCKRUFF[] = INCGFX_U32("graphics/pokemon/rockruff/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ROCKRUFF[] = INCGFX_U32("graphics/pokemon/rockruff/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ROCKRUFF[] = INCGFX_U8("graphics/pokemon/rockruff/icon.png", ".4bpp");
const u32 gMonFrontPic_LYCANROC[] = INCGFX_U32("graphics/pokemon/lycanroc/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LYCANROC[] = INCGFX_U32("graphics/pokemon/lycanroc/back.png", ".4bpp.lz");
const u32 gMonPalette_LYCANROC[] = INCGFX_U32("graphics/pokemon/lycanroc/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LYCANROC[] = INCGFX_U32("graphics/pokemon/lycanroc/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LYCANROC[] = INCGFX_U8("graphics/pokemon/lycanroc/icon.png", ".4bpp");
const u32 gMonFrontPic_WISHIWASHI[] = INCGFX_U32("graphics/pokemon/wishiwashi/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_WISHIWASHI[] = INCGFX_U32("graphics/pokemon/wishiwashi/back.png", ".4bpp.lz");
const u32 gMonPalette_WISHIWASHI[] = INCGFX_U32("graphics/pokemon/wishiwashi/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WISHIWASHI[] = INCGFX_U32("graphics/pokemon/wishiwashi/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WISHIWASHI[] = INCGFX_U8("graphics/pokemon/wishiwashi/icon.png", ".4bpp");
const u32 gMonFrontPic_MAREANIE[] = INCGFX_U32("graphics/pokemon/mareanie/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MAREANIE[] = INCGFX_U32("graphics/pokemon/mareanie/back.png", ".4bpp.lz");
const u32 gMonPalette_MAREANIE[] = INCGFX_U32("graphics/pokemon/mareanie/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MAREANIE[] = INCGFX_U32("graphics/pokemon/mareanie/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MAREANIE[] = INCGFX_U8("graphics/pokemon/mareanie/icon.png", ".4bpp");
const u32 gMonFrontPic_TOXAPEX[] = INCGFX_U32("graphics/pokemon/toxapex/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TOXAPEX[] = INCGFX_U32("graphics/pokemon/toxapex/back.png", ".4bpp.lz");
const u32 gMonPalette_TOXAPEX[] = INCGFX_U32("graphics/pokemon/toxapex/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TOXAPEX[] = INCGFX_U32("graphics/pokemon/toxapex/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TOXAPEX[] = INCGFX_U8("graphics/pokemon/toxapex/icon.png", ".4bpp");
const u32 gMonFrontPic_MUDBRAY[] = INCGFX_U32("graphics/pokemon/mudbray/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MUDBRAY[] = INCGFX_U32("graphics/pokemon/mudbray/back.png", ".4bpp.lz");
const u32 gMonPalette_MUDBRAY[] = INCGFX_U32("graphics/pokemon/mudbray/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MUDBRAY[] = INCGFX_U32("graphics/pokemon/mudbray/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MUDBRAY[] = INCGFX_U8("graphics/pokemon/mudbray/icon.png", ".4bpp");
const u32 gMonFrontPic_MUDSDALE[] = INCGFX_U32("graphics/pokemon/mudsdale/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MUDSDALE[] = INCGFX_U32("graphics/pokemon/mudsdale/back.png", ".4bpp.lz");
const u32 gMonPalette_MUDSDALE[] = INCGFX_U32("graphics/pokemon/mudsdale/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MUDSDALE[] = INCGFX_U32("graphics/pokemon/mudsdale/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MUDSDALE[] = INCGFX_U8("graphics/pokemon/mudsdale/icon.png", ".4bpp");
const u32 gMonFrontPic_DEWPIDER[] = INCGFX_U32("graphics/pokemon/dewpider/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DEWPIDER[] = INCGFX_U32("graphics/pokemon/dewpider/back.png", ".4bpp.lz");
const u32 gMonPalette_DEWPIDER[] = INCGFX_U32("graphics/pokemon/dewpider/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DEWPIDER[] = INCGFX_U32("graphics/pokemon/dewpider/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DEWPIDER[] = INCGFX_U8("graphics/pokemon/dewpider/icon.png", ".4bpp");
const u32 gMonFrontPic_ARAQUANID[] = INCGFX_U32("graphics/pokemon/araquanid/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ARAQUANID[] = INCGFX_U32("graphics/pokemon/araquanid/back.png", ".4bpp.lz");
const u32 gMonPalette_ARAQUANID[] = INCGFX_U32("graphics/pokemon/araquanid/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARAQUANID[] = INCGFX_U32("graphics/pokemon/araquanid/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARAQUANID[] = INCGFX_U8("graphics/pokemon/araquanid/icon.png", ".4bpp");
const u32 gMonFrontPic_FOMANTIS[] = INCGFX_U32("graphics/pokemon/fomantis/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FOMANTIS[] = INCGFX_U32("graphics/pokemon/fomantis/back.png", ".4bpp.lz");
const u32 gMonPalette_FOMANTIS[] = INCGFX_U32("graphics/pokemon/fomantis/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FOMANTIS[] = INCGFX_U32("graphics/pokemon/fomantis/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FOMANTIS[] = INCGFX_U8("graphics/pokemon/fomantis/icon.png", ".4bpp");
const u32 gMonFrontPic_LURANTIS[] = INCGFX_U32("graphics/pokemon/lurantis/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LURANTIS[] = INCGFX_U32("graphics/pokemon/lurantis/back.png", ".4bpp.lz");
const u32 gMonPalette_LURANTIS[] = INCGFX_U32("graphics/pokemon/lurantis/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LURANTIS[] = INCGFX_U32("graphics/pokemon/lurantis/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LURANTIS[] = INCGFX_U8("graphics/pokemon/lurantis/icon.png", ".4bpp");
const u32 gMonFrontPic_MORELULL[] = INCGFX_U32("graphics/pokemon/morelull/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MORELULL[] = INCGFX_U32("graphics/pokemon/morelull/back.png", ".4bpp.lz");
const u32 gMonPalette_MORELULL[] = INCGFX_U32("graphics/pokemon/morelull/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MORELULL[] = INCGFX_U32("graphics/pokemon/morelull/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MORELULL[] = INCGFX_U8("graphics/pokemon/morelull/icon.png", ".4bpp");
const u32 gMonFrontPic_SHIINOTIC[] = INCGFX_U32("graphics/pokemon/shiinotic/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SHIINOTIC[] = INCGFX_U32("graphics/pokemon/shiinotic/back.png", ".4bpp.lz");
const u32 gMonPalette_SHIINOTIC[] = INCGFX_U32("graphics/pokemon/shiinotic/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SHIINOTIC[] = INCGFX_U32("graphics/pokemon/shiinotic/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SHIINOTIC[] = INCGFX_U8("graphics/pokemon/shiinotic/icon.png", ".4bpp");
const u32 gMonFrontPic_SALANDIT[] = INCGFX_U32("graphics/pokemon/salandit/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SALANDIT[] = INCGFX_U32("graphics/pokemon/salandit/back.png", ".4bpp.lz");
const u32 gMonPalette_SALANDIT[] = INCGFX_U32("graphics/pokemon/salandit/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SALANDIT[] = INCGFX_U32("graphics/pokemon/salandit/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SALANDIT[] = INCGFX_U8("graphics/pokemon/salandit/icon.png", ".4bpp");
const u32 gMonFrontPic_SALAZZLE[] = INCGFX_U32("graphics/pokemon/salazzle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SALAZZLE[] = INCGFX_U32("graphics/pokemon/salazzle/back.png", ".4bpp.lz");
const u32 gMonPalette_SALAZZLE[] = INCGFX_U32("graphics/pokemon/salazzle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SALAZZLE[] = INCGFX_U32("graphics/pokemon/salazzle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SALAZZLE[] = INCGFX_U8("graphics/pokemon/salazzle/icon.png", ".4bpp");
const u32 gMonFrontPic_STUFFUL[] = INCGFX_U32("graphics/pokemon/stufful/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_STUFFUL[] = INCGFX_U32("graphics/pokemon/stufful/back.png", ".4bpp.lz");
const u32 gMonPalette_STUFFUL[] = INCGFX_U32("graphics/pokemon/stufful/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STUFFUL[] = INCGFX_U32("graphics/pokemon/stufful/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STUFFUL[] = INCGFX_U8("graphics/pokemon/stufful/icon.png", ".4bpp");
const u32 gMonFrontPic_BEWEAR[] = INCGFX_U32("graphics/pokemon/bewear/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BEWEAR[] = INCGFX_U32("graphics/pokemon/bewear/back.png", ".4bpp.lz");
const u32 gMonPalette_BEWEAR[] = INCGFX_U32("graphics/pokemon/bewear/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BEWEAR[] = INCGFX_U32("graphics/pokemon/bewear/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BEWEAR[] = INCGFX_U8("graphics/pokemon/bewear/icon.png", ".4bpp");
const u32 gMonFrontPic_BOUNSWEET[] = INCGFX_U32("graphics/pokemon/bounsweet/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BOUNSWEET[] = INCGFX_U32("graphics/pokemon/bounsweet/back.png", ".4bpp.lz");
const u32 gMonPalette_BOUNSWEET[] = INCGFX_U32("graphics/pokemon/bounsweet/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BOUNSWEET[] = INCGFX_U32("graphics/pokemon/bounsweet/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BOUNSWEET[] = INCGFX_U8("graphics/pokemon/bounsweet/icon.png", ".4bpp");
const u32 gMonFrontPic_STEENEE[] = INCGFX_U32("graphics/pokemon/steenee/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_STEENEE[] = INCGFX_U32("graphics/pokemon/steenee/back.png", ".4bpp.lz");
const u32 gMonPalette_STEENEE[] = INCGFX_U32("graphics/pokemon/steenee/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STEENEE[] = INCGFX_U32("graphics/pokemon/steenee/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STEENEE[] = INCGFX_U8("graphics/pokemon/steenee/icon.png", ".4bpp");
const u32 gMonFrontPic_TSAREENA[] = INCGFX_U32("graphics/pokemon/tsareena/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TSAREENA[] = INCGFX_U32("graphics/pokemon/tsareena/back.png", ".4bpp.lz");
const u32 gMonPalette_TSAREENA[] = INCGFX_U32("graphics/pokemon/tsareena/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TSAREENA[] = INCGFX_U32("graphics/pokemon/tsareena/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TSAREENA[] = INCGFX_U8("graphics/pokemon/tsareena/icon.png", ".4bpp");
const u32 gMonFrontPic_COMFEY[] = INCGFX_U32("graphics/pokemon/comfey/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_COMFEY[] = INCGFX_U32("graphics/pokemon/comfey/back.png", ".4bpp.lz");
const u32 gMonPalette_COMFEY[] = INCGFX_U32("graphics/pokemon/comfey/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_COMFEY[] = INCGFX_U32("graphics/pokemon/comfey/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_COMFEY[] = INCGFX_U8("graphics/pokemon/comfey/icon.png", ".4bpp");
const u32 gMonFrontPic_ORANGURU[] = INCGFX_U32("graphics/pokemon/oranguru/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ORANGURU[] = INCGFX_U32("graphics/pokemon/oranguru/back.png", ".4bpp.lz");
const u32 gMonPalette_ORANGURU[] = INCGFX_U32("graphics/pokemon/oranguru/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ORANGURU[] = INCGFX_U32("graphics/pokemon/oranguru/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ORANGURU[] = INCGFX_U8("graphics/pokemon/oranguru/icon.png", ".4bpp");
const u32 gMonFrontPic_PASSIMIAN[] = INCGFX_U32("graphics/pokemon/passimian/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PASSIMIAN[] = INCGFX_U32("graphics/pokemon/passimian/back.png", ".4bpp.lz");
const u32 gMonPalette_PASSIMIAN[] = INCGFX_U32("graphics/pokemon/passimian/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PASSIMIAN[] = INCGFX_U32("graphics/pokemon/passimian/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PASSIMIAN[] = INCGFX_U8("graphics/pokemon/passimian/icon.png", ".4bpp");
const u32 gMonFrontPic_WIMPOD[] = INCGFX_U32("graphics/pokemon/wimpod/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_WIMPOD[] = INCGFX_U32("graphics/pokemon/wimpod/back.png", ".4bpp.lz");
const u32 gMonPalette_WIMPOD[] = INCGFX_U32("graphics/pokemon/wimpod/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WIMPOD[] = INCGFX_U32("graphics/pokemon/wimpod/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WIMPOD[] = INCGFX_U8("graphics/pokemon/wimpod/icon.png", ".4bpp");
const u32 gMonFrontPic_GOLISOPOD[] = INCGFX_U32("graphics/pokemon/golisopod/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GOLISOPOD[] = INCGFX_U32("graphics/pokemon/golisopod/back.png", ".4bpp.lz");
const u32 gMonPalette_GOLISOPOD[] = INCGFX_U32("graphics/pokemon/golisopod/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOLISOPOD[] = INCGFX_U32("graphics/pokemon/golisopod/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOLISOPOD[] = INCGFX_U8("graphics/pokemon/golisopod/icon.png", ".4bpp");
const u32 gMonFrontPic_SANDYGAST[] = INCGFX_U32("graphics/pokemon/sandygast/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SANDYGAST[] = INCGFX_U32("graphics/pokemon/sandygast/back.png", ".4bpp.lz");
const u32 gMonPalette_SANDYGAST[] = INCGFX_U32("graphics/pokemon/sandygast/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SANDYGAST[] = INCGFX_U32("graphics/pokemon/sandygast/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SANDYGAST[] = INCGFX_U8("graphics/pokemon/sandygast/icon.png", ".4bpp");
const u32 gMonFrontPic_PALOSSAND[] = INCGFX_U32("graphics/pokemon/palossand/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PALOSSAND[] = INCGFX_U32("graphics/pokemon/palossand/back.png", ".4bpp.lz");
const u32 gMonPalette_PALOSSAND[] = INCGFX_U32("graphics/pokemon/palossand/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PALOSSAND[] = INCGFX_U32("graphics/pokemon/palossand/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PALOSSAND[] = INCGFX_U8("graphics/pokemon/palossand/icon.png", ".4bpp");
const u32 gMonFrontPic_PYUKUMUKU[] = INCGFX_U32("graphics/pokemon/pyukumuku/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PYUKUMUKU[] = INCGFX_U32("graphics/pokemon/pyukumuku/back.png", ".4bpp.lz");
const u32 gMonPalette_PYUKUMUKU[] = INCGFX_U32("graphics/pokemon/pyukumuku/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PYUKUMUKU[] = INCGFX_U32("graphics/pokemon/pyukumuku/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PYUKUMUKU[] = INCGFX_U8("graphics/pokemon/pyukumuku/icon.png", ".4bpp");
const u32 gMonFrontPic_TYPE_NULL[] = INCGFX_U32("graphics/pokemon/type_null/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TYPE_NULL[] = INCGFX_U32("graphics/pokemon/type_null/back.png", ".4bpp.lz");
const u32 gMonPalette_TYPE_NULL[] = INCGFX_U32("graphics/pokemon/type_null/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TYPE_NULL[] = INCGFX_U32("graphics/pokemon/type_null/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TYPE_NULL[] = INCGFX_U8("graphics/pokemon/type_null/icon.png", ".4bpp");
const u32 gMonFrontPic_SILVALLY[] = INCGFX_U32("graphics/pokemon/silvally/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SILVALLY[] = INCGFX_U32("graphics/pokemon/silvally/back.png", ".4bpp.lz");
const u32 gMonPalette_SILVALLY[] = INCGFX_U32("graphics/pokemon/silvally/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SILVALLY[] = INCGFX_U32("graphics/pokemon/silvally/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SILVALLY[] = INCGFX_U8("graphics/pokemon/silvally/icon.png", ".4bpp");
const u32 gMonFrontPic_MINIOR[] = INCGFX_U32("graphics/pokemon/minior/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MINIOR[] = INCGFX_U32("graphics/pokemon/minior/back.png", ".4bpp.lz");
const u32 gMonPalette_MINIOR[] = INCGFX_U32("graphics/pokemon/minior/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MINIOR[] = INCGFX_U32("graphics/pokemon/minior/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MINIOR[] = INCGFX_U8("graphics/pokemon/minior/icon.png", ".4bpp");
const u32 gMonFrontPic_KOMALA[] = INCGFX_U32("graphics/pokemon/komala/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KOMALA[] = INCGFX_U32("graphics/pokemon/komala/back.png", ".4bpp.lz");
const u32 gMonPalette_KOMALA[] = INCGFX_U32("graphics/pokemon/komala/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KOMALA[] = INCGFX_U32("graphics/pokemon/komala/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KOMALA[] = INCGFX_U8("graphics/pokemon/komala/icon.png", ".4bpp");
const u32 gMonFrontPic_TURTONATOR[] = INCGFX_U32("graphics/pokemon/turtonator/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TURTONATOR[] = INCGFX_U32("graphics/pokemon/turtonator/back.png", ".4bpp.lz");
const u32 gMonPalette_TURTONATOR[] = INCGFX_U32("graphics/pokemon/turtonator/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TURTONATOR[] = INCGFX_U32("graphics/pokemon/turtonator/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TURTONATOR[] = INCGFX_U8("graphics/pokemon/turtonator/icon.png", ".4bpp");
const u32 gMonFrontPic_TOGEDEMARU[] = INCGFX_U32("graphics/pokemon/togedemaru/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TOGEDEMARU[] = INCGFX_U32("graphics/pokemon/togedemaru/back.png", ".4bpp.lz");
const u32 gMonPalette_TOGEDEMARU[] = INCGFX_U32("graphics/pokemon/togedemaru/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TOGEDEMARU[] = INCGFX_U32("graphics/pokemon/togedemaru/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TOGEDEMARU[] = INCGFX_U8("graphics/pokemon/togedemaru/icon.png", ".4bpp");
const u32 gMonFrontPic_MIMIKYU[] = INCGFX_U32("graphics/pokemon/mimikyu/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MIMIKYU[] = INCGFX_U32("graphics/pokemon/mimikyu/back.png", ".4bpp.lz");
const u32 gMonPalette_MIMIKYU[] = INCGFX_U32("graphics/pokemon/mimikyu/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MIMIKYU[] = INCGFX_U32("graphics/pokemon/mimikyu/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MIMIKYU[] = INCGFX_U8("graphics/pokemon/mimikyu/icon.png", ".4bpp");
const u32 gMonFrontPic_BRUXISH[] = INCGFX_U32("graphics/pokemon/bruxish/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BRUXISH[] = INCGFX_U32("graphics/pokemon/bruxish/back.png", ".4bpp.lz");
const u32 gMonPalette_BRUXISH[] = INCGFX_U32("graphics/pokemon/bruxish/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BRUXISH[] = INCGFX_U32("graphics/pokemon/bruxish/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BRUXISH[] = INCGFX_U8("graphics/pokemon/bruxish/icon.png", ".4bpp");
const u32 gMonFrontPic_DRAMPA[] = INCGFX_U32("graphics/pokemon/drampa/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DRAMPA[] = INCGFX_U32("graphics/pokemon/drampa/back.png", ".4bpp.lz");
const u32 gMonPalette_DRAMPA[] = INCGFX_U32("graphics/pokemon/drampa/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRAMPA[] = INCGFX_U32("graphics/pokemon/drampa/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRAMPA[] = INCGFX_U8("graphics/pokemon/drampa/icon.png", ".4bpp");
const u32 gMonFrontPic_DHELMISE[] = INCGFX_U32("graphics/pokemon/dhelmise/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DHELMISE[] = INCGFX_U32("graphics/pokemon/dhelmise/back.png", ".4bpp.lz");
const u32 gMonPalette_DHELMISE[] = INCGFX_U32("graphics/pokemon/dhelmise/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DHELMISE[] = INCGFX_U32("graphics/pokemon/dhelmise/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DHELMISE[] = INCGFX_U8("graphics/pokemon/dhelmise/icon.png", ".4bpp");
const u32 gMonFrontPic_JANGMO_O[] = INCGFX_U32("graphics/pokemon/jangmo_o/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_JANGMO_O[] = INCGFX_U32("graphics/pokemon/jangmo_o/back.png", ".4bpp.lz");
const u32 gMonPalette_JANGMO_O[] = INCGFX_U32("graphics/pokemon/jangmo_o/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_JANGMO_O[] = INCGFX_U32("graphics/pokemon/jangmo_o/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_JANGMO_O[] = INCGFX_U8("graphics/pokemon/jangmo_o/icon.png", ".4bpp");
const u32 gMonFrontPic_HAKAMO_O[] = INCGFX_U32("graphics/pokemon/hakamo_o/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_HAKAMO_O[] = INCGFX_U32("graphics/pokemon/hakamo_o/back.png", ".4bpp.lz");
const u32 gMonPalette_HAKAMO_O[] = INCGFX_U32("graphics/pokemon/hakamo_o/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HAKAMO_O[] = INCGFX_U32("graphics/pokemon/hakamo_o/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HAKAMO_O[] = INCGFX_U8("graphics/pokemon/hakamo_o/icon.png", ".4bpp");
const u32 gMonFrontPic_KOMMO_O[] = INCGFX_U32("graphics/pokemon/kommo_o/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KOMMO_O[] = INCGFX_U32("graphics/pokemon/kommo_o/back.png", ".4bpp.lz");
const u32 gMonPalette_KOMMO_O[] = INCGFX_U32("graphics/pokemon/kommo_o/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KOMMO_O[] = INCGFX_U32("graphics/pokemon/kommo_o/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KOMMO_O[] = INCGFX_U8("graphics/pokemon/kommo_o/icon.png", ".4bpp");
const u32 gMonFrontPic_TAPU_KOKO[] = INCGFX_U32("graphics/pokemon/tapu_koko/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TAPU_KOKO[] = INCGFX_U32("graphics/pokemon/tapu_koko/back.png", ".4bpp.lz");
const u32 gMonPalette_TAPU_KOKO[] = INCGFX_U32("graphics/pokemon/tapu_koko/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TAPU_KOKO[] = INCGFX_U32("graphics/pokemon/tapu_koko/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TAPU_KOKO[] = INCGFX_U8("graphics/pokemon/tapu_koko/icon.png", ".4bpp");
const u32 gMonFrontPic_TAPU_LELE[] = INCGFX_U32("graphics/pokemon/tapu_lele/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TAPU_LELE[] = INCGFX_U32("graphics/pokemon/tapu_lele/back.png", ".4bpp.lz");
const u32 gMonPalette_TAPU_LELE[] = INCGFX_U32("graphics/pokemon/tapu_lele/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TAPU_LELE[] = INCGFX_U32("graphics/pokemon/tapu_lele/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TAPU_LELE[] = INCGFX_U8("graphics/pokemon/tapu_lele/icon.png", ".4bpp");
const u32 gMonFrontPic_TAPU_BULU[] = INCGFX_U32("graphics/pokemon/tapu_bulu/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TAPU_BULU[] = INCGFX_U32("graphics/pokemon/tapu_bulu/back.png", ".4bpp.lz");
const u32 gMonPalette_TAPU_BULU[] = INCGFX_U32("graphics/pokemon/tapu_bulu/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TAPU_BULU[] = INCGFX_U32("graphics/pokemon/tapu_bulu/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TAPU_BULU[] = INCGFX_U8("graphics/pokemon/tapu_bulu/icon.png", ".4bpp");
const u32 gMonFrontPic_TAPU_FINI[] = INCGFX_U32("graphics/pokemon/tapu_fini/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TAPU_FINI[] = INCGFX_U32("graphics/pokemon/tapu_fini/back.png", ".4bpp.lz");
const u32 gMonPalette_TAPU_FINI[] = INCGFX_U32("graphics/pokemon/tapu_fini/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TAPU_FINI[] = INCGFX_U32("graphics/pokemon/tapu_fini/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TAPU_FINI[] = INCGFX_U8("graphics/pokemon/tapu_fini/icon.png", ".4bpp");
const u32 gMonFrontPic_COSMOG[] = INCGFX_U32("graphics/pokemon/cosmog/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_COSMOG[] = INCGFX_U32("graphics/pokemon/cosmog/back.png", ".4bpp.lz");
const u32 gMonPalette_COSMOG[] = INCGFX_U32("graphics/pokemon/cosmog/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_COSMOG[] = INCGFX_U32("graphics/pokemon/cosmog/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_COSMOG[] = INCGFX_U8("graphics/pokemon/cosmog/icon.png", ".4bpp");
const u32 gMonFrontPic_COSMOEM[] = INCGFX_U32("graphics/pokemon/cosmoem/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_COSMOEM[] = INCGFX_U32("graphics/pokemon/cosmoem/back.png", ".4bpp.lz");
const u32 gMonPalette_COSMOEM[] = INCGFX_U32("graphics/pokemon/cosmoem/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_COSMOEM[] = INCGFX_U32("graphics/pokemon/cosmoem/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_COSMOEM[] = INCGFX_U8("graphics/pokemon/cosmoem/icon.png", ".4bpp");
const u32 gMonFrontPic_SOLGALEO[] = INCGFX_U32("graphics/pokemon/solgaleo/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SOLGALEO[] = INCGFX_U32("graphics/pokemon/solgaleo/back.png", ".4bpp.lz");
const u32 gMonPalette_SOLGALEO[] = INCGFX_U32("graphics/pokemon/solgaleo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SOLGALEO[] = INCGFX_U32("graphics/pokemon/solgaleo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SOLGALEO[] = INCGFX_U8("graphics/pokemon/solgaleo/icon.png", ".4bpp");
const u32 gMonFrontPic_LUNALA[] = INCGFX_U32("graphics/pokemon/lunala/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_LUNALA[] = INCGFX_U32("graphics/pokemon/lunala/back.png", ".4bpp.lz");
const u32 gMonPalette_LUNALA[] = INCGFX_U32("graphics/pokemon/lunala/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LUNALA[] = INCGFX_U32("graphics/pokemon/lunala/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LUNALA[] = INCGFX_U8("graphics/pokemon/lunala/icon.png", ".4bpp");
const u32 gMonFrontPic_NIHILEGO[] = INCGFX_U32("graphics/pokemon/nihilego/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_NIHILEGO[] = INCGFX_U32("graphics/pokemon/nihilego/back.png", ".4bpp.lz");
const u32 gMonPalette_NIHILEGO[] = INCGFX_U32("graphics/pokemon/nihilego/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_NIHILEGO[] = INCGFX_U32("graphics/pokemon/nihilego/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_NIHILEGO[] = INCGFX_U8("graphics/pokemon/nihilego/icon.png", ".4bpp");
const u32 gMonFrontPic_BUZZWOLE[] = INCGFX_U32("graphics/pokemon/buzzwole/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BUZZWOLE[] = INCGFX_U32("graphics/pokemon/buzzwole/back.png", ".4bpp.lz");
const u32 gMonPalette_BUZZWOLE[] = INCGFX_U32("graphics/pokemon/buzzwole/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BUZZWOLE[] = INCGFX_U32("graphics/pokemon/buzzwole/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BUZZWOLE[] = INCGFX_U8("graphics/pokemon/buzzwole/icon.png", ".4bpp");
const u32 gMonFrontPic_PHEROMOSA[] = INCGFX_U32("graphics/pokemon/pheromosa/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PHEROMOSA[] = INCGFX_U32("graphics/pokemon/pheromosa/back.png", ".4bpp.lz");
const u32 gMonPalette_PHEROMOSA[] = INCGFX_U32("graphics/pokemon/pheromosa/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PHEROMOSA[] = INCGFX_U32("graphics/pokemon/pheromosa/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PHEROMOSA[] = INCGFX_U8("graphics/pokemon/pheromosa/icon.png", ".4bpp");
const u32 gMonFrontPic_XURKITREE[] = INCGFX_U32("graphics/pokemon/xurkitree/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_XURKITREE[] = INCGFX_U32("graphics/pokemon/xurkitree/back.png", ".4bpp.lz");
const u32 gMonPalette_XURKITREE[] = INCGFX_U32("graphics/pokemon/xurkitree/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_XURKITREE[] = INCGFX_U32("graphics/pokemon/xurkitree/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_XURKITREE[] = INCGFX_U8("graphics/pokemon/xurkitree/icon.png", ".4bpp");
const u32 gMonFrontPic_CELESTEELA[] = INCGFX_U32("graphics/pokemon/celesteela/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CELESTEELA[] = INCGFX_U32("graphics/pokemon/celesteela/back.png", ".4bpp.lz");
const u32 gMonPalette_CELESTEELA[] = INCGFX_U32("graphics/pokemon/celesteela/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CELESTEELA[] = INCGFX_U32("graphics/pokemon/celesteela/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CELESTEELA[] = INCGFX_U8("graphics/pokemon/celesteela/icon.png", ".4bpp");
const u32 gMonFrontPic_KARTANA[] = INCGFX_U32("graphics/pokemon/kartana/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_KARTANA[] = INCGFX_U32("graphics/pokemon/kartana/back.png", ".4bpp.lz");
const u32 gMonPalette_KARTANA[] = INCGFX_U32("graphics/pokemon/kartana/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KARTANA[] = INCGFX_U32("graphics/pokemon/kartana/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KARTANA[] = INCGFX_U8("graphics/pokemon/kartana/icon.png", ".4bpp");
const u32 gMonFrontPic_GUZZLORD[] = INCGFX_U32("graphics/pokemon/guzzlord/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GUZZLORD[] = INCGFX_U32("graphics/pokemon/guzzlord/back.png", ".4bpp.lz");
const u32 gMonPalette_GUZZLORD[] = INCGFX_U32("graphics/pokemon/guzzlord/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GUZZLORD[] = INCGFX_U32("graphics/pokemon/guzzlord/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GUZZLORD[] = INCGFX_U8("graphics/pokemon/guzzlord/icon.png", ".4bpp");
const u32 gMonFrontPic_NECROZMA[] = INCGFX_U32("graphics/pokemon/necrozma/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_NECROZMA[] = INCGFX_U32("graphics/pokemon/necrozma/back.png", ".4bpp.lz");
const u32 gMonPalette_NECROZMA[] = INCGFX_U32("graphics/pokemon/necrozma/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_NECROZMA[] = INCGFX_U32("graphics/pokemon/necrozma/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_NECROZMA[] = INCGFX_U8("graphics/pokemon/necrozma/icon.png", ".4bpp");
const u32 gMonFrontPic_MAGEARNA[] = INCGFX_U32("graphics/pokemon/magearna/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MAGEARNA[] = INCGFX_U32("graphics/pokemon/magearna/back.png", ".4bpp.lz");
const u32 gMonPalette_MAGEARNA[] = INCGFX_U32("graphics/pokemon/magearna/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MAGEARNA[] = INCGFX_U32("graphics/pokemon/magearna/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MAGEARNA[] = INCGFX_U8("graphics/pokemon/magearna/icon.png", ".4bpp");
const u32 gMonFrontPic_MARSHADOW[] = INCGFX_U32("graphics/pokemon/marshadow/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MARSHADOW[] = INCGFX_U32("graphics/pokemon/marshadow/back.png", ".4bpp.lz");
const u32 gMonPalette_MARSHADOW[] = INCGFX_U32("graphics/pokemon/marshadow/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MARSHADOW[] = INCGFX_U32("graphics/pokemon/marshadow/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MARSHADOW[] = INCGFX_U8("graphics/pokemon/marshadow/icon.png", ".4bpp");
const u32 gMonFrontPic_POIPOLE[] = INCGFX_U32("graphics/pokemon/poipole/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_POIPOLE[] = INCGFX_U32("graphics/pokemon/poipole/back.png", ".4bpp.lz");
const u32 gMonPalette_POIPOLE[] = INCGFX_U32("graphics/pokemon/poipole/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_POIPOLE[] = INCGFX_U32("graphics/pokemon/poipole/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_POIPOLE[] = INCGFX_U8("graphics/pokemon/poipole/icon.png", ".4bpp");
const u32 gMonFrontPic_NAGANADEL[] = INCGFX_U32("graphics/pokemon/naganadel/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_NAGANADEL[] = INCGFX_U32("graphics/pokemon/naganadel/back.png", ".4bpp.lz");
const u32 gMonPalette_NAGANADEL[] = INCGFX_U32("graphics/pokemon/naganadel/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_NAGANADEL[] = INCGFX_U32("graphics/pokemon/naganadel/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_NAGANADEL[] = INCGFX_U8("graphics/pokemon/naganadel/icon.png", ".4bpp");
const u32 gMonFrontPic_STAKATAKA[] = INCGFX_U32("graphics/pokemon/stakataka/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_STAKATAKA[] = INCGFX_U32("graphics/pokemon/stakataka/back.png", ".4bpp.lz");
const u32 gMonPalette_STAKATAKA[] = INCGFX_U32("graphics/pokemon/stakataka/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STAKATAKA[] = INCGFX_U32("graphics/pokemon/stakataka/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STAKATAKA[] = INCGFX_U8("graphics/pokemon/stakataka/icon.png", ".4bpp");
const u32 gMonFrontPic_BLACEPHALON[] = INCGFX_U32("graphics/pokemon/blacephalon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BLACEPHALON[] = INCGFX_U32("graphics/pokemon/blacephalon/back.png", ".4bpp.lz");
const u32 gMonPalette_BLACEPHALON[] = INCGFX_U32("graphics/pokemon/blacephalon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BLACEPHALON[] = INCGFX_U32("graphics/pokemon/blacephalon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BLACEPHALON[] = INCGFX_U8("graphics/pokemon/blacephalon/icon.png", ".4bpp");
const u32 gMonFrontPic_ZERAORA[] = INCGFX_U32("graphics/pokemon/zeraora/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ZERAORA[] = INCGFX_U32("graphics/pokemon/zeraora/back.png", ".4bpp.lz");
const u32 gMonPalette_ZERAORA[] = INCGFX_U32("graphics/pokemon/zeraora/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZERAORA[] = INCGFX_U32("graphics/pokemon/zeraora/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZERAORA[] = INCGFX_U8("graphics/pokemon/zeraora/icon.png", ".4bpp");
const u32 gMonFrontPic_MELTAN[] = INCGFX_U32("graphics/pokemon/meltan/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MELTAN[] = INCGFX_U32("graphics/pokemon/meltan/back.png", ".4bpp.lz");
const u32 gMonPalette_MELTAN[] = INCGFX_U32("graphics/pokemon/meltan/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MELTAN[] = INCGFX_U32("graphics/pokemon/meltan/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MELTAN[] = INCGFX_U8("graphics/pokemon/meltan/icon.png", ".4bpp");
const u32 gMonFrontPic_MELMETAL[] = INCGFX_U32("graphics/pokemon/melmetal/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_MELMETAL[] = INCGFX_U32("graphics/pokemon/melmetal/back.png", ".4bpp.lz");
const u32 gMonPalette_MELMETAL[] = INCGFX_U32("graphics/pokemon/melmetal/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MELMETAL[] = INCGFX_U32("graphics/pokemon/melmetal/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MELMETAL[] = INCGFX_U8("graphics/pokemon/melmetal/icon.png", ".4bpp");
const u32 gMonFrontPic_GROOKEY[] = INCGFX_U32("graphics/pokemon/grookey/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GROOKEY[] = INCGFX_U32("graphics/pokemon/grookey/back.png", ".4bpp.lz");
const u32 gMonPalette_GROOKEY[] = INCGFX_U32("graphics/pokemon/grookey/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GROOKEY[] = INCGFX_U32("graphics/pokemon/grookey/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GROOKEY[] = INCGFX_U8("graphics/pokemon/grookey/icon.png", ".4bpp");
const u32 gMonFrontPic_THWACKEY[] = INCGFX_U32("graphics/pokemon/thwackey/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_THWACKEY[] = INCGFX_U32("graphics/pokemon/thwackey/back.png", ".4bpp.lz");
const u32 gMonPalette_THWACKEY[] = INCGFX_U32("graphics/pokemon/thwackey/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_THWACKEY[] = INCGFX_U32("graphics/pokemon/thwackey/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_THWACKEY[] = INCGFX_U8("graphics/pokemon/thwackey/icon.png", ".4bpp");
const u32 gMonFrontPic_RILLABOOM[] = INCGFX_U32("graphics/pokemon/rillaboom/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_RILLABOOM[] = INCGFX_U32("graphics/pokemon/rillaboom/back.png", ".4bpp.lz");
const u32 gMonPalette_RILLABOOM[] = INCGFX_U32("graphics/pokemon/rillaboom/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RILLABOOM[] = INCGFX_U32("graphics/pokemon/rillaboom/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RILLABOOM[] = INCGFX_U8("graphics/pokemon/rillaboom/icon.png", ".4bpp");
const u32 gMonFrontPic_SCORBUNNY[] = INCGFX_U32("graphics/pokemon/scorbunny/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SCORBUNNY[] = INCGFX_U32("graphics/pokemon/scorbunny/back.png", ".4bpp.lz");
const u32 gMonPalette_SCORBUNNY[] = INCGFX_U32("graphics/pokemon/scorbunny/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SCORBUNNY[] = INCGFX_U32("graphics/pokemon/scorbunny/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SCORBUNNY[] = INCGFX_U8("graphics/pokemon/scorbunny/icon.png", ".4bpp");
const u32 gMonFrontPic_RABOOT[] = INCGFX_U32("graphics/pokemon/raboot/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_RABOOT[] = INCGFX_U32("graphics/pokemon/raboot/back.png", ".4bpp.lz");
const u32 gMonPalette_RABOOT[] = INCGFX_U32("graphics/pokemon/raboot/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RABOOT[] = INCGFX_U32("graphics/pokemon/raboot/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RABOOT[] = INCGFX_U8("graphics/pokemon/raboot/icon.png", ".4bpp");
const u32 gMonFrontPic_CINDERACE[] = INCGFX_U32("graphics/pokemon/cinderace/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CINDERACE[] = INCGFX_U32("graphics/pokemon/cinderace/back.png", ".4bpp.lz");
const u32 gMonPalette_CINDERACE[] = INCGFX_U32("graphics/pokemon/cinderace/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CINDERACE[] = INCGFX_U32("graphics/pokemon/cinderace/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CINDERACE[] = INCGFX_U8("graphics/pokemon/cinderace/icon.png", ".4bpp");
const u32 gMonFrontPic_SOBBLE[] = INCGFX_U32("graphics/pokemon/sobble/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SOBBLE[] = INCGFX_U32("graphics/pokemon/sobble/back.png", ".4bpp.lz");
const u32 gMonPalette_SOBBLE[] = INCGFX_U32("graphics/pokemon/sobble/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SOBBLE[] = INCGFX_U32("graphics/pokemon/sobble/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SOBBLE[] = INCGFX_U8("graphics/pokemon/sobble/icon.png", ".4bpp");
const u32 gMonFrontPic_DRIZZILE[] = INCGFX_U32("graphics/pokemon/drizzile/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DRIZZILE[] = INCGFX_U32("graphics/pokemon/drizzile/back.png", ".4bpp.lz");
const u32 gMonPalette_DRIZZILE[] = INCGFX_U32("graphics/pokemon/drizzile/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRIZZILE[] = INCGFX_U32("graphics/pokemon/drizzile/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRIZZILE[] = INCGFX_U8("graphics/pokemon/drizzile/icon.png", ".4bpp");
const u32 gMonFrontPic_INTELEON[] = INCGFX_U32("graphics/pokemon/inteleon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_INTELEON[] = INCGFX_U32("graphics/pokemon/inteleon/back.png", ".4bpp.lz");
const u32 gMonPalette_INTELEON[] = INCGFX_U32("graphics/pokemon/inteleon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_INTELEON[] = INCGFX_U32("graphics/pokemon/inteleon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_INTELEON[] = INCGFX_U8("graphics/pokemon/inteleon/icon.png", ".4bpp");
const u32 gMonFrontPic_SKWOVET[] = INCGFX_U32("graphics/pokemon/skwovet/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SKWOVET[] = INCGFX_U32("graphics/pokemon/skwovet/back.png", ".4bpp.lz");
const u32 gMonPalette_SKWOVET[] = INCGFX_U32("graphics/pokemon/skwovet/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SKWOVET[] = INCGFX_U32("graphics/pokemon/skwovet/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SKWOVET[] = INCGFX_U8("graphics/pokemon/skwovet/icon.png", ".4bpp");
const u32 gMonFrontPic_GREEDENT[] = INCGFX_U32("graphics/pokemon/greedent/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_GREEDENT[] = INCGFX_U32("graphics/pokemon/greedent/back.png", ".4bpp.lz");
const u32 gMonPalette_GREEDENT[] = INCGFX_U32("graphics/pokemon/greedent/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GREEDENT[] = INCGFX_U32("graphics/pokemon/greedent/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GREEDENT[] = INCGFX_U8("graphics/pokemon/greedent/icon.png", ".4bpp");
const u32 gMonFrontPic_ROOKIDEE[] = INCGFX_U32("graphics/pokemon/rookidee/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ROOKIDEE[] = INCGFX_U32("graphics/pokemon/rookidee/back.png", ".4bpp.lz");
const u32 gMonPalette_ROOKIDEE[] = INCGFX_U32("graphics/pokemon/rookidee/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ROOKIDEE[] = INCGFX_U32("graphics/pokemon/rookidee/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ROOKIDEE[] = INCGFX_U8("graphics/pokemon/rookidee/icon.png", ".4bpp");
const u32 gMonFrontPic_CORVISQUIRE[] = INCGFX_U32("graphics/pokemon/corvisquire/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CORVISQUIRE[] = INCGFX_U32("graphics/pokemon/corvisquire/back.png", ".4bpp.lz");
const u32 gMonPalette_CORVISQUIRE[] = INCGFX_U32("graphics/pokemon/corvisquire/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CORVISQUIRE[] = INCGFX_U32("graphics/pokemon/corvisquire/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CORVISQUIRE[] = INCGFX_U8("graphics/pokemon/corvisquire/icon.png", ".4bpp");
const u32 gMonFrontPic_CORVIKNIGHT[] = INCGFX_U32("graphics/pokemon/corviknight/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CORVIKNIGHT[] = INCGFX_U32("graphics/pokemon/corviknight/back.png", ".4bpp.lz");
const u32 gMonPalette_CORVIKNIGHT[] = INCGFX_U32("graphics/pokemon/corviknight/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CORVIKNIGHT[] = INCGFX_U32("graphics/pokemon/corviknight/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CORVIKNIGHT[] = INCGFX_U8("graphics/pokemon/corviknight/icon.png", ".4bpp");
const u32 gMonFrontPic_BLIPBUG[] = INCGFX_U32("graphics/pokemon/blipbug/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BLIPBUG[] = INCGFX_U32("graphics/pokemon/blipbug/back.png", ".4bpp.lz");
const u32 gMonPalette_BLIPBUG[] = INCGFX_U32("graphics/pokemon/blipbug/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BLIPBUG[] = INCGFX_U32("graphics/pokemon/blipbug/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BLIPBUG[] = INCGFX_U8("graphics/pokemon/blipbug/icon.png", ".4bpp");
const u32 gMonFrontPic_DOTTLER[] = INCGFX_U32("graphics/pokemon/dottler/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DOTTLER[] = INCGFX_U32("graphics/pokemon/dottler/back.png", ".4bpp.lz");
const u32 gMonPalette_DOTTLER[] = INCGFX_U32("graphics/pokemon/dottler/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DOTTLER[] = INCGFX_U32("graphics/pokemon/dottler/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DOTTLER[] = INCGFX_U8("graphics/pokemon/dottler/icon.png", ".4bpp");
const u32 gMonFrontPic_ORBEETLE[] = INCGFX_U32("graphics/pokemon/orbeetle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ORBEETLE[] = INCGFX_U32("graphics/pokemon/orbeetle/back.png", ".4bpp.lz");
const u32 gMonPalette_ORBEETLE[] = INCGFX_U32("graphics/pokemon/orbeetle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ORBEETLE[] = INCGFX_U32("graphics/pokemon/orbeetle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ORBEETLE[] = INCGFX_U8("graphics/pokemon/orbeetle/icon.png", ".4bpp");
const u32 gMonFrontPic_NICKIT[] = INCGFX_U32("graphics/pokemon/nickit/front.png", ".4bpp.lz");
const u32 gMonBackPic_NICKIT[] = INCGFX_U32("graphics/pokemon/nickit/back.png", ".4bpp.lz");
const u32 gMonPalette_NICKIT[] = INCGFX_U32("graphics/pokemon/nickit/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_NICKIT[] = INCGFX_U32("graphics/pokemon/nickit/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_NICKIT[] = INCGFX_U8("graphics/pokemon/nickit/icon.png", ".4bpp");
const u32 gMonFrontPic_THIEVUL[] = INCGFX_U32("graphics/pokemon/thievul/front.png", ".4bpp.lz");
const u32 gMonBackPic_THIEVUL[] = INCGFX_U32("graphics/pokemon/thievul/back.png", ".4bpp.lz");
const u32 gMonPalette_THIEVUL[] = INCGFX_U32("graphics/pokemon/thievul/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_THIEVUL[] = INCGFX_U32("graphics/pokemon/thievul/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_THIEVUL[] = INCGFX_U8("graphics/pokemon/thievul/icon.png", ".4bpp");
const u32 gMonFrontPic_GOSSIFLEUR[] = INCGFX_U32("graphics/pokemon/gossifleur/front.png", ".4bpp.lz");
const u32 gMonBackPic_GOSSIFLEUR[] = INCGFX_U32("graphics/pokemon/gossifleur/back.png", ".4bpp.lz");
const u32 gMonPalette_GOSSIFLEUR[] = INCGFX_U32("graphics/pokemon/gossifleur/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOSSIFLEUR[] = INCGFX_U32("graphics/pokemon/gossifleur/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOSSIFLEUR[] = INCGFX_U8("graphics/pokemon/gossifleur/icon.png", ".4bpp");
const u32 gMonFrontPic_ELDEGOSS[] = INCGFX_U32("graphics/pokemon/eldegoss/front.png", ".4bpp.lz");
const u32 gMonBackPic_ELDEGOSS[] = INCGFX_U32("graphics/pokemon/eldegoss/back.png", ".4bpp.lz");
const u32 gMonPalette_ELDEGOSS[] = INCGFX_U32("graphics/pokemon/eldegoss/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ELDEGOSS[] = INCGFX_U32("graphics/pokemon/eldegoss/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ELDEGOSS[] = INCGFX_U8("graphics/pokemon/eldegoss/icon.png", ".4bpp");
const u32 gMonFrontPic_WOOLOO[] = INCGFX_U32("graphics/pokemon/wooloo/front.png", ".4bpp.lz");
const u32 gMonBackPic_WOOLOO[] = INCGFX_U32("graphics/pokemon/wooloo/back.png", ".4bpp.lz");
const u32 gMonPalette_WOOLOO[] = INCGFX_U32("graphics/pokemon/wooloo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WOOLOO[] = INCGFX_U32("graphics/pokemon/wooloo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WOOLOO[] = INCGFX_U8("graphics/pokemon/wooloo/icon.png", ".4bpp");
const u32 gMonFrontPic_DUBWOOL[] = INCGFX_U32("graphics/pokemon/dubwool/front.png", ".4bpp.lz");
const u32 gMonBackPic_DUBWOOL[] = INCGFX_U32("graphics/pokemon/dubwool/back.png", ".4bpp.lz");
const u32 gMonPalette_DUBWOOL[] = INCGFX_U32("graphics/pokemon/dubwool/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DUBWOOL[] = INCGFX_U32("graphics/pokemon/dubwool/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DUBWOOL[] = INCGFX_U8("graphics/pokemon/dubwool/icon.png", ".4bpp");
const u32 gMonFrontPic_CHEWTLE[] = INCGFX_U32("graphics/pokemon/chewtle/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CHEWTLE[] = INCGFX_U32("graphics/pokemon/chewtle/back.png", ".4bpp.lz");
const u32 gMonPalette_CHEWTLE[] = INCGFX_U32("graphics/pokemon/chewtle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHEWTLE[] = INCGFX_U32("graphics/pokemon/chewtle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHEWTLE[] = INCGFX_U8("graphics/pokemon/chewtle/icon.png", ".4bpp");
const u32 gMonFrontPic_DREDNAW[] = INCGFX_U32("graphics/pokemon/drednaw/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DREDNAW[] = INCGFX_U32("graphics/pokemon/drednaw/back.png", ".4bpp.lz");
const u32 gMonPalette_DREDNAW[] = INCGFX_U32("graphics/pokemon/drednaw/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DREDNAW[] = INCGFX_U32("graphics/pokemon/drednaw/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DREDNAW[] = INCGFX_U8("graphics/pokemon/drednaw/icon.png", ".4bpp");
const u32 gMonFrontPic_YAMPER[] = INCGFX_U32("graphics/pokemon/yamper/front.png", ".4bpp.lz");
const u32 gMonBackPic_YAMPER[] = INCGFX_U32("graphics/pokemon/yamper/back.png", ".4bpp.lz");
const u32 gMonPalette_YAMPER[] = INCGFX_U32("graphics/pokemon/yamper/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_YAMPER[] = INCGFX_U32("graphics/pokemon/yamper/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_YAMPER[] = INCGFX_U8("graphics/pokemon/yamper/icon.png", ".4bpp");
const u32 gMonFrontPic_BOLTUND[] = INCGFX_U32("graphics/pokemon/boltund/front.png", ".4bpp.lz");
const u32 gMonBackPic_BOLTUND[] = INCGFX_U32("graphics/pokemon/boltund/back.png", ".4bpp.lz");
const u32 gMonPalette_BOLTUND[] = INCGFX_U32("graphics/pokemon/boltund/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BOLTUND[] = INCGFX_U32("graphics/pokemon/boltund/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BOLTUND[] = INCGFX_U8("graphics/pokemon/boltund/icon.png", ".4bpp");
const u32 gMonFrontPic_ROLYCOLY[] = INCGFX_U32("graphics/pokemon/rolycoly/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ROLYCOLY[] = INCGFX_U32("graphics/pokemon/rolycoly/back.png", ".4bpp.lz");
const u32 gMonPalette_ROLYCOLY[] = INCGFX_U32("graphics/pokemon/rolycoly/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ROLYCOLY[] = INCGFX_U32("graphics/pokemon/rolycoly/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ROLYCOLY[] = INCGFX_U8("graphics/pokemon/rolycoly/icon.png", ".4bpp");
const u32 gMonFrontPic_CARKOL[] = INCGFX_U32("graphics/pokemon/carkol/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CARKOL[] = INCGFX_U32("graphics/pokemon/carkol/back.png", ".4bpp.lz");
const u32 gMonPalette_CARKOL[] = INCGFX_U32("graphics/pokemon/carkol/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CARKOL[] = INCGFX_U32("graphics/pokemon/carkol/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CARKOL[] = INCGFX_U8("graphics/pokemon/carkol/icon.png", ".4bpp");
const u32 gMonFrontPic_COALOSSAL[] = INCGFX_U32("graphics/pokemon/coalossal/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_COALOSSAL[] = INCGFX_U32("graphics/pokemon/coalossal/back.png", ".4bpp.lz");
const u32 gMonPalette_COALOSSAL[] = INCGFX_U32("graphics/pokemon/coalossal/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_COALOSSAL[] = INCGFX_U32("graphics/pokemon/coalossal/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_COALOSSAL[] = INCGFX_U8("graphics/pokemon/coalossal/icon.png", ".4bpp");
const u32 gMonFrontPic_APPLIN[] = INCGFX_U32("graphics/pokemon/applin/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_APPLIN[] = INCGFX_U32("graphics/pokemon/applin/back.png", ".4bpp.lz");
const u32 gMonPalette_APPLIN[] = INCGFX_U32("graphics/pokemon/applin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_APPLIN[] = INCGFX_U32("graphics/pokemon/applin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_APPLIN[] = INCGFX_U8("graphics/pokemon/applin/icon.png", ".4bpp");
const u32 gMonFrontPic_FLAPPLE[] = INCGFX_U32("graphics/pokemon/flapple/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_FLAPPLE[] = INCGFX_U32("graphics/pokemon/flapple/back.png", ".4bpp.lz");
const u32 gMonPalette_FLAPPLE[] = INCGFX_U32("graphics/pokemon/flapple/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLAPPLE[] = INCGFX_U32("graphics/pokemon/flapple/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLAPPLE[] = INCGFX_U8("graphics/pokemon/flapple/icon.png", ".4bpp");
const u32 gMonFrontPic_APPLETUN[] = INCGFX_U32("graphics/pokemon/appletun/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_APPLETUN[] = INCGFX_U32("graphics/pokemon/appletun/back.png", ".4bpp.lz");
const u32 gMonPalette_APPLETUN[] = INCGFX_U32("graphics/pokemon/appletun/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_APPLETUN[] = INCGFX_U32("graphics/pokemon/appletun/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_APPLETUN[] = INCGFX_U8("graphics/pokemon/appletun/icon.png", ".4bpp");
const u32 gMonFrontPic_SILICOBRA[] = INCGFX_U32("graphics/pokemon/silicobra/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SILICOBRA[] = INCGFX_U32("graphics/pokemon/silicobra/back.png", ".4bpp.lz");
const u32 gMonPalette_SILICOBRA[] = INCGFX_U32("graphics/pokemon/silicobra/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SILICOBRA[] = INCGFX_U32("graphics/pokemon/silicobra/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SILICOBRA[] = INCGFX_U8("graphics/pokemon/silicobra/icon.png", ".4bpp");
const u32 gMonFrontPic_SANDACONDA[] = INCGFX_U32("graphics/pokemon/sandaconda/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SANDACONDA[] = INCGFX_U32("graphics/pokemon/sandaconda/back.png", ".4bpp.lz");
const u32 gMonPalette_SANDACONDA[] = INCGFX_U32("graphics/pokemon/sandaconda/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SANDACONDA[] = INCGFX_U32("graphics/pokemon/sandaconda/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SANDACONDA[] = INCGFX_U8("graphics/pokemon/sandaconda/icon.png", ".4bpp");
const u32 gMonFrontPic_CRAMORANT[] = INCGFX_U32("graphics/pokemon/cramorant/front.png", ".4bpp.lz");
const u32 gMonBackPic_CRAMORANT[] = INCGFX_U32("graphics/pokemon/cramorant/back.png", ".4bpp.lz");
const u32 gMonPalette_CRAMORANT[] = INCGFX_U32("graphics/pokemon/cramorant/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CRAMORANT[] = INCGFX_U32("graphics/pokemon/cramorant/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CRAMORANT[] = INCGFX_U8("graphics/pokemon/cramorant/icon.png", ".4bpp");
const u32 gMonFrontPic_ARROKUDA[] = INCGFX_U32("graphics/pokemon/arrokuda/front.png", ".4bpp.lz");
const u32 gMonBackPic_ARROKUDA[] = INCGFX_U32("graphics/pokemon/arrokuda/back.png", ".4bpp.lz");
const u32 gMonPalette_ARROKUDA[] = INCGFX_U32("graphics/pokemon/arrokuda/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARROKUDA[] = INCGFX_U32("graphics/pokemon/arrokuda/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARROKUDA[] = INCGFX_U8("graphics/pokemon/arrokuda/icon.png", ".4bpp");
const u32 gMonFrontPic_BARRASKEWDA[] = INCGFX_U32("graphics/pokemon/barraskewda/front.png", ".4bpp.lz");
const u32 gMonBackPic_BARRASKEWDA[] = INCGFX_U32("graphics/pokemon/barraskewda/back.png", ".4bpp.lz");
const u32 gMonPalette_BARRASKEWDA[] = INCGFX_U32("graphics/pokemon/barraskewda/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BARRASKEWDA[] = INCGFX_U32("graphics/pokemon/barraskewda/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BARRASKEWDA[] = INCGFX_U8("graphics/pokemon/barraskewda/icon.png", ".4bpp");
const u32 gMonFrontPic_TOXEL[] = INCGFX_U32("graphics/pokemon/toxel/front.png", ".4bpp.lz");
const u32 gMonBackPic_TOXEL[] = INCGFX_U32("graphics/pokemon/toxel/back.png", ".4bpp.lz");
const u32 gMonPalette_TOXEL[] = INCGFX_U32("graphics/pokemon/toxel/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TOXEL[] = INCGFX_U32("graphics/pokemon/toxel/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TOXEL[] = INCGFX_U8("graphics/pokemon/toxel/icon.png", ".4bpp");
const u32 gMonFrontPic_TOXTRICITY[] = INCGFX_U32("graphics/pokemon/toxtricity/front.png", ".4bpp.lz");
const u32 gMonBackPic_TOXTRICITY[] = INCGFX_U32("graphics/pokemon/toxtricity/back.png", ".4bpp.lz");
const u32 gMonPalette_TOXTRICITY[] = INCGFX_U32("graphics/pokemon/toxtricity/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TOXTRICITY[] = INCGFX_U32("graphics/pokemon/toxtricity/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TOXTRICITY[] = INCGFX_U8("graphics/pokemon/toxtricity/icon.png", ".4bpp");
const u32 gMonFrontPic_SIZZLIPEDE[] = INCGFX_U32("graphics/pokemon/sizzlipede/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_SIZZLIPEDE[] = INCGFX_U32("graphics/pokemon/sizzlipede/back.png", ".4bpp.lz");
const u32 gMonPalette_SIZZLIPEDE[] = INCGFX_U32("graphics/pokemon/sizzlipede/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SIZZLIPEDE[] = INCGFX_U32("graphics/pokemon/sizzlipede/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SIZZLIPEDE[] = INCGFX_U8("graphics/pokemon/sizzlipede/icon.png", ".4bpp");
const u32 gMonFrontPic_CENTISKORCH[] = INCGFX_U32("graphics/pokemon/centiskorch/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CENTISKORCH[] = INCGFX_U32("graphics/pokemon/centiskorch/back.png", ".4bpp.lz");
const u32 gMonPalette_CENTISKORCH[] = INCGFX_U32("graphics/pokemon/centiskorch/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CENTISKORCH[] = INCGFX_U32("graphics/pokemon/centiskorch/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CENTISKORCH[] = INCGFX_U8("graphics/pokemon/centiskorch/icon.png", ".4bpp");
const u32 gMonFrontPic_CLOBBOPUS[] = INCGFX_U32("graphics/pokemon/clobbopus/front.png", ".4bpp.lz");
const u32 gMonBackPic_CLOBBOPUS[] = INCGFX_U32("graphics/pokemon/clobbopus/back.png", ".4bpp.lz");
const u32 gMonPalette_CLOBBOPUS[] = INCGFX_U32("graphics/pokemon/clobbopus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CLOBBOPUS[] = INCGFX_U32("graphics/pokemon/clobbopus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CLOBBOPUS[] = INCGFX_U8("graphics/pokemon/clobbopus/icon.png", ".4bpp");
const u32 gMonFrontPic_GRAPPLOCT[] = INCGFX_U32("graphics/pokemon/grapploct/front.png", ".4bpp.lz");
const u32 gMonBackPic_GRAPPLOCT[] = INCGFX_U32("graphics/pokemon/grapploct/back.png", ".4bpp.lz");
const u32 gMonPalette_GRAPPLOCT[] = INCGFX_U32("graphics/pokemon/grapploct/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GRAPPLOCT[] = INCGFX_U32("graphics/pokemon/grapploct/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GRAPPLOCT[] = INCGFX_U8("graphics/pokemon/grapploct/icon.png", ".4bpp");
const u32 gMonFrontPic_SINISTEA[] = INCGFX_U32("graphics/pokemon/sinistea/front.png", ".4bpp.lz");
const u32 gMonBackPic_SINISTEA[] = INCGFX_U32("graphics/pokemon/sinistea/back.png", ".4bpp.lz");
const u32 gMonPalette_SINISTEA[] = INCGFX_U32("graphics/pokemon/sinistea/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SINISTEA[] = INCGFX_U32("graphics/pokemon/sinistea/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SINISTEA[] = INCGFX_U8("graphics/pokemon/sinistea/icon.png", ".4bpp");
const u32 gMonFrontPic_POLTEAGEIST[] = INCGFX_U32("graphics/pokemon/polteageist/front.png", ".4bpp.lz");
const u32 gMonBackPic_POLTEAGEIST[] = INCGFX_U32("graphics/pokemon/polteageist/back.png", ".4bpp.lz");
const u32 gMonPalette_POLTEAGEIST[] = INCGFX_U32("graphics/pokemon/polteageist/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_POLTEAGEIST[] = INCGFX_U32("graphics/pokemon/polteageist/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_POLTEAGEIST[] = INCGFX_U8("graphics/pokemon/polteageist/icon.png", ".4bpp");
const u32 gMonFrontPic_HATENNA[] = INCGFX_U32("graphics/pokemon/hatenna/front.png", ".4bpp.lz");
const u32 gMonBackPic_HATENNA[] = INCGFX_U32("graphics/pokemon/hatenna/back.png", ".4bpp.lz");
const u32 gMonPalette_HATENNA[] = INCGFX_U32("graphics/pokemon/hatenna/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HATENNA[] = INCGFX_U32("graphics/pokemon/hatenna/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HATENNA[] = INCGFX_U8("graphics/pokemon/hatenna/icon.png", ".4bpp");
const u32 gMonFrontPic_HATTREM[] = INCGFX_U32("graphics/pokemon/hattrem/front.png", ".4bpp.lz");
const u32 gMonBackPic_HATTREM[] = INCGFX_U32("graphics/pokemon/hattrem/back.png", ".4bpp.lz");
const u32 gMonPalette_HATTREM[] = INCGFX_U32("graphics/pokemon/hattrem/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HATTREM[] = INCGFX_U32("graphics/pokemon/hattrem/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HATTREM[] = INCGFX_U8("graphics/pokemon/hattrem/icon.png", ".4bpp");
const u32 gMonFrontPic_HATTERENE[] = INCGFX_U32("graphics/pokemon/hatterene/front.png", ".4bpp.lz");
const u32 gMonBackPic_HATTERENE[] = INCGFX_U32("graphics/pokemon/hatterene/back.png", ".4bpp.lz");
const u32 gMonPalette_HATTERENE[] = INCGFX_U32("graphics/pokemon/hatterene/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HATTERENE[] = INCGFX_U32("graphics/pokemon/hatterene/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HATTERENE[] = INCGFX_U8("graphics/pokemon/hatterene/icon.png", ".4bpp");
const u32 gMonFrontPic_IMPIDIMP[] = INCGFX_U32("graphics/pokemon/impidimp/front.png", ".4bpp.lz");
const u32 gMonBackPic_IMPIDIMP[] = INCGFX_U32("graphics/pokemon/impidimp/back.png", ".4bpp.lz");
const u32 gMonPalette_IMPIDIMP[] = INCGFX_U32("graphics/pokemon/impidimp/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IMPIDIMP[] = INCGFX_U32("graphics/pokemon/impidimp/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IMPIDIMP[] = INCGFX_U8("graphics/pokemon/impidimp/icon.png", ".4bpp");
const u32 gMonFrontPic_MORGREM[] = INCGFX_U32("graphics/pokemon/morgrem/front.png", ".4bpp.lz");
const u32 gMonBackPic_MORGREM[] = INCGFX_U32("graphics/pokemon/morgrem/back.png", ".4bpp.lz");
const u32 gMonPalette_MORGREM[] = INCGFX_U32("graphics/pokemon/morgrem/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MORGREM[] = INCGFX_U32("graphics/pokemon/morgrem/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MORGREM[] = INCGFX_U8("graphics/pokemon/morgrem/icon.png", ".4bpp");
const u32 gMonFrontPic_GRIMMSNARL[] = INCGFX_U32("graphics/pokemon/grimmsnarl/front.png", ".4bpp.lz");
const u32 gMonBackPic_GRIMMSNARL[] = INCGFX_U32("graphics/pokemon/grimmsnarl/back.png", ".4bpp.lz");
const u32 gMonPalette_GRIMMSNARL[] = INCGFX_U32("graphics/pokemon/grimmsnarl/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GRIMMSNARL[] = INCGFX_U32("graphics/pokemon/grimmsnarl/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GRIMMSNARL[] = INCGFX_U8("graphics/pokemon/grimmsnarl/icon.png", ".4bpp");
const u32 gMonFrontPic_OBSTAGOON[] = INCGFX_U32("graphics/pokemon/obstagoon/front.png", ".4bpp.lz");
const u32 gMonBackPic_OBSTAGOON[] = INCGFX_U32("graphics/pokemon/obstagoon/back.png", ".4bpp.lz");
const u32 gMonPalette_OBSTAGOON[] = INCGFX_U32("graphics/pokemon/obstagoon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_OBSTAGOON[] = INCGFX_U32("graphics/pokemon/obstagoon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_OBSTAGOON[] = INCGFX_U8("graphics/pokemon/obstagoon/icon.png", ".4bpp");
const u32 gMonFrontPic_PERRSERKER[] = INCGFX_U32("graphics/pokemon/perrserker/front.png", ".4bpp.lz");
const u32 gMonBackPic_PERRSERKER[] = INCGFX_U32("graphics/pokemon/perrserker/back.png", ".4bpp.lz");
const u32 gMonPalette_PERRSERKER[] = INCGFX_U32("graphics/pokemon/perrserker/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PERRSERKER[] = INCGFX_U32("graphics/pokemon/perrserker/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PERRSERKER[] = INCGFX_U8("graphics/pokemon/perrserker/icon.png", ".4bpp");
const u32 gMonFrontPic_CURSOLA[] = INCGFX_U32("graphics/pokemon/cursola/front.png", ".4bpp.lz");
const u32 gMonBackPic_CURSOLA[] = INCGFX_U32("graphics/pokemon/cursola/back.png", ".4bpp.lz");
const u32 gMonPalette_CURSOLA[] = INCGFX_U32("graphics/pokemon/cursola/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CURSOLA[] = INCGFX_U32("graphics/pokemon/cursola/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CURSOLA[] = INCGFX_U8("graphics/pokemon/cursola/icon.png", ".4bpp");
const u32 gMonFrontPic_SIRFETCHD[] = INCGFX_U32("graphics/pokemon/sirfetchd/front.png", ".4bpp.lz");
const u32 gMonBackPic_SIRFETCHD[] = INCGFX_U32("graphics/pokemon/sirfetchd/back.png", ".4bpp.lz");
const u32 gMonPalette_SIRFETCHD[] = INCGFX_U32("graphics/pokemon/sirfetchd/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SIRFETCHD[] = INCGFX_U32("graphics/pokemon/sirfetchd/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SIRFETCHD[] = INCGFX_U8("graphics/pokemon/sirfetchd/icon.png", ".4bpp");
const u32 gMonFrontPic_MR_RIME[] = INCGFX_U32("graphics/pokemon/mr_rime/front.png", ".4bpp.lz");
const u32 gMonBackPic_MR_RIME[] = INCGFX_U32("graphics/pokemon/mr_rime/back.png", ".4bpp.lz");
const u32 gMonPalette_MR_RIME[] = INCGFX_U32("graphics/pokemon/mr_rime/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MR_RIME[] = INCGFX_U32("graphics/pokemon/mr_rime/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MR_RIME[] = INCGFX_U8("graphics/pokemon/mr_rime/icon.png", ".4bpp");
const u32 gMonFrontPic_RUNERIGUS[] = INCGFX_U32("graphics/pokemon/runerigus/front.png", ".4bpp.lz");
const u32 gMonBackPic_RUNERIGUS[] = INCGFX_U32("graphics/pokemon/runerigus/back.png", ".4bpp.lz");
const u32 gMonPalette_RUNERIGUS[] = INCGFX_U32("graphics/pokemon/runerigus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RUNERIGUS[] = INCGFX_U32("graphics/pokemon/runerigus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RUNERIGUS[] = INCGFX_U8("graphics/pokemon/runerigus/icon.png", ".4bpp");
const u32 gMonFrontPic_MILCERY[] = INCGFX_U32("graphics/pokemon/milcery/front.png", ".4bpp.lz");
const u32 gMonBackPic_MILCERY[] = INCGFX_U32("graphics/pokemon/milcery/back.png", ".4bpp.lz");
const u32 gMonPalette_MILCERY[] = INCGFX_U32("graphics/pokemon/milcery/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MILCERY[] = INCGFX_U32("graphics/pokemon/milcery/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MILCERY[] = INCGFX_U8("graphics/pokemon/milcery/icon.png", ".4bpp");
const u32 gMonFrontPic_ALCREMIE[] = INCGFX_U32("graphics/pokemon/alcremie/front.png", ".4bpp.lz");
const u32 gMonBackPic_ALCREMIE[] = INCGFX_U32("graphics/pokemon/alcremie/back.png", ".4bpp.lz");
const u32 gMonPalette_ALCREMIE[] = INCGFX_U32("graphics/pokemon/alcremie/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ALCREMIE[] = INCGFX_U32("graphics/pokemon/alcremie/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ALCREMIE[] = INCGFX_U8("graphics/pokemon/alcremie/icon.png", ".4bpp");
const u32 gMonFrontPic_FALINKS[] = INCGFX_U32("graphics/pokemon/falinks/front.png", ".4bpp.lz");
const u32 gMonBackPic_FALINKS[] = INCGFX_U32("graphics/pokemon/falinks/back.png", ".4bpp.lz");
const u32 gMonPalette_FALINKS[] = INCGFX_U32("graphics/pokemon/falinks/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FALINKS[] = INCGFX_U32("graphics/pokemon/falinks/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FALINKS[] = INCGFX_U8("graphics/pokemon/falinks/icon.png", ".4bpp");
const u32 gMonFrontPic_PINCURCHIN[] = INCGFX_U32("graphics/pokemon/pincurchin/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_PINCURCHIN[] = INCGFX_U32("graphics/pokemon/pincurchin/back.png", ".4bpp.lz");
const u32 gMonPalette_PINCURCHIN[] = INCGFX_U32("graphics/pokemon/pincurchin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PINCURCHIN[] = INCGFX_U32("graphics/pokemon/pincurchin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PINCURCHIN[] = INCGFX_U8("graphics/pokemon/pincurchin/icon.png", ".4bpp");
const u32 gMonFrontPic_SNOM[] = INCGFX_U32("graphics/pokemon/snom/front.png", ".4bpp.lz");
const u32 gMonBackPic_SNOM[] = INCGFX_U32("graphics/pokemon/snom/back.png", ".4bpp.lz");
const u32 gMonPalette_SNOM[] = INCGFX_U32("graphics/pokemon/snom/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SNOM[] = INCGFX_U32("graphics/pokemon/snom/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SNOM[] = INCGFX_U8("graphics/pokemon/snom/icon.png", ".4bpp");
const u32 gMonFrontPic_FROSMOTH[] = INCGFX_U32("graphics/pokemon/frosmoth/front.png", ".4bpp.lz");
const u32 gMonBackPic_FROSMOTH[] = INCGFX_U32("graphics/pokemon/frosmoth/back.png", ".4bpp.lz");
const u32 gMonPalette_FROSMOTH[] = INCGFX_U32("graphics/pokemon/frosmoth/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FROSMOTH[] = INCGFX_U32("graphics/pokemon/frosmoth/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FROSMOTH[] = INCGFX_U8("graphics/pokemon/frosmoth/icon.png", ".4bpp");
const u32 gMonFrontPic_STONJOURNER[] = INCGFX_U32("graphics/pokemon/stonjourner/front.png", ".4bpp.lz");
const u32 gMonBackPic_STONJOURNER[] = INCGFX_U32("graphics/pokemon/stonjourner/back.png", ".4bpp.lz");
const u32 gMonPalette_STONJOURNER[] = INCGFX_U32("graphics/pokemon/stonjourner/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_STONJOURNER[] = INCGFX_U32("graphics/pokemon/stonjourner/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_STONJOURNER[] = INCGFX_U8("graphics/pokemon/stonjourner/icon.png", ".4bpp");
const u32 gMonFrontPic_EISCUE[] = INCGFX_U32("graphics/pokemon/eiscue/front.png", ".4bpp.lz");
const u32 gMonBackPic_EISCUE[] = INCGFX_U32("graphics/pokemon/eiscue/back.png", ".4bpp.lz");
const u32 gMonPalette_EISCUE[] = INCGFX_U32("graphics/pokemon/eiscue/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_EISCUE[] = INCGFX_U32("graphics/pokemon/eiscue/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_EISCUE[] = INCGFX_U8("graphics/pokemon/eiscue/icon.png", ".4bpp");
const u32 gMonFrontPic_INDEEDEE[] = INCGFX_U32("graphics/pokemon/indeedee/front.png", ".4bpp.lz");
const u32 gMonBackPic_INDEEDEE[] = INCGFX_U32("graphics/pokemon/indeedee/back.png", ".4bpp.lz");
const u32 gMonPalette_INDEEDEE[] = INCGFX_U32("graphics/pokemon/indeedee/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_INDEEDEE[] = INCGFX_U32("graphics/pokemon/indeedee/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_INDEEDEE[] = INCGFX_U8("graphics/pokemon/indeedee/icon.png", ".4bpp");
const u32 gMonFrontPic_MORPEKO[] = INCGFX_U32("graphics/pokemon/morpeko/front.png", ".4bpp.lz");
const u32 gMonBackPic_MORPEKO[] = INCGFX_U32("graphics/pokemon/morpeko/back.png", ".4bpp.lz");
const u32 gMonPalette_MORPEKO[] = INCGFX_U32("graphics/pokemon/morpeko/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MORPEKO[] = INCGFX_U32("graphics/pokemon/morpeko/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MORPEKO[] = INCGFX_U8("graphics/pokemon/morpeko/icon.png", ".4bpp");
const u32 gMonFrontPic_CUFANT[] = INCGFX_U32("graphics/pokemon/cufant/front.png", ".4bpp.lz");
const u32 gMonBackPic_CUFANT[] = INCGFX_U32("graphics/pokemon/cufant/back.png", ".4bpp.lz");
const u32 gMonPalette_CUFANT[] = INCGFX_U32("graphics/pokemon/cufant/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CUFANT[] = INCGFX_U32("graphics/pokemon/cufant/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CUFANT[] = INCGFX_U8("graphics/pokemon/cufant/icon.png", ".4bpp");
const u32 gMonFrontPic_COPPERAJAH[] = INCGFX_U32("graphics/pokemon/copperajah/front.png", ".4bpp.lz");
const u32 gMonBackPic_COPPERAJAH[] = INCGFX_U32("graphics/pokemon/copperajah/back.png", ".4bpp.lz");
const u32 gMonPalette_COPPERAJAH[] = INCGFX_U32("graphics/pokemon/copperajah/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_COPPERAJAH[] = INCGFX_U32("graphics/pokemon/copperajah/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_COPPERAJAH[] = INCGFX_U8("graphics/pokemon/copperajah/icon.png", ".4bpp");
const u32 gMonFrontPic_DRACOZOLT[] = INCGFX_U32("graphics/pokemon/dracozolt/front.png", ".4bpp.lz");
const u32 gMonBackPic_DRACOZOLT[] = INCGFX_U32("graphics/pokemon/dracozolt/back.png", ".4bpp.lz");
const u32 gMonPalette_DRACOZOLT[] = INCGFX_U32("graphics/pokemon/dracozolt/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRACOZOLT[] = INCGFX_U32("graphics/pokemon/dracozolt/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRACOZOLT[] = INCGFX_U8("graphics/pokemon/dracozolt/icon.png", ".4bpp");
const u32 gMonFrontPic_ARCTOZOLT[] = INCGFX_U32("graphics/pokemon/arctozolt/front.png", ".4bpp.lz");
const u32 gMonBackPic_ARCTOZOLT[] = INCGFX_U32("graphics/pokemon/arctozolt/back.png", ".4bpp.lz");
const u32 gMonPalette_ARCTOZOLT[] = INCGFX_U32("graphics/pokemon/arctozolt/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARCTOZOLT[] = INCGFX_U32("graphics/pokemon/arctozolt/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARCTOZOLT[] = INCGFX_U8("graphics/pokemon/arctozolt/icon.png", ".4bpp");
const u32 gMonFrontPic_DRACOVISH[] = INCGFX_U32("graphics/pokemon/dracovish/front.png", ".4bpp.lz");
const u32 gMonBackPic_DRACOVISH[] = INCGFX_U32("graphics/pokemon/dracovish/back.png", ".4bpp.lz");
const u32 gMonPalette_DRACOVISH[] = INCGFX_U32("graphics/pokemon/dracovish/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRACOVISH[] = INCGFX_U32("graphics/pokemon/dracovish/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRACOVISH[] = INCGFX_U8("graphics/pokemon/dracovish/icon.png", ".4bpp");
const u32 gMonFrontPic_ARCTOVISH[] = INCGFX_U32("graphics/pokemon/arctovish/front.png", ".4bpp.lz");
const u32 gMonBackPic_ARCTOVISH[] = INCGFX_U32("graphics/pokemon/arctovish/back.png", ".4bpp.lz");
const u32 gMonPalette_ARCTOVISH[] = INCGFX_U32("graphics/pokemon/arctovish/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARCTOVISH[] = INCGFX_U32("graphics/pokemon/arctovish/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARCTOVISH[] = INCGFX_U8("graphics/pokemon/arctovish/icon.png", ".4bpp");
const u32 gMonFrontPic_DURALUDON[] = INCGFX_U32("graphics/pokemon/duraludon/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_DURALUDON[] = INCGFX_U32("graphics/pokemon/duraludon/back.png", ".4bpp.lz");
const u32 gMonPalette_DURALUDON[] = INCGFX_U32("graphics/pokemon/duraludon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DURALUDON[] = INCGFX_U32("graphics/pokemon/duraludon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DURALUDON[] = INCGFX_U8("graphics/pokemon/duraludon/icon.png", ".4bpp");
const u32 gMonFrontPic_DREEPY[] = INCGFX_U32("graphics/pokemon/dreepy/front.png", ".4bpp.lz");
const u32 gMonBackPic_DREEPY[] = INCGFX_U32("graphics/pokemon/dreepy/back.png", ".4bpp.lz");
const u32 gMonPalette_DREEPY[] = INCGFX_U32("graphics/pokemon/dreepy/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DREEPY[] = INCGFX_U32("graphics/pokemon/dreepy/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DREEPY[] = INCGFX_U8("graphics/pokemon/dreepy/icon.png", ".4bpp");
const u32 gMonFrontPic_DRAKLOAK[] = INCGFX_U32("graphics/pokemon/drakloak/front.png", ".4bpp.lz");
const u32 gMonBackPic_DRAKLOAK[] = INCGFX_U32("graphics/pokemon/drakloak/back.png", ".4bpp.lz");
const u32 gMonPalette_DRAKLOAK[] = INCGFX_U32("graphics/pokemon/drakloak/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRAKLOAK[] = INCGFX_U32("graphics/pokemon/drakloak/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRAKLOAK[] = INCGFX_U8("graphics/pokemon/drakloak/icon.png", ".4bpp");
const u32 gMonFrontPic_DRAGAPULT[] = INCGFX_U32("graphics/pokemon/dragapult/front.png", ".4bpp.lz");
const u32 gMonBackPic_DRAGAPULT[] = INCGFX_U32("graphics/pokemon/dragapult/back.png", ".4bpp.lz");
const u32 gMonPalette_DRAGAPULT[] = INCGFX_U32("graphics/pokemon/dragapult/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DRAGAPULT[] = INCGFX_U32("graphics/pokemon/dragapult/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DRAGAPULT[] = INCGFX_U8("graphics/pokemon/dragapult/icon.png", ".4bpp");
const u32 gMonFrontPic_ZACIAN[] = INCGFX_U32("graphics/pokemon/zacian/front.png", ".4bpp.lz");
const u32 gMonBackPic_ZACIAN[] = INCGFX_U32("graphics/pokemon/zacian/back.png", ".4bpp.lz");
const u32 gMonPalette_ZACIAN[] = INCGFX_U32("graphics/pokemon/zacian/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZACIAN[] = INCGFX_U32("graphics/pokemon/zacian/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZACIAN[] = INCGFX_U8("graphics/pokemon/zacian/icon.png", ".4bpp");
const u32 gMonFrontPic_ZAMAZENTA[] = INCGFX_U32("graphics/pokemon/zamazenta/front.png", ".4bpp.lz");
const u32 gMonBackPic_ZAMAZENTA[] = INCGFX_U32("graphics/pokemon/zamazenta/back.png", ".4bpp.lz");
const u32 gMonPalette_ZAMAZENTA[] = INCGFX_U32("graphics/pokemon/zamazenta/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZAMAZENTA[] = INCGFX_U32("graphics/pokemon/zamazenta/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZAMAZENTA[] = INCGFX_U8("graphics/pokemon/zamazenta/icon.png", ".4bpp");
const u32 gMonFrontPic_ETERNATUS[] = INCGFX_U32("graphics/pokemon/eternatus/front.png", ".4bpp.lz");
const u32 gMonBackPic_ETERNATUS[] = INCGFX_U32("graphics/pokemon/eternatus/back.png", ".4bpp.lz");
const u32 gMonPalette_ETERNATUS[] = INCGFX_U32("graphics/pokemon/eternatus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ETERNATUS[] = INCGFX_U32("graphics/pokemon/eternatus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ETERNATUS[] = INCGFX_U8("graphics/pokemon/eternatus/icon.png", ".4bpp");
const u32 gMonFrontPic_KUBFU[] = INCGFX_U32("graphics/pokemon/kubfu/front.png", ".4bpp.lz");
const u32 gMonBackPic_KUBFU[] = INCGFX_U32("graphics/pokemon/kubfu/back.png", ".4bpp.lz");
const u32 gMonPalette_KUBFU[] = INCGFX_U32("graphics/pokemon/kubfu/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KUBFU[] = INCGFX_U32("graphics/pokemon/kubfu/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KUBFU[] = INCGFX_U8("graphics/pokemon/kubfu/icon.png", ".4bpp");
const u32 gMonFrontPic_URSHIFU[] = INCGFX_U32("graphics/pokemon/urshifu/front.png", ".4bpp.lz");
const u32 gMonBackPic_URSHIFU[] = INCGFX_U32("graphics/pokemon/urshifu/back.png", ".4bpp.lz");
const u32 gMonPalette_URSHIFU[] = INCGFX_U32("graphics/pokemon/urshifu/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_URSHIFU[] = INCGFX_U32("graphics/pokemon/urshifu/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_URSHIFU[] = INCGFX_U8("graphics/pokemon/urshifu/icon.png", ".4bpp");
const u32 gMonFrontPic_ZARUDE[] = INCGFX_U32("graphics/pokemon/zarude/front.png", ".4bpp.lz");
const u32 gMonBackPic_ZARUDE[] = INCGFX_U32("graphics/pokemon/zarude/back.png", ".4bpp.lz");
const u32 gMonPalette_ZARUDE[] = INCGFX_U32("graphics/pokemon/zarude/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ZARUDE[] = INCGFX_U32("graphics/pokemon/zarude/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ZARUDE[] = INCGFX_U8("graphics/pokemon/zarude/icon.png", ".4bpp");
const u32 gMonFrontPic_REGIELEKI[] = INCGFX_U32("graphics/pokemon/regieleki/front.png", ".4bpp.lz");
const u32 gMonBackPic_REGIELEKI[] = INCGFX_U32("graphics/pokemon/regieleki/back.png", ".4bpp.lz");
const u32 gMonPalette_REGIELEKI[] = INCGFX_U32("graphics/pokemon/regieleki/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_REGIELEKI[] = INCGFX_U32("graphics/pokemon/regieleki/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_REGIELEKI[] = INCGFX_U8("graphics/pokemon/regieleki/icon.png", ".4bpp");
const u32 gMonFrontPic_REGIDRAGO[] = INCGFX_U32("graphics/pokemon/regidrago/front.png", ".4bpp.lz");
const u32 gMonBackPic_REGIDRAGO[] = INCGFX_U32("graphics/pokemon/regidrago/back.png", ".4bpp.lz");
const u32 gMonPalette_REGIDRAGO[] = INCGFX_U32("graphics/pokemon/regidrago/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_REGIDRAGO[] = INCGFX_U32("graphics/pokemon/regidrago/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_REGIDRAGO[] = INCGFX_U8("graphics/pokemon/regidrago/icon.png", ".4bpp");
const u32 gMonFrontPic_GLASTRIER[] = INCGFX_U32("graphics/pokemon/glastrier/front.png", ".4bpp.lz");
const u32 gMonBackPic_GLASTRIER[] = INCGFX_U32("graphics/pokemon/glastrier/back.png", ".4bpp.lz");
const u32 gMonPalette_GLASTRIER[] = INCGFX_U32("graphics/pokemon/glastrier/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GLASTRIER[] = INCGFX_U32("graphics/pokemon/glastrier/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GLASTRIER[] = INCGFX_U8("graphics/pokemon/glastrier/icon.png", ".4bpp");
const u32 gMonFrontPic_SPECTRIER[] = INCGFX_U32("graphics/pokemon/spectrier/front.png", ".4bpp.lz");
const u32 gMonBackPic_SPECTRIER[] = INCGFX_U32("graphics/pokemon/spectrier/back.png", ".4bpp.lz");
const u32 gMonPalette_SPECTRIER[] = INCGFX_U32("graphics/pokemon/spectrier/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SPECTRIER[] = INCGFX_U32("graphics/pokemon/spectrier/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SPECTRIER[] = INCGFX_U8("graphics/pokemon/spectrier/icon.png", ".4bpp");
const u32 gMonFrontPic_CALYREX[] = INCGFX_U32("graphics/pokemon/calyrex/front.png", ".4bpp.lz");
const u32 gMonBackPic_CALYREX[] = INCGFX_U32("graphics/pokemon/calyrex/back.png", ".4bpp.lz");
const u32 gMonPalette_CALYREX[] = INCGFX_U32("graphics/pokemon/calyrex/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CALYREX[] = INCGFX_U32("graphics/pokemon/calyrex/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CALYREX[] = INCGFX_U8("graphics/pokemon/calyrex/icon.png", ".4bpp");
const u32 gMonFrontPic_WYRDEER[] = INCGFX_U32("graphics/pokemon/wyrdeer/front.png", ".4bpp.lz");
const u32 gMonBackPic_WYRDEER[] = INCGFX_U32("graphics/pokemon/wyrdeer/back.png", ".4bpp.lz");
const u32 gMonPalette_WYRDEER[] = INCGFX_U32("graphics/pokemon/wyrdeer/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WYRDEER[] = INCGFX_U32("graphics/pokemon/wyrdeer/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WYRDEER[] = INCGFX_U8("graphics/pokemon/wyrdeer/icon.png", ".4bpp");
const u32 gMonFrontPic_KLEAVOR[] = INCGFX_U32("graphics/pokemon/kleavor/front.png", ".4bpp.lz");
const u32 gMonBackPic_KLEAVOR[] = INCGFX_U32("graphics/pokemon/kleavor/back.png", ".4bpp.lz");
const u32 gMonPalette_KLEAVOR[] = INCGFX_U32("graphics/pokemon/kleavor/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KLEAVOR[] = INCGFX_U32("graphics/pokemon/kleavor/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KLEAVOR[] = INCGFX_U8("graphics/pokemon/kleavor/icon.png", ".4bpp");
const u32 gMonFrontPic_URSALUNA[] = INCGFX_U32("graphics/pokemon/ursaluna/front.png", ".4bpp.lz");
const u32 gMonBackPic_URSALUNA[] = INCGFX_U32("graphics/pokemon/ursaluna/back.png", ".4bpp.lz");
const u32 gMonPalette_URSALUNA[] = INCGFX_U32("graphics/pokemon/ursaluna/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_URSALUNA[] = INCGFX_U32("graphics/pokemon/ursaluna/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_URSALUNA[] = INCGFX_U8("graphics/pokemon/ursaluna/icon.png", ".4bpp");
const u32 gMonFrontPic_BASCULEGION[] = INCGFX_U32("graphics/pokemon/basculegion/front.png", ".4bpp.lz");
const u32 gMonBackPic_BASCULEGION[] = INCGFX_U32("graphics/pokemon/basculegion/back.png", ".4bpp.lz");
const u32 gMonPalette_BASCULEGION[] = INCGFX_U32("graphics/pokemon/basculegion/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BASCULEGION[] = INCGFX_U32("graphics/pokemon/basculegion/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BASCULEGION[] = INCGFX_U8("graphics/pokemon/basculegion/icon.png", ".4bpp");
const u32 gMonFrontPic_SNEASLER[] = INCGFX_U32("graphics/pokemon/sneasler/front.png", ".4bpp.lz");
const u32 gMonBackPic_SNEASLER[] = INCGFX_U32("graphics/pokemon/sneasler/back.png", ".4bpp.lz");
const u32 gMonPalette_SNEASLER[] = INCGFX_U32("graphics/pokemon/sneasler/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SNEASLER[] = INCGFX_U32("graphics/pokemon/sneasler/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SNEASLER[] = INCGFX_U8("graphics/pokemon/sneasler/icon.png", ".4bpp");
const u32 gMonFrontPic_OVERQWIL[] = INCGFX_U32("graphics/pokemon/overqwil/front.png", ".4bpp.lz");
const u32 gMonBackPic_OVERQWIL[] = INCGFX_U32("graphics/pokemon/overqwil/back.png", ".4bpp.lz");
const u32 gMonPalette_OVERQWIL[] = INCGFX_U32("graphics/pokemon/overqwil/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_OVERQWIL[] = INCGFX_U32("graphics/pokemon/overqwil/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_OVERQWIL[] = INCGFX_U8("graphics/pokemon/overqwil/icon.png", ".4bpp");
const u32 gMonFrontPic_ENAMORUS[] = INCGFX_U32("graphics/pokemon/enamorus/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_ENAMORUS[] = INCGFX_U32("graphics/pokemon/enamorus/back.png", ".4bpp.lz");
const u32 gMonPalette_ENAMORUS[] = INCGFX_U32("graphics/pokemon/enamorus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ENAMORUS[] = INCGFX_U32("graphics/pokemon/enamorus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ENAMORUS[] = INCGFX_U8("graphics/pokemon/enamorus/icon.png", ".4bpp");
const u32 gMonFrontPic_SPRIGATITO[] = INCGFX_U32("graphics/pokemon/sprigatito/front.png", ".4bpp.lz");
const u32 gMonBackPic_SPRIGATITO[] = INCGFX_U32("graphics/pokemon/sprigatito/back.png", ".4bpp.lz");
const u32 gMonPalette_SPRIGATITO[] = INCGFX_U32("graphics/pokemon/sprigatito/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SPRIGATITO[] = INCGFX_U32("graphics/pokemon/sprigatito/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SPRIGATITO[] = INCGFX_U8("graphics/pokemon/sprigatito/icon.png", ".4bpp");
const u32 gMonFrontPic_FLORAGATO[] = INCGFX_U32("graphics/pokemon/floragato/front.png", ".4bpp.lz");
const u32 gMonBackPic_FLORAGATO[] = INCGFX_U32("graphics/pokemon/floragato/back.png", ".4bpp.lz");
const u32 gMonPalette_FLORAGATO[] = INCGFX_U32("graphics/pokemon/floragato/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLORAGATO[] = INCGFX_U32("graphics/pokemon/floragato/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLORAGATO[] = INCGFX_U8("graphics/pokemon/floragato/icon.png", ".4bpp");
const u32 gMonFrontPic_MEOWSCARADA[] = INCGFX_U32("graphics/pokemon/meowscarada/front.png", ".4bpp.lz");
const u32 gMonBackPic_MEOWSCARADA[] = INCGFX_U32("graphics/pokemon/meowscarada/back.png", ".4bpp.lz");
const u32 gMonPalette_MEOWSCARADA[] = INCGFX_U32("graphics/pokemon/meowscarada/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MEOWSCARADA[] = INCGFX_U32("graphics/pokemon/meowscarada/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MEOWSCARADA[] = INCGFX_U8("graphics/pokemon/meowscarada/icon.png", ".4bpp");
const u32 gMonFrontPic_FUECOCO[] = INCGFX_U32("graphics/pokemon/fuecoco/front.png", ".4bpp.lz");
const u32 gMonBackPic_FUECOCO[] = INCGFX_U32("graphics/pokemon/fuecoco/back.png", ".4bpp.lz");
const u32 gMonPalette_FUECOCO[] = INCGFX_U32("graphics/pokemon/fuecoco/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FUECOCO[] = INCGFX_U32("graphics/pokemon/fuecoco/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FUECOCO[] = INCGFX_U8("graphics/pokemon/fuecoco/icon.png", ".4bpp");
const u32 gMonFrontPic_CROCALOR[] = INCGFX_U32("graphics/pokemon/crocalor/front.png", ".4bpp.lz");
const u32 gMonBackPic_CROCALOR[] = INCGFX_U32("graphics/pokemon/crocalor/back.png", ".4bpp.lz");
const u32 gMonPalette_CROCALOR[] = INCGFX_U32("graphics/pokemon/crocalor/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CROCALOR[] = INCGFX_U32("graphics/pokemon/crocalor/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CROCALOR[] = INCGFX_U8("graphics/pokemon/crocalor/icon.png", ".4bpp");
const u32 gMonFrontPic_SKELEDIRGE[] = INCGFX_U32("graphics/pokemon/skeledirge/front.png", ".4bpp.lz");
const u32 gMonBackPic_SKELEDIRGE[] = INCGFX_U32("graphics/pokemon/skeledirge/back.png", ".4bpp.lz");
const u32 gMonPalette_SKELEDIRGE[] = INCGFX_U32("graphics/pokemon/skeledirge/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SKELEDIRGE[] = INCGFX_U32("graphics/pokemon/skeledirge/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SKELEDIRGE[] = INCGFX_U8("graphics/pokemon/skeledirge/icon.png", ".4bpp");
const u32 gMonFrontPic_QUAXLY[] = INCGFX_U32("graphics/pokemon/quaxly/front.png", ".4bpp.lz");
const u32 gMonBackPic_QUAXLY[] = INCGFX_U32("graphics/pokemon/quaxly/back.png", ".4bpp.lz");
const u32 gMonPalette_QUAXLY[] = INCGFX_U32("graphics/pokemon/quaxly/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_QUAXLY[] = INCGFX_U32("graphics/pokemon/quaxly/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_QUAXLY[] = INCGFX_U8("graphics/pokemon/quaxly/icon.png", ".4bpp");
const u32 gMonFrontPic_QUAXWELL[] = INCGFX_U32("graphics/pokemon/quaxwell/front.png", ".4bpp.lz");
const u32 gMonBackPic_QUAXWELL[] = INCGFX_U32("graphics/pokemon/quaxwell/back.png", ".4bpp.lz");
const u32 gMonPalette_QUAXWELL[] = INCGFX_U32("graphics/pokemon/quaxwell/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_QUAXWELL[] = INCGFX_U32("graphics/pokemon/quaxwell/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_QUAXWELL[] = INCGFX_U8("graphics/pokemon/quaxwell/icon.png", ".4bpp");
const u32 gMonFrontPic_QUAQUAVAL[] = INCGFX_U32("graphics/pokemon/quaquaval/front.png", ".4bpp.lz");
const u32 gMonBackPic_QUAQUAVAL[] = INCGFX_U32("graphics/pokemon/quaquaval/back.png", ".4bpp.lz");
const u32 gMonPalette_QUAQUAVAL[] = INCGFX_U32("graphics/pokemon/quaquaval/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_QUAQUAVAL[] = INCGFX_U32("graphics/pokemon/quaquaval/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_QUAQUAVAL[] = INCGFX_U8("graphics/pokemon/quaquaval/icon.png", ".4bpp");
const u32 gMonFrontPic_LECHONK[] = INCGFX_U32("graphics/pokemon/lechonk/front.png", ".4bpp.lz");
const u32 gMonBackPic_LECHONK[] = INCGFX_U32("graphics/pokemon/lechonk/back.png", ".4bpp.lz");
const u32 gMonPalette_LECHONK[] = INCGFX_U32("graphics/pokemon/lechonk/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LECHONK[] = INCGFX_U32("graphics/pokemon/lechonk/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LECHONK[] = INCGFX_U8("graphics/pokemon/lechonk/icon.png", ".4bpp");
const u32 gMonFrontPic_OINKOLOGNE[] = INCGFX_U32("graphics/pokemon/oinkologne/front.png", ".4bpp.lz");
const u32 gMonBackPic_OINKOLOGNE[] = INCGFX_U32("graphics/pokemon/oinkologne/back.png", ".4bpp.lz");
const u32 gMonPalette_OINKOLOGNE[] = INCGFX_U32("graphics/pokemon/oinkologne/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_OINKOLOGNE[] = INCGFX_U32("graphics/pokemon/oinkologne/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_OINKOLOGNE[] = INCGFX_U8("graphics/pokemon/oinkologne/icon.png", ".4bpp");
const u32 gMonFrontPic_TAROUNTULA[] = INCGFX_U32("graphics/pokemon/tarountula/front.png", ".4bpp.lz");
const u32 gMonBackPic_TAROUNTULA[] = INCGFX_U32("graphics/pokemon/tarountula/back.png", ".4bpp.lz");
const u32 gMonPalette_TAROUNTULA[] = INCGFX_U32("graphics/pokemon/tarountula/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TAROUNTULA[] = INCGFX_U32("graphics/pokemon/tarountula/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TAROUNTULA[] = INCGFX_U8("graphics/pokemon/tarountula/icon.png", ".4bpp");
const u32 gMonFrontPic_SPIDOPS[] = INCGFX_U32("graphics/pokemon/spidops/front.png", ".4bpp.lz");
const u32 gMonBackPic_SPIDOPS[] = INCGFX_U32("graphics/pokemon/spidops/back.png", ".4bpp.lz");
const u32 gMonPalette_SPIDOPS[] = INCGFX_U32("graphics/pokemon/spidops/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SPIDOPS[] = INCGFX_U32("graphics/pokemon/spidops/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SPIDOPS[] = INCGFX_U8("graphics/pokemon/spidops/icon.png", ".4bpp");
const u32 gMonFrontPic_NYMBLE[] = INCGFX_U32("graphics/pokemon/nymble/front.png", ".4bpp.lz");
const u32 gMonBackPic_NYMBLE[] = INCGFX_U32("graphics/pokemon/nymble/back.png", ".4bpp.lz");
const u32 gMonPalette_NYMBLE[] = INCGFX_U32("graphics/pokemon/nymble/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_NYMBLE[] = INCGFX_U32("graphics/pokemon/nymble/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_NYMBLE[] = INCGFX_U8("graphics/pokemon/nymble/icon.png", ".4bpp");
const u32 gMonFrontPic_LOKIX[] = INCGFX_U32("graphics/pokemon/lokix/front.png", ".4bpp.lz");
const u32 gMonBackPic_LOKIX[] = INCGFX_U32("graphics/pokemon/lokix/back.png", ".4bpp.lz");
const u32 gMonPalette_LOKIX[] = INCGFX_U32("graphics/pokemon/lokix/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_LOKIX[] = INCGFX_U32("graphics/pokemon/lokix/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_LOKIX[] = INCGFX_U8("graphics/pokemon/lokix/icon.png", ".4bpp");
const u32 gMonFrontPic_PAWMI[] = INCGFX_U32("graphics/pokemon/pawmi/front.png", ".4bpp.lz");
const u32 gMonBackPic_PAWMI[] = INCGFX_U32("graphics/pokemon/pawmi/back.png", ".4bpp.lz");
const u32 gMonPalette_PAWMI[] = INCGFX_U32("graphics/pokemon/pawmi/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PAWMI[] = INCGFX_U32("graphics/pokemon/pawmi/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PAWMI[] = INCGFX_U8("graphics/pokemon/pawmi/icon.png", ".4bpp");
const u32 gMonFrontPic_PAWMO[] = INCGFX_U32("graphics/pokemon/pawmo/front.png", ".4bpp.lz");
const u32 gMonBackPic_PAWMO[] = INCGFX_U32("graphics/pokemon/pawmo/back.png", ".4bpp.lz");
const u32 gMonPalette_PAWMO[] = INCGFX_U32("graphics/pokemon/pawmo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PAWMO[] = INCGFX_U32("graphics/pokemon/pawmo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PAWMO[] = INCGFX_U8("graphics/pokemon/pawmo/icon.png", ".4bpp");
const u32 gMonFrontPic_PAWMOT[] = INCGFX_U32("graphics/pokemon/pawmot/front.png", ".4bpp.lz");
const u32 gMonBackPic_PAWMOT[] = INCGFX_U32("graphics/pokemon/pawmot/back.png", ".4bpp.lz");
const u32 gMonPalette_PAWMOT[] = INCGFX_U32("graphics/pokemon/pawmot/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PAWMOT[] = INCGFX_U32("graphics/pokemon/pawmot/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PAWMOT[] = INCGFX_U8("graphics/pokemon/pawmot/icon.png", ".4bpp");
const u32 gMonFrontPic_TANDEMAUS[] = INCGFX_U32("graphics/pokemon/tandemaus/front.png", ".4bpp.lz");
const u32 gMonBackPic_TANDEMAUS[] = INCGFX_U32("graphics/pokemon/tandemaus/back.png", ".4bpp.lz");
const u32 gMonPalette_TANDEMAUS[] = INCGFX_U32("graphics/pokemon/tandemaus/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TANDEMAUS[] = INCGFX_U32("graphics/pokemon/tandemaus/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TANDEMAUS[] = INCGFX_U8("graphics/pokemon/tandemaus/icon.png", ".4bpp");
const u32 gMonFrontPic_MAUSHOLD[] = INCGFX_U32("graphics/pokemon/maushold/front.png", ".4bpp.lz");
const u32 gMonBackPic_MAUSHOLD[] = INCGFX_U32("graphics/pokemon/maushold/back.png", ".4bpp.lz");
const u32 gMonPalette_MAUSHOLD[] = INCGFX_U32("graphics/pokemon/maushold/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MAUSHOLD[] = INCGFX_U32("graphics/pokemon/maushold/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MAUSHOLD[] = INCGFX_U8("graphics/pokemon/maushold/icon.png", ".4bpp");
const u32 gMonFrontPic_FIDOUGH[] = INCGFX_U32("graphics/pokemon/fidough/front.png", ".4bpp.lz");
const u32 gMonBackPic_FIDOUGH[] = INCGFX_U32("graphics/pokemon/fidough/back.png", ".4bpp.lz");
const u32 gMonPalette_FIDOUGH[] = INCGFX_U32("graphics/pokemon/fidough/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FIDOUGH[] = INCGFX_U32("graphics/pokemon/fidough/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FIDOUGH[] = INCGFX_U8("graphics/pokemon/fidough/icon.png", ".4bpp");
const u32 gMonFrontPic_DACHSBUN[] = INCGFX_U32("graphics/pokemon/dachsbun/front.png", ".4bpp.lz");
const u32 gMonBackPic_DACHSBUN[] = INCGFX_U32("graphics/pokemon/dachsbun/back.png", ".4bpp.lz");
const u32 gMonPalette_DACHSBUN[] = INCGFX_U32("graphics/pokemon/dachsbun/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DACHSBUN[] = INCGFX_U32("graphics/pokemon/dachsbun/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DACHSBUN[] = INCGFX_U8("graphics/pokemon/dachsbun/icon.png", ".4bpp");
const u32 gMonFrontPic_SMOLIV[] = INCGFX_U32("graphics/pokemon/smoliv/front.png", ".4bpp.lz");
const u32 gMonBackPic_SMOLIV[] = INCGFX_U32("graphics/pokemon/smoliv/back.png", ".4bpp.lz");
const u32 gMonPalette_SMOLIV[] = INCGFX_U32("graphics/pokemon/smoliv/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SMOLIV[] = INCGFX_U32("graphics/pokemon/smoliv/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SMOLIV[] = INCGFX_U8("graphics/pokemon/smoliv/icon.png", ".4bpp");
const u32 gMonFrontPic_DOLLIV[] = INCGFX_U32("graphics/pokemon/dolliv/front.png", ".4bpp.lz");
const u32 gMonBackPic_DOLLIV[] = INCGFX_U32("graphics/pokemon/dolliv/back.png", ".4bpp.lz");
const u32 gMonPalette_DOLLIV[] = INCGFX_U32("graphics/pokemon/dolliv/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DOLLIV[] = INCGFX_U32("graphics/pokemon/dolliv/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DOLLIV[] = INCGFX_U8("graphics/pokemon/dolliv/icon.png", ".4bpp");
const u32 gMonFrontPic_ARBOLIVA[] = INCGFX_U32("graphics/pokemon/arboliva/front.png", ".4bpp.lz");
const u32 gMonBackPic_ARBOLIVA[] = INCGFX_U32("graphics/pokemon/arboliva/back.png", ".4bpp.lz");
const u32 gMonPalette_ARBOLIVA[] = INCGFX_U32("graphics/pokemon/arboliva/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARBOLIVA[] = INCGFX_U32("graphics/pokemon/arboliva/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARBOLIVA[] = INCGFX_U8("graphics/pokemon/arboliva/icon.png", ".4bpp");
const u32 gMonFrontPic_SQUAWKABILLY[] = INCGFX_U32("graphics/pokemon/squawkabilly/front.png", ".4bpp.lz");
const u32 gMonBackPic_SQUAWKABILLY[] = INCGFX_U32("graphics/pokemon/squawkabilly/back.png", ".4bpp.lz");
const u32 gMonPalette_SQUAWKABILLY[] = INCGFX_U32("graphics/pokemon/squawkabilly/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SQUAWKABILLY[] = INCGFX_U32("graphics/pokemon/squawkabilly/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SQUAWKABILLY[] = INCGFX_U8("graphics/pokemon/squawkabilly/icon.png", ".4bpp");
const u32 gMonFrontPic_NACLI[] = INCGFX_U32("graphics/pokemon/nacli/front.png", ".4bpp.lz");
const u32 gMonBackPic_NACLI[] = INCGFX_U32("graphics/pokemon/nacli/back.png", ".4bpp.lz");
const u32 gMonPalette_NACLI[] = INCGFX_U32("graphics/pokemon/nacli/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_NACLI[] = INCGFX_U32("graphics/pokemon/nacli/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_NACLI[] = INCGFX_U8("graphics/pokemon/nacli/icon.png", ".4bpp");
const u32 gMonFrontPic_NACLSTACK[] = INCGFX_U32("graphics/pokemon/naclstack/front.png", ".4bpp.lz");
const u32 gMonBackPic_NACLSTACK[] = INCGFX_U32("graphics/pokemon/naclstack/back.png", ".4bpp.lz");
const u32 gMonPalette_NACLSTACK[] = INCGFX_U32("graphics/pokemon/naclstack/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_NACLSTACK[] = INCGFX_U32("graphics/pokemon/naclstack/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_NACLSTACK[] = INCGFX_U8("graphics/pokemon/naclstack/icon.png", ".4bpp");
const u32 gMonFrontPic_GARGANACL[] = INCGFX_U32("graphics/pokemon/garganacl/front.png", ".4bpp.lz");
const u32 gMonBackPic_GARGANACL[] = INCGFX_U32("graphics/pokemon/garganacl/back.png", ".4bpp.lz");
const u32 gMonPalette_GARGANACL[] = INCGFX_U32("graphics/pokemon/garganacl/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GARGANACL[] = INCGFX_U32("graphics/pokemon/garganacl/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GARGANACL[] = INCGFX_U8("graphics/pokemon/garganacl/icon.png", ".4bpp");
const u32 gMonFrontPic_CHARCADET[] = INCGFX_U32("graphics/pokemon/charcadet/front.png", ".4bpp.lz");
const u32 gMonBackPic_CHARCADET[] = INCGFX_U32("graphics/pokemon/charcadet/back.png", ".4bpp.lz");
const u32 gMonPalette_CHARCADET[] = INCGFX_U32("graphics/pokemon/charcadet/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHARCADET[] = INCGFX_U32("graphics/pokemon/charcadet/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHARCADET[] = INCGFX_U8("graphics/pokemon/charcadet/icon.png", ".4bpp");
const u32 gMonFrontPic_ARMAROUGE[] = INCGFX_U32("graphics/pokemon/armarouge/front.png", ".4bpp.lz");
const u32 gMonBackPic_ARMAROUGE[] = INCGFX_U32("graphics/pokemon/armarouge/back.png", ".4bpp.lz");
const u32 gMonPalette_ARMAROUGE[] = INCGFX_U32("graphics/pokemon/armarouge/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARMAROUGE[] = INCGFX_U32("graphics/pokemon/armarouge/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARMAROUGE[] = INCGFX_U8("graphics/pokemon/armarouge/icon.png", ".4bpp");
const u32 gMonFrontPic_CERULEDGE[] = INCGFX_U32("graphics/pokemon/ceruledge/front.png", ".4bpp.lz");
const u32 gMonBackPic_CERULEDGE[] = INCGFX_U32("graphics/pokemon/ceruledge/back.png", ".4bpp.lz");
const u32 gMonPalette_CERULEDGE[] = INCGFX_U32("graphics/pokemon/ceruledge/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CERULEDGE[] = INCGFX_U32("graphics/pokemon/ceruledge/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CERULEDGE[] = INCGFX_U8("graphics/pokemon/ceruledge/icon.png", ".4bpp");
const u32 gMonFrontPic_TADBULB[] = INCGFX_U32("graphics/pokemon/tadbulb/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_TADBULB[] = INCGFX_U32("graphics/pokemon/tadbulb/back.png", ".4bpp.lz");
const u32 gMonPalette_TADBULB[] = INCGFX_U32("graphics/pokemon/tadbulb/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TADBULB[] = INCGFX_U32("graphics/pokemon/tadbulb/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TADBULB[] = INCGFX_U8("graphics/pokemon/tadbulb/icon.png", ".4bpp");
const u32 gMonFrontPic_BELLIBOLT[] = INCGFX_U32("graphics/pokemon/bellibolt/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_BELLIBOLT[] = INCGFX_U32("graphics/pokemon/bellibolt/back.png", ".4bpp.lz");
const u32 gMonPalette_BELLIBOLT[] = INCGFX_U32("graphics/pokemon/bellibolt/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BELLIBOLT[] = INCGFX_U32("graphics/pokemon/bellibolt/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BELLIBOLT[] = INCGFX_U8("graphics/pokemon/bellibolt/icon.png", ".4bpp");
const u32 gMonFrontPic_WATTREL[] = INCGFX_U32("graphics/pokemon/wattrel/front.png", ".4bpp.lz");
const u32 gMonBackPic_WATTREL[] = INCGFX_U32("graphics/pokemon/wattrel/back.png", ".4bpp.lz");
const u32 gMonPalette_WATTREL[] = INCGFX_U32("graphics/pokemon/wattrel/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WATTREL[] = INCGFX_U32("graphics/pokemon/wattrel/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WATTREL[] = INCGFX_U8("graphics/pokemon/wattrel/icon.png", ".4bpp");
const u32 gMonFrontPic_KILOWATTREL[] = INCGFX_U32("graphics/pokemon/kilowattrel/front.png", ".4bpp.lz");
const u32 gMonBackPic_KILOWATTREL[] = INCGFX_U32("graphics/pokemon/kilowattrel/back.png", ".4bpp.lz");
const u32 gMonPalette_KILOWATTREL[] = INCGFX_U32("graphics/pokemon/kilowattrel/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KILOWATTREL[] = INCGFX_U32("graphics/pokemon/kilowattrel/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KILOWATTREL[] = INCGFX_U8("graphics/pokemon/kilowattrel/icon.png", ".4bpp");
const u32 gMonFrontPic_MASCHIFF[] = INCGFX_U32("graphics/pokemon/maschiff/front.png", ".4bpp.lz");
const u32 gMonBackPic_MASCHIFF[] = INCGFX_U32("graphics/pokemon/maschiff/back.png", ".4bpp.lz");
const u32 gMonPalette_MASCHIFF[] = INCGFX_U32("graphics/pokemon/maschiff/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MASCHIFF[] = INCGFX_U32("graphics/pokemon/maschiff/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MASCHIFF[] = INCGFX_U8("graphics/pokemon/maschiff/icon.png", ".4bpp");
const u32 gMonFrontPic_MABOSSTIFF[] = INCGFX_U32("graphics/pokemon/mabosstiff/front.png", ".4bpp.lz");
const u32 gMonBackPic_MABOSSTIFF[] = INCGFX_U32("graphics/pokemon/mabosstiff/back.png", ".4bpp.lz");
const u32 gMonPalette_MABOSSTIFF[] = INCGFX_U32("graphics/pokemon/mabosstiff/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MABOSSTIFF[] = INCGFX_U32("graphics/pokemon/mabosstiff/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MABOSSTIFF[] = INCGFX_U8("graphics/pokemon/mabosstiff/icon.png", ".4bpp");
const u32 gMonFrontPic_SHROODLE[] = INCGFX_U32("graphics/pokemon/shroodle/front.png", ".4bpp.lz");
const u32 gMonBackPic_SHROODLE[] = INCGFX_U32("graphics/pokemon/shroodle/back.png", ".4bpp.lz");
const u32 gMonPalette_SHROODLE[] = INCGFX_U32("graphics/pokemon/shroodle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SHROODLE[] = INCGFX_U32("graphics/pokemon/shroodle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SHROODLE[] = INCGFX_U8("graphics/pokemon/shroodle/icon.png", ".4bpp");
const u32 gMonFrontPic_GRAFAIAI[] = INCGFX_U32("graphics/pokemon/grafaiai/front.png", ".4bpp.lz");
const u32 gMonBackPic_GRAFAIAI[] = INCGFX_U32("graphics/pokemon/grafaiai/back.png", ".4bpp.lz");
const u32 gMonPalette_GRAFAIAI[] = INCGFX_U32("graphics/pokemon/grafaiai/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GRAFAIAI[] = INCGFX_U32("graphics/pokemon/grafaiai/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GRAFAIAI[] = INCGFX_U8("graphics/pokemon/grafaiai/icon.png", ".4bpp");
const u32 gMonFrontPic_BRAMBLIN[] = INCGFX_U32("graphics/pokemon/bramblin/front.png", ".4bpp.lz");
const u32 gMonBackPic_BRAMBLIN[] = INCGFX_U32("graphics/pokemon/bramblin/back.png", ".4bpp.lz");
const u32 gMonPalette_BRAMBLIN[] = INCGFX_U32("graphics/pokemon/bramblin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BRAMBLIN[] = INCGFX_U32("graphics/pokemon/bramblin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BRAMBLIN[] = INCGFX_U8("graphics/pokemon/bramblin/icon.png", ".4bpp");
const u32 gMonFrontPic_BRAMBLEGHAST[] = INCGFX_U32("graphics/pokemon/brambleghast/front.png", ".4bpp.lz");
const u32 gMonBackPic_BRAMBLEGHAST[] = INCGFX_U32("graphics/pokemon/brambleghast/back.png", ".4bpp.lz");
const u32 gMonPalette_BRAMBLEGHAST[] = INCGFX_U32("graphics/pokemon/brambleghast/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BRAMBLEGHAST[] = INCGFX_U32("graphics/pokemon/brambleghast/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BRAMBLEGHAST[] = INCGFX_U8("graphics/pokemon/brambleghast/icon.png", ".4bpp");
const u32 gMonFrontPic_TOEDSCOOL[] = INCGFX_U32("graphics/pokemon/toedscool/front.png", ".4bpp.lz");
const u32 gMonBackPic_TOEDSCOOL[] = INCGFX_U32("graphics/pokemon/toedscool/back.png", ".4bpp.lz");
const u32 gMonPalette_TOEDSCOOL[] = INCGFX_U32("graphics/pokemon/toedscool/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TOEDSCOOL[] = INCGFX_U32("graphics/pokemon/toedscool/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TOEDSCOOL[] = INCGFX_U8("graphics/pokemon/toedscool/icon.png", ".4bpp");
const u32 gMonFrontPic_TOEDSCRUEL[] = INCGFX_U32("graphics/pokemon/toedscruel/front.png", ".4bpp.lz");
const u32 gMonBackPic_TOEDSCRUEL[] = INCGFX_U32("graphics/pokemon/toedscruel/back.png", ".4bpp.lz");
const u32 gMonPalette_TOEDSCRUEL[] = INCGFX_U32("graphics/pokemon/toedscruel/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TOEDSCRUEL[] = INCGFX_U32("graphics/pokemon/toedscruel/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TOEDSCRUEL[] = INCGFX_U8("graphics/pokemon/toedscruel/icon.png", ".4bpp");
const u32 gMonFrontPic_KLAWF[] = INCGFX_U32("graphics/pokemon/klawf/front.png", ".4bpp.lz");
const u32 gMonBackPic_KLAWF[] = INCGFX_U32("graphics/pokemon/klawf/back.png", ".4bpp.lz");
const u32 gMonPalette_KLAWF[] = INCGFX_U32("graphics/pokemon/klawf/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KLAWF[] = INCGFX_U32("graphics/pokemon/klawf/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KLAWF[] = INCGFX_U8("graphics/pokemon/klawf/icon.png", ".4bpp");
const u32 gMonFrontPic_CAPSAKID[] = INCGFX_U32("graphics/pokemon/capsakid/front.png", ".4bpp.lz");
const u32 gMonBackPic_CAPSAKID[] = INCGFX_U32("graphics/pokemon/capsakid/back.png", ".4bpp.lz");
const u32 gMonPalette_CAPSAKID[] = INCGFX_U32("graphics/pokemon/capsakid/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CAPSAKID[] = INCGFX_U32("graphics/pokemon/capsakid/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CAPSAKID[] = INCGFX_U8("graphics/pokemon/capsakid/icon.png", ".4bpp");
const u32 gMonFrontPic_SCOVILLAIN[] = INCGFX_U32("graphics/pokemon/scovillain/front.png", ".4bpp.lz");
const u32 gMonBackPic_SCOVILLAIN[] = INCGFX_U32("graphics/pokemon/scovillain/back.png", ".4bpp.lz");
const u32 gMonPalette_SCOVILLAIN[] = INCGFX_U32("graphics/pokemon/scovillain/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SCOVILLAIN[] = INCGFX_U32("graphics/pokemon/scovillain/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SCOVILLAIN[] = INCGFX_U8("graphics/pokemon/scovillain/icon.png", ".4bpp");
const u32 gMonFrontPic_RELLOR[] = INCGFX_U32("graphics/pokemon/rellor/front.png", ".4bpp.lz");
const u32 gMonBackPic_RELLOR[] = INCGFX_U32("graphics/pokemon/rellor/back.png", ".4bpp.lz");
const u32 gMonPalette_RELLOR[] = INCGFX_U32("graphics/pokemon/rellor/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RELLOR[] = INCGFX_U32("graphics/pokemon/rellor/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RELLOR[] = INCGFX_U8("graphics/pokemon/rellor/icon.png", ".4bpp");
const u32 gMonFrontPic_RABSCA[] = INCGFX_U32("graphics/pokemon/rabsca/front.png", ".4bpp.lz");
const u32 gMonBackPic_RABSCA[] = INCGFX_U32("graphics/pokemon/rabsca/back.png", ".4bpp.lz");
const u32 gMonPalette_RABSCA[] = INCGFX_U32("graphics/pokemon/rabsca/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RABSCA[] = INCGFX_U32("graphics/pokemon/rabsca/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RABSCA[] = INCGFX_U8("graphics/pokemon/rabsca/icon.png", ".4bpp");
const u32 gMonFrontPic_FLITTLE[] = INCGFX_U32("graphics/pokemon/flittle/front.png", ".4bpp.lz");
const u32 gMonBackPic_FLITTLE[] = INCGFX_U32("graphics/pokemon/flittle/back.png", ".4bpp.lz");
const u32 gMonPalette_FLITTLE[] = INCGFX_U32("graphics/pokemon/flittle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLITTLE[] = INCGFX_U32("graphics/pokemon/flittle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLITTLE[] = INCGFX_U8("graphics/pokemon/flittle/icon.png", ".4bpp");
const u32 gMonFrontPic_ESPATHRA[] = INCGFX_U32("graphics/pokemon/espathra/front.png", ".4bpp.lz");
const u32 gMonBackPic_ESPATHRA[] = INCGFX_U32("graphics/pokemon/espathra/back.png", ".4bpp.lz");
const u32 gMonPalette_ESPATHRA[] = INCGFX_U32("graphics/pokemon/espathra/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ESPATHRA[] = INCGFX_U32("graphics/pokemon/espathra/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ESPATHRA[] = INCGFX_U8("graphics/pokemon/espathra/icon.png", ".4bpp");
const u32 gMonFrontPic_TINKATINK[] = INCGFX_U32("graphics/pokemon/tinkatink/front.png", ".4bpp.lz");
const u32 gMonBackPic_TINKATINK[] = INCGFX_U32("graphics/pokemon/tinkatink/back.png", ".4bpp.lz");
const u32 gMonPalette_TINKATINK[] = INCGFX_U32("graphics/pokemon/tinkatink/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TINKATINK[] = INCGFX_U32("graphics/pokemon/tinkatink/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TINKATINK[] = INCGFX_U8("graphics/pokemon/tinkatink/icon.png", ".4bpp");
const u32 gMonFrontPic_TINKATUFF[] = INCGFX_U32("graphics/pokemon/tinkatuff/front.png", ".4bpp.lz");
const u32 gMonBackPic_TINKATUFF[] = INCGFX_U32("graphics/pokemon/tinkatuff/back.png", ".4bpp.lz");
const u32 gMonPalette_TINKATUFF[] = INCGFX_U32("graphics/pokemon/tinkatuff/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TINKATUFF[] = INCGFX_U32("graphics/pokemon/tinkatuff/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TINKATUFF[] = INCGFX_U8("graphics/pokemon/tinkatuff/icon.png", ".4bpp");
const u32 gMonFrontPic_TINKATON[] = INCGFX_U32("graphics/pokemon/tinkaton/front.png", ".4bpp.lz");
const u32 gMonBackPic_TINKATON[] = INCGFX_U32("graphics/pokemon/tinkaton/back.png", ".4bpp.lz");
const u32 gMonPalette_TINKATON[] = INCGFX_U32("graphics/pokemon/tinkaton/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TINKATON[] = INCGFX_U32("graphics/pokemon/tinkaton/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TINKATON[] = INCGFX_U8("graphics/pokemon/tinkaton/icon.png", ".4bpp");
const u32 gMonFrontPic_WIGLETT[] = INCGFX_U32("graphics/pokemon/wiglett/front.png", ".4bpp.lz");
const u32 gMonBackPic_WIGLETT[] = INCGFX_U32("graphics/pokemon/wiglett/back.png", ".4bpp.lz");
const u32 gMonPalette_WIGLETT[] = INCGFX_U32("graphics/pokemon/wiglett/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WIGLETT[] = INCGFX_U32("graphics/pokemon/wiglett/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WIGLETT[] = INCGFX_U8("graphics/pokemon/wiglett/icon.png", ".4bpp");
const u32 gMonFrontPic_WUGTRIO[] = INCGFX_U32("graphics/pokemon/wugtrio/front.png", ".4bpp.lz");
const u32 gMonBackPic_WUGTRIO[] = INCGFX_U32("graphics/pokemon/wugtrio/back.png", ".4bpp.lz");
const u32 gMonPalette_WUGTRIO[] = INCGFX_U32("graphics/pokemon/wugtrio/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WUGTRIO[] = INCGFX_U32("graphics/pokemon/wugtrio/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WUGTRIO[] = INCGFX_U8("graphics/pokemon/wugtrio/icon.png", ".4bpp");
const u32 gMonFrontPic_BOMBIRDIER[] = INCGFX_U32("graphics/pokemon/bombirdier/front.png", ".4bpp.lz");
const u32 gMonBackPic_BOMBIRDIER[] = INCGFX_U32("graphics/pokemon/bombirdier/back.png", ".4bpp.lz");
const u32 gMonPalette_BOMBIRDIER[] = INCGFX_U32("graphics/pokemon/bombirdier/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BOMBIRDIER[] = INCGFX_U32("graphics/pokemon/bombirdier/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BOMBIRDIER[] = INCGFX_U8("graphics/pokemon/bombirdier/icon.png", ".4bpp");
const u32 gMonFrontPic_FINIZEN[] = INCGFX_U32("graphics/pokemon/finizen/front.png", ".4bpp.lz");
const u32 gMonBackPic_FINIZEN[] = INCGFX_U32("graphics/pokemon/finizen/back.png", ".4bpp.lz");
const u32 gMonPalette_FINIZEN[] = INCGFX_U32("graphics/pokemon/finizen/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FINIZEN[] = INCGFX_U32("graphics/pokemon/finizen/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FINIZEN[] = INCGFX_U8("graphics/pokemon/finizen/icon.png", ".4bpp");
const u32 gMonFrontPic_PALAFIN[] = INCGFX_U32("graphics/pokemon/palafin/front.png", ".4bpp.lz");
const u32 gMonBackPic_PALAFIN[] = INCGFX_U32("graphics/pokemon/palafin/back.png", ".4bpp.lz");
const u32 gMonPalette_PALAFIN[] = INCGFX_U32("graphics/pokemon/palafin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PALAFIN[] = INCGFX_U32("graphics/pokemon/palafin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PALAFIN[] = INCGFX_U8("graphics/pokemon/palafin/icon.png", ".4bpp");
const u32 gMonFrontPic_VAROOM[] = INCGFX_U32("graphics/pokemon/varoom/front.png", ".4bpp.lz");
const u32 gMonBackPic_VAROOM[] = INCGFX_U32("graphics/pokemon/varoom/back.png", ".4bpp.lz");
const u32 gMonPalette_VAROOM[] = INCGFX_U32("graphics/pokemon/varoom/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VAROOM[] = INCGFX_U32("graphics/pokemon/varoom/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VAROOM[] = INCGFX_U8("graphics/pokemon/varoom/icon.png", ".4bpp");
const u32 gMonFrontPic_REVAVROOM[] = INCGFX_U32("graphics/pokemon/revavroom/front.png", ".4bpp.lz");
const u32 gMonBackPic_REVAVROOM[] = INCGFX_U32("graphics/pokemon/revavroom/back.png", ".4bpp.lz");
const u32 gMonPalette_REVAVROOM[] = INCGFX_U32("graphics/pokemon/revavroom/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_REVAVROOM[] = INCGFX_U32("graphics/pokemon/revavroom/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_REVAVROOM[] = INCGFX_U8("graphics/pokemon/revavroom/icon.png", ".4bpp");
const u32 gMonFrontPic_CYCLIZAR[] = INCGFX_U32("graphics/pokemon/cyclizar/front.png", ".4bpp.lz");
const u32 gMonBackPic_CYCLIZAR[] = INCGFX_U32("graphics/pokemon/cyclizar/back.png", ".4bpp.lz");
const u32 gMonPalette_CYCLIZAR[] = INCGFX_U32("graphics/pokemon/cyclizar/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CYCLIZAR[] = INCGFX_U32("graphics/pokemon/cyclizar/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CYCLIZAR[] = INCGFX_U8("graphics/pokemon/cyclizar/icon.png", ".4bpp");
const u32 gMonFrontPic_ORTHWORM[] = INCGFX_U32("graphics/pokemon/orthworm/front.png", ".4bpp.lz");
const u32 gMonBackPic_ORTHWORM[] = INCGFX_U32("graphics/pokemon/orthworm/back.png", ".4bpp.lz");
const u32 gMonPalette_ORTHWORM[] = INCGFX_U32("graphics/pokemon/orthworm/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ORTHWORM[] = INCGFX_U32("graphics/pokemon/orthworm/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ORTHWORM[] = INCGFX_U8("graphics/pokemon/orthworm/icon.png", ".4bpp");
const u32 gMonFrontPic_GLIMMET[] = INCGFX_U32("graphics/pokemon/glimmet/front.png", ".4bpp.lz");
const u32 gMonBackPic_GLIMMET[] = INCGFX_U32("graphics/pokemon/glimmet/back.png", ".4bpp.lz");
const u32 gMonPalette_GLIMMET[] = INCGFX_U32("graphics/pokemon/glimmet/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GLIMMET[] = INCGFX_U32("graphics/pokemon/glimmet/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GLIMMET[] = INCGFX_U8("graphics/pokemon/glimmet/icon.png", ".4bpp");
const u32 gMonFrontPic_GLIMMORA[] = INCGFX_U32("graphics/pokemon/glimmora/front.png", ".4bpp.lz");
const u32 gMonBackPic_GLIMMORA[] = INCGFX_U32("graphics/pokemon/glimmora/back.png", ".4bpp.lz");
const u32 gMonPalette_GLIMMORA[] = INCGFX_U32("graphics/pokemon/glimmora/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GLIMMORA[] = INCGFX_U32("graphics/pokemon/glimmora/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GLIMMORA[] = INCGFX_U8("graphics/pokemon/glimmora/icon.png", ".4bpp");
const u32 gMonFrontPic_GREAVARD[] = INCGFX_U32("graphics/pokemon/greavard/front.png", ".4bpp.lz");
const u32 gMonBackPic_GREAVARD[] = INCGFX_U32("graphics/pokemon/greavard/back.png", ".4bpp.lz");
const u32 gMonPalette_GREAVARD[] = INCGFX_U32("graphics/pokemon/greavard/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GREAVARD[] = INCGFX_U32("graphics/pokemon/greavard/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GREAVARD[] = INCGFX_U8("graphics/pokemon/greavard/icon.png", ".4bpp");
const u32 gMonFrontPic_HOUNDSTONE[] = INCGFX_U32("graphics/pokemon/houndstone/front.png", ".4bpp.lz");
const u32 gMonBackPic_HOUNDSTONE[] = INCGFX_U32("graphics/pokemon/houndstone/back.png", ".4bpp.lz");
const u32 gMonPalette_HOUNDSTONE[] = INCGFX_U32("graphics/pokemon/houndstone/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HOUNDSTONE[] = INCGFX_U32("graphics/pokemon/houndstone/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HOUNDSTONE[] = INCGFX_U8("graphics/pokemon/houndstone/icon.png", ".4bpp");
const u32 gMonFrontPic_FLAMIGO[] = INCGFX_U32("graphics/pokemon/flamigo/front.png", ".4bpp.lz");
const u32 gMonBackPic_FLAMIGO[] = INCGFX_U32("graphics/pokemon/flamigo/back.png", ".4bpp.lz");
const u32 gMonPalette_FLAMIGO[] = INCGFX_U32("graphics/pokemon/flamigo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLAMIGO[] = INCGFX_U32("graphics/pokemon/flamigo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLAMIGO[] = INCGFX_U8("graphics/pokemon/flamigo/icon.png", ".4bpp");
const u32 gMonFrontPic_CETODDLE[] = INCGFX_U32("graphics/pokemon/cetoddle/front.png", ".4bpp.lz");
const u32 gMonBackPic_CETODDLE[] = INCGFX_U32("graphics/pokemon/cetoddle/back.png", ".4bpp.lz");
const u32 gMonPalette_CETODDLE[] = INCGFX_U32("graphics/pokemon/cetoddle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CETODDLE[] = INCGFX_U32("graphics/pokemon/cetoddle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CETODDLE[] = INCGFX_U8("graphics/pokemon/cetoddle/icon.png", ".4bpp");
const u32 gMonFrontPic_CETITAN[] = INCGFX_U32("graphics/pokemon/cetitan/front.png", ".4bpp.lz");
const u32 gMonBackPic_CETITAN[] = INCGFX_U32("graphics/pokemon/cetitan/back.png", ".4bpp.lz");
const u32 gMonPalette_CETITAN[] = INCGFX_U32("graphics/pokemon/cetitan/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CETITAN[] = INCGFX_U32("graphics/pokemon/cetitan/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CETITAN[] = INCGFX_U8("graphics/pokemon/cetitan/icon.png", ".4bpp");
const u32 gMonFrontPic_VELUZA[] = INCGFX_U32("graphics/pokemon/veluza/front.png", ".4bpp.lz");
const u32 gMonBackPic_VELUZA[] = INCGFX_U32("graphics/pokemon/veluza/back.png", ".4bpp.lz");
const u32 gMonPalette_VELUZA[] = INCGFX_U32("graphics/pokemon/veluza/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_VELUZA[] = INCGFX_U32("graphics/pokemon/veluza/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_VELUZA[] = INCGFX_U8("graphics/pokemon/veluza/icon.png", ".4bpp");
const u32 gMonFrontPic_DONDOZO[] = INCGFX_U32("graphics/pokemon/dondozo/front.png", ".4bpp.lz");
const u32 gMonBackPic_DONDOZO[] = INCGFX_U32("graphics/pokemon/dondozo/back.png", ".4bpp.lz");
const u32 gMonPalette_DONDOZO[] = INCGFX_U32("graphics/pokemon/dondozo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DONDOZO[] = INCGFX_U32("graphics/pokemon/dondozo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DONDOZO[] = INCGFX_U8("graphics/pokemon/dondozo/icon.png", ".4bpp");
const u32 gMonFrontPic_TATSUGIRI[] = INCGFX_U32("graphics/pokemon/tatsugiri/front.png", ".4bpp.lz");
const u32 gMonBackPic_TATSUGIRI[] = INCGFX_U32("graphics/pokemon/tatsugiri/back.png", ".4bpp.lz");
const u32 gMonPalette_TATSUGIRI[] = INCGFX_U32("graphics/pokemon/tatsugiri/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TATSUGIRI[] = INCGFX_U32("graphics/pokemon/tatsugiri/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TATSUGIRI[] = INCGFX_U8("graphics/pokemon/tatsugiri/icon.png", ".4bpp");
const u32 gMonFrontPic_ANNIHILAPE[] = INCGFX_U32("graphics/pokemon/annihilape/front.png", ".4bpp.lz");
const u32 gMonBackPic_ANNIHILAPE[] = INCGFX_U32("graphics/pokemon/annihilape/back.png", ".4bpp.lz");
const u32 gMonPalette_ANNIHILAPE[] = INCGFX_U32("graphics/pokemon/annihilape/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ANNIHILAPE[] = INCGFX_U32("graphics/pokemon/annihilape/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ANNIHILAPE[] = INCGFX_U8("graphics/pokemon/annihilape/icon.png", ".4bpp");
const u32 gMonFrontPic_CLODSIRE[] = INCGFX_U32("graphics/pokemon/clodsire/anim_front.png", ".4bpp.lz");
const u32 gMonBackPic_CLODSIRE[] = INCGFX_U32("graphics/pokemon/clodsire/back.png", ".4bpp.lz");
const u32 gMonPalette_CLODSIRE[] = INCGFX_U32("graphics/pokemon/clodsire/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CLODSIRE[] = INCGFX_U32("graphics/pokemon/clodsire/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CLODSIRE[] = INCGFX_U8("graphics/pokemon/clodsire/icon.png", ".4bpp");
const u32 gMonFrontPic_FARIGIRAF[] = INCGFX_U32("graphics/pokemon/farigiraf/front.png", ".4bpp.lz");
const u32 gMonBackPic_FARIGIRAF[] = INCGFX_U32("graphics/pokemon/farigiraf/back.png", ".4bpp.lz");
const u32 gMonPalette_FARIGIRAF[] = INCGFX_U32("graphics/pokemon/farigiraf/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FARIGIRAF[] = INCGFX_U32("graphics/pokemon/farigiraf/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FARIGIRAF[] = INCGFX_U8("graphics/pokemon/farigiraf/icon.png", ".4bpp");
const u32 gMonFrontPic_DUDUNSPARCE[] = INCGFX_U32("graphics/pokemon/dudunsparce/front.png", ".4bpp.lz");
const u32 gMonBackPic_DUDUNSPARCE[] = INCGFX_U32("graphics/pokemon/dudunsparce/back.png", ".4bpp.lz");
const u32 gMonPalette_DUDUNSPARCE[] = INCGFX_U32("graphics/pokemon/dudunsparce/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DUDUNSPARCE[] = INCGFX_U32("graphics/pokemon/dudunsparce/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DUDUNSPARCE[] = INCGFX_U8("graphics/pokemon/dudunsparce/icon.png", ".4bpp");
const u32 gMonFrontPic_KINGAMBIT[] = INCGFX_U32("graphics/pokemon/kingambit/front.png", ".4bpp.lz");
const u32 gMonBackPic_KINGAMBIT[] = INCGFX_U32("graphics/pokemon/kingambit/back.png", ".4bpp.lz");
const u32 gMonPalette_KINGAMBIT[] = INCGFX_U32("graphics/pokemon/kingambit/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KINGAMBIT[] = INCGFX_U32("graphics/pokemon/kingambit/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KINGAMBIT[] = INCGFX_U8("graphics/pokemon/kingambit/icon.png", ".4bpp");
const u32 gMonFrontPic_GREAT_TUSK[] = INCGFX_U32("graphics/pokemon/great_tusk/front.png", ".4bpp.lz");
const u32 gMonBackPic_GREAT_TUSK[] = INCGFX_U32("graphics/pokemon/great_tusk/back.png", ".4bpp.lz");
const u32 gMonPalette_GREAT_TUSK[] = INCGFX_U32("graphics/pokemon/great_tusk/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GREAT_TUSK[] = INCGFX_U32("graphics/pokemon/great_tusk/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GREAT_TUSK[] = INCGFX_U8("graphics/pokemon/great_tusk/icon.png", ".4bpp");
const u32 gMonFrontPic_SCREAM_TAIL[] = INCGFX_U32("graphics/pokemon/scream_tail/front.png", ".4bpp.lz");
const u32 gMonBackPic_SCREAM_TAIL[] = INCGFX_U32("graphics/pokemon/scream_tail/back.png", ".4bpp.lz");
const u32 gMonPalette_SCREAM_TAIL[] = INCGFX_U32("graphics/pokemon/scream_tail/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SCREAM_TAIL[] = INCGFX_U32("graphics/pokemon/scream_tail/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SCREAM_TAIL[] = INCGFX_U8("graphics/pokemon/scream_tail/icon.png", ".4bpp");
const u32 gMonFrontPic_BRUTE_BONNET[] = INCGFX_U32("graphics/pokemon/brute_bonnet/front.png", ".4bpp.lz");
const u32 gMonBackPic_BRUTE_BONNET[] = INCGFX_U32("graphics/pokemon/brute_bonnet/back.png", ".4bpp.lz");
const u32 gMonPalette_BRUTE_BONNET[] = INCGFX_U32("graphics/pokemon/brute_bonnet/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BRUTE_BONNET[] = INCGFX_U32("graphics/pokemon/brute_bonnet/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BRUTE_BONNET[] = INCGFX_U8("graphics/pokemon/brute_bonnet/icon.png", ".4bpp");
const u32 gMonFrontPic_FLUTTER_MANE[] = INCGFX_U32("graphics/pokemon/flutter_mane/front.png", ".4bpp.lz");
const u32 gMonBackPic_FLUTTER_MANE[] = INCGFX_U32("graphics/pokemon/flutter_mane/back.png", ".4bpp.lz");
const u32 gMonPalette_FLUTTER_MANE[] = INCGFX_U32("graphics/pokemon/flutter_mane/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FLUTTER_MANE[] = INCGFX_U32("graphics/pokemon/flutter_mane/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FLUTTER_MANE[] = INCGFX_U8("graphics/pokemon/flutter_mane/icon.png", ".4bpp");
const u32 gMonFrontPic_SLITHER_WING[] = INCGFX_U32("graphics/pokemon/slither_wing/front.png", ".4bpp.lz");
const u32 gMonBackPic_SLITHER_WING[] = INCGFX_U32("graphics/pokemon/slither_wing/back.png", ".4bpp.lz");
const u32 gMonPalette_SLITHER_WING[] = INCGFX_U32("graphics/pokemon/slither_wing/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SLITHER_WING[] = INCGFX_U32("graphics/pokemon/slither_wing/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SLITHER_WING[] = INCGFX_U8("graphics/pokemon/slither_wing/icon.png", ".4bpp");
const u32 gMonFrontPic_SANDY_SHOCKS[] = INCGFX_U32("graphics/pokemon/sandy_shocks/front.png", ".4bpp.lz");
const u32 gMonBackPic_SANDY_SHOCKS[] = INCGFX_U32("graphics/pokemon/sandy_shocks/back.png", ".4bpp.lz");
const u32 gMonPalette_SANDY_SHOCKS[] = INCGFX_U32("graphics/pokemon/sandy_shocks/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SANDY_SHOCKS[] = INCGFX_U32("graphics/pokemon/sandy_shocks/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SANDY_SHOCKS[] = INCGFX_U8("graphics/pokemon/sandy_shocks/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_TREADS[] = INCGFX_U32("graphics/pokemon/iron_treads/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_TREADS[] = INCGFX_U32("graphics/pokemon/iron_treads/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_TREADS[] = INCGFX_U32("graphics/pokemon/iron_treads/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_TREADS[] = INCGFX_U32("graphics/pokemon/iron_treads/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_TREADS[] = INCGFX_U8("graphics/pokemon/iron_treads/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_BUNDLE[] = INCGFX_U32("graphics/pokemon/iron_bundle/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_BUNDLE[] = INCGFX_U32("graphics/pokemon/iron_bundle/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_BUNDLE[] = INCGFX_U32("graphics/pokemon/iron_bundle/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_BUNDLE[] = INCGFX_U32("graphics/pokemon/iron_bundle/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_BUNDLE[] = INCGFX_U8("graphics/pokemon/iron_bundle/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_HANDS[] = INCGFX_U32("graphics/pokemon/iron_hands/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_HANDS[] = INCGFX_U32("graphics/pokemon/iron_hands/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_HANDS[] = INCGFX_U32("graphics/pokemon/iron_hands/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_HANDS[] = INCGFX_U32("graphics/pokemon/iron_hands/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_HANDS[] = INCGFX_U8("graphics/pokemon/iron_hands/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_JUGULIS[] = INCGFX_U32("graphics/pokemon/iron_jugulis/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_JUGULIS[] = INCGFX_U32("graphics/pokemon/iron_jugulis/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_JUGULIS[] = INCGFX_U32("graphics/pokemon/iron_jugulis/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_JUGULIS[] = INCGFX_U32("graphics/pokemon/iron_jugulis/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_JUGULIS[] = INCGFX_U8("graphics/pokemon/iron_jugulis/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_MOTH[] = INCGFX_U32("graphics/pokemon/iron_moth/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_MOTH[] = INCGFX_U32("graphics/pokemon/iron_moth/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_MOTH[] = INCGFX_U32("graphics/pokemon/iron_moth/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_MOTH[] = INCGFX_U32("graphics/pokemon/iron_moth/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_MOTH[] = INCGFX_U8("graphics/pokemon/iron_moth/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_THORNS[] = INCGFX_U32("graphics/pokemon/iron_thorns/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_THORNS[] = INCGFX_U32("graphics/pokemon/iron_thorns/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_THORNS[] = INCGFX_U32("graphics/pokemon/iron_thorns/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_THORNS[] = INCGFX_U32("graphics/pokemon/iron_thorns/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_THORNS[] = INCGFX_U8("graphics/pokemon/iron_thorns/icon.png", ".4bpp");
const u32 gMonFrontPic_FRIGIBAX[] = INCGFX_U32("graphics/pokemon/frigibax/front.png", ".4bpp.lz");
const u32 gMonBackPic_FRIGIBAX[] = INCGFX_U32("graphics/pokemon/frigibax/back.png", ".4bpp.lz");
const u32 gMonPalette_FRIGIBAX[] = INCGFX_U32("graphics/pokemon/frigibax/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FRIGIBAX[] = INCGFX_U32("graphics/pokemon/frigibax/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FRIGIBAX[] = INCGFX_U8("graphics/pokemon/frigibax/icon.png", ".4bpp");
const u32 gMonFrontPic_ARCTIBAX[] = INCGFX_U32("graphics/pokemon/arctibax/front.png", ".4bpp.lz");
const u32 gMonBackPic_ARCTIBAX[] = INCGFX_U32("graphics/pokemon/arctibax/back.png", ".4bpp.lz");
const u32 gMonPalette_ARCTIBAX[] = INCGFX_U32("graphics/pokemon/arctibax/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARCTIBAX[] = INCGFX_U32("graphics/pokemon/arctibax/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARCTIBAX[] = INCGFX_U8("graphics/pokemon/arctibax/icon.png", ".4bpp");
const u32 gMonFrontPic_BAXCALIBUR[] = INCGFX_U32("graphics/pokemon/baxcalibur/front.png", ".4bpp.lz");
const u32 gMonBackPic_BAXCALIBUR[] = INCGFX_U32("graphics/pokemon/baxcalibur/back.png", ".4bpp.lz");
const u32 gMonPalette_BAXCALIBUR[] = INCGFX_U32("graphics/pokemon/baxcalibur/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_BAXCALIBUR[] = INCGFX_U32("graphics/pokemon/baxcalibur/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_BAXCALIBUR[] = INCGFX_U8("graphics/pokemon/baxcalibur/icon.png", ".4bpp");
const u32 gMonFrontPic_GIMMIGHOUL[] = INCGFX_U32("graphics/pokemon/gimmighoul/front.png", ".4bpp.lz");
const u32 gMonBackPic_GIMMIGHOUL[] = INCGFX_U32("graphics/pokemon/gimmighoul/back.png", ".4bpp.lz");
const u32 gMonPalette_GIMMIGHOUL[] = INCGFX_U32("graphics/pokemon/gimmighoul/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GIMMIGHOUL[] = INCGFX_U32("graphics/pokemon/gimmighoul/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GIMMIGHOUL[] = INCGFX_U8("graphics/pokemon/gimmighoul/icon.png", ".4bpp");
const u32 gMonFrontPic_GHOLDENGO[] = INCGFX_U32("graphics/pokemon/gholdengo/front.png", ".4bpp.lz");
const u32 gMonBackPic_GHOLDENGO[] = INCGFX_U32("graphics/pokemon/gholdengo/back.png", ".4bpp.lz");
const u32 gMonPalette_GHOLDENGO[] = INCGFX_U32("graphics/pokemon/gholdengo/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GHOLDENGO[] = INCGFX_U32("graphics/pokemon/gholdengo/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GHOLDENGO[] = INCGFX_U8("graphics/pokemon/gholdengo/icon.png", ".4bpp");
const u32 gMonFrontPic_WO_CHIEN[] = INCGFX_U32("graphics/pokemon/wo_chien/front.png", ".4bpp.lz");
const u32 gMonBackPic_WO_CHIEN[] = INCGFX_U32("graphics/pokemon/wo_chien/back.png", ".4bpp.lz");
const u32 gMonPalette_WO_CHIEN[] = INCGFX_U32("graphics/pokemon/wo_chien/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WO_CHIEN[] = INCGFX_U32("graphics/pokemon/wo_chien/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WO_CHIEN[] = INCGFX_U8("graphics/pokemon/wo_chien/icon.png", ".4bpp");
const u32 gMonFrontPic_CHIEN_PAO[] = INCGFX_U32("graphics/pokemon/chien_pao/front.png", ".4bpp.lz");
const u32 gMonBackPic_CHIEN_PAO[] = INCGFX_U32("graphics/pokemon/chien_pao/back.png", ".4bpp.lz");
const u32 gMonPalette_CHIEN_PAO[] = INCGFX_U32("graphics/pokemon/chien_pao/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHIEN_PAO[] = INCGFX_U32("graphics/pokemon/chien_pao/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHIEN_PAO[] = INCGFX_U8("graphics/pokemon/chien_pao/icon.png", ".4bpp");
const u32 gMonFrontPic_TING_LU[] = INCGFX_U32("graphics/pokemon/ting_lu/front.png", ".4bpp.lz");
const u32 gMonBackPic_TING_LU[] = INCGFX_U32("graphics/pokemon/ting_lu/back.png", ".4bpp.lz");
const u32 gMonPalette_TING_LU[] = INCGFX_U32("graphics/pokemon/ting_lu/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TING_LU[] = INCGFX_U32("graphics/pokemon/ting_lu/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TING_LU[] = INCGFX_U8("graphics/pokemon/ting_lu/icon.png", ".4bpp");
const u32 gMonFrontPic_CHI_YU[] = INCGFX_U32("graphics/pokemon/chi_yu/front.png", ".4bpp.lz");
const u32 gMonBackPic_CHI_YU[] = INCGFX_U32("graphics/pokemon/chi_yu/back.png", ".4bpp.lz");
const u32 gMonPalette_CHI_YU[] = INCGFX_U32("graphics/pokemon/chi_yu/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_CHI_YU[] = INCGFX_U32("graphics/pokemon/chi_yu/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_CHI_YU[] = INCGFX_U8("graphics/pokemon/chi_yu/icon.png", ".4bpp");
const u32 gMonFrontPic_ROARING_MOON[] = INCGFX_U32("graphics/pokemon/roaring_moon/front.png", ".4bpp.lz");
const u32 gMonBackPic_ROARING_MOON[] = INCGFX_U32("graphics/pokemon/roaring_moon/back.png", ".4bpp.lz");
const u32 gMonPalette_ROARING_MOON[] = INCGFX_U32("graphics/pokemon/roaring_moon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ROARING_MOON[] = INCGFX_U32("graphics/pokemon/roaring_moon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ROARING_MOON[] = INCGFX_U8("graphics/pokemon/roaring_moon/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_VALIANT[] = INCGFX_U32("graphics/pokemon/iron_valiant/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_VALIANT[] = INCGFX_U32("graphics/pokemon/iron_valiant/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_VALIANT[] = INCGFX_U32("graphics/pokemon/iron_valiant/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_VALIANT[] = INCGFX_U32("graphics/pokemon/iron_valiant/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_VALIANT[] = INCGFX_U8("graphics/pokemon/iron_valiant/icon.png", ".4bpp");
const u32 gMonFrontPic_KORAIDON[] = INCGFX_U32("graphics/pokemon/koraidon/front.png", ".4bpp.lz");
const u32 gMonBackPic_KORAIDON[] = INCGFX_U32("graphics/pokemon/koraidon/back.png", ".4bpp.lz");
const u32 gMonPalette_KORAIDON[] = INCGFX_U32("graphics/pokemon/koraidon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_KORAIDON[] = INCGFX_U32("graphics/pokemon/koraidon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_KORAIDON[] = INCGFX_U8("graphics/pokemon/koraidon/icon.png", ".4bpp");
const u32 gMonFrontPic_MIRAIDON[] = INCGFX_U32("graphics/pokemon/miraidon/front.png", ".4bpp.lz");
const u32 gMonBackPic_MIRAIDON[] = INCGFX_U32("graphics/pokemon/miraidon/back.png", ".4bpp.lz");
const u32 gMonPalette_MIRAIDON[] = INCGFX_U32("graphics/pokemon/miraidon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MIRAIDON[] = INCGFX_U32("graphics/pokemon/miraidon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MIRAIDON[] = INCGFX_U8("graphics/pokemon/miraidon/icon.png", ".4bpp");
const u32 gMonFrontPic_WALKING_WAKE[] = INCGFX_U32("graphics/pokemon/walking_wake/front.png", ".4bpp.lz");
const u32 gMonBackPic_WALKING_WAKE[] = INCGFX_U32("graphics/pokemon/walking_wake/back.png", ".4bpp.lz");
const u32 gMonPalette_WALKING_WAKE[] = INCGFX_U32("graphics/pokemon/walking_wake/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_WALKING_WAKE[] = INCGFX_U32("graphics/pokemon/walking_wake/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_WALKING_WAKE[] = INCGFX_U8("graphics/pokemon/walking_wake/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_LEAVES[] = INCGFX_U32("graphics/pokemon/iron_leaves/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_LEAVES[] = INCGFX_U32("graphics/pokemon/iron_leaves/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_LEAVES[] = INCGFX_U32("graphics/pokemon/iron_leaves/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_LEAVES[] = INCGFX_U32("graphics/pokemon/iron_leaves/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_LEAVES[] = INCGFX_U8("graphics/pokemon/iron_leaves/icon.png", ".4bpp");
const u32 gMonFrontPic_DIPPLIN[] = INCGFX_U32("graphics/pokemon/dipplin/front.png", ".4bpp.lz");
const u32 gMonBackPic_DIPPLIN[] = INCGFX_U32("graphics/pokemon/dipplin/back.png", ".4bpp.lz");
const u32 gMonPalette_DIPPLIN[] = INCGFX_U32("graphics/pokemon/dipplin/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_DIPPLIN[] = INCGFX_U32("graphics/pokemon/dipplin/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_DIPPLIN[] = INCGFX_U8("graphics/pokemon/dipplin/icon.png", ".4bpp");
const u32 gMonFrontPic_POLTCHAGEIST[] = INCGFX_U32("graphics/pokemon/poltchageist/front.png", ".4bpp.lz");
const u32 gMonBackPic_POLTCHAGEIST[] = INCGFX_U32("graphics/pokemon/poltchageist/back.png", ".4bpp.lz");
const u32 gMonPalette_POLTCHAGEIST[] = INCGFX_U32("graphics/pokemon/poltchageist/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_POLTCHAGEIST[] = INCGFX_U32("graphics/pokemon/poltchageist/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_POLTCHAGEIST[] = INCGFX_U8("graphics/pokemon/poltchageist/icon.png", ".4bpp");
const u32 gMonFrontPic_SINISTCHA[] = INCGFX_U32("graphics/pokemon/sinistcha/front.png", ".4bpp.lz");
const u32 gMonBackPic_SINISTCHA[] = INCGFX_U32("graphics/pokemon/sinistcha/back.png", ".4bpp.lz");
const u32 gMonPalette_SINISTCHA[] = INCGFX_U32("graphics/pokemon/sinistcha/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_SINISTCHA[] = INCGFX_U32("graphics/pokemon/sinistcha/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_SINISTCHA[] = INCGFX_U8("graphics/pokemon/sinistcha/icon.png", ".4bpp");
const u32 gMonFrontPic_OKIDOGI[] = INCGFX_U32("graphics/pokemon/okidogi/front.png", ".4bpp.lz");
const u32 gMonBackPic_OKIDOGI[] = INCGFX_U32("graphics/pokemon/okidogi/back.png", ".4bpp.lz");
const u32 gMonPalette_OKIDOGI[] = INCGFX_U32("graphics/pokemon/okidogi/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_OKIDOGI[] = INCGFX_U32("graphics/pokemon/okidogi/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_OKIDOGI[] = INCGFX_U8("graphics/pokemon/okidogi/icon.png", ".4bpp");
const u32 gMonFrontPic_MUNKIDORI[] = INCGFX_U32("graphics/pokemon/munkidori/front.png", ".4bpp.lz");
const u32 gMonBackPic_MUNKIDORI[] = INCGFX_U32("graphics/pokemon/munkidori/back.png", ".4bpp.lz");
const u32 gMonPalette_MUNKIDORI[] = INCGFX_U32("graphics/pokemon/munkidori/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_MUNKIDORI[] = INCGFX_U32("graphics/pokemon/munkidori/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_MUNKIDORI[] = INCGFX_U8("graphics/pokemon/munkidori/icon.png", ".4bpp");
const u32 gMonFrontPic_FEZANDIPITI[] = INCGFX_U32("graphics/pokemon/fezandipiti/front.png", ".4bpp.lz");
const u32 gMonBackPic_FEZANDIPITI[] = INCGFX_U32("graphics/pokemon/fezandipiti/back.png", ".4bpp.lz");
const u32 gMonPalette_FEZANDIPITI[] = INCGFX_U32("graphics/pokemon/fezandipiti/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_FEZANDIPITI[] = INCGFX_U32("graphics/pokemon/fezandipiti/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_FEZANDIPITI[] = INCGFX_U8("graphics/pokemon/fezandipiti/icon.png", ".4bpp");
const u32 gMonFrontPic_OGERPON[] = INCGFX_U32("graphics/pokemon/ogerpon/front.png", ".4bpp.lz");
const u32 gMonBackPic_OGERPON[] = INCGFX_U32("graphics/pokemon/ogerpon/back.png", ".4bpp.lz");
const u32 gMonPalette_OGERPON[] = INCGFX_U32("graphics/pokemon/ogerpon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_OGERPON[] = INCGFX_U32("graphics/pokemon/ogerpon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_OGERPON[] = INCGFX_U8("graphics/pokemon/ogerpon/icon.png", ".4bpp");
const u32 gMonFrontPic_ARCHALUDON[] = INCGFX_U32("graphics/pokemon/archaludon/front.png", ".4bpp.lz");
const u32 gMonBackPic_ARCHALUDON[] = INCGFX_U32("graphics/pokemon/archaludon/back.png", ".4bpp.lz");
const u32 gMonPalette_ARCHALUDON[] = INCGFX_U32("graphics/pokemon/archaludon/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_ARCHALUDON[] = INCGFX_U32("graphics/pokemon/archaludon/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_ARCHALUDON[] = INCGFX_U8("graphics/pokemon/archaludon/icon.png", ".4bpp");
const u32 gMonFrontPic_HYDRAPPLE[] = INCGFX_U32("graphics/pokemon/hydrapple/front.png", ".4bpp.lz");
const u32 gMonBackPic_HYDRAPPLE[] = INCGFX_U32("graphics/pokemon/hydrapple/back.png", ".4bpp.lz");
const u32 gMonPalette_HYDRAPPLE[] = INCGFX_U32("graphics/pokemon/hydrapple/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_HYDRAPPLE[] = INCGFX_U32("graphics/pokemon/hydrapple/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_HYDRAPPLE[] = INCGFX_U8("graphics/pokemon/hydrapple/icon.png", ".4bpp");
const u32 gMonFrontPic_GOUGING_FIRE[] = INCGFX_U32("graphics/pokemon/gouging_fire/front.png", ".4bpp.lz");
const u32 gMonBackPic_GOUGING_FIRE[] = INCGFX_U32("graphics/pokemon/gouging_fire/back.png", ".4bpp.lz");
const u32 gMonPalette_GOUGING_FIRE[] = INCGFX_U32("graphics/pokemon/gouging_fire/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_GOUGING_FIRE[] = INCGFX_U32("graphics/pokemon/gouging_fire/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_GOUGING_FIRE[] = INCGFX_U8("graphics/pokemon/gouging_fire/icon.png", ".4bpp");
const u32 gMonFrontPic_RAGING_BOLT[] = INCGFX_U32("graphics/pokemon/raging_bolt/front.png", ".4bpp.lz");
const u32 gMonBackPic_RAGING_BOLT[] = INCGFX_U32("graphics/pokemon/raging_bolt/back.png", ".4bpp.lz");
const u32 gMonPalette_RAGING_BOLT[] = INCGFX_U32("graphics/pokemon/raging_bolt/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_RAGING_BOLT[] = INCGFX_U32("graphics/pokemon/raging_bolt/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_RAGING_BOLT[] = INCGFX_U8("graphics/pokemon/raging_bolt/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_BOULDER[] = INCGFX_U32("graphics/pokemon/iron_boulder/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_BOULDER[] = INCGFX_U32("graphics/pokemon/iron_boulder/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_BOULDER[] = INCGFX_U32("graphics/pokemon/iron_boulder/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_BOULDER[] = INCGFX_U32("graphics/pokemon/iron_boulder/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_BOULDER[] = INCGFX_U8("graphics/pokemon/iron_boulder/icon.png", ".4bpp");
const u32 gMonFrontPic_IRON_CROWN[] = INCGFX_U32("graphics/pokemon/iron_crown/front.png", ".4bpp.lz");
const u32 gMonBackPic_IRON_CROWN[] = INCGFX_U32("graphics/pokemon/iron_crown/back.png", ".4bpp.lz");
const u32 gMonPalette_IRON_CROWN[] = INCGFX_U32("graphics/pokemon/iron_crown/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_IRON_CROWN[] = INCGFX_U32("graphics/pokemon/iron_crown/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_IRON_CROWN[] = INCGFX_U8("graphics/pokemon/iron_crown/icon.png", ".4bpp");
const u32 gMonFrontPic_TERAPAGOS[] = INCGFX_U32("graphics/pokemon/terapagos/front.png", ".4bpp.lz");
const u32 gMonBackPic_TERAPAGOS[] = INCGFX_U32("graphics/pokemon/terapagos/back.png", ".4bpp.lz");
const u32 gMonPalette_TERAPAGOS[] = INCGFX_U32("graphics/pokemon/terapagos/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_TERAPAGOS[] = INCGFX_U32("graphics/pokemon/terapagos/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_TERAPAGOS[] = INCGFX_U8("graphics/pokemon/terapagos/icon.png", ".4bpp");
const u32 gMonFrontPic_PECHARUNT[] = INCGFX_U32("graphics/pokemon/pecharunt/front.png", ".4bpp.lz");
const u32 gMonBackPic_PECHARUNT[] = INCGFX_U32("graphics/pokemon/pecharunt/back.png", ".4bpp.lz");
const u32 gMonPalette_PECHARUNT[] = INCGFX_U32("graphics/pokemon/pecharunt/normal.pal", ".gbapal.lz");
const u32 gMonShinyPalette_PECHARUNT[] = INCGFX_U32("graphics/pokemon/pecharunt/shiny.pal", ".gbapal.lz");
const u8 gMonIcon_PECHARUNT[] = INCGFX_U8("graphics/pokemon/pecharunt/icon.png", ".4bpp");
