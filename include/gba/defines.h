#ifndef GUARD_GBA_DEFINES_H
#define GUARD_GBA_DEFINES_H

#include <stddef.h>

#define TRUE  1
#define FALSE 0

#define IWRAM_DATA
#define EWRAM_DATA
#define COMMON_DATA
#define UNUSED __attribute__((unused))

#if MODERN
#define NOINLINE __attribute__((noinline))
#else
#define NOINLINE
#endif

#define ALIGNED(n) __attribute__((aligned(n)))

#define BG_PLTT_SIZE  0x200
#define OBJ_PLTT_SIZE 0x200

#define BG_PLTT_CAPACITY  (2 * BG_PLTT_SIZE)
#define OBJ_PLTT_CAPACITY (2 * OBJ_PLTT_SIZE)

#define OBJ_PLTT  (PLTT + BG_PLTT_CAPACITY)
#define PLTT_SIZE (BG_PLTT_CAPACITY + OBJ_PLTT_CAPACITY)

extern struct SoundInfo * SOUND_INFO_PTR;
extern unsigned short INTR_CHECK;
extern void * INTR_VECTOR;

extern unsigned char PLTT[PLTT_SIZE] __attribute__ ((aligned (4)));

#define BG_PLTT       PLTT

#define VRAM_SIZE 0x30000
#ifdef PLATFORM_SDL2
extern unsigned char *Gfx_GetLegacyVramPtr(void);
#define VRAM (uintptr_t)Gfx_GetLegacyVramPtr()
#else
extern unsigned char VRAM_[VRAM_SIZE] __attribute__ ((aligned (4)));
#define VRAM (uintptr_t)VRAM_
#endif

#define BG_VRAM           VRAM
#define BG_VRAM_SIZE      0x10000
#define BG_CHAR_SIZE      0x4000
#define BG_SCREEN_SIZE    0x800
#define BG_CHAR_ADDR(n)   (BG_VRAM + (BG_CHAR_SIZE * (n)))
#define BG_SCREEN_ADDR(n) (BG_VRAM + (BG_SCREEN_SIZE * (n)))

#define BG_TILE_H_FLIP(n) (0x400 + (n))
#define BG_TILE_V_FLIP(n) (0x800 + (n))

#define NUM_BACKGROUNDS 4

// text-mode BG
#define OBJ_VRAM0      (VRAM + 0x10000)
#define OBJ_VRAM0_SIZE 0x8000

#define OBJ_VRAM_EXT     (OBJ_VRAM0 + OBJ_VRAM0_SIZE)
#define OBJ_VRAM_EXT_SIZE OBJ_VRAM0_SIZE
#define BG_VRAM_EXT      (OBJ_VRAM_EXT + OBJ_VRAM_EXT_SIZE)
#define BG_VRAM_EXT_SIZE BG_VRAM_SIZE

// bitmap-mode BG
#define OBJ_VRAM1      (VRAM + 0x14000)
#define OBJ_VRAM1_SIZE 0x4000

#define OAM_ENTRY_COUNT 255
#define OAM_SIZE 0x7F8
extern unsigned char OAM[OAM_SIZE] __attribute__ ((aligned (4)));

#define ROM_HEADER_SIZE   0xC0

// Dimensions of a tile in pixels
#define TILE_WIDTH  8
#define TILE_HEIGHT 8

// Dimensions of the original screen and its UI tilemaps.
#define GBA_DISPLAY_WIDTH  240
#define GBA_DISPLAY_HEIGHT 160
#define DISPLAY_TILE_WIDTH  (GBA_DISPLAY_WIDTH / TILE_WIDTH)
#define DISPLAY_TILE_HEIGHT (GBA_DISPLAY_HEIGHT / TILE_HEIGHT)

#define DISPLAY_WIDTH  320
#define DISPLAY_HEIGHT 180

#define GBA_VIEW_X    ((DISPLAY_WIDTH - GBA_DISPLAY_WIDTH) / 2)
#define GBA_VIEW_Y    ((DISPLAY_HEIGHT - GBA_DISPLAY_HEIGHT) / 2)
#define GBA_VIEW_BG_X (-GBA_VIEW_X * 256)
#define GBA_VIEW_BG_Y (-GBA_VIEW_Y * 256)

#define DISPLAY_SCANLINE_COUNT 228

// Size of different tile formats in bytes
#define TILE_SIZE(bpp) ((bpp) * TILE_WIDTH * TILE_HEIGHT / 8)
#define TILE_SIZE_1BPP TILE_SIZE(1) // 8
#define TILE_SIZE_4BPP TILE_SIZE(4) // 32
#define TILE_SIZE_8BPP TILE_SIZE(8) // 64

#define TILE_OFFSET_4BPP(n) ((n) * TILE_SIZE_4BPP)
#define TILE_OFFSET_8BPP(n) ((n) * TILE_SIZE_8BPP)

#define LEGACY_OBJ_TILE_COUNT (OBJ_VRAM0_SIZE / TILE_SIZE_4BPP)
#define TOTAL_OBJ_TILE_COUNT (LEGACY_OBJ_TILE_COUNT + OBJ_VRAM_EXT_SIZE / TILE_SIZE_4BPP)

#define PLTT_SIZEOF(n) ((n) * sizeof(u16))
#define PLTT_SIZE_4BPP PLTT_SIZEOF(16)
#define PLTT_SIZE_8BPP PLTT_SIZEOF(256)

#define PLTT_OFFSET_4BPP(n) ((n) * PLTT_SIZE_4BPP)

#endif // GUARD_GBA_DEFINES_H
