#include "global.h"
#include "battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"
#include "battle_util.h"
#include "battle_main.h"
#include "item.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/moves.h"

static struct AiLogicData sAiLogicData;
struct AiLogicData *gAiLogicData = &sAiLogicData;

bool32 IsBattlerAlive(u8 battler)
{
    if (battler >= gBattlersCount)
        return FALSE;
    return (gBattleMons[battler].hp != 0);
}

u16 AI_GetAbility(u8 battler)
{
    if (battler >= gBattlersCount)
        return ABILITY_NONE;
    return gBattleMons[battler].ability;
}

u16 AI_GetHoldEffect(u8 battler)
{
    if (battler >= gBattlersCount)
        return 0;
    return GetItemHoldEffect(gBattleMons[battler].item);
}

bool32 AI_IsAbilityOnSide(u8 battler, u16 ability)
{
    u8 side = gBattlerPositions[battler] & BIT_SIDE;
    u32 i;
    for (i = 0; i < gBattlersCount; i++)
    {
        if ((gBattlerPositions[i] & BIT_SIDE) == side && IsBattlerAlive(i) && gBattleMons[i].ability == ability)
            return TRUE;
    }
    return FALSE;
}

bool32 AI_HasMove(u8 battler, u16 move)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (gBattleMons[battler].moves[i] == move)
            return TRUE;
    }
    return FALSE;
}

bool32 AI_HasMoveEffect(u8 battler, u16 effect)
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

u32 AI_GetBattlerType(u8 battler, u8 index)
{
    if (battler >= gBattlersCount || index >= 2)
        return TYPE_MYSTERY;
    return gBattleMons[battler].types[index];
}

bool32 AI_IsBattlerType(u8 battler, u8 type)
{
    return (gBattleMons[battler].types[0] == type || gBattleMons[battler].types[1] == type);
}
