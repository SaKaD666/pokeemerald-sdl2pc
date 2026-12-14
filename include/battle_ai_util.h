#ifndef GUARD_BATTLE_AI_UTIL_H
#define GUARD_BATTLE_AI_UTIL_H

#include "battle.h"
#include "battle_ai_main.h"

bool32 IsBattlerAlive(u8 battler);
bool32 AI_IsAbilityOnSide(u8 battler, u16 ability);
u16 AI_GetAbility(u8 battler);
u16 AI_GetHoldEffect(u8 battler);
bool32 AI_HasMove(u8 battler, u16 move);
bool32 AI_HasMoveEffect(u8 battler, u16 effect);
u32 AI_GetBattlerType(u8 battler, u8 index);
bool32 AI_IsBattlerType(u8 battler, u8 type);

#endif // GUARD_BATTLE_AI_UTIL_H
