#include "global.h"
#include "battle.h"
#include "battle_ai_field_statuses.h"
#include "battle_ai_util.h"
#include "battle_ai_main.h"
#include "battle_util.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/battle_move_effects.h"
#include "constants/moves.h"

static bool32 HasBattlerDamagingMoveOfType(u8 battler, u8 type)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[battler].moves[i];
        if (move != MOVE_NONE && gBattleMoves[move].power > 0 && gBattleMoves[move].type == type)
            return TRUE;
    }
    return FALSE;
}

static bool32 HasBattlerMove(u8 battler, u16 move)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (gBattleMons[battler].moves[i] == move)
            return TRUE;
    }
    return FALSE;
}

static bool32 HasBattlerMoveEffect(u8 battler, u16 effect)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[battler].moves[i];
        if (move != MOVE_NONE && gBattleMoves[move].effect == effect)
            return TRUE;
    }
    return FALSE;
}

static bool32 IsLightSensitiveMove(u16 move)
{
    return (move == MOVE_SOLAR_BEAM || move == MOVE_SOLAR_BLADE);
}

static bool32 HasLightSensitiveMove(u8 battler)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (IsLightSensitiveMove(gBattleMons[battler].moves[i]))
            return TRUE;
    }
    return FALSE;
}

static enum FieldEffectOutcome BenefitsFromSun(u8 battler)
{
    u16 ability = gBattleMons[battler].ability;
    if (gBattleMons[battler].hp == 0)
        return FIELD_EFFECT_NEUTRAL;

    if (ability == ABILITY_CHLOROPHYLL || ability == ABILITY_SOLAR_POWER
     || ability == ABILITY_FLOWER_GIFT || ability == ABILITY_HARVEST
     || ability == ABILITY_LEAF_GUARD || ability == ABILITY_PROTOSYNTHESIS
     || ability == ABILITY_ORICHALCUM_PULSE)
        return FIELD_EFFECT_POSITIVE;

    if (HasBattlerDamagingMoveOfType(battler, TYPE_FIRE) || HasLightSensitiveMove(battler)
     || HasBattlerMoveEffect(battler, EFFECT_MORNING_SUN))
        return FIELD_EFFECT_POSITIVE;

    if (ability == ABILITY_DRY_SKIN || HasBattlerDamagingMoveOfType(battler, TYPE_WATER))
        return FIELD_EFFECT_NEGATIVE;

    return FIELD_EFFECT_NEUTRAL;
}

static enum FieldEffectOutcome BenefitsFromRain(u8 battler)
{
    u16 ability = gBattleMons[battler].ability;
    if (gBattleMons[battler].hp == 0)
        return FIELD_EFFECT_NEUTRAL;

    if (ability == ABILITY_SWIFT_SWIM || ability == ABILITY_RAIN_DISH
     || ability == ABILITY_DRY_SKIN || ability == ABILITY_HYDRATION)
        return FIELD_EFFECT_POSITIVE;

    if (HasBattlerDamagingMoveOfType(battler, TYPE_WATER)
     || HasBattlerMove(battler, MOVE_THUNDER) || HasBattlerMove(battler, MOVE_HURRICANE))
        return FIELD_EFFECT_POSITIVE;

    if (HasBattlerDamagingMoveOfType(battler, TYPE_FIRE) || HasLightSensitiveMove(battler))
        return FIELD_EFFECT_NEGATIVE;

    return FIELD_EFFECT_NEUTRAL;
}

static enum FieldEffectOutcome BenefitsFromSandstorm(u8 battler)
{
    u16 ability = gBattleMons[battler].ability;
    if (gBattleMons[battler].hp == 0)
        return FIELD_EFFECT_NEUTRAL;

    if (ability == ABILITY_SAND_VEIL || ability == ABILITY_SAND_RUSH || ability == ABILITY_SAND_FORCE)
        return FIELD_EFFECT_POSITIVE;

    if (gBattleMons[battler].types[0] == TYPE_ROCK || gBattleMons[battler].types[1] == TYPE_ROCK)
        return FIELD_EFFECT_POSITIVE;

    if (gBattleMons[battler].types[0] != TYPE_GROUND && gBattleMons[battler].types[1] != TYPE_GROUND
     && gBattleMons[battler].types[0] != TYPE_STEEL && gBattleMons[battler].types[1] != TYPE_STEEL
     && ability != ABILITY_MAGIC_GUARD && ability != ABILITY_OVERCOAT)
        return FIELD_EFFECT_NEGATIVE;

    return FIELD_EFFECT_NEUTRAL;
}

static enum FieldEffectOutcome BenefitsFromHailOrSnow(u8 battler, u32 weather)
{
    u16 ability = gBattleMons[battler].ability;
    if (gBattleMons[battler].hp == 0)
        return FIELD_EFFECT_NEUTRAL;

    if (ability == ABILITY_ICE_BODY || ability == ABILITY_SNOW_CLOAK || ability == ABILITY_SLUSH_RUSH)
        return FIELD_EFFECT_POSITIVE;

    if (gBattleMons[battler].types[0] == TYPE_ICE || gBattleMons[battler].types[1] == TYPE_ICE
     || HasBattlerMove(battler, MOVE_BLIZZARD) || HasBattlerMove(battler, MOVE_AURORA_VEIL))
        return FIELD_EFFECT_POSITIVE;

    if ((weather & B_WEATHER_HAIL) && ability != ABILITY_MAGIC_GUARD && ability != ABILITY_OVERCOAT)
        return FIELD_EFFECT_NEGATIVE;

    return FIELD_EFFECT_NEUTRAL;
}

bool32 WeatherChecker(u8 battler, u32 weather, enum FieldEffectOutcome desiredResult)
{
    enum FieldEffectOutcome outcome = FIELD_EFFECT_NEUTRAL;

    if (weather & B_WEATHER_SUN)
        outcome = BenefitsFromSun(battler);
    else if (weather & B_WEATHER_RAIN)
        outcome = BenefitsFromRain(battler);
    else if (weather & B_WEATHER_SANDSTORM)
        outcome = BenefitsFromSandstorm(battler);
    else if (weather & (B_WEATHER_HAIL | B_WEATHER_SNOW))
        outcome = BenefitsFromHailOrSnow(battler, weather);

    return (outcome == desiredResult);
}

bool32 TerrainChecker(u8 battler, u32 terrain, enum FieldEffectOutcome desiredResult)
{
    enum FieldEffectOutcome outcome = FIELD_EFFECT_NEUTRAL;
    u16 ability = gBattleMons[battler].ability;

    if (gBattleMons[battler].hp == 0)
        return (desiredResult == FIELD_EFFECT_NEUTRAL);

    if (terrain & FIELD_STATUS_ELECTRIC_TERRAIN)
    {
        if (ability == ABILITY_SURGE_SURFER || ability == ABILITY_QUARK_DRIVE
         || (IsBattlerGrounded(battler) && HasBattlerDamagingMoveOfType(battler, TYPE_ELECTRIC)))
            outcome = FIELD_EFFECT_POSITIVE;
    }
    else if (terrain & FIELD_STATUS_GRASSY_TERRAIN)
    {
        if (ability == ABILITY_GRASS_PELT
         || (IsBattlerGrounded(battler) && HasBattlerDamagingMoveOfType(battler, TYPE_GRASS)))
            outcome = FIELD_EFFECT_POSITIVE;
    }
    else if (terrain & FIELD_STATUS_PSYCHIC_TERRAIN)
    {
        if (IsBattlerGrounded(battler) && HasBattlerDamagingMoveOfType(battler, TYPE_PSYCHIC))
            outcome = FIELD_EFFECT_POSITIVE;
    }
    else if (terrain & FIELD_STATUS_MISTY_TERRAIN)
    {
        if (IsBattlerGrounded(battler) && HasBattlerDamagingMoveOfType(battler, TYPE_DRAGON))
            outcome = FIELD_EFFECT_NEGATIVE;
    }

    return (outcome == desiredResult);
}

bool32 FieldStatusChecker(u8 battler, u32 fieldStatus, enum FieldEffectOutcome desiredResult)
{
    if (fieldStatus & FIELD_STATUS_TERRAIN_ANY)
        return TerrainChecker(battler, fieldStatus, desiredResult);

    if (fieldStatus & FIELD_STATUS_TRICK_ROOM)
    {
        bool32 isSlow = (gBattleMons[battler].speed < 70);
        enum FieldEffectOutcome outcome = isSlow ? FIELD_EFFECT_POSITIVE : FIELD_EFFECT_NEGATIVE;
        return (outcome == desiredResult);
    }

    return (desiredResult == FIELD_EFFECT_NEUTRAL);
}

s32 CalcWeatherScore(u8 battlerAtk, u8 battlerDef, u16 move, struct AiLogicData *aiData)
{
    u32 weather = 0;
    if (gBattleMoves[move].effect == EFFECT_SUNNY_DAY)
        weather = B_WEATHER_SUN_TEMPORARY;
    else if (gBattleMoves[move].effect == EFFECT_RAIN_DANCE)
        weather = B_WEATHER_RAIN_TEMPORARY;
    else if (gBattleMoves[move].effect == EFFECT_SANDSTORM)
        weather = B_WEATHER_SANDSTORM_TEMPORARY;
    else if (gBattleMoves[move].effect == EFFECT_HAIL)
        weather = B_WEATHER_HAIL_TEMPORARY;

    if (weather == 0)
        return 0;

    if (gBattleWeather & weather)
        return -5;

    if (WeatherChecker(battlerAtk, weather, FIELD_EFFECT_POSITIVE))
        return 4;
    if (WeatherChecker(battlerAtk, weather, FIELD_EFFECT_NEGATIVE))
        return -4;

    return 0;
}
