#ifndef GUARD_BATTLE_AI_MAIN_H
#define GUARD_BATTLE_AI_MAIN_H

#include "battle.h"

struct SimulatedDamage
{
    s32 minimum;
    s32 median;
    s32 maximum;
};

struct AiLogicData
{
    u16 abilities[MAX_BATTLERS_COUNT];
    u16 items[MAX_BATTLERS_COUNT];
    u16 holdEffects[MAX_BATTLERS_COUNT];
    u8 holdEffectParams[MAX_BATTLERS_COUNT];
    u16 predictedMoves[MAX_BATTLERS_COUNT];
    u8 hpPercents[MAX_BATTLERS_COUNT];
    u16 speedStats[MAX_BATTLERS_COUNT];
    u8 shouldSwitch;
    u8 mostSuitableMonId[MAX_BATTLERS_COUNT];
    u8 moveLimitations[MAX_BATTLERS_COUNT];
    struct SimulatedDamage simulatedDmg[MAX_BATTLERS_COUNT][MAX_BATTLERS_COUNT][MAX_MON_MOVES];
};

extern struct AiLogicData *gAiLogicData;

u8 AI_ChooseBestMove(u8 battlerAtk, u8 battlerDef);

#endif // GUARD_BATTLE_AI_MAIN_H
