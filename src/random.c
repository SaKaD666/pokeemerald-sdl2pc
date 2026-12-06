#include "global.h"
#include "random.h"

EWRAM_DATA static u8 sUnknown = 0;
EWRAM_DATA static u32 sRandCount = 0;

// IWRAM common
COMMON_DATA u32 gRngValue = 0;
COMMON_DATA u32 gRng2Value = 0;

#ifdef PLATFORM_SDL2
static u64 sPcgState = 0x853c49e6748fea9bULL;
static u64 sPcgState2 = 0x853c49e6748fea9bULL;
static u32 sLastRngValue = 0;
static const u64 sPcgInc = 0xda3e39cb94b95bdbULL;
static const u64 sPcgInc2 = 0x14057b7ef767814fULL;

static u32 Pcg32Next(u64 *state, u64 inc)
{
    u64 oldstate = *state;
    u32 xorshifted;
    u32 rot;

    *state = oldstate * 6364136223846793005ULL + inc;
    xorshifted = (u32)(((oldstate >> 18u) ^ oldstate) >> 27u);
    rot = (u32)(oldstate >> 59u);
    return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

static void Pcg32Seed(u64 *state, u64 inc, u64 initstate)
{
    *state = 0U;
    Pcg32Next(state, inc);
    *state += initstate;
    Pcg32Next(state, inc);
}

u16 Random(void)
{
    if (gRngValue != sLastRngValue)
        Pcg32Seed(&sPcgState, sPcgInc, gRngValue);
    gRngValue = Pcg32Next(&sPcgState, sPcgInc);
    sLastRngValue = gRngValue;
    sRandCount++;
    return gRngValue >> 16;
}

void SeedRng(u16 seed)
{
    Pcg32Seed(&sPcgState, sPcgInc, seed);
    gRngValue = (u32)(sPcgState >> 32);
    sLastRngValue = gRngValue;
    sUnknown = 0;
}

void SeedRng2(u16 seed)
{
    Pcg32Seed(&sPcgState2, sPcgInc2, seed);
    gRng2Value = (u32)(sPcgState2 >> 32);
}

u16 Random2(void)
{
    gRng2Value = Pcg32Next(&sPcgState2, sPcgInc2);
    return gRng2Value >> 16;
}
#else
u16 Random(void)
{
    gRngValue = ISO_RANDOMIZE1(gRngValue);
    sRandCount++;
    return gRngValue >> 16;
}

void SeedRng(u16 seed)
{
    gRngValue = seed;
    sUnknown = 0;
}

void SeedRng2(u16 seed)
{
    gRng2Value = seed;
}

u16 Random2(void)
{
    gRng2Value = ISO_RANDOMIZE1(gRng2Value);
    return gRng2Value >> 16;
}
#endif
