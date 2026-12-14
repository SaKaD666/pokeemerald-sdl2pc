#ifndef GUARD_BATTLE_AI_SWITCH_H
#define GUARD_BATTLE_AI_SWITCH_H

#include "battle.h"

s32 AI_GetSwitchinScore(u8 battler, u8 partyId, u8 opposingBattler);
bool32 AI_ShouldSwitch(u8 battler);

#endif // GUARD_BATTLE_AI_SWITCH_H
