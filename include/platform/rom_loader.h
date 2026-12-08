#ifndef GUARD_PLATFORM_ROM_LOADER_H
#define GUARD_PLATFORM_ROM_LOADER_H

#include "global.h"

struct SDL_Window;

/**
 * Scan the executable directory for a valid Pokémon Emerald USA (BPEE) GBA ROM
 * and load it into RAM. Displays/logs an error on failure.
 */
bool8 RomLoader_Init(struct SDL_Window *window);

/**
 * Free the loaded ROM buffer from RAM.
 */
void RomLoader_Shutdown(void);

/**
 * Return a pointer to the loaded ROM data in RAM (or NULL if not loaded).
 * If outSize is non-NULL, writes the ROM size in bytes.
 */
const u8 *RomLoader_GetData(u32 *outSize);

#endif // GUARD_PLATFORM_ROM_LOADER_H
