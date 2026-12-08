#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>

#include "platform/rom_loader.h"

#define GBA_HEADER_GAME_CODE_OFFSET 0xACu
#define GBA_ROM_MIN_SIZE_BYTES (16u * 1024u * 1024u)

static u8 *sRomData = NULL;
static u32 sRomSize = 0;

static bool8 HasGbaExtension(const char *filename)
{
    size_t len;

    if (filename == NULL)
        return FALSE;

    len = strlen(filename);
    if (len < 4)
        return FALSE;

    return (tolower((unsigned char)filename[len - 4]) == '.'
         && tolower((unsigned char)filename[len - 3]) == 'g'
         && tolower((unsigned char)filename[len - 2]) == 'b'
         && tolower((unsigned char)filename[len - 1]) == 'a');
}

static bool8 TryLoadBpeeRom(const char *fullPath)
{
    FILE *file;
    long fileSize;
    u8 *buffer;
    size_t bytesRead;

    file = fopen(fullPath, "rb");
    if (file == NULL)
        return FALSE;

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return FALSE;
    }

    fileSize = ftell(file);
    if (fileSize < (long)GBA_ROM_MIN_SIZE_BYTES)
    {
        fclose(file);
        return FALSE;
    }

    if (fseek(file, 0, SEEK_SET) != 0)
    {
        fclose(file);
        return FALSE;
    }

    buffer = (u8 *)malloc((size_t)fileSize);
    if (buffer == NULL)
    {
        fclose(file);
        return FALSE;
    }

    bytesRead = fread(buffer, 1, (size_t)fileSize, file);
    fclose(file);

    if (bytesRead != (size_t)fileSize)
    {
        free(buffer);
        return FALSE;
    }

    if (memcmp(buffer + GBA_HEADER_GAME_CODE_OFFSET, "BPEE", 4) != 0)
    {
        free(buffer);
        return FALSE;
    }

    sRomData = buffer;
    sRomSize = (u32)fileSize;
    return TRUE;
}

static void ReportMissingRomError(SDL_Window *window, const char *searchDir)
{
    char message[512];

    snprintf(message, sizeof(message),
             "No valid Pokemon Emerald USA (BPEE) .gba ROM (>= 16 MB) was found in:\n%s",
             searchDir);

    fprintf(stderr, "[RomLoader] %s\n", message);
#ifndef __SWITCH__
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,
                             "Botis - Missing ROM (BPEE)",
                             message,
                             window);
#else
    (void)window;
#endif
}

bool8 RomLoader_Init(struct SDL_Window *window)
{
    char *basePath;
    const char *searchDir;
    DIR *dir;
    struct dirent *entry;
    char fullPath[1024];
    size_t dirLen;
    bool8 needsSlash;

    if (sRomData != NULL)
        return TRUE;

    basePath = SDL_GetBasePath();
    searchDir = (basePath != NULL && basePath[0] != '\0') ? basePath : ".";

    dir = opendir(searchDir);
    if (dir != NULL)
    {
        dirLen = strlen(searchDir);
        needsSlash = (dirLen > 0 && searchDir[dirLen - 1] != '/' && searchDir[dirLen - 1] != '\\');

        while ((entry = readdir(dir)) != NULL)
        {
            if (!HasGbaExtension(entry->d_name))
                continue;

            snprintf(fullPath, sizeof(fullPath), "%s%s%s",
                     searchDir,
                     needsSlash ? "/" : "",
                     entry->d_name);

            if (TryLoadBpeeRom(fullPath))
                break;
        }
        closedir(dir);
    }

    if (sRomData == NULL)
    {
        ReportMissingRomError((SDL_Window *)window, searchDir);
        if (basePath != NULL)
            SDL_free(basePath);
        return FALSE;
    }

    if (basePath != NULL)
        SDL_free(basePath);
    return TRUE;
}

void RomLoader_Shutdown(void)
{
    if (sRomData != NULL)
    {
        free(sRomData);
        sRomData = NULL;
    }
    sRomSize = 0;
}

const u8 *RomLoader_GetData(u32 *outSize)
{
    if (outSize != NULL)
        *outSize = sRomSize;
    return sRomData;
}
