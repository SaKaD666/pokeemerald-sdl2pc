#ifndef GUARD_BATTLE_AI_DISTILL_COMPAT_H
#define GUARD_BATTLE_AI_DISTILL_COMPAT_H

#define GetConfig(x)                 1
#define gFieldStatuses               (gBattleStruct->fieldStatuses)
#define STATUS_FIELD_TRICK_ROOM      FIELD_STATUS_TRICK_ROOM
#define STATUS_FIELD_GRAVITY         FIELD_STATUS_GRAVITY
#define STATUS_FIELD_MAGIC_ROOM      FIELD_STATUS_MAGIC_ROOM
#define STATUS_FIELD_WONDER_ROOM     FIELD_STATUS_WONDER_ROOM
#define STATUS_FIELD_ELECTRIC_TERRAIN FIELD_STATUS_ELECTRIC_TERRAIN
#define STATUS_FIELD_GRASSY_TERRAIN  FIELD_STATUS_GRASSY_TERRAIN
#define STATUS_FIELD_MISTY_TERRAIN   FIELD_STATUS_MISTY_TERRAIN
#define STATUS_FIELD_PSYCHIC_TERRAIN FIELD_STATUS_PSYCHIC_TERRAIN
#define IsDoubleBattle()             ((gBattleTypeFlags & BATTLE_TYPE_DOUBLE) != 0)
#define GetBattlerSide(b)            (gBattlerPositions[b] & BIT_SIDE)
#define GetBattlerParty(b)           (((gBattlerPositions[b] & BIT_SIDE) == B_SIDE_PLAYER) ? gPlayerParty : gEnemyParty)
#define GetMovePower(m)              (gBattleMoves[m].power)
#define GetMoveType(m)               (gBattleMoves[m].type)
#define GetMoveEffect(m)             (gBattleMoves[m].effect)
#define GetMoveAccuracy(m)           (gBattleMoves[m].accuracy)
#define GetMoveCategory(m)           (gBattleMoves[m].category)
#define GetBattlerAbility(b)         (gBattleMons[b].ability)
#define IsSpeciesOfType(s, t)        (gSpeciesInfo[s].types[0] == (t) || gSpeciesInfo[s].types[1] == (t))
#define RandomUniform(tag, lo, hi)   ((lo) + (Random() % ((hi) - (lo) + 1)))
#define AI_FLAG_SEQUENCE_SWITCHING   0
#define SWITCH_AFTER_KO              0
#define SWITCH_MID_BATTLE_OPTIONAL   1

#define GEN_1 1
#define GEN_2 2
#define GEN_3 3
#define GEN_4 4
#define GEN_5 5
#define GEN_6 6
#define GEN_7 7
#define GEN_8 8
#define GEN_9 9

#ifndef HOLD_EFFECT_CHOICE_SCARF
#define HOLD_EFFECT_CHOICE_SCARF     0xFE
#endif
#define AI_SCORE_DEFAULT             100
#define SET_SCORE(b, slot, val)      do { } while (0)
#define GetAILastPartyIndex(b)       (PARTY_SIZE - 1)
#define RNG_AI_SCORE_TIE_DOUBLES_MOVE 0
#define RNG_AI_SCORE_TIE_SINGLES      0

struct CompatAiBattleData
{
    u8 chosenMoveIndex[MAX_BATTLERS_COUNT];
    u8 chosenTarget[MAX_BATTLERS_COUNT];
    s32 finalScore[MAX_BATTLERS_COUNT][MAX_BATTLERS_COUNT][MAX_MON_MOVES];
};
static struct CompatAiBattleData sCompatAiBattleData;
#define gAiBattleData (&sCompatAiBattleData)

struct CompatAiThinking
{
    u64 aiFlags[MAX_BATTLERS_COUNT];
    s32 score[MAX_MON_MOVES];
};
static struct CompatAiThinking sCompatAiThinking;
#define gAiThinkingStruct (&sCompatAiThinking)

typedef u16 uq4_12_t;
#define UQ_4_12(x)                   ((u16)((x) * 4096))
#define MOVES_COUNT_ALL              MOVES_COUNT
#define gMovesInfo                   gBattleMoves
#define MoveInfo                     BattleMove
#define DAMAGE_CATEGORY_STATUS       CATEGORY_STATUS
#define DAMAGE_CATEGORY_PHYSICAL     CATEGORY_PHYSICAL
#define DAMAGE_CATEGORY_SPECIAL      CATEGORY_SPECIAL
#define EFFECT_FIXED_PERCENT_DAMAGE  EFFECT_SUPER_FANG
#define gBattleTurnCounter           (gBattleResults.battleTurnCounter)
#define AI_FLAG_OMNISCIENT           0
#define AI_FLAG_MOVE_OMNISCIENCE     0
#define AI_FLAG_ABILITY_OMNISCIENCE  0
#define AI_FLAG_ITEM_OMNISCIENCE     0
#define Sfc32State                   u32
#define HOLD_EFFECT_HEAVY_DUTY_BOOTS 0xFD
#define HOLD_EFFECT_AIR_BALLOON      0xFC
#define HAZARDS_STEALTH_ROCK         1
#define HAZARDS_SPIKES               2
#define IsHazardOnSide(s, h)         (((h) == HAZARDS_SPIKES) && ((gSideStatuses[s] & SIDE_STATUS_SPIKES) != 0))
#define TARGET_ALLY                  MOVE_TARGET_USER_OR_SELECTED
#define TARGET_USER_OR_ALLY          MOVE_TARGET_USER_OR_SELECTED
#define AI_GetBattlerMoveTargetType(b, m) (gBattleMoves[m].target)
#define CanTargetBattler(a, b, m)    TRUE
#define IsBattlerTrapped(a, b)       FALSE
#define STATUS_FIELD_FAIRY_LOCK      FIELD_STATUS_FAIRY_LOCK
#define GetOppositeBattler(b)        ((b) ^ BIT_SIDE)
#define GetActiveBattlerIds(b, p1, p2) do { *(p1) = (b); *(p2) = (b); } while (0)
#define IsPartyMonOnFieldOrChosenToSwitch(b, i, in1, in2) FALSE
#define IsPartyMonPlannedToBeSwitchedInByPartner(i, b) FALSE

#ifndef EFFECT_AFTER_YOU
#define EFFECT_AFTER_YOU 4096
#endif
#ifndef EFFECT_ALLY_SWITCH
#define EFFECT_ALLY_SWITCH 4097
#endif
#ifndef EFFECT_AURORA_VEIL
#define EFFECT_AURORA_VEIL 4098
#endif
#ifndef EFFECT_AUTOTOMIZE
#define EFFECT_AUTOTOMIZE 4099
#endif
#ifndef EFFECT_BELCH
#define EFFECT_BELCH 4100
#endif
#ifndef EFFECT_BESTOW
#define EFFECT_BESTOW 4101
#endif
#ifndef EFFECT_BODY_PRESS
#define EFFECT_BODY_PRESS 4102
#endif
#ifndef EFFECT_CEASELESS_EDGE
#define EFFECT_CEASELESS_EDGE 4103
#endif
#ifndef EFFECT_CELEBRATE
#define EFFECT_CELEBRATE 4104
#endif
#ifndef EFFECT_CHLOROBLAST
#define EFFECT_CHLOROBLAST 4105
#endif
#ifndef EFFECT_CLANGOROUS_SOUL
#define EFFECT_CLANGOROUS_SOUL 4106
#endif
#ifndef EFFECT_COPYCAT
#define EFFECT_COPYCAT 4107
#endif
#ifndef EFFECT_COURT_CHANGE
#define EFFECT_COURT_CHANGE 4108
#endif
#ifndef EFFECT_DARK_VOID
#define EFFECT_DARK_VOID 4109
#endif
#ifndef EFFECT_DEFOG
#define EFFECT_DEFOG 4110
#endif
#ifndef EFFECT_DOODLE
#define EFFECT_DOODLE 4111
#endif
#ifndef EFFECT_DO_NOTHING
#define EFFECT_DO_NOTHING 4112
#endif
#ifndef EFFECT_DRAGON_CHEER
#define EFFECT_DRAGON_CHEER 4113
#endif
#ifndef EFFECT_ELECTRIFY
#define EFFECT_ELECTRIFY 4114
#endif
#ifndef EFFECT_EMBARGO
#define EFFECT_EMBARGO 4115
#endif
#ifndef EFFECT_ENTRAINMENT
#define EFFECT_ENTRAINMENT 4116
#endif
#ifndef EFFECT_FAIRY_LOCK
#define EFFECT_FAIRY_LOCK 4117
#endif
#ifndef EFFECT_FELL_STINGER
#define EFFECT_FELL_STINGER 4118
#endif
#ifndef EFFECT_FINAL_GAMBIT
#define EFFECT_FINAL_GAMBIT 4119
#endif
#ifndef EFFECT_FIRST_TURN_ONLY
#define EFFECT_FIRST_TURN_ONLY 4120
#endif
#ifndef EFFECT_FLOWER_SHIELD
#define EFFECT_FLOWER_SHIELD 4121
#endif
#ifndef EFFECT_GRAVITY
#define EFFECT_GRAVITY 4122
#endif
#ifndef EFFECT_GROWTH
#define EFFECT_GROWTH 4123
#endif
#ifndef EFFECT_GUARD_SPLIT
#define EFFECT_GUARD_SPLIT 4124
#endif
#ifndef EFFECT_GUARD_SWAP
#define EFFECT_GUARD_SWAP 4125
#endif
#ifndef EFFECT_HAPPY_HOUR
#define EFFECT_HAPPY_HOUR 4126
#endif
#ifndef EFFECT_HEALING_WISH
#define EFFECT_HEALING_WISH 4127
#endif
#ifndef EFFECT_HEAL_PULSE
#define EFFECT_HEAL_PULSE 4128
#endif
#ifndef EFFECT_HEART_SWAP
#define EFFECT_HEART_SWAP 4129
#endif
#ifndef EFFECT_HIT_ESCAPE
#define EFFECT_HIT_ESCAPE 4130
#endif
#ifndef EFFECT_HOLD_HANDS
#define EFFECT_HOLD_HANDS 4131
#endif
#ifndef EFFECT_INSTRUCT
#define EFFECT_INSTRUCT 4132
#endif
#ifndef EFFECT_ION_DELUGE
#define EFFECT_ION_DELUGE 4133
#endif
#ifndef EFFECT_JUNGLE_HEALING
#define EFFECT_JUNGLE_HEALING 4134
#endif
#ifndef EFFECT_LASER_FOCUS
#define EFFECT_LASER_FOCUS 4135
#endif
#ifndef EFFECT_LAST_RESORT
#define EFFECT_LAST_RESORT 4136
#endif
#ifndef EFFECT_LIFE_DEW
#define EFFECT_LIFE_DEW 4137
#endif
#ifndef EFFECT_LUNAR_DANCE
#define EFFECT_LUNAR_DANCE 4138
#endif
#ifndef EFFECT_MAGIC_ROOM
#define EFFECT_MAGIC_ROOM 4139
#endif
#ifndef EFFECT_MAT_BLOCK
#define EFFECT_MAT_BLOCK 4140
#endif
#ifndef EFFECT_MAX_HP_50_RECOIL
#define EFFECT_MAX_HP_50_RECOIL 4141
#endif
#ifndef EFFECT_ME_FIRST
#define EFFECT_ME_FIRST 4142
#endif
#ifndef EFFECT_MIRACLE_EYE
#define EFFECT_MIRACLE_EYE 4143
#endif
#ifndef EFFECT_NON_VOLATILE_STATUS
#define EFFECT_NON_VOLATILE_STATUS 4144
#endif
#ifndef EFFECT_NO_RETREAT
#define EFFECT_NO_RETREAT 4145
#endif
#ifndef EFFECT_OVERWRITE_ABILITY
#define EFFECT_OVERWRITE_ABILITY 4146
#endif
#ifndef EFFECT_PARTING_SHOT
#define EFFECT_PARTING_SHOT 4147
#endif
#ifndef EFFECT_POWDER
#define EFFECT_POWDER 4148
#endif
#ifndef EFFECT_POWER_SPLIT
#define EFFECT_POWER_SPLIT 4149
#endif
#ifndef EFFECT_POWER_SWAP
#define EFFECT_POWER_SWAP 4150
#endif
#ifndef EFFECT_POWER_TRICK
#define EFFECT_POWER_TRICK 4151
#endif
#ifndef EFFECT_PSYSHOCK
#define EFFECT_PSYSHOCK 4152
#endif
#ifndef EFFECT_PURIFY
#define EFFECT_PURIFY 4153
#endif
#ifndef EFFECT_QUASH
#define EFFECT_QUASH 4154
#endif
#ifndef EFFECT_REFLECT_DAMAGE
#define EFFECT_REFLECT_DAMAGE 4155
#endif
#ifndef EFFECT_REFLECT_TYPE
#define EFFECT_REFLECT_TYPE 4156
#endif
#ifndef EFFECT_ROOST
#define EFFECT_ROOST 4157
#endif
#ifndef EFFECT_ROTOTILLER
#define EFFECT_ROTOTILLER 4158
#endif
#ifndef EFFECT_SHED_TAIL
#define EFFECT_SHED_TAIL 4159
#endif
#ifndef EFFECT_SHORE_UP
#define EFFECT_SHORE_UP 4160
#endif
#ifndef EFFECT_SPEED_SWAP
#define EFFECT_SPEED_SWAP 4161
#endif
#ifndef EFFECT_STAT_CHANGE
#define EFFECT_STAT_CHANGE 4162
#endif
#ifndef EFFECT_STAT_CHANGE_MAGNETIC
#define EFFECT_STAT_CHANGE_MAGNETIC 4163
#endif
#ifndef EFFECT_STAT_CHANGE_ON_STATUS
#define EFFECT_STAT_CHANGE_ON_STATUS 4164
#endif
#ifndef EFFECT_STEALTH_ROCK
#define EFFECT_STEALTH_ROCK 4165
#endif
#ifndef EFFECT_STEEL_ROLLER
#define EFFECT_STEEL_ROLLER 4166
#endif
#ifndef EFFECT_STICKY_WEB
#define EFFECT_STICKY_WEB 4167
#endif
#ifndef EFFECT_STONE_AXE
#define EFFECT_STONE_AXE 4168
#endif
#ifndef EFFECT_STRENGTH_SAP
#define EFFECT_STRENGTH_SAP 4169
#endif
#ifndef EFFECT_STUFF_CHEEKS
#define EFFECT_STUFF_CHEEKS 4170
#endif
#ifndef EFFECT_SUCKER_PUNCH
#define EFFECT_SUCKER_PUNCH 4171
#endif
#ifndef EFFECT_TAILWIND
#define EFFECT_TAILWIND 4172
#endif
#ifndef EFFECT_TAKE_HEART
#define EFFECT_TAKE_HEART 4173
#endif
#ifndef EFFECT_TEATIME
#define EFFECT_TEATIME 4174
#endif
#ifndef EFFECT_TELEKINESIS
#define EFFECT_TELEKINESIS 4175
#endif
#ifndef EFFECT_TERRAIN
#define EFFECT_TERRAIN 4176
#endif
#ifndef EFFECT_TIDY_UP
#define EFFECT_TIDY_UP 4177
#endif
#ifndef EFFECT_TOXIC_SPIKES
#define EFFECT_TOXIC_SPIKES 4178
#endif
#ifndef EFFECT_TOXIC_THREAD
#define EFFECT_TOXIC_THREAD 4179
#endif
#ifndef EFFECT_TRICK_ROOM
#define EFFECT_TRICK_ROOM 4180
#endif
#ifndef EFFECT_TWO_TURNS_ATTACK
#define EFFECT_TWO_TURNS_ATTACK 4181
#endif
#ifndef EFFECT_UPPER_HAND
#define EFFECT_UPPER_HAND 4182
#endif
#ifndef EFFECT_WEATHER
#define EFFECT_WEATHER 4183
#endif
#ifndef EFFECT_WEATHER_AND_SWITCH
#define EFFECT_WEATHER_AND_SWITCH 4184
#endif
#ifndef EFFECT_WONDER_ROOM
#define EFFECT_WONDER_ROOM 4185
#endif
#define AI_FLAG_CONSERVATIVE 0
#define AI_FLAG_RISKY 0
#define TARGET_USER MOVE_TARGET_USER
#define IsBattleMoveSpecial(m) (gBattleMoves[m].category == CATEGORY_SPECIAL)

#ifndef HOLD_EFFECT_BLACK_SLUDGE
#define HOLD_EFFECT_BLACK_SLUDGE 4352
#endif
#ifndef HOLD_EFFECT_CHOICE_SPECS
#define HOLD_EFFECT_CHOICE_SPECS 4353
#endif
#ifndef HOLD_EFFECT_CLEAR_AMULET
#define HOLD_EFFECT_CLEAR_AMULET 4354
#endif
#ifndef HOLD_EFFECT_COVERT_CLOAK
#define HOLD_EFFECT_COVERT_CLOAK 4355
#endif
#ifndef HOLD_EFFECT_CUSTAP_BERRY
#define HOLD_EFFECT_CUSTAP_BERRY 4356
#endif
#ifndef HOLD_EFFECT_EJECT_PACK
#define HOLD_EFFECT_EJECT_PACK 4357
#endif
#ifndef HOLD_EFFECT_EVIOLITE
#define HOLD_EFFECT_EVIOLITE 4358
#endif
#ifndef HOLD_EFFECT_FOCUS_SASH
#define HOLD_EFFECT_FOCUS_SASH 4359
#endif
#ifndef HOLD_EFFECT_LIFE_ORB
#define HOLD_EFFECT_LIFE_ORB 4360
#endif
#ifndef HOLD_EFFECT_POWER_HERB
#define HOLD_EFFECT_POWER_HERB 4361
#endif
#ifndef HOLD_EFFECT_PROTECTIVE_PADS
#define HOLD_EFFECT_PROTECTIVE_PADS 4362
#endif
#ifndef HOLD_EFFECT_ROCKY_HELMET
#define HOLD_EFFECT_ROCKY_HELMET 4363
#endif
#ifndef HOLD_EFFECT_SAFETY_GOGGLES
#define HOLD_EFFECT_SAFETY_GOGGLES 4364
#endif
#ifndef HOLD_EFFECT_WEAKNESS_POLICY
#define HOLD_EFFECT_WEAKNESS_POLICY 4365
#endif
#ifndef HOLD_EFFECT_WHITE_HERB
#define HOLD_EFFECT_WHITE_HERB 4366
#endif
#ifndef AI_FLAG_POWERFUL_STATUS
#define AI_FLAG_POWERFUL_STATUS 0
#endif
#ifndef AI_FLAG_PREFER_HIGHEST_DAMAGE_MOVE
#define AI_FLAG_PREFER_HIGHEST_DAMAGE_MOVE 0
#endif
#ifndef AI_FLAG_SMART_SWITCHING
#define AI_FLAG_SMART_SWITCHING 0
#endif
#ifndef AI_FLAG_TRY_TO_FAINT
#define AI_FLAG_TRY_TO_FAINT 0
#endif
#ifndef MOVE_EFFECT_ABSORB
#define MOVE_EFFECT_ABSORB 4608
#endif
#ifndef MOVE_EFFECT_FREEZE_OR_FROSTBITE
#define MOVE_EFFECT_FREEZE_OR_FROSTBITE 4609
#endif
#ifndef MOVE_EFFECT_STAT_MINUS
#define MOVE_EFFECT_STAT_MINUS 4610
#endif
#ifndef MOVE_EFFECT_STAT_PLUS
#define MOVE_EFFECT_STAT_PLUS 4611
#endif
#ifndef MOVE_EFFECT_THROAT_CHOP
#define MOVE_EFFECT_THROAT_CHOP 4612
#endif
#define GIMMICK_NONE 0
#define IsExplosionMove(m) (gBattleMoves[m].effect == EFFECT_EXPLOSION)
#define MoveHasAdditionalEffectSelf(m, e) FALSE
#define GetSpeciesAbility(s, idx) (gSpeciesInfo[s].abilities[idx])
struct AdditionalEffect { u16 moveEffect; u8 self; u8 speed; u8 attack; u8 spAtk; u8 defense; u8 spDef; u8 accuracy; u8 chance; u8 sheerForceOverride; struct { u8 absorbPercentage; } argument; };
#define GetMoveAdditionalEffectById(m, idx) ((const struct AdditionalEffect *)NULL)
static inline u16 CompatTypeEff(u8 atkType, u8 defType) {
    u16 mult = 4096;
    u32 i = 0;
    while (gTypeEffectiveness[i] != TYPE_ENDTABLE) {
        if (gTypeEffectiveness[i] == TYPE_FORESIGHT) { i += 3; continue; }
        if (gTypeEffectiveness[i] == atkType && gTypeEffectiveness[i+1] == defType)
            mult = (mult * gTypeEffectiveness[i+2]) / 10;
        i += 3;
    }
    return mult;
}


struct CompatAbilityInfo { s8 aiRating; };
static const struct CompatAbilityInfo sCompatAbilitiesInfo[1] = {{0}};
#define gAbilitiesInfo sCompatAbilitiesInfo
#define GetSpeciesLevelUpLearnset(s) (gLevelUpLearnsets[s])
#define GetSpeciesTeachableLearnset(s) ((const u16 *)NULL)
#define IsValidForBattle(m) TRUE
#define IsAceMon(b, s) FALSE
#define HAZARDS_STICKY_WEB 3
#define GetSpeciesBaseAttack(s) (gSpeciesInfo[s].baseAttack)
#define GetSpeciesBaseSpAttack(s) (gSpeciesInfo[s].baseSpAttack)
#define MoveHasAdditionalEffect(m, e) FALSE
#define GetMovePriority(m) (gBattleMoves[m].priority)
#define IsBattlerAlly(a, b) ((gBattlerPositions[a] & BIT_SIDE) == (gBattlerPositions[b] & BIT_SIDE))
struct AiCalcValues { u16 move; u32 weather; u32 terrain; u8 gimmickAtk; u16 typeEffectiveness; };
static inline struct SimulatedDamage AI_CalcDamage(struct AiCalcValues *calc, u8 atk, u8 def) {
    struct SimulatedDamage sd;
    s32 d = CalculateBaseDamage(&gBattleMons[atk], &gBattleMons[def], calc->move,
                                gSideStatuses[gBattlerPositions[def] & BIT_SIDE],
                                0, gBattleMoves[calc->move].type, atk, def);
    sd.minimum = (d * 85) / 100;
    sd.median = (d * 92) / 100;
    sd.maximum = d;
    calc->typeEffectiveness = 4096;
    return sd;
}


#define B_TERRAIN_ELECTRIC FIELD_STATUS_ELECTRIC_TERRAIN
#define B_TERRAIN_MISTY    FIELD_STATUS_MISTY_TERRAIN
#define B_TERRAIN_GRASSY   FIELD_STATUS_GRASSY_TERRAIN
#define B_TERRAIN_PSYCHIC  FIELD_STATUS_PSYCHIC_TERRAIN
#define AI_IsBattlerGrounded(b) IsBattlerGrounded(b)
#define IsBattleMoveStatus(m) (gBattleMoves[m].category == CATEGORY_STATUS)
#define MoveIsAffectedBySheerForce(m) FALSE


#define IsBattlersFirstTurn(b) (gDisableStructs[b].isFirstTurn != 0)
struct CompatPartyState { u16 usedHeldItem; u8 ateBerry; };
static const struct CompatPartyState sCompatPartyState = {0, 0};
#define GetBattlerPartyState(b) (&sCompatPartyState)
#define ShouldCureStatus(a, b, d) FALSE
#define AnyPartyMemberStatused(b, s) FALSE
#define HAZARDS_TOXIC_SPIKES 4
#define BATTLE_WEATHER_RAIN B_WEATHER_RAIN
#define BATTLE_WEATHER_SUN B_WEATHER_SUN
#define BATTLE_WEATHER_SANDSTORM B_WEATHER_SANDSTORM
#define BATTLE_WEATHER_HAIL B_WEATHER_HAIL
#define BATTLE_WEATHER_SNOW B_WEATHER_SNOW
#define B_WEATHER_PRIMAL_ANY (B_WEATHER_RAIN_PRIMAL | B_WEATHER_SUN_PRIMAL)
#define GetMoveNonVolatileStatus(m) 0


#define B_TERRAIN_NONE 0
#define CanUseLastResort(b) FALSE
#define GetMoveWeatherType(m) 0
#define GetMoveCriticalHitStage(m) 0
#define IsSoundMove(m) FALSE
#define GetPartnerBattler(b) ((b) ^ BIT_FLANK)

#endif // GUARD_BATTLE_AI_DISTILL_COMPAT_H
