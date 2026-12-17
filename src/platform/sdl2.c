#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "platform/debug_tools.h"

#ifdef BOTIS_DEBUG_TOOLS
#include <stdarg.h>
#include <sys/stat.h>
#endif

#ifndef __SWITCH__
#include "embedded_icon.h"
#endif



#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <xinput.h>
#endif

#include <SDL2/SDL.h>
#ifdef PLATFORM_VULKAN
#include "platform/vulkan_video.h"
#endif

#include "global.h"
#include "platform/gfx.h"
#include "dma3.h"
#include "platform.h"
#include "rtc.h"
#include "gba/defines.h"
#include "gba/m4a_internal.h"
#include "agbplay_c.h"
#include <dirent.h>

static uint8_t *sAgbplayRomBuf = NULL;
static size_t sAgbplayRomSize = 0;

void RomGraphics_Init(void);

const uint8_t *Platform_GetRomData(size_t *outSize)
{
    if (outSize)
        *outSize = sAgbplayRomSize;
    return sAgbplayRomBuf;
}
#include "gba/flash_internal.h"
#include "platform/dma.h"
#include "platform/framedraw.h"
#include "platform/system.h"

extern void (*const gIntrTable[])(void);

SDL_Thread *mainLoopThread;
SDL_Window *sdlWindow;
#ifdef __SWITCH__
static SDL_Joystick *sdlJoystick = NULL;
#endif
#ifndef PLATFORM_VULKAN
SDL_Renderer *sdlRenderer;
SDL_Texture *sdlTexture;
#endif
static uint16_t videoFrame[DISPLAY_WIDTH * DISPLAY_HEIGHT];
SDL_sem *vBlankSemaphore;
SDL_atomic_t isFrameAvailable;
bool speedUp = false;
unsigned int videoScale = 1;
#ifndef PLATFORM_VULKAN
bool videoScaleChanged = false;
#endif
bool isRunning = true;
bool paused = false;
bool windowPaused = false;
double simTime = 0;
double lastGameTime = 0;
double curGameTime = 0;
double fixedTimestep = 1.0 / 60.0; // 16.666667ms
double timeScale = 1.0;
struct SiiRtcInfo internalClock;

static const char *sSavePath = NULL;

extern void AgbMain(void);
extern void MainLoop(void);
#include <setjmp.h>
extern void DoSoftReset(void);
extern void PortableSoftReset(void);
static jmp_buf sSoftResetJmp;
static bool sSoftResetJmpReady = false;

int DoMain(void *param);
void ProcessEvents(void);
void VDraw(void);

static void ReadSaveFile(const char *path);
static void StoreSaveFile(void);

static void UpdateInternalClock(void);

#ifdef BOTIS_DEBUG_TOOLS
#include "gpu_regs.h"
bool32 IsWideFieldUi(void);

static FILE *sDebugLogFile = NULL;
#ifdef BOTIS_DEBUG_TOOLS
static u16 sDebugMinuteOffset = 0;
static u8 sDebugSeasonOffset = 0;

u8 DebugGetSeasonOffset(void)
{
    return sDebugSeasonOffset;
}
#endif

void DebugLogInit(void)
{
    if (sDebugLogFile != NULL)
        fclose(sDebugLogFile);
    sDebugLogFile = fopen("botis_debug.log", "w");
    if (sDebugLogFile != NULL)
    {
        fprintf(sDebugLogFile, "=== Botis Debug Log Started ===\n");
        fflush(sDebugLogFile);
    }
}

void DebugLog(const char *fmt, ...)
{
    va_list args;

    if (sDebugLogFile == NULL)
        sDebugLogFile = fopen("botis_debug.log", "a");
    if (sDebugLogFile == NULL)
        return;

    va_start(args, fmt);
    vfprintf(sDebugLogFile, fmt, args);
    va_end(args);
    fputc('\n', sDebugLogFile);
    fflush(sDebugLogFile);
}

static void DebugWriteBinaryFile(const char *path, const void *data, size_t size)
{
    FILE *f = fopen(path, "wb");
    if (f != NULL)
    {
        fwrite(data, 1, size, f);
        fclose(f);
    }
}

#include "malloc.h"
#include "task.h"
#include "window.h"
#include "platform/ppu_tilepool.h"

void DebugDumpSnapshot(void)
{
    static unsigned int sDumpIndex = 0;
    char path[128];
    FILE *f;
    SDL_Surface *surface = NULL;

    mkdir("debug_dump", 0755);

    snprintf(path, sizeof(path), "debug_dump/%03u_state.txt", sDumpIndex);
    f = fopen(path, "w");
    if (f != NULL)
    {
        fprintf(f, "=== Botis Snapshot ===\n");
        fprintf(f, "Display: %dx%d wideFieldUi=%u\n",
                DISPLAY_WIDTH, DISPLAY_HEIGHT, IsWideFieldUi());
        fprintf(f, "DISPCNT=0x%04X\n", GetGpuReg(REG_OFFSET_DISPCNT));
        fprintf(f, "BG0CNT=0x%04X HOFS=%u VOFS=%u\n",
                GetGpuReg(REG_OFFSET_BG0CNT),
                GetGpuReg(REG_OFFSET_BG0HOFS),
                GetGpuReg(REG_OFFSET_BG0VOFS));
        fprintf(f, "BG1CNT=0x%04X HOFS=%u VOFS=%u\n",
                GetGpuReg(REG_OFFSET_BG1CNT),
                GetGpuReg(REG_OFFSET_BG1HOFS),
                GetGpuReg(REG_OFFSET_BG1VOFS));
        fprintf(f, "BG2CNT=0x%04X HOFS=%u VOFS=%u\n",
                GetGpuReg(REG_OFFSET_BG2CNT),
                GetGpuReg(REG_OFFSET_BG2HOFS),
                GetGpuReg(REG_OFFSET_BG2VOFS));
        fprintf(f, "BG3CNT=0x%04X HOFS=%u VOFS=%u\n",
                GetGpuReg(REG_OFFSET_BG3CNT),
                GetGpuReg(REG_OFFSET_BG3HOFS),
                GetGpuReg(REG_OFFSET_BG3VOFS));
        fprintf(f, "BLDCNT=0x%04X BLDALPHA=0x%04X BLDY=0x%04X\n",
                GetGpuReg(REG_OFFSET_BLDCNT),
                GetGpuReg(REG_OFFSET_BLDALPHA),
                GetGpuReg(REG_OFFSET_BLDY));
        fprintf(f, "WININ=0x%04X WINOUT=0x%04X\n",
                GetGpuReg(REG_OFFSET_WININ),
                GetGpuReg(REG_OFFSET_WINOUT));

        HeapDebug_Dump(f);
        {
            u32 activeTasks = 0, activeSprites = 0, activeWindows = 0;
            u32 i;
            for (i = 0; i < NUM_TASKS; i++)
                if (gTasks[i].isActive) activeTasks++;
            for (i = 0; i < MAX_SPRITES; i++)
                if (gSprites[i].inUse) activeSprites++;
            for (i = 0; i < WINDOWS_MAX; i++)
                if (gWindows[i].window.bg != 0xFF) activeWindows++;
            fprintf(f, "Counts: tasks=%u/%u sprites=%u/%u windows=%u/%u\n",
                    activeTasks, NUM_TASKS, activeSprites, MAX_SPRITES, activeWindows, WINDOWS_MAX);
            fprintf(f, "TilePools: BG0=%u BG1=%u BG2=%u BG3=%u OBJ=%u\n",
                    PpuTilePool_GetBg(0)->usedTiles,
                    PpuTilePool_GetBg(1)->usedTiles,
                    PpuTilePool_GetBg(2)->usedTiles,
                    PpuTilePool_GetBg(3)->usedTiles,
                    PpuTilePool_GetObj()->usedTiles);
        }
        fclose(f);
    }

#ifdef PLATFORM_VULKAN
    {
        extern bool VulkanVideo_ReadbackFrameRGBA8(void *dst320x180);
        static uint32_t sGpuReadback[DISPLAY_WIDTH * DISPLAY_HEIGHT];
        if (VulkanVideo_ReadbackFrameRGBA8(sGpuReadback))
        {
            surface = SDL_CreateRGBSurfaceFrom(
                sGpuReadback,
                DISPLAY_WIDTH,
                DISPLAY_HEIGHT,
                32,
                DISPLAY_WIDTH * (int)sizeof(uint32_t),
                0x000000FFu, 0x0000FF00u, 0x00FF0000u, 0xFF000000u);
        }
    }
#endif
    if (surface == NULL)
    {
        surface = SDL_CreateRGBSurfaceFrom(
            videoFrame,
            DISPLAY_WIDTH,
            DISPLAY_HEIGHT,
            16,
            DISPLAY_WIDTH * (int)sizeof(Uint16),
            0x001F, 0x03E0, 0x7C00, 0);
    }
    if (surface != NULL)
    {
        snprintf(path, sizeof(path), "debug_dump/%03u_screenshot.bmp", sDumpIndex);
        SDL_SaveBMP(surface, path);
        SDL_FreeSurface(surface);
    }

    snprintf(path, sizeof(path), "debug_dump/%03u_vram.bin", sDumpIndex);
    {
        const void *bg0 = Bg_GetCharSheetPtr(0, 0);
        DebugWriteBinaryFile(path, bg0 != NULL ? bg0 : (const void *)Gfx_GetAtlasBuffer(), VRAM_SIZE);
    }
    snprintf(path, sizeof(path), "debug_dump/%03u_pltt.bin", sDumpIndex);
    DebugWriteBinaryFile(path, (const void *)PLTT, PLTT_SIZE);
    snprintf(path, sizeof(path), "debug_dump/%03u_oam.bin", sDumpIndex);
    DebugWriteBinaryFile(path, (const void *)OAM, OAM_SIZE);

    DebugLog("Snapshot %03u saved to debug_dump/", sDumpIndex);
    sDumpIndex++;
}
#endif

int main(int argc, char **argv)
{
    DebugLogInit();
    // Open an output console on Windows
#ifdef _WIN32
    AllocConsole() ;
    AttachConsole( GetCurrentProcessId() ) ;
    freopen( "CON", "w", stdout ) ;
#endif

    ReadSaveFile("botis.sav");

#ifdef __SWITCH__
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_JOYSTICK) < 0)
#else
    if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0)
#endif
    {
        DBGPRINTF("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

#ifdef __SWITCH__
    if (SDL_NumJoysticks() > 0)
        sdlJoystick = SDL_JoystickOpen(0);
    Uint32 windowFlags = SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN_DESKTOP;
    sdlWindow = SDL_CreateWindow("Botis", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, windowFlags);
#else
    Uint32 windowFlags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE;
#ifdef PLATFORM_VULKAN
    windowFlags |= SDL_WINDOW_VULKAN | SDL_WINDOW_ALLOW_HIGHDPI;
#endif
    sdlWindow = SDL_CreateWindow("Botis", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, DISPLAY_WIDTH * videoScale, DISPLAY_HEIGHT * videoScale, windowFlags);
#endif
    if (sdlWindow == NULL)
    {
        DBGPRINTF("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

#ifndef __SWITCH__
    {
        SDL_RWops *iconRw = SDL_RWFromConstMem(icon_bmp, icon_bmp_len);
        if (iconRw != NULL)
        {
            SDL_Surface *iconSurface = SDL_LoadBMP_RW(iconRw, 1);
            if (iconSurface != NULL)
            {
                SDL_SetWindowIcon(sdlWindow, iconSurface);
                SDL_FreeSurface(iconSurface);
            }
        }
    }
#endif

#ifdef PLATFORM_VULKAN
    if (!PlatformVulkan_Init(sdlWindow))
    {
        SDL_DestroyWindow(sdlWindow);
        agbplay_shutdown();
    if (sAgbplayRomBuf)
    {
        free(sAgbplayRomBuf);
        sAgbplayRomBuf = NULL;
        sAgbplayRomSize = 0;
    }
    SDL_Quit();
        return 1;
    }
#else
    sdlRenderer = SDL_CreateRenderer(sdlWindow, -1, SDL_RENDERER_PRESENTVSYNC);
    if (sdlRenderer == NULL)
    {
        DBGPRINTF("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }
    SDL_SetRenderDrawColor(sdlRenderer, 255, 255, 255, 255);
    SDL_RenderClear(sdlRenderer);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    SDL_RenderSetLogicalSize(sdlRenderer, DISPLAY_WIDTH, DISPLAY_HEIGHT);

    sdlTexture = SDL_CreateTexture(sdlRenderer,
                                   SDL_PIXELFORMAT_ABGR1555,
                                   SDL_TEXTUREACCESS_STREAMING,
                                   DISPLAY_WIDTH, DISPLAY_HEIGHT);
    if (sdlTexture == NULL)
    {
        DBGPRINTF("Texture could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }
#endif

    simTime = curGameTime = lastGameTime = SDL_GetPerformanceCounter();

    isFrameAvailable.value = 0;
    vBlankSemaphore = SDL_CreateSemaphore(0);

    SDL_AudioSpec want;

    SDL_memset(&want, 0, sizeof(want)); /* or SDL_zero(want) */
    want.freq = 48000;
    want.format = AUDIO_F32;
    want.channels = 2;
#ifdef __SWITCH__
    want.samples = 1024;
#else
    want.samples = 512;
#endif
    {
        char *basePath = SDL_GetBasePath();
        const char *searchDirs[4] = {
            basePath ? basePath : ".",
#ifdef __SWITCH__
            ".",
            "sdmc:/switch/Botis/",
            "sdmc:/switch/",
#else
            NULL,
            NULL,
            NULL,
#endif
        };
        int d;
        for (d = 0; d < 4 && searchDirs[d] != NULL && sAgbplayRomBuf == NULL; d++)
        {
        const char *dirPath = searchDirs[d];
        DIR *dir = opendir(dirPath);
        if (dir)
        {
            struct dirent *ent;
            while ((ent = readdir(dir)) != NULL)
            {
                size_t len = strlen(ent->d_name);
                if (len < 4 || strcmp(ent->d_name + len - 4, ".gba") != 0)
                    continue;
                char fullPath[1024];
                size_t dlen = strlen(dirPath);
                if (dlen > 0 && dirPath[dlen - 1] == '/')
                    snprintf(fullPath, sizeof(fullPath), "%s%s", dirPath, ent->d_name);
                else
                    snprintf(fullPath, sizeof(fullPath), "%s/%s", dirPath, ent->d_name);
                FILE *f = fopen(fullPath, "rb");
                if (!f)
                    continue;
                fseek(f, 0, SEEK_END);
                long fsize = ftell(f);
                if (fsize < 0x200 || fsize > 32 * 1024 * 1024)
                {
                    fclose(f);
                    continue;
                }
                uint8_t headerCode[4] = {0};
                fseek(f, 0xAC, SEEK_SET);
                if (fread(headerCode, 1, 4, f) != 4 || memcmp(headerCode, "BPEE", 4) != 0)
                {
                    fclose(f);
                    continue;
                }
                sAgbplayRomBuf = (uint8_t *)malloc((size_t)fsize);
                if (sAgbplayRomBuf)
                {
                    fseek(f, 0, SEEK_SET);
                    if (fread(sAgbplayRomBuf, 1, (size_t)fsize, f) == (size_t)fsize)
                    {
                        sAgbplayRomSize = (size_t)fsize;
                        AgbplayConfig cfg = {0};
                        cfg.sample_rate = want.freq;
                        cfg.song_table_pos = 0x6B49F0; /* BPEE gSongTable */
                        cfg.cry_table_pos = 0x69DCF4;  /* BPEE gCryTable */
                        cfg.song_count = 600;
                        cfg.max_loops = -1;
                        cfg.reverb_level = 0;
                        cfg.pcm_vol = 15;
                        cfg.pcm_freq = 4; /* 13379 Hz */
                        cfg.resampler_type_normal = 1; /* linear */
                        cfg.resampler_type_fixed = 1;  /* linear */
                        cfg.accurate_ch3_quantization = 1;
                        cfg.accurate_ch3_volume = 1;
                        cfg.emulate_cgb_sustain_bug = 1;
                        cfg.cgb_polyphony = 0; /* mono_strict */
                        agbplay_init(sAgbplayRomBuf, (size_t)fsize, &cfg);
                        const char *audioLogPath = getenv("BOTIS_AUDIO_LOG");
                        if (audioLogPath)
                            agbplay_debug_open(audioLogPath);
                        RomGraphics_Init();
                    }
                    else
                    {
                        free(sAgbplayRomBuf);
                        sAgbplayRomBuf = NULL;
                    }
                }
                fclose(f);
                break;
            }
            closedir(dir);
        }
        }
        if (basePath)
            SDL_free(basePath);
    }


    if (SDL_OpenAudio(&want, 0) < 0)
        SDL_Log("Failed to open audio: %s", SDL_GetError());
    else
    {
        if (want.format != AUDIO_F32) /* we let this one thing change. */
            SDL_Log("We didn't get Float32 audio format.");
        SDL_PauseAudio(0);
    }

    AgbMain();

    double accumulator = 0.0;

    memset(&internalClock, 0, sizeof(internalClock));
    internalClock.status = SIIRTCINFO_24HOUR;
    UpdateInternalClock();

    bool isGameStepDrawn = false;
#ifdef PERF_PROFILE_LOG
    FILE *perfFile = NULL;
    const double perfFreqInvMs = 1000.0 / (double)SDL_GetPerformanceFrequency();
    double perfWinStart = 0.0;
    uint32_t perfFrames = 0, perfTicks = 0, perfDraws = 0, perfAudios = 0, perfSlow = 0;
    double sumDt = 0, sumEvents = 0, sumMain = 0, sumDraw = 0, sumVBlank = 0, sumAudio = 0, sumVk = 0, sumCpu = 0;
    double maxDt = 0, maxEvents = 0, maxMain = 0, maxDraw = 0, maxVBlank = 0, maxAudio = 0, maxVk = 0, maxCpu = 0;
    double sumGpuDraw = 0, sumGpuTot = 0, maxGpuDraw = 0, maxGpuTot = 0;
    uint32_t minAudioQ = UINT32_MAX, maxAudioQ = 0;
    if (perfFile != NULL)
    {
        fprintf(perfFile, "# Botis-perf log (times in ms)\n");
#ifdef PLATFORM_VULKAN
        const char *pmLog = PlatformVulkan_GetPresentModeLog();
        if (pmLog != NULL && pmLog[0] != '\0')
            fprintf(perfFile, "# %s\n", pmLog);
#endif
        fflush(perfFile);
    }
#endif
    while (isRunning)
    {
        double deltaTime;
#ifdef PERF_PROFILE_LOG
        uint64_t tFrame0 = SDL_GetPerformanceCounter();
        double fEvents = 0, fMain = 0, fDraw = 0, fVBlank = 0, fAudio = 0, fVk = 0;
        uint32_t fTicks = 0, fAudioQ = 0;
        if (perfWinStart == 0.0)
            perfWinStart = (double)tFrame0 * perfFreqInvMs;
#endif

        ProcessEvents();
#ifdef PERF_PROFILE_LOG
        uint64_t tAfterEvents = SDL_GetPerformanceCounter();
        fEvents = (double)(tAfterEvents - tFrame0) * perfFreqInvMs;
#endif

        curGameTime = SDL_GetPerformanceCounter();
        deltaTime = (double)((curGameTime - lastGameTime) / (double)SDL_GetPerformanceFrequency());
        if (deltaTime < 0.0)
            deltaTime = 0.0;
        else if (deltaTime > fixedTimestep * 2.0)
            deltaTime = fixedTimestep * 2.0;
        deltaTime *= timeScale; //apply speedup

        if (!paused && !windowPaused)
        {
            isGameStepDrawn = false;

            if (timeScale == 1.0 && deltaTime >= 0.010 && accumulator < fixedTimestep)
            {
                accumulator = fixedTimestep;
            }
            else
            {
                double maxAccumulator = fixedTimestep * 2.0 * timeScale;
                accumulator += deltaTime;
                if (accumulator > maxAccumulator)
                    accumulator = maxAccumulator;
            }

            if (setjmp(sSoftResetJmp) != 0)
            {
                Bg_ResetDynamicResources(); Gfx_ResetLayers();
                memset((void *)PLTT, 0, PLTT_SIZE);
                memset((void *)OAM, 0, OAM_SIZE);
                SetFrameViewGbaZoom(FALSE);
                PortableSoftReset();
                accumulator = 0.0;
            }
            sSoftResetJmpReady = true;

            while (accumulator >= fixedTimestep)
            {
                //run game logic, draw frame and process DMAs and vblank
#ifdef PERF_PROFILE_LOG
                uint64_t t0 = SDL_GetPerformanceCounter();
#endif
                ENTER_VBLANK(); //you must be in VBlank before running a game tick
                BeginDma3Frame();
                MainLoop();
#ifdef PERF_PROFILE_LOG
                uint64_t t1 = SDL_GetPerformanceCounter();
                fMain += (double)(t1 - t0) * perfFreqInvMs;
                fTicks++;
#endif
#ifdef PERF_PROFILE_LOG
                uint64_t tVb0 = SDL_GetPerformanceCounter();
#endif
                RunDMAsAndVBlank();
#ifdef PERF_PROFILE_LOG
                uint64_t tVb1 = SDL_GetPerformanceCounter();
                fVBlank += (double)(tVb1 - tVb0) * perfFreqInvMs;
#endif
                if (accumulator < fixedTimestep * 2.0)
                {
                    VDraw();
#ifdef PERF_PROFILE_LOG
                    uint64_t t2 = SDL_GetPerformanceCounter();
                    fDraw += (double)(t2 - tVb1) * perfFreqInvMs;
                    perfDraws++;
#endif
                    isGameStepDrawn = true;
                }

                accumulator -= fixedTimestep;
            }

            //samples per frame is 701, that gets multipled by two when being queued and then multipled by four because samples are float32 which are 4 bytes long hence the divide by 8
            //this number is then checked against samples per frame multipled by three rounded down to 2000 to give it enough margin of error while not desyncing
            //this is all done to sync audio to gameplay
#ifdef PERF_PROFILE_LOG
            uint64_t tAud0 = SDL_GetPerformanceCounter();
            uint32_t queuedSamples = SDL_GetQueuedAudioSize(1) / 8;
            uint32_t audTarget = (fTicks > 1) ? fTicks : ((queuedSamples < 512) ? 2 : 1);
            for (uint32_t a = 0; a < audTarget; a++)
            {
                fAudioQ = SDL_GetQueuedAudioSize(1) / 8;
                if (fAudioQ < minAudioQ) minAudioQ = fAudioQ;
                if (fAudioQ > maxAudioQ) maxAudioQ = fAudioQ;
                if (fAudioQ >= 4096)
                    break;
                AudioUpdate();
                perfAudios++;
            }
            fAudio = (double)(SDL_GetPerformanceCounter() - tAud0) * perfFreqInvMs;
#else
            u32 queuedSamples = SDL_GetQueuedAudioSize(1) / 8;
            u32 audTarget = (queuedSamples < 512) ? 2 : 1;
            for (u32 a = 0; a < audTarget; a++)
            {
                if (SDL_GetQueuedAudioSize(1) / 8 >= 4096)
                    break;
                AudioUpdate();
            }
#endif

#ifndef PLATFORM_VULKAN
            if (videoScaleChanged)
            {
                SDL_SetWindowSize(sdlWindow, DISPLAY_WIDTH * videoScale, DISPLAY_HEIGHT * videoScale);
                videoScaleChanged = false;
            }
#endif
        }
        else
        {
            accumulator = 0.0;
        }

        lastGameTime = curGameTime;

        if (windowPaused)
        {
            SDL_Delay(16);
            continue;
        }

#ifdef PERF_PROFILE_LOG
        uint64_t tVk0 = SDL_GetPerformanceCounter();
#endif
#ifdef PLATFORM_VULKAN
        if (!PlatformVulkan_RenderFrame(isGameStepDrawn ? videoFrame : NULL))
            isRunning = false;
#else
        SDL_RenderCopy(sdlRenderer, sdlTexture, NULL, NULL);
        SDL_RenderPresent(sdlRenderer);
#endif
#ifdef PERF_PROFILE_LOG
        uint64_t tFrameEnd = SDL_GetPerformanceCounter();
        fVk = (double)(tFrameEnd - tVk0) * perfFreqInvMs;
        double fGpuDraw = 0.0, fGpuTot = 0.0;
#ifdef PLATFORM_VULKAN
        PlatformVulkan_GetGpuPerfMs(&fGpuDraw, &fGpuTot);
#endif
        double fDtMs = deltaTime * 1000.0;
        double fCpuMs = fEvents + fMain + fDraw + fVBlank + fAudio;
        perfFrames++;
        perfTicks += fTicks;
        sumDt += fDtMs; sumEvents += fEvents; sumMain += fMain; sumDraw += fDraw;
        sumVBlank += fVBlank; sumAudio += fAudio; sumVk += fVk; sumCpu += fCpuMs;
        sumGpuDraw += fGpuDraw; sumGpuTot += fGpuTot;
        if (fDtMs > maxDt) maxDt = fDtMs;
        if (fEvents > maxEvents) maxEvents = fEvents;
        if (fMain > maxMain) maxMain = fMain;
        if (fDraw > maxDraw) maxDraw = fDraw;
        if (fVBlank > maxVBlank) maxVBlank = fVBlank;
        if (fAudio > maxAudio) maxAudio = fAudio;
        if (fVk > maxVk) maxVk = fVk;
        if (fCpuMs > maxCpu) maxCpu = fCpuMs;
        if (fGpuDraw > maxGpuDraw) maxGpuDraw = fGpuDraw;
        if (fGpuTot > maxGpuTot) maxGpuTot = fGpuTot;
        if (fCpuMs >= 12.0 || fDtMs >= 22.0 || fTicks > 1)
        {
            perfSlow++;
            if (perfFile != NULL)
            {
                fprintf(perfFile,
                        "[SPIKE] dt=%.2f cpu=%.2f (ev=%.2f main=%.2f draw=%.2f vb=%.2f aud=%.2f) vk=%.2f gpu=(draw=%.2f tot=%.2f) ticks=%u audQ=%u\n",
                        fDtMs, fCpuMs, fEvents, fMain, fDraw, fVBlank, fAudio, fVk, fGpuDraw, fGpuTot, fTicks, fAudioQ);
            }
        }
        double nowMs = (double)tFrameEnd * perfFreqInvMs;
        if (nowMs - perfWinStart >= 1000.0)
        {
            if (perfFile != NULL)
            {
                double invF = 1.0 / (double)(perfFrames ? perfFrames : 1);
                fprintf(perfFile,
                        "[1s] fps=%u ticks=%u draws=%u auds=%u slow=%u | avg(dt=%.2f cpu=%.2f ev=%.2f main=%.2f draw=%.2f vb=%.2f aud=%.2f vk=%.2f gpuDraw=%.2f gpuLcd=%.2f gpuTot=%.2f) | max(dt=%.2f cpu=%.2f ev=%.2f main=%.2f draw=%.2f vb=%.2f aud=%.2f vk=%.2f gpuDraw=%.2f gpuTot=%.2f) | audQ=[%u..%u]\n",
                        perfFrames, perfTicks, perfDraws, perfAudios, perfSlow,
                        sumDt * invF, sumCpu * invF, sumEvents * invF, sumMain * invF, sumDraw * invF, sumVBlank * invF, sumAudio * invF, sumVk * invF, sumGpuDraw * invF, (sumGpuTot - sumGpuDraw) * invF, sumGpuTot * invF,
                        maxDt, maxCpu, maxEvents, maxMain, maxDraw, maxVBlank, maxAudio, maxVk, maxGpuDraw, maxGpuTot,
                        minAudioQ, maxAudioQ);
                fflush(perfFile);
            }
            perfWinStart = nowMs;
            perfFrames = perfTicks = perfDraws = perfAudios = perfSlow = 0;
            sumDt = sumEvents = sumMain = sumDraw = sumVBlank = sumAudio = sumVk = sumCpu = 0;
            maxDt = maxEvents = maxMain = maxDraw = maxVBlank = maxAudio = maxVk = maxCpu = 0;
            sumGpuDraw = sumGpuTot = maxGpuDraw = maxGpuTot = 0;
            minAudioQ = UINT32_MAX; maxAudioQ = 0;
        }
#endif
        {
            uint64_t perfFreq = SDL_GetPerformanceFrequency();
            double targetFrameTicks = fixedTimestep * (double)perfFreq;
            uint64_t targetEnd = lastGameTime + (uint64_t)targetFrameTicks;
            uint64_t now = SDL_GetPerformanceCounter();
            if (now < targetEnd)
            {
                double remainingMs = (double)(targetEnd - now) * 1000.0 / (double)perfFreq;
                if (remainingMs > 2.0)
                    SDL_Delay((uint32_t)(remainingMs - 1.5));
                while (SDL_GetPerformanceCounter() < targetEnd)
                {
                }
            }
        }
    }

#ifdef PERF_PROFILE_LOG
    if (perfFile != NULL)
        fclose(perfFile);
#endif

#ifdef PLATFORM_VULKAN
    PlatformVulkan_Shutdown();
#endif
    SDL_DestroyWindow(sdlWindow);
    agbplay_shutdown();
    if (sAgbplayRomBuf)
    {
        free(sAgbplayRomBuf);
        sAgbplayRomBuf = NULL;
        sAgbplayRomSize = 0;
    }
    SDL_Quit();
    return 0;
}

static void ReadSaveFile(const char *path)
{
    FILE *file;

    sSavePath = path;
    memset(FLASH_BASE, 0xFF, sizeof(FLASH_BASE));
    file = fopen(path, "rb");
    if (file != NULL)
    {
        size_t bytesRead = fread(FLASH_BASE, 1, sizeof(FLASH_BASE), file);
        memset(FLASH_BASE + bytesRead, 0xFF, sizeof(FLASH_BASE) - bytesRead);
        fclose(file);
    }
}

static void StoreSaveFile(void)
{
    char tmpPath[512];
    FILE *tmpFile;
    size_t written;

    if (sSavePath == NULL)
        return;

    snprintf(tmpPath, sizeof(tmpPath), "%s.tmp", sSavePath);
    tmpFile = fopen(tmpPath, "wb");
    if (tmpFile == NULL)
        return;

    written = fwrite(FLASH_BASE, 1, sizeof(FLASH_BASE), tmpFile);
    fflush(tmpFile);
    fclose(tmpFile);

    if (written != sizeof(FLASH_BASE))
    {
        remove(tmpPath);
        return;
    }

#ifdef _WIN32
    MoveFileExA(tmpPath, sSavePath, MOVEFILE_REPLACE_EXISTING);
#elif defined(__SWITCH__)
    remove(sSavePath);
    rename(tmpPath, sSavePath);
#else
    rename(tmpPath, sSavePath);
#endif
}

void Platform_StoreSaveFile(void)
{
    StoreSaveFile();
}

void Platform_ReadFlash(u16 sectorNum, u32 offset, u8 *dest, u32 size)
{
    size_t address;

    if (sectorNum >= gFlash->sector.count || offset >= gFlash->sector.size)
    {
        memset(dest, 0xFF, size);
        return;
    }

    address = (size_t)sectorNum * gFlash->sector.size + offset;
    if (address >= sizeof(FLASH_BASE) || size > sizeof(FLASH_BASE) - address)
    {
        memset(dest, 0xFF, size);
        return;
    }

    memcpy(dest, FLASH_BASE + address, size);
}

void Platform_QueueAudio(float *audioBuffer, s32 samplesPerFrame)
{
    SDL_QueueAudio(1, audioBuffer, samplesPerFrame);
}



// Key mappings
#define KEY_A_BUTTON      SDLK_z
#define KEY_B_BUTTON      SDLK_x
#define KEY_START_BUTTON  SDLK_RETURN
#define KEY_SELECT_BUTTON SDLK_p
#define KEY_L_BUTTON      SDLK_a
#define KEY_R_BUTTON      SDLK_s
#define KEY_DPAD_UP       SDLK_UP
#define KEY_DPAD_DOWN     SDLK_DOWN
#define KEY_DPAD_LEFT     SDLK_LEFT
#define KEY_DPAD_RIGHT    SDLK_RIGHT

#define HANDLE_KEYUP(key) \
case KEY_##key:  keys &= ~key; break;

#define HANDLE_KEYDOWN(key) \
case KEY_##key:  keys |= key; break;

static u16 keys;

static void ClearHeldInputs(void)
{
    keys = 0;
    speedUp = false;
    timeScale = 1.0;
}

static void UpdateAudioPauseState(void)
{
    SDL_PauseAudio((paused || windowPaused) ? 1 : 0);
}

void ProcessEvents(void)
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_QUIT:
            isRunning = false;
            break;
#ifdef __SWITCH__
        case SDL_JOYDEVICEADDED:
            if (sdlJoystick == NULL)
                sdlJoystick = SDL_JoystickOpen(event.jdevice.which);
            break;
        case SDL_JOYDEVICEREMOVED:
            if (sdlJoystick != NULL && event.jdevice.which == SDL_JoystickInstanceID(sdlJoystick))
            {
                SDL_JoystickClose(sdlJoystick);
                sdlJoystick = NULL;
            }
            break;
#endif
        case SDL_KEYUP:
            switch (event.key.keysym.sym)
            {
            HANDLE_KEYUP(A_BUTTON)
            HANDLE_KEYUP(B_BUTTON)
            HANDLE_KEYUP(START_BUTTON)
            HANDLE_KEYUP(SELECT_BUTTON)
            HANDLE_KEYUP(L_BUTTON)
            HANDLE_KEYUP(R_BUTTON)
            HANDLE_KEYUP(DPAD_UP)
            HANDLE_KEYUP(DPAD_DOWN)
            HANDLE_KEYUP(DPAD_LEFT)
            HANDLE_KEYUP(DPAD_RIGHT)
            case SDLK_SPACE:
                if (speedUp)
                {
                    speedUp = false;
                    timeScale = 1.0;
                    //SDL_ClearQueuedAudio(1);
                    //SDL_PauseAudio(0);
                }
                break;
            }
            break;
        case SDL_KEYDOWN:
            switch (event.key.keysym.sym)
            {
            HANDLE_KEYDOWN(A_BUTTON)
            HANDLE_KEYDOWN(B_BUTTON)
            HANDLE_KEYDOWN(START_BUTTON)
            HANDLE_KEYDOWN(L_BUTTON)
            HANDLE_KEYDOWN(R_BUTTON)
            HANDLE_KEYDOWN(DPAD_UP)
            HANDLE_KEYDOWN(DPAD_DOWN)
            HANDLE_KEYDOWN(DPAD_LEFT)
            HANDLE_KEYDOWN(DPAD_RIGHT)
            case SDLK_r:
                if (event.key.keysym.mod & (KMOD_LCTRL | KMOD_RCTRL))
                {
                    DoSoftReset();
                }
                break;
            case KEY_SELECT_BUTTON:
                if (event.key.keysym.mod & (KMOD_LCTRL | KMOD_RCTRL))
                {
                    paused = !paused;
                    UpdateAudioPauseState();
                }
                else
                {
                    keys |= SELECT_BUTTON;
                }
                break;
            case SDLK_SPACE:
                if (!speedUp)
                {
                    speedUp = true;
                    timeScale = 5.0;
                    //SDL_PauseAudio(1);
                }
                break;
#ifdef BOTIS_DEBUG_TOOLS
            case SDLK_o:
                DebugDumpSnapshot();
                break;
            case SDLK_u:
                if (event.key.repeat == 0)
                    sDebugSeasonOffset = (sDebugSeasonOffset + 1) & 3;
                break;
#endif
            }
            break;
        case SDL_WINDOWEVENT:
#ifndef __SWITCH__
            if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST)
            {
                windowPaused = true;
                ClearHeldInputs();
                UpdateAudioPauseState();
            }
            else if (event.window.event == SDL_WINDOWEVENT_FOCUS_GAINED)
            {
                if ((SDL_GetWindowFlags(sdlWindow) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN)) == 0)
                {
                    windowPaused = false;
                    UpdateAudioPauseState();
                }
            }
            else
#endif
            if (event.window.event == SDL_WINDOWEVENT_MINIMIZED
             || event.window.event == SDL_WINDOWEVENT_HIDDEN)
            {
                windowPaused = true;
                ClearHeldInputs();
                UpdateAudioPauseState();
            }
            else if (event.window.event == SDL_WINDOWEVENT_RESTORED
                  || event.window.event == SDL_WINDOWEVENT_SHOWN
                  || event.window.event == SDL_WINDOWEVENT_EXPOSED)
            {
                if ((SDL_GetWindowFlags(sdlWindow) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN)) == 0)
                {
                    windowPaused = false;
                    UpdateAudioPauseState();
                }
            }
#ifndef PLATFORM_VULKAN
            else if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
            {
                unsigned int w = event.window.data1;
                unsigned int h = event.window.data2;
                
                videoScale = 0;
                if (w / DISPLAY_WIDTH > videoScale)
                    videoScale = w / DISPLAY_WIDTH;
                if (h / DISPLAY_HEIGHT > videoScale)
                    videoScale = h / DISPLAY_HEIGHT;
                if (videoScale < 1)
                    videoScale = 1;

                videoScaleChanged = true;
            }
#endif
            break;
        case SDL_APP_WILLENTERBACKGROUND:
            windowPaused = true;
            ClearHeldInputs();
            UpdateAudioPauseState();
            break;
        case SDL_APP_DIDENTERFOREGROUND:
            windowPaused = false;
            UpdateAudioPauseState();
            break;
        }
    }
}

#ifdef _WIN32
#define STICK_THRESHOLD 0.5f
u16 GetXInputKeys()
{
    XINPUT_STATE state;
    ZeroMemory(&state, sizeof(XINPUT_STATE));

    DWORD dwResult = XInputGetState(0, &state);
    u16 xinputKeys = 0;

    if (dwResult == ERROR_SUCCESS)
    {
        /* A */      xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_A) >> 12;
        /* B */      xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_X) >> 13;
        /* Start */  xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_START) >> 1;
        /* Select */ xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_BACK) >> 3;
        /* L */      xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) << 1;
        /* R */      xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) >> 1;
        /* Up */     xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_UP) << 6;
        /* Down */   xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN) << 6;
        /* Left */   xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT) << 3;
        /* Right */  xinputKeys |= (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) << 1;


        /* Control Stick */
        float xAxis = (float)state.Gamepad.sThumbLX / (float)SHRT_MAX;
        float yAxis = (float)state.Gamepad.sThumbLY / (float)SHRT_MAX;

        if (xAxis < -STICK_THRESHOLD) xinputKeys |= DPAD_LEFT;
        if (xAxis >  STICK_THRESHOLD) xinputKeys |= DPAD_RIGHT;
        if (yAxis < -STICK_THRESHOLD) xinputKeys |= DPAD_DOWN;
        if (yAxis >  STICK_THRESHOLD) xinputKeys |= DPAD_UP;


        /* Speedup */
        // Note: 'speedup' variable is only (un)set on keyboard input
        double oldTimeScale = timeScale;
        timeScale = (state.Gamepad.bRightTrigger > 0x80 || speedUp) ? 5.0 : 1.0;

        if (oldTimeScale != timeScale)
        {
            if (timeScale > 1.0)
            {
                SDL_PauseAudio(1);
            }
            else
            {
                SDL_ClearQueuedAudio(1);
                SDL_PauseAudio(0);
            }
        }
    }

    return xinputKeys;
}
#endif // _WIN32

#ifdef __SWITCH__
#define SWITCH_STICK_THRESHOLD 16000
static u16 GetSwitchJoystickKeys(void)
{
    static u32 turboPhase = 0;
    u16 joyKeys = 0;
    bool turboX;
    bool turboY;

    if (sdlJoystick == NULL)
        return 0;

    if (SDL_JoystickGetButton(sdlJoystick, 0))  joyKeys |= A_BUTTON;
    if (SDL_JoystickGetButton(sdlJoystick, 1))  joyKeys |= B_BUTTON;
    if (SDL_JoystickGetButton(sdlJoystick, 6))  joyKeys |= L_BUTTON;
    if (SDL_JoystickGetButton(sdlJoystick, 7))  joyKeys |= R_BUTTON;
    if (SDL_JoystickGetButton(sdlJoystick, 10)) joyKeys |= START_BUTTON;
    if (SDL_JoystickGetButton(sdlJoystick, 11)) joyKeys |= SELECT_BUTTON;
    if (SDL_JoystickGetButton(sdlJoystick, 12)) joyKeys |= DPAD_LEFT;
    if (SDL_JoystickGetButton(sdlJoystick, 13)) joyKeys |= DPAD_UP;
    if (SDL_JoystickGetButton(sdlJoystick, 14)) joyKeys |= DPAD_RIGHT;
    if (SDL_JoystickGetButton(sdlJoystick, 15)) joyKeys |= DPAD_DOWN;

    turboX = SDL_JoystickGetButton(sdlJoystick, 2);
    turboY = SDL_JoystickGetButton(sdlJoystick, 3);
    if (turboX || turboY)
    {
        if ((turboPhase++ & 1) == 0)
        {
            if (turboX) joyKeys |= A_BUTTON;
            if (turboY) joyKeys |= B_BUTTON;
        }
    }
    else
    {
        turboPhase = 0;
    }

    Sint16 lxAxis = SDL_JoystickGetAxis(sdlJoystick, 0);
    Sint16 lyAxis = SDL_JoystickGetAxis(sdlJoystick, 1);
    Sint16 rxAxis = SDL_JoystickGetAxis(sdlJoystick, 2);
    Sint16 ryAxis = SDL_JoystickGetAxis(sdlJoystick, 3);
    if (lxAxis < -SWITCH_STICK_THRESHOLD || rxAxis < -SWITCH_STICK_THRESHOLD) joyKeys |= DPAD_LEFT;
    if (lxAxis >  SWITCH_STICK_THRESHOLD || rxAxis >  SWITCH_STICK_THRESHOLD) joyKeys |= DPAD_RIGHT;
    if (lyAxis < -SWITCH_STICK_THRESHOLD || ryAxis < -SWITCH_STICK_THRESHOLD) joyKeys |= DPAD_UP;
    if (lyAxis >  SWITCH_STICK_THRESHOLD || ryAxis >  SWITCH_STICK_THRESHOLD) joyKeys |= DPAD_DOWN;

    timeScale = (SDL_JoystickGetButton(sdlJoystick, 8) || SDL_JoystickGetButton(sdlJoystick, 9) || speedUp) ? 5.0 : 1.0;

    return joyKeys;
}
#endif // __SWITCH__

#ifdef __SWITCH__
// switch-sdl2 unconditionally calls SDL_EGL_CreateSurface inside SWITCH_CreateWindow
// even when OpenGL is not used. Provide non-failing dummy EGL stubs so SDL_CreateWindow
// succeeds without touching nwindowGetDefault() or pulling in old switch-mesa.
void *eglGetDisplay(void *d) { (void)d; return (void *)(uintptr_t)1; }
void *eglGetPlatformDisplay(unsigned int p, void *d, const intptr_t *a) { (void)p; (void)d; (void)a; return (void *)(uintptr_t)1; }
unsigned int eglInitialize(void *d, int *maj, int *min) { (void)d; if (maj) *maj = 1; if (min) *min = 4; return 1; }
unsigned int eglTerminate(void *d) { (void)d; return 1; }
void *eglGetProcAddress(const char *p) { (void)p; return NULL; }
unsigned int eglChooseConfig(void *d, const int *a, void **c, int s, int *n) { (void)d; (void)a; if (c && s > 0) c[0] = (void *)(uintptr_t)1; if (n) *n = 1; return 1; }
unsigned int eglGetConfigAttrib(void *d, void *c, int a, int *v) { (void)d; (void)c; (void)a; if (v) *v = 0; return 1; }
void *eglCreateContext(void *d, void *c, void *s, const int *a) { (void)d; (void)c; (void)s; (void)a; return (void *)(uintptr_t)1; }
unsigned int eglDestroyContext(void *d, void *c) { (void)d; (void)c; return 1; }
void *eglCreatePbufferSurface(void *d, void *c, const int *a) { (void)d; (void)c; (void)a; return (void *)(uintptr_t)1; }
void *eglCreateWindowSurface(void *d, void *c, void *w, const int *a) { (void)d; (void)c; (void)w; (void)a; return (void *)(uintptr_t)1; }
unsigned int eglDestroySurface(void *d, void *s) { (void)d; (void)s; return 1; }
unsigned int eglMakeCurrent(void *d, void *dr, void *rd, void *c) { (void)d; (void)dr; (void)rd; (void)c; return 1; }
unsigned int eglSwapBuffers(void *d, void *s) { (void)d; (void)s; return 1; }
unsigned int eglSwapInterval(void *d, int i) { (void)d; (void)i; return 1; }
unsigned int eglWaitNative(int e) { (void)e; return 1; }
unsigned int eglWaitGL(void) { return 1; }
unsigned int eglBindAPI(unsigned int a) { (void)a; return 1; }
unsigned int eglQueryAPI(void) { return 0x30A0; }
const char *eglQueryString(void *d, int n) { (void)d; (void)n; return ""; }
int eglGetError(void) { return 0x3000; }
#endif

u16 Platform_GetKeyInput(void)
{
#ifdef _WIN32
    u16 gamepadKeys = GetXInputKeys();
    return (gamepadKeys != 0) ? gamepadKeys : keys;
#endif
#ifdef __SWITCH__
    return GetSwitchJoystickKeys() | keys;
#endif

    return keys;
}

void VDraw(void)
{
    DrawFrame(videoFrame);
#ifndef PLATFORM_VULKAN
    SDL_UpdateTexture(sdlTexture, NULL, videoFrame, DISPLAY_WIDTH * sizeof (Uint16));
#endif
    ENTER_VBLANK();
}

int DoMain(void *data)
{
    AgbMain();
    return 0;
}

void VBlankIntrWait(void)
{
    return;
}

u8 BinToBcd(u8 bin)
{
    int placeCounter = 1;
    u8 out = 0;
    do
    {
        out |= (bin % 10) * placeCounter;
        placeCounter *= 16;
    }
    while ((bin /= 10) > 0);

    return out;
}

void Platform_GetStatus(struct SiiRtcInfo *rtc)
{
    rtc->status = internalClock.status;
}

void Platform_SetStatus(struct SiiRtcInfo *rtc)
{
    internalClock.status = rtc->status;
}

static void UpdateInternalClock(void)
{
    static time_t sLastRtcTime = (time_t)-1;
    time_t rawTime = time(NULL);
    struct tm *time;
    int year;
    int sec;
    int hour;
    int minute;

#ifdef BOTIS_DEBUG_TOOLS
    const Uint8 *keys = SDL_GetKeyboardState(NULL);
    bool keyHeld = (keys != NULL && keys[SDL_SCANCODE_I] != 0);

    if (keyHeld)
        sDebugMinuteOffset = (u16)((sDebugMinuteOffset + 3) % 1440);
    else if (rawTime == sLastRtcTime)
        return;
#else
    if (rawTime == sLastRtcTime)
        return;
#endif

    time = localtime(&rawTime);
    if (time == NULL)
        return;

    sLastRtcTime = rawTime;
    hour = time->tm_hour;
    minute = time->tm_min;
#ifdef BOTIS_DEBUG_TOOLS
    {
        int totalMinutes = (hour * 60 + minute + (int)sDebugMinuteOffset) % 1440;
        hour = totalMinutes / 60;
        minute = totalMinutes % 60;
    }
#endif

    year = time->tm_year - 100;
    if (year < 0)
        year = 0;
    else if (year > 99)
        year = 99;

    sec = time->tm_sec;
    if (sec < 0)
        sec = 0;
    else if (sec > 59)
        sec = 59;

    internalClock.year = BinToBcd((u8)year);
    internalClock.month = BinToBcd((u8)(time->tm_mon + 1));
    internalClock.day = BinToBcd((u8)time->tm_mday);
    internalClock.dayOfWeek = BinToBcd((u8)time->tm_wday);
    internalClock.hour = BinToBcd((u8)hour);
    internalClock.minute = BinToBcd((u8)minute);
    internalClock.second = BinToBcd((u8)sec);
}

void Platform_GetDateTime(struct SiiRtcInfo *rtc)
{
    UpdateInternalClock();

    rtc->year = internalClock.year;
    rtc->month = internalClock.month;
    rtc->day = internalClock.day;
    rtc->dayOfWeek = internalClock.dayOfWeek;
    rtc->hour = internalClock.hour;
    rtc->minute = internalClock.minute;
    rtc->second = internalClock.second;
}

void Platform_SetDateTime(struct SiiRtcInfo *rtc)
{
    internalClock.month = rtc->month;
    internalClock.day = rtc->day;
    internalClock.dayOfWeek = rtc->dayOfWeek;
    internalClock.hour = rtc->hour;
    internalClock.minute = rtc->minute;
    internalClock.second = rtc->second;
}

void Platform_GetTime(struct SiiRtcInfo *rtc)
{
    UpdateInternalClock();

    rtc->hour = internalClock.hour;
    rtc->minute = internalClock.minute;
    rtc->second = internalClock.second;
}

void Platform_SetTime(struct SiiRtcInfo *rtc)
{
    internalClock.hour = rtc->hour;
    internalClock.minute = rtc->minute;
    internalClock.second = rtc->second;
}

void Platform_SetAlarm(u8 *alarmData)
{
    // TODO
}

void SoftReset(u32 resetFlags)
{
    (void)resetFlags;
    if (sSoftResetJmpReady)
        longjmp(sSoftResetJmp, 1);
}
