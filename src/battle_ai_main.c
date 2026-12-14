#include "global.h"
#include "battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"
#include "battle_ai_field_statuses.h"
#include "pokemon.h"
#include "random.h"
#include "constants/battle.h"
#include "constants/battle_move_effects.h"
#include "constants/moves.h"

static s32 AI_ScoreMoveModern(u8 battlerAtk, u8 battlerDef, u16 move)
{
    s32 score = 100;
    s32 dmg;

    if (move == MOVE_NONE)
        return -1000;

    if (gBattleMoves[move].power > 0)
    {
        dmg = CalculateBaseDamage(&gBattleMons[battlerAtk], &gBattleMons[battlerDef], move,
                                  gSideStatuses[gBattlerPositions[battlerDef] & BIT_SIDE],
                                  0, gBattleMoves[move].type, battlerAtk, battlerDef);
        if (dmg >= gBattleMons[battlerDef].hp)
            score += 30;
        else if (gBattleMons[battlerDef].maxHP > 0)
            score += (dmg * 20) / gBattleMons[battlerDef].maxHP;
    }
    else
    {
        score += CalcWeatherScore(battlerAtk, battlerDef, move, gAiLogicData);
        if (gBattleMoves[move].effect == EFFECT_RESTORE_HP
         && (gBattleMons[battlerAtk].hp * 2) < gBattleMons[battlerAtk].maxHP)
            score += 15;
    }

    return score;
}

u8 AI_ChooseBestMove(u8 battlerAtk, u8 battlerDef)
{
    u8 bestMoveIdx = 0;
    s32 bestScore = -10000;
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gBattleMons[battlerAtk].moves[i];
        s32 score;

        if (move == MOVE_NONE || gBattleMons[battlerAtk].pp[i] == 0)
            continue;

        score = AI_ScoreMoveModern(battlerAtk, battlerDef, move);
        if (score > bestScore)
        {
            bestScore = score;
            bestMoveIdx = i;
        }
    }

    return bestMoveIdx;
}
