#ifdef PLATFORM_SDL2
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
#include "dma3.h"
#include "platform.h"
#include "rtc.h"
#include "gba/defines.h"
#include "gba/m4a_internal.h"
#include "cgb_audio.h"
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
double simTime = 0;
double lastGameTime = 0;
double curGameTime = 0;
double fixedTimestep = 1.0 / 60.0; // 16.666667ms
double timeScale = 1.0;
struct SiiRtcInfo internalClock;

static FILE *sSaveFile = NULL;

extern void AgbMain(void);
extern void MainLoop(void);
extern void DoSoftReset(void);

int DoMain(void *param);
void ProcessEvents(void);
void VDraw(void);

static void ReadSaveFile(char *path);
static void StoreSaveFile(void);
static void CloseSaveFile(void);

static void UpdateInternalClock(void);

int main(int argc, char **argv)
{
    // Open an output console on Windows
#ifdef _WIN32
    AllocConsole() ;
    AttachConsole( GetCurrentProcessId() ) ;
    freopen( "CON", "w", stdout ) ;
#endif

    ReadSaveFile("pokeemerald-v4.sav");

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
    sdlWindow = SDL_CreateWindow("pokeemerald", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, windowFlags);
#else
    Uint32 windowFlags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE;
#ifdef PLATFORM_VULKAN
    windowFlags |= SDL_WINDOW_VULKAN | SDL_WINDOW_ALLOW_HIGHDPI;
#endif
    sdlWindow = SDL_CreateWindow("pokeemerald", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, DISPLAY_WIDTH * videoScale, DISPLAY_HEIGHT * videoScale, windowFlags);
#endif
    if (sdlWindow == NULL)
    {
        DBGPRINTF("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

#ifdef PLATFORM_VULKAN
    if (!PlatformVulkan_Init(sdlWindow))
    {
        SDL_DestroyWindow(sdlWindow);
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
    want.freq = 42048;
    want.format = AUDIO_F32;
    want.channels = 2;
    want.samples = 1024;
    cgb_audio_init(want.freq);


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
    while (isRunning)
    {
        double deltaTime;

        ProcessEvents();

        curGameTime = SDL_GetPerformanceCounter();
        deltaTime = (double)((curGameTime - lastGameTime) / (double)SDL_GetPerformanceFrequency());
        if (deltaTime < 0.0)
            deltaTime = 0.0;
        else if (deltaTime > fixedTimestep * 2.0)
            deltaTime = fixedTimestep * 2.0;
        deltaTime *= timeScale; //apply speedup

        if (!paused)
        {
            isGameStepDrawn = false;

            if (timeScale == 1.0 && deltaTime >= 0.010 && deltaTime <= 0.024 && accumulator < fixedTimestep)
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

            while (accumulator >= fixedTimestep)
            {
                //run game logic, draw frame and process DMAs and vblank
                ENTER_VBLANK(); //you must be in VBlank before running a game tick
                BeginDma3Frame();
                MainLoop();
                if (!isGameStepDrawn)
                {
                    VDraw();
                    isGameStepDrawn = true;
                }
                RunDMAsAndVBlank();

                accumulator -= fixedTimestep;
            }

            //samples per frame is 701, that gets multipled by two when being queued and then multipled by four because samples are float32 which are 4 bytes long hence the divide by 8
            //this number is then checked against samples per frame multipled by three rounded down to 2000 to give it enough margin of error while not desyncing
            //this is all done to sync audio to gameplay
            if (SDL_GetQueuedAudioSize(1)/8 < 2000)
            {
                AudioUpdate();
            }

#ifndef PLATFORM_VULKAN
            if (videoScaleChanged)
            {
                SDL_SetWindowSize(sdlWindow, DISPLAY_WIDTH * videoScale, DISPLAY_HEIGHT * videoScale);
                videoScaleChanged = false;
            }
#endif
        }

        lastGameTime = curGameTime;

#ifdef PLATFORM_VULKAN
        if (!PlatformVulkan_RenderFrame(isGameStepDrawn ? videoFrame : NULL))
            isRunning = false;
#else
        SDL_RenderCopy(sdlRenderer, sdlTexture, NULL, NULL);
        SDL_RenderPresent(sdlRenderer);
#endif
    }

    CloseSaveFile();

#ifdef PLATFORM_VULKAN
    PlatformVulkan_Shutdown();
#endif
    SDL_DestroyWindow(sdlWindow);
    SDL_Quit();
    return 0;
}

static void ReadSaveFile(char *path)
{
    memset(FLASH_BASE, 0xFF, sizeof(FLASH_BASE));
    sSaveFile = fopen(path, "r+b");
    if (sSaveFile == NULL)
    {
        FILE *created = fopen(path, "ab");
        if (created != NULL)
        {
            fclose(created);
            sSaveFile = fopen(path, "r+b");
        }
    }

    if (sSaveFile != NULL)
    {
        size_t bytesRead = fread(FLASH_BASE, 1, sizeof(FLASH_BASE), sSaveFile);
        memset(FLASH_BASE + bytesRead, 0xFF, sizeof(FLASH_BASE) - bytesRead);
    }
}

static void StoreSaveFile()
{
    if (sSaveFile != NULL)
    {
        fseek(sSaveFile, 0, SEEK_SET);
        fwrite(FLASH_BASE, 1, sizeof(FLASH_BASE), sSaveFile);
        fflush(sSaveFile);
    }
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


static void CloseSaveFile()
{
    if (sSaveFile != NULL)
    {
        fclose(sSaveFile);
    }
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
            }
            break;
        case SDL_WINDOWEVENT:
#ifndef PLATFORM_VULKAN
            if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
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
    time_t rawTime = time(NULL);
    struct tm *time = localtime(&rawTime);

    internalClock.year = BinToBcd(time->tm_year - 100);
    internalClock.month = BinToBcd(time->tm_mon + 1);
    internalClock.day = BinToBcd(time->tm_mday);
    internalClock.dayOfWeek = BinToBcd(time->tm_wday);
    internalClock.hour = BinToBcd(time->tm_hour);
    internalClock.minute = BinToBcd(time->tm_min);
    internalClock.second = BinToBcd(time->tm_sec);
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
    DBGPRINTF("GetDateTime: %d-%02d-%02d %02d:%02d:%02d\n", ConvertBcdToBinary(rtc->year),
                                                         ConvertBcdToBinary(rtc->month),
                                                         ConvertBcdToBinary(rtc->day),
                                                         ConvertBcdToBinary(rtc->hour),
                                                         ConvertBcdToBinary(rtc->minute),
                                                         ConvertBcdToBinary(rtc->second));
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
    DBGPRINTF("GetTime: %02d:%02d:%02d\n", ConvertBcdToBinary(rtc->hour),
                                        ConvertBcdToBinary(rtc->minute),
                                        ConvertBcdToBinary(rtc->second));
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
    puts("Soft Reset called. Exiting.");
    exit(0);
}

#endif
