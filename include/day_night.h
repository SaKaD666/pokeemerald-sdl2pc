#ifndef GUARD_DAY_NIGHT_H
#define GUARD_DAY_NIGHT_H

#include "global.h"

struct MapLayout;
struct Tileset;

struct DayNightTint
{
    u16 scaleR; // 256 = 1.0x (neutral)
    u16 scaleG;
    u16 scaleB;
};

bool8 IsDayNightOutdoorMap(void);
bool8 IsDayNightActiveInOverworld(void);
void DayNight_RefreshTime(void);
u32 DayNight_GetTintKey(void);
struct DayNightTint DayNight_GetCurrentTint(void);
u16 DayNight_GetPaletteExemptMask(u8 palBank);
bool8 DayNight_IsLitWindowActive(void);
bool8 DayNight_IsWindowMetatile(const struct MapLayout *mapLayout, u16 metatileId);
bool8 DayNight_IsTopLayerOnlyWindowMetatile(const struct MapLayout *mapLayout, u16 metatileId);
bool8 DayNight_IsLitWindowBank(u8 basePalBank);
u16 DayNight_GetLitWindowMask(u8 basePalBank);
u16 DayNight_GetWindowColor(u8 colorIndex, u16 origColor);
u16 DayNight_ApplyTintToColor(u16 color, const struct DayNightTint *tint);
void DayNight_ApplyTintToPaletteRange(u16 offset, u16 count, u16 exemptMask);
void DayNight_ClearGlows(void);
void DayNight_UpdateOverworldGlows(void);
void DayNight_ApplyGlowScanline(u16 *pixels, u16 vcount);
void DayNight_PatchTilesetData(const struct Tileset *tileset, u8 *tileData);
void DayNight_EnsureTilesetVramPatched(void);

#endif // GUARD_DAY_NIGHT_H
