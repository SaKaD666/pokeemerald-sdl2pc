#include "global.h"
#include "music_player.h"
#include "sound_mixer.h"
#include "mp2k_common.h"
#include "agbplay_c.h"

void Platform_QueueAudio(float *audioBuffer, s32 bytesPerFrame);

u32 umul3232H32(u32 a, u32 b) { return (u32)(((u64)a * (u64)b) >> 32); }
void TrackStop(struct MP2KPlayerState *unused1, struct MP2KTrack *unused2) { (void)unused1; (void)unused2; }
void MPlayJumpTableCopy(void **mplayJumpTable)
{
    extern void *const gMPlayJumpTableTemplate[];
    memcpy(mplayJumpTable, gMPlayJumpTableTemplate, 36 * sizeof(void *));
}
void MP2KPlayerMain(void *unused) { (void)unused; }
void MP2KClearChain(void *unused) { (void)unused; }
void SoundMainBTM(void *ptr) { memset(ptr, 0, 64); }

void m4aSoundVSync(void)
{
    struct SoundMixerState *mixer = SOUND_MIXER_INFO_PTR;
    if (mixer->lockStatus - PLAYER_UNLOCKED <= 1)
    {
        static float agbplayBuf[2048 * 2];
        if (mixer->samplesPerFrame <= 2048 && agbplay_process(agbplayBuf, (size_t)mixer->samplesPerFrame) == 0)
        {
            Platform_QueueAudio(agbplayBuf, mixer->samplesPerFrame * 2 * (s32)sizeof(float));
        }
        if ((s8)(--mixer->dmaCounter) <= 0)
            mixer->dmaCounter = mixer->framesPerDmaCycle;
    }
}
