#include "global.h"
#include "battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"
#include "battle_ai_switch.h"
#include "pokemon.h"
#include "battle_main.h"
#include "constants/abilities.h"
#include "constants/moves.h"

static u16 GetSwitchTypeEffectiveness(u8 moveType, u8 defType1, u8 defType2)
{
    u16 mult = 40;
    u32 i = 0;
    while (gTypeEffectiveness[i] != TYPE_ENDTABLE)
    {
        if (gTypeEffectiveness[i] == TYPE_FORESIGHT)
        {
            i += 3;
            continue;
        }
        if (gTypeEffectiveness[i] == moveType)
        {
            if (gTypeEffectiveness[i + 1] == defType1)
                mult = (mult * gTypeEffectiveness[i + 2]) / 10;
            if (defType2 != defType1 && gTypeEffectiveness[i + 1] == defType2)
                mult = (mult * gTypeEffectiveness[i + 2]) / 10;
        }
        i += 3;
    }
    return mult;
}

s32 AI_GetSwitchinScore(u8 battler, u8 partyId, u8 opposingBattler)
{
    struct Pokemon *mon;
    u16 species;
    u16 hp, maxHp;
    u16 ability;
    s32 score = 0;
    u32 i;

    if ((gBattlerPositions[battler] & BIT_SIDE) == B_SIDE_PLAYER)
        mon = &gPlayerParty[partyId];
    else
        mon = &gEnemyParty[partyId];

    hp = GetMonData(mon, MON_DATA_HP);
    maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    if (hp == 0 || maxHp == 0)
        return -1000;

    species = GetMonData(mon, MON_DATA_SPECIES);
    ability = GetMonAbility(mon);

    // Favor healthy switch-ins
    score += (hp * 20) / maxHp;

    // Evaluate offensive moves against opposingBattler
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = GetMonData(mon, MON_DATA_MOVE1 + i);
        if (move != MOVE_NONE && gBattleMoves[move].power > 0)
        {
            u8 moveType = gBattleMoves[move].type;
            u8 defType1 = gBattleMons[opposingBattler].types[0];
            u8 defType2 = gBattleMons[opposingBattler].types[1];
            u16 mult = GetSwitchTypeEffectiveness(moveType, defType1, defType2);
            if (mult >= 80) // Super effective (2x or 4x in 40-base)
                score += 15;
            else if (mult == 0)
                score -= 10;
        }
    }

    // Penalize if weak to opposing STAB
    for (i = 0; i < 2; i++)
    {
        u8 atkType = gBattleMons[opposingBattler].types[i];
        u8 monType1 = gSpeciesInfo[species].types[0];
        u8 monType2 = gSpeciesInfo[species].types[1];
        u16 mult = GetSwitchTypeEffectiveness(atkType, monType1, monType2);
        if (mult >= 80)
            score -= 15;
        else if (mult == 0)
            score += 15;
    }

    if (ability == ABILITY_INTIMIDATE || ability == ABILITY_REGENERATOR)
        score += 10;

    return score;
}

bool32 AI_ShouldSwitch(u8 battler)
{
    u8 opposingBattler = battler ^ BIT_SIDE;
    u8 i;
    s32 currentScore = 0;
    s32 bestScore = -1000;

    if (!IsBattlerAlive(battler) || !IsBattlerAlive(opposingBattler))
        return FALSE;

    // Simple threshold check: if current mon has < 25% HP and a much better switch exists
    if ((gBattleMons[battler].hp * 4) < gBattleMons[battler].maxHP)
        currentScore -= 10;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        s32 score = AI_GetSwitchinScore(battler, i, opposingBattler);
        if (score > bestScore)
            bestScore = score;
    }

    return (bestScore >= currentScore + 25);
}
