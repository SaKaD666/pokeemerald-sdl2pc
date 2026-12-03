#include "global.h"
#include "day_night.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "main.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "palette.h"
#include "rtc.h"
#include "sprite.h"
#include "tilesets.h"
#include "constants/map_types.h"
#include "constants/rgb.h"

extern const struct Tileset gTileset_General;
extern const struct Tileset gTileset_Petalburg;
extern const struct Tileset gTileset_Rustboro;
extern const struct Tileset gTileset_Dewford;
extern const struct Tileset gTileset_Slateport;
extern const struct Tileset gTileset_Mauville;
extern const struct Tileset gTileset_Lavaridge;
extern const struct Tileset gTileset_Fallarbor;
extern const struct Tileset gTileset_Lilycove;
extern const struct Tileset gTileset_Mossdeep;
extern const struct Tileset gTileset_EverGrande;

struct DayNightKeyframe
{
    u16 minute;
    u16 scaleR;
    u16 scaleG;
    u16 scaleB;
};

static const struct DayNightKeyframe sDayNightKeyframes[] =
{
    {    0,  90, 102, 184 }, // 00:00 Night
    {  300,  90, 102, 184 }, // 05:00 Dawn start
    {  375, 218, 184, 224 }, // 06:15 Dawn peak
    {  420, 256, 236, 208 }, // 07:00 Morning start
    {  600, 256, 256, 256 }, // 10:00 Day start (neutral)
    { 1020, 256, 256, 256 }, // 17:00 Dusk start
    { 1110, 256, 164, 116 }, // 18:30 Sunset
    { 1170, 148, 128, 196 }, // 19:30 Twilight
    { 1200,  90, 102, 184 }, // 20:00 Night start
    { 1440,  90, 102, 184 }, // 24:00 Night end
};

// Per-palette 16-bit exemption masks (bit i = 1 exempts color index i from night tinting).
// Populated for glowing details/windows in later phases.
static const u16 sDayNightPaletteExemptMasks[64] = {0};

bool8 IsDayNightOutdoorMap(void)
{
    switch (gMapHeader.mapType)
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_OCEAN_ROUTE:
        return TRUE;
    default:
        return FALSE;
    }
}

void DayNight_RefreshTime(void)
{
    RtcCalcLocalTime();
}

struct DayNightTint DayNight_GetCurrentTint(void)
{
    u16 minute = (u16)gLocalTime.hours * 60 + (u16)gLocalTime.minutes;
    u32 i;

    if (minute >= 1440)
        minute %= 1440;

    for (i = 0; i < ARRAY_COUNT(sDayNightKeyframes) - 1; i++)
    {
        const struct DayNightKeyframe *a = &sDayNightKeyframes[i];
        const struct DayNightKeyframe *b = &sDayNightKeyframes[i + 1];

        if (minute >= a->minute && minute <= b->minute)
        {
            u16 span = b->minute - a->minute;
            u16 elapsed = minute - a->minute;
            struct DayNightTint tint;

            if (span == 0)
            {
                tint.scaleR = a->scaleR;
                tint.scaleG = a->scaleG;
                tint.scaleB = a->scaleB;
                return tint;
            }

            tint.scaleR = (u16)((s32)a->scaleR + ((s32)b->scaleR - (s32)a->scaleR) * elapsed / span);
            tint.scaleG = (u16)((s32)a->scaleG + ((s32)b->scaleG - (s32)a->scaleG) * elapsed / span);
            tint.scaleB = (u16)((s32)a->scaleB + ((s32)b->scaleB - (s32)a->scaleB) * elapsed / span);
            return tint;
        }
    }

    return (struct DayNightTint){ 256, 256, 256 };
}

bool8 IsDayNightActiveInOverworld(void)
{
    struct DayNightTint tint;

    if (!IsDayNightOutdoorMap())
        return FALSE;

    tint = DayNight_GetCurrentTint();
    return (tint.scaleR != 256 || tint.scaleG != 256 || tint.scaleB != 256);
}

u32 DayNight_GetTintKey(void)
{
    struct DayNightTint tint;

    if (!IsDayNightOutdoorMap())
        return 0;

    tint = DayNight_GetCurrentTint();
    return ((u32)DayNight_IsLitWindowActive() << 30)
         | ((u32)tint.scaleR << 20)
         | ((u32)tint.scaleG << 10)
         | (u32)tint.scaleB;
}

bool8 DayNight_IsLitWindowActive(void)
{
    u16 minute;

    if (!IsDayNightOutdoorMap())
        return FALSE;

    minute = (u16)gLocalTime.hours * 60 + (u16)gLocalTime.minutes;
    if (minute >= 1440)
        minute %= 1440;

    // Lit from 18:30 (1110) through 06:00 (360).
    return (minute >= 1110 || minute < 360);
}

bool8 DayNight_IsWindowMetatile(const struct MapLayout *mapLayout, u16 metatileId)
{
    if (!DayNight_IsLitWindowActive() || mapLayout == NULL)
        return FALSE;

    if (metatileId < NUM_METATILES_IN_PRIMARY)
    {
        if (mapLayout->primaryTileset == &gTileset_General)
        {
            switch (metatileId)
            {
            case 0x00B: // Standard house window top (pal 5)
            case 0x013: // Standard house window bottom (pal 5)
            case 0x021: // Standard house door glass (pal 1)
            case 0x039: // Poké Mart door top (pal 1)
            case 0x041: // Poké Mart door (pal 1)
            case 0x059: // Poké Center door top (pal 1)
            case 0x061: // Poké Center door (pal 1)
            case 0x1C0: // Gym windows (pal 5)
            case 0x1C1:
            case 0x1C2:
            case 0x1C3:
            case 0x1C4:
            case 0x1C5: // Gym door top (pal 5)
            case 0x1CD: // Gym door (pal 5)
                return TRUE;
            }
        }
        return FALSE;
    }

    if (mapLayout->secondaryTileset == &gTileset_Petalburg)
    {
        switch (metatileId)
        {
        case 0x20F: // Littleroot house windows (pal 8)
        case 0x217:
        case 0x232: // Birch's Lab windows (pal 6)
        case 0x23A:
        case 0x249: // Littleroot house door (pal 8)
        case 0x27D: // Oldale / Petalburg house windows (pal 9)
        case 0x287: // Oldale house door (pal 9)
        case 0x28F:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Rustboro)
    {
        switch (metatileId)
        {
        case 0x212: // Rustboro streetlamp head on sidewalk (pal 5)
        case 0x213: // Rustboro streetlamp head alt (pal 5)
        case 0x23A: // Rustboro stone house arched windows (pal 11)
        case 0x242: // Rustboro apartment windows (pal 10)
        case 0x2D0: // Rustboro Gym left window edge on pavement (pal 5)
        case 0x2D1: // Rustboro Gym right window edge on pavement (pal 5)
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Dewford)
    {
        switch (metatileId)
        {
        case 0x21E: // Dewford house windows (pal 5)
        case 0x226:
        case 0x233: // Dewford Hall windows (pal 5)
        case 0x234:
        case 0x235:
        case 0x236:
        case 0x237:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Slateport)
    {
        switch (metatileId)
        {
        case 0x250: // Slateport Harbor / Shipyard (pal 10)
        case 0x251:
        case 0x253:
        case 0x254:
        case 0x268: // Slateport Fan Club / buildings (pal 1)
        case 0x269:
        case 0x2B5:
        case 0x2B6:
        case 0x2B7:
        case 0x2BD:
        case 0x2BF:
        case 0x2C5:
        case 0x2D7:
        case 0x2DC:
        case 0x381: // Slateport Contest Hall / Museum (pal 1)
        case 0x382:
        case 0x383:
        case 0x384:
        case 0x385:
        case 0x389:
        case 0x38A:
        case 0x38B:
        case 0x38C:
        case 0x38D:
        case 0x393:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Mauville)
    {
        switch (metatileId)
        {
        case 0x2D1: // Mauville Game Corner / Bike Shop (pal 10)
        case 0x2D2:
        case 0x2DA:
        case 0x2E0:
        case 0x2E1:
        case 0x2E2:
        case 0x2E4:
        case 0x2E8:
        case 0x2E9:
        case 0x2EB:
        case 0x2EC:
        case 0x38B: // Verdanturf houses (pal 5)
        case 0x3A1:
        case 0x3BB: // Verdanturf Contest Hall (pal 1)
        case 0x3BC:
        case 0x3BD:
        case 0x3C2:
        case 0x3C3:
        case 0x3C4:
        case 0x3C5:
        case 0x3C6:
        case 0x3CA:
        case 0x3CB:
        case 0x3CC:
        case 0x3CD:
        case 0x3CE:
        case 0x3D4:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Lavaridge)
    {
        switch (metatileId)
        {
        case 0x29A:
        case 0x29B:
        case 0x29C:
        case 0x2A1:
        case 0x2A3:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Fallarbor)
    {
        switch (metatileId)
        {
        case 0x29E: // Fallarbor houses (pal 7)
        case 0x2A6:
        case 0x35A: // Fallarbor Contest Hall (pal 1)
        case 0x35B:
        case 0x35C:
        case 0x35D:
        case 0x35E:
        case 0x362:
        case 0x363:
        case 0x364:
        case 0x365:
        case 0x366:
        case 0x36C:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Lilycove)
    {
        switch (metatileId)
        {
        case 0x23F: // Lilycove Dept Store / Museum (pal 8)
        case 0x243:
        case 0x244:
        case 0x247:
        case 0x24B:
        case 0x24C:
        case 0x24D:
        case 0x255:
        case 0x2A5: // Lilycove houses (pal 5)
        case 0x2AD:
        case 0x2D6: // Lilycove Contest Hall / Motel (pal 1)
        case 0x2D7:
        case 0x2E0:
        case 0x2E1:
        case 0x2E2:
        case 0x2E3:
        case 0x2E4:
        case 0x2ED:
        case 0x2EE:
        case 0x2FD:
        case 0x30B:
        case 0x30C:
        case 0x30D:
        case 0x34B:
        case 0x34C:
        case 0x34E:
        case 0x34F:
        case 0x353:
        case 0x354:
        case 0x356:
        case 0x35D:
        case 0x35E:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Mossdeep)
    {
        switch (metatileId)
        {
        case 0x2DD: // Mossdeep Space Center (pal 8)
        case 0x2E4:
        case 0x2E5:
        case 0x2E6:
        case 0x2EC:
        case 0x2ED:
        case 0x2EE:
        case 0x3B9:
        case 0x3BC:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_EverGrande)
    {
        if (metatileId == 0x202)
            return TRUE;
    }

    return FALSE;
}

bool8 DayNight_IsTopLayerOnlyWindowMetatile(const struct MapLayout *mapLayout, u16 metatileId)
{
    if (mapLayout == NULL)
        return FALSE;
    return (mapLayout->secondaryTileset == &gTileset_Rustboro
         && (metatileId == 0x212 || metatileId == 0x213));
}

bool8 DayNight_IsLitWindowBank(u8 basePalBank)
{
    return (basePalBank == 1 || basePalBank == 5 || basePalBank == 6 || basePalBank == 7
         || basePalBank == 8 || basePalBank == 9 || basePalBank == 10 || basePalBank == 11);
}

u16 DayNight_GetWindowColor(u8 colorIndex, u16 origColor)
{
    if (colorIndex == 9)
        return RGB2(31, 29, 14);
    if (colorIndex == 10)
        return RGB2(29, 21, 6);
    return origColor;
}

u16 DayNight_GetPaletteExemptMask(u8 palBank)
{
    if (palBank >= 32 && palBank < 45 && DayNight_IsLitWindowBank(palBank - 32))
        return (1u << 9) | (1u << 10);
    if (palBank >= ARRAY_COUNT(sDayNightPaletteExemptMasks))
        return 0;
    return sDayNightPaletteExemptMasks[palBank];
}

u16 DayNight_ApplyTintToColor(u16 color, const struct DayNightTint *tint)
{
    u32 r;
    u32 g;
    u32 b;

    if (tint->scaleR == 256 && tint->scaleG == 256 && tint->scaleB == 256)
        return color;

    r = (GET_R(color) * tint->scaleR) >> 8;
    g = (GET_G(color) * tint->scaleG) >> 8;
    b = (GET_B(color) * tint->scaleB) >> 8;
    return RGB2(min(r, 31), min(g, 31), min(b, 31));
}

void DayNight_ApplyTintToPaletteRange(u16 offset, u16 count, u16 exemptMask)
{
    struct DayNightTint tint;
    u16 i;

    if (!IsDayNightOutdoorMap())
        return;

    tint = DayNight_GetCurrentTint();
    if (tint.scaleR == 256 && tint.scaleG == 256 && tint.scaleB == 256)
        return;

    for (i = 0; i < count; i++)
    {
        if (exemptMask & (1u << (i & 15)))
            continue;
        gPlttBufferUnfaded[offset + i] = DayNight_ApplyTintToColor(gPlttBufferUnfaded[offset + i], &tint);
        gPlttBufferFaded[offset + i] = gPlttBufferUnfaded[offset + i];
    }
}

#define DAY_NIGHT_MAX_GLOWS 64

struct DayNightGlow
{
    s16 screenX;
    s16 screenY;
    u8 radius;
    u8 r;
    u8 g;
    u8 b;
};

static struct DayNightGlow sDayNightGlows[DAY_NIGHT_MAX_GLOWS];
static u8 sDayNightGlowCount = 0;

void DayNight_ClearGlows(void)
{
    sDayNightGlowCount = 0;
}

static void AddDayNightGlow(s16 screenX, s16 screenY, u8 radius, u8 r, u8 g, u8 b)
{
    if (sDayNightGlowCount >= DAY_NIGHT_MAX_GLOWS)
        return;
    if (screenX + radius <= 0 || screenX - radius >= DISPLAY_WIDTH)
        return;
    if (screenY + radius <= 0 || screenY - radius >= DISPLAY_HEIGHT)
        return;

    sDayNightGlows[sDayNightGlowCount].screenX = screenX;
    sDayNightGlows[sDayNightGlowCount].screenY = screenY;
    sDayNightGlows[sDayNightGlowCount].radius = radius;
    sDayNightGlows[sDayNightGlowCount].r = r;
    sDayNightGlows[sDayNightGlowCount].g = g;
    sDayNightGlows[sDayNightGlowCount].b = b;
    sDayNightGlowCount++;
}

void DayNight_UpdateOverworldGlows(void)
{
    s16 originScreenX;
    s16 originScreenY;
    s16 originX;
    s16 originY;
    s32 dx;
    s32 dy;

    sDayNightGlowCount = 0;

    if (!IsDayNightActiveInOverworld() || !DayNight_IsLitWindowActive() || gMapHeader.mapLayout == NULL)
        return;

    FieldCamera_GetOriginScreenPos(&originScreenX, &originScreenY);
    originX = gSaveBlock1Ptr->pos.x;
    originY = gSaveBlock1Ptr->pos.y;

    for (dy = 0; dy <= 14; dy++)
    {
        for (dx = -4; dx <= 17; dx++)
        {
            s16 mapX = originX + dx;
            s16 mapY = originY + dy;
            u16 metatileId = MapGridGetMetatileIdAt(mapX, mapY);

            if (!DayNight_IsWindowMetatile(gMapHeader.mapLayout, metatileId))
                continue;

            {
                s16 sx = originScreenX + dx * 16;
                s16 sy = originScreenY + dy * 16;
                u8 behavior = MapGridGetMetatileBehaviorAt(mapX, mapY);

                if (gMapHeader.mapLayout->secondaryTileset == &gTileset_Rustboro
                 && (metatileId == 0x212 || metatileId == 0x213))
                {
                    AddDayNightGlow(sx + 8, sy + 14, 28, 10, 7, 3);
                }
                else if (MetatileBehavior_IsDoor(behavior)
                 || MetatileBehavior_IsNonAnimDoor(behavior)
                 || MetatileBehavior_IsWarpDoor(behavior)
                 || (gMapHeader.mapLayout->primaryTileset == &gTileset_General && metatileId == 0x021))
                {
                    AddDayNightGlow(sx + 8, sy + 18, 24, 8, 5, 2);
                }
                else
                {
                    // Skip roof-eave top halves and upper halves of 2-tile tall windows to avoid double stacking
                    if (gMapHeader.mapLayout->primaryTileset == &gTileset_General
                     && (metatileId == 0x00B || metatileId == 0x039 || metatileId == 0x059 || metatileId == 0x1C5))
                        continue;
                    AddDayNightGlow(sx + 8, sy + 10, 15, 5, 3, 1);
                }
            }
        }
    }
}

void DayNight_ApplyGlowScanline(u16 *pixels, u16 vcount)
{
    u8 i;
    u32 fadeScale;

    if (sDayNightGlowCount == 0 || gMain.callback2 != CB2_Overworld)
        return;
    if (gPaletteFade.active && gPaletteFade.y >= 12)
        return;

    fadeScale = (gPaletteFade.active && gPaletteFade.y > 0) ? (16 - gPaletteFade.y) : 16;

    for (i = 0; i < sDayNightGlowCount; i++)
    {
        const struct DayNightGlow *glow = &sDayNightGlows[i];
        s32 dy = (s32)vcount - (s32)glow->screenY;
        s32 rad = (s32)glow->radius;
        s32 r2;
        s32 dy2;
        s32 xStart;
        s32 xEnd;
        s32 x;

        if (dy <= -rad || dy >= rad)
            continue;

        r2 = rad * rad;
        dy2 = dy * dy;
        xStart = glow->screenX - rad + 1;
        xEnd = glow->screenX + rad;
        if (xStart < 0)
            xStart = 0;
        if (xEnd > DISPLAY_WIDTH)
            xEnd = DISPLAY_WIDTH;

        for (x = xStart; x < xEnd; x++)
        {
            s32 dx = x - (s32)glow->screenX;
            s32 d2 = dx * dx + dy2;
            if (d2 < r2)
            {
                u32 w = (u32)(((r2 - d2) * (s32)fadeScale) / r2);
                u32 addR = ((u32)glow->r * w) >> 4;
                u32 addG = ((u32)glow->g * w) >> 4;
                u32 addB = ((u32)glow->b * w) >> 4;

                if ((addR | addG | addB) != 0)
                {
                    u16 col = pixels[x];
                    u32 cr = (col & 0x1F) + addR;
                    u32 cg = ((col >> 5) & 0x1F) + addG;
                    u32 cb = ((col >> 10) & 0x1F) + addB;
                    if (cr > 31) cr = 31;
                    if (cg > 31) cg = 31;
                    if (cb > 31) cb = 31;
                    pixels[x] = (u16)((col & 0x8000) | cr | (cg << 5) | (cb << 10));
                }
            }
        }
    }
}
