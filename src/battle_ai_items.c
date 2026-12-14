#include "global.h"
#include "battle.h"
#include "battle_ai_items.h"
#include "battle_ai_util.h"
#include "item.h"
#include "constants/battle.h"
#include "constants/items.h"

static bool32 AI_ShouldHealMon(u8 battler)
{
    u16 hp = gBattleMons[battler].hp;
    u16 maxHp = gBattleMons[battler].maxHP;

    if (hp == 0 || maxHp == 0)
        return FALSE;

    // Heal if below 35% HP
    return ((hp * 100) / maxHp < 35);
}

bool32 AI_ShouldUseItem(u8 battler)
{
    u32 i;
    u8 validMons = 0;

    if (!IsBattlerAlive(battler))
        return FALSE;

    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER))
        return FALSE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gEnemyParty[i], MON_DATA_HP) != 0)
            validMons++;
    }

    if (validMons == 0)
        return FALSE;

    if (AI_ShouldHealMon(battler))
    {
        for (i = 0; i < ARRAY_COUNT(gBattleResources->battleHistory->trainerItems); i++)
        {
            u16 item = gBattleResources->battleHistory->trainerItems[i];
            if (item == ITEM_FULL_RESTORE || item == ITEM_MAX_POTION || item == ITEM_HYPER_POTION || item == ITEM_SUPER_POTION || item == ITEM_POTION)
                return TRUE;
        }
    }

    if (gBattleMons[battler].status1 & (STATUS1_SLEEP | STATUS1_FREEZE | STATUS1_BURN | STATUS1_PARALYSIS | STATUS1_POISON | STATUS1_TOXIC_POISON))
    {
        for (i = 0; i < ARRAY_COUNT(gBattleResources->battleHistory->trainerItems); i++)
        {
            u16 item = gBattleResources->battleHistory->trainerItems[i];
            if (item == ITEM_FULL_RESTORE || item == ITEM_FULL_HEAL)
                return TRUE;
        }
    }

    return FALSE;
}
