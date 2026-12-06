#ifndef GUARD_QOL_FIELD_MOVES_H
#define GUARD_QOL_FIELD_MOVES_H

//#define QOL_NO_MESSAGING

bool32 PartyHasMonLearnsKnowsFieldMove(u16 move);
bool32 CanUseCut(s16 x, s16 y);
const u8 *UseCut(void);
bool32 CanUseRockSmash(s16 x, s16 y);
const u8 *UseRockSmash(void);
bool32 CanUseStrength(void);
const u8 *UseStrength(void);
bool32 CanUseSurf(void);
const u8 *UseSurf(void);
bool32 CanUseWaterfall(void);
const u8 *UseWaterfall(void);
bool32 CanUseDiveDown(void);
bool32 CanUseDiveEmerge(void);
const u8 *UseDive(void);
bool32 CanUseFlash(void);
void TryUseFlash(void);
bool32 CanUseFly(void);
void UseFly(void);

#endif // GUARD_QOL_FIELD_MOVES_H
