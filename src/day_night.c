#include "global.h"
#include "platform/gfx.h"
#include "bg.h"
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
extern const struct Tileset gTileset_Fortree;
extern const struct Tileset gTileset_Lilycove;
extern const struct Tileset gTileset_Mossdeep;
extern const struct Tileset gTileset_Sootopolis;
extern const struct Tileset gTileset_Pacifidlog;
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
    u16 minute;
    u32 i;

    if (gMapHeader.mapType == MAP_TYPE_UNDERGROUND)
        return (struct DayNightTint){ 108, 112, 152 };

    minute = (u16)gLocalTime.hours * 60 + (u16)gLocalTime.minutes;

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

    if (!IsDayNightOutdoorMap() && gMapHeader.mapType != MAP_TYPE_UNDERGROUND)
        return FALSE;

    tint = DayNight_GetCurrentTint();
    return (tint.scaleR != 256 || tint.scaleG != 256 || tint.scaleB != 256);
}

u32 DayNight_GetTintKey(void)
{
    struct DayNightTint tint;

    if (!IsDayNightOutdoorMap() && gMapHeader.mapType != MAP_TYPE_UNDERGROUND)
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

    if (!IsDayNightOutdoorMap() && gMapHeader.mapType != MAP_TYPE_UNDERGROUND)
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
        case 0x24E: // Slateport Lighthouse lantern room (pal 6)
        case 0x24F:
        case 0x250: // Slateport Harbor (pal 10)
        case 0x251:
        case 0x253:
        case 0x254:
        case 0x256: // Slateport Lighthouse tower window (pal 6)
        case 0x257:
        case 0x25E:
        case 0x25F:
        case 0x268: // Slateport Museum porthole windows (pal 1)
        case 0x269:
        case 0x2AB: // Slateport Shipyard windows (pal 6)
        case 0x2BD: // Slateport Museum porthole windows (pal 1)
        case 0x2BF:
        case 0x2D1: // Slateport house window top (pal 5)
        case 0x2DC: // Slateport Fan Club door (pal 1)
        case 0x322: // Slateport Oceanic Museum center arched windows (pal 8)
        case 0x329: // Slateport Oceanic Museum left wing arched window (pal 8)
        case 0x32A: // Slateport Oceanic Museum entrance doorway (pal 8 / pal 6)
        case 0x32B: // Slateport Oceanic Museum right wing arched window (pal 8)
        case 0x37A: // Slateport Battle Tent dome & building (pal 1)
        case 0x37B:
        case 0x37C:
        case 0x381: // Slateport Contest Hall / Battle Tent (pal 1)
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
        case 0x26F: // Mauville buildings / houses windows (pal 7, idx 15)
        case 0x277:
        case 0x2A3:
        case 0x2A6:
        case 0x2AB:
        case 0x2D1: // Mauville Game Corner / Bike Shop (pal 10)
        case 0x2D2:
        case 0x2D8:
        case 0x2D9:
        case 0x2DA:
        case 0x2DC:
        case 0x2E0:
        case 0x2E1:
        case 0x2E2:
        case 0x2E3:
        case 0x2E4:
        case 0x2E8:
        case 0x2E9:
        case 0x2EA:
        case 0x2EB:
        case 0x2EC:
        case 0x38B: // Verdanturf houses (pal 5)
        case 0x393:
        case 0x3A1:
        case 0x3BB: // Verdanturf Contest Hall / Battle Tent (pal 1)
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
        if (metatileId == 0x29F) // Lavaridge Gym right window edge (pal 5)
            return TRUE;
    }

    if (mapLayout->secondaryTileset == &gTileset_Fallarbor)
    {
        switch (metatileId)
        {
        case 0x29E: // Fallarbor houses (pal 7)
        case 0x2A6:
        case 0x353: // Fallarbor Battle Tent dome & building (pal 1)
        case 0x354:
        case 0x355:
        case 0x35A: // Fallarbor Contest Hall / Battle Tent (pal 1)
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

    if (mapLayout->secondaryTileset == &gTileset_Fortree)
    {
        switch (metatileId)
        {
        case 0x22C: // Fortree treehouse left window top (pal 10)
        case 0x22D: // Fortree treehouse doorway top (pal 10)
        case 0x22E: // Fortree treehouse right window top (pal 10)
        case 0x234: // Fortree treehouse left window (pal 10)
        case 0x235: // Fortree treehouse doorway (pal 10)
        case 0x236: // Fortree treehouse right window (pal 10)
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Lilycove)
    {
        switch (metatileId)
        {
        case 0x20D: // Lilycove Museum lower wing windows (pal 8)
        case 0x23F: // Lilycove Fan Club windows (pal 8)
        case 0x243:
        case 0x244:
        case 0x247:
        case 0x24B:
        case 0x24C:
        case 0x24D:
        case 0x255:
        case 0x271: // Lilycove Museum upper windows (pal 8)
        case 0x272:
        case 0x280:
        case 0x2A5: // Lilycove Cove Lily Motel windows (pal 5)
        case 0x2AD:
        case 0x2D6: // Lilycove Dept Store display windows (pal 1)
        case 0x2D7:
        case 0x2ED: // Lilycove Dept Store upper windows (pal 5)
        case 0x2EE:
        case 0x2FB:
        case 0x2FD:
        case 0x306:
        case 0x307:
        case 0x30B: // Lilycove Dept Store entrance (pal 5)
        case 0x30C:
        case 0x30D:
        case 0x34B: // Lilycove Harbor windows (pal 1)
        case 0x34C:
        case 0x34E:
        case 0x34F:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Mossdeep)
    {
        switch (metatileId)
        {
        case 0x299: // Mossdeep house door diamond
        case 0x2A1:
        case 0x29A: // Mossdeep house windows
        case 0x29B:
        case 0x2A2:
        case 0x2A3:
        case 0x354:
        case 0x35C:
        case 0x364:
        case 0x365:
        case 0x366:
        case 0x36B:
        case 0x36C:
        case 0x36D:
        case 0x36E:
        case 0x2DB: // Mossdeep Space Center windows
        case 0x2DD: // Mossdeep Space Center (pal 8)
        case 0x2DF:
        case 0x2E4:
        case 0x2E5:
        case 0x2E6:
        case 0x2EC:
        case 0x2ED:
        case 0x2EE:
        case 0x3B8:
        case 0x3B9:
        case 0x3BC:
        case 0x3BD:
        case 0x3C0:
        case 0x3C1:
        case 0x3C4:
        case 0x3C5:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Sootopolis)
    {
        switch (metatileId)
        {
        case 0x204: // Sootopolis arched windows
        case 0x20C:
        case 0x237:
        case 0x23F:
        case 0x212: // Sootopolis diamond windows
        case 0x21A:
        case 0x236:
        case 0x23E:
        case 0x21C: // Sootopolis shuttered windows
        case 0x21E:
        case 0x214: // Sootopolis door top arch
        case 0x216:
            return TRUE;
        }
    }

    if (mapLayout->secondaryTileset == &gTileset_Pacifidlog)
    {
        switch (metatileId)
        {
        case 0x212: // Pacifidlog house door
        case 0x21A:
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
         && (metatileId == 0x212 || metatileId == 0x213
          || metatileId == 0x2D0 || metatileId == 0x2D1));
}

bool8 DayNight_IsLitWindowBank(u8 basePalBank)
{
    return (basePalBank == 1 || basePalBank == 5 || basePalBank == 6 || basePalBank == 7
         || basePalBank == 8 || basePalBank == 9 || basePalBank == 10 || basePalBank == 11);
}

u16 DayNight_GetLitWindowMask(u8 basePalBank)
{
    if (basePalBank == 7 && gMapHeader.mapLayout != NULL
     && gMapHeader.mapLayout->secondaryTileset == &gTileset_Mauville)
        return (1u << 15);
    if (basePalBank == 6 && gMapHeader.mapLayout != NULL
     && gMapHeader.mapLayout->secondaryTileset == &gTileset_Slateport)
        return (1u << 9);
    if (basePalBank == 10 && gMapHeader.mapLayout != NULL
     && gMapHeader.mapLayout->secondaryTileset == &gTileset_Fortree)
        return (1u << 15);
    if (basePalBank == 1 && gMapHeader.mapLayout != NULL
     && gMapHeader.mapLayout->secondaryTileset == &gTileset_Mossdeep)
        return (1u << 9) | (1u << 10) | (1u << 15);
    if (basePalBank == 9 && gMapHeader.mapLayout != NULL
     && gMapHeader.mapLayout->secondaryTileset == &gTileset_Mossdeep)
        return (1u << 15);
    if (basePalBank == 6 && gMapHeader.mapLayout != NULL
     && gMapHeader.mapLayout->secondaryTileset == &gTileset_Sootopolis)
        return (1u << 9) | (1u << 10) | (1u << 15);
    if (basePalBank == 9 && gMapHeader.mapLayout != NULL
     && gMapHeader.mapLayout->secondaryTileset == &gTileset_Pacifidlog)
        return (1u << 15);
    if (DayNight_IsLitWindowBank(basePalBank))
        return (1u << 9) | (1u << 10);
    return 0;
}

u16 DayNight_GetWindowColor(u8 colorIndex, u16 origColor)
{
    if (colorIndex == 9 || colorIndex == 15)
        return RGB2(31, 29, 14);
    if (colorIndex == 10)
        return RGB2(29, 21, 6);
    return origColor;
}

u16 DayNight_GetPaletteExemptMask(u8 palBank)
{
    if (palBank >= 32 && palBank < 45)
        return DayNight_GetLitWindowMask(palBank - 32);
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

    if (!IsDayNightOutdoorMap() && gMapHeader.mapType != MAP_TYPE_UNDERGROUND)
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

    DayNight_EnsureTilesetVramPatched();
    sDayNightGlowCount = 0;

    if (!IsDayNightActiveInOverworld() || !DayNight_IsLitWindowActive() || gMapHeader.mapLayout == NULL)
        return;

    FieldCamera_GetOriginScreenPos(&originScreenX, &originScreenY);
    originX = gSaveBlock1Ptr->pos.x;
    originY = gSaveBlock1Ptr->pos.y;

    for (dy = 0; dy <= 14; dy++)
    {
        for (dx = -6; dx <= 19; dx++)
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
                else if (gMapHeader.mapLayout->secondaryTileset == &gTileset_Slateport
                      && (metatileId == 0x24E || metatileId == 0x24F
                       || metatileId == 0x256 || metatileId == 0x257
                       || metatileId == 0x25E || metatileId == 0x25F))
                {
                    if (metatileId == 0x24E)
                        AddDayNightGlow(sx + 16, sy + 12, 28, 9, 6, 2);
                    else if (metatileId == 0x256)
                        AddDayNightGlow(sx + 16, sy + 15, 13, 4, 2, 1);
                }
                else if (gMapHeader.mapLayout->secondaryTileset == &gTileset_Fortree
                      && (metatileId == 0x22C || metatileId == 0x22D || metatileId == 0x22E
                       || metatileId == 0x234 || metatileId == 0x235 || metatileId == 0x236))
                {
                    if (metatileId == 0x234)
                        AddDayNightGlow(sx + 5, sy + 2, 13, 4, 2, 1);
                    else if (metatileId == 0x235)
                        AddDayNightGlow(sx + 8, sy + 2, 22, 7, 4, 2);
                    else if (metatileId == 0x236)
                        AddDayNightGlow(sx + 3, sy + 2, 13, 4, 2, 1);
                }
                else if (gMapHeader.mapLayout->secondaryTileset == &gTileset_Lilycove
                      && (metatileId == 0x271 || metatileId == 0x272 || metatileId == 0x280 || metatileId == 0x20D))
                {
                    if (metatileId == 0x271 || metatileId == 0x20D)
                        AddDayNightGlow(sx + 8, sy + 4, 14, 4, 3, 1);
                    else if (metatileId == 0x272)
                        AddDayNightGlow(sx + 16, sy + 4, 14, 4, 3, 1);
                }
                else if (gMapHeader.mapLayout->secondaryTileset == &gTileset_Slateport && metatileId == 0x2AB)
                {
                    AddDayNightGlow(sx + 8, sy + 16, 16, 5, 3, 1);
                }
                else if (gMapHeader.mapLayout->secondaryTileset == &gTileset_Slateport
                      && (metatileId == 0x322 || metatileId == 0x329 || metatileId == 0x32A || metatileId == 0x32B))
                {
                    if (metatileId == 0x329)
                        AddDayNightGlow(sx + 4, sy + 4, 15, 5, 3, 1);
                    else if (metatileId == 0x32B)
                        AddDayNightGlow(sx + 12, sy + 4, 15, 5, 3, 1);
                    else if (metatileId == 0x322)
                        AddDayNightGlow(sx + 8, sy + 12, 15, 5, 3, 1);
                    else
                        AddDayNightGlow(sx + 8, sy + 8, 22, 7, 4, 2);
                }
                else
                {
                    // Skip roof-eave top halves and upper halves of 2-tile tall windows to avoid double stacking
                    if ((gMapHeader.mapLayout->primaryTileset == &gTileset_General
                      && (metatileId == 0x00B || metatileId == 0x039 || metatileId == 0x059 || metatileId == 0x1C5))
                     || (gMapHeader.mapLayout->secondaryTileset == &gTileset_Slateport && metatileId == 0x2D1)
                     || (gMapHeader.mapLayout->secondaryTileset == &gTileset_Mauville
                      && (metatileId == 0x38B || metatileId == 0x26F
                       || metatileId == 0x2D8 || metatileId == 0x2D9 || metatileId == 0x2DC))
                     || (gMapHeader.mapLayout->secondaryTileset == &gTileset_Lilycove
                      && (metatileId == 0x23F || metatileId == 0x243 || metatileId == 0x244
                       || metatileId == 0x247 || metatileId == 0x24C || metatileId == 0x24D
                       || metatileId == 0x255 || metatileId == 0x2A5 || metatileId == 0x2EE
                       || metatileId == 0x306 || metatileId == 0x307
                       || metatileId == 0x30B || metatileId == 0x30D
                       || metatileId == 0x34C || metatileId == 0x34F)))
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
    if (gPaletteFade.y >= 16 || gPaletteFade.bufferTransferDisabled)
        return;

    fadeScale = (gPaletteFade.y > 0) ? (16 - gPaletteFade.y) : 16;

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

void DayNight_FillGpuGlowData(struct DayNightGpuGlowData *out)
{
    u8 i;

    if (sDayNightGlowCount == 0 || gMain.callback2 != CB2_Overworld
     || gPaletteFade.y >= 16 || gPaletteFade.bufferTransferDisabled)
    {
        out->count = 0;
        out->fadeScale = 0;
        return;
    }

    out->count = sDayNightGlowCount;
    out->fadeScale = (gPaletteFade.y > 0) ? (16 - gPaletteFade.y) : 16;
    for (i = 0; i < sDayNightGlowCount; i++)
    {
        const struct DayNightGlow *src = &sDayNightGlows[i];
        out->glows[i].screenX = (int32_t)src->screenX;
        out->glows[i].screenY = (int32_t)src->screenY;
        out->glows[i].radius = (uint32_t)src->radius;
        out->glows[i].rgb = (uint32_t)src->r | ((uint32_t)src->g << 8) | ((uint32_t)src->b << 16);
    }
}

struct TilesetPixelPatch
{
    u16 tile;
    u8 x;
    u8 y;
    u8 expected;
    u8 replacement;
};

static const struct TilesetPixelPatch sGeneralWindowTilePatches[] = {
    { 166, 2, 3, 2, 9 },
    { 166, 3, 3, 2, 9 },
    { 166, 4, 3, 2, 9 },
    { 166, 5, 3, 2, 9 },
    { 166, 6, 3, 2, 9 },
    { 166, 2, 4, 2, 9 },
    { 166, 3, 4, 2, 9 },
    { 166, 4, 4, 2, 9 },
    { 166, 5, 4, 2, 9 },
    { 166, 6, 4, 2, 9 },
    { 166, 2, 6, 3, 9 },
    { 166, 3, 6, 3, 9 },
    { 166, 4, 6, 3, 9 },
    { 166, 5, 6, 3, 9 },
    { 166, 6, 6, 3, 9 },
    { 166, 2, 7, 3, 9 },
    { 166, 3, 7, 3, 9 },
    { 166, 4, 7, 3, 9 },
    { 166, 5, 7, 3, 9 },
    { 166, 6, 7, 3, 9 },
    { 182, 2, 0, 3, 9 },
    { 182, 3, 0, 3, 9 },
    { 182, 4, 0, 3, 9 },
    { 182, 5, 0, 3, 9 },
    { 182, 6, 0, 3, 9 },
    { 182, 2, 2, 4, 10 },
    { 182, 3, 2, 4, 10 },
    { 182, 4, 2, 4, 10 },
    { 182, 5, 2, 4, 10 },
    { 182, 6, 2, 4, 10 },
    { 182, 2, 3, 4, 10 },
    { 182, 3, 3, 4, 10 },
    { 182, 4, 3, 4, 10 },
    { 182, 5, 3, 4, 10 },
    { 182, 6, 3, 4, 10 },
    { 182, 2, 4, 4, 10 },
    { 182, 3, 4, 4, 10 },
    { 182, 4, 4, 4, 10 },
    { 182, 5, 4, 4, 10 },
    { 182, 6, 4, 4, 10 },
    { 218, 1, 7, 4, 9 },
    { 218, 2, 7, 4, 9 },
    { 218, 3, 7, 4, 9 },
    { 218, 4, 7, 4, 9 },
    { 218, 5, 7, 4, 9 },
    { 218, 6, 7, 4, 9 },
    { 232, 1, 0, 4, 9 },
    { 232, 2, 0, 4, 9 },
    { 232, 3, 0, 4, 9 },
    { 232, 4, 0, 4, 9 },
    { 232, 5, 0, 4, 9 },
    { 232, 6, 0, 4, 9 },
    { 232, 7, 0, 4, 9 },
    { 232, 1, 1, 4, 9 },
    { 232, 2, 1, 4, 9 },
    { 232, 3, 1, 4, 9 },
    { 232, 4, 1, 4, 9 },
    { 232, 5, 1, 4, 9 },
    { 232, 6, 1, 4, 9 },
    { 232, 7, 1, 4, 9 },
    { 232, 1, 2, 3, 9 },
    { 232, 2, 2, 3, 9 },
    { 232, 3, 2, 3, 9 },
    { 232, 4, 2, 3, 9 },
    { 232, 5, 2, 3, 9 },
    { 232, 6, 2, 3, 9 },
    { 232, 7, 2, 3, 9 },
    { 232, 1, 3, 3, 9 },
    { 232, 2, 3, 3, 9 },
    { 232, 3, 3, 3, 9 },
    { 232, 4, 3, 3, 9 },
    { 232, 5, 3, 3, 9 },
    { 232, 6, 3, 3, 9 },
    { 232, 7, 3, 3, 9 },
    { 232, 1, 4, 2, 9 },
    { 232, 2, 4, 2, 9 },
    { 232, 3, 4, 2, 9 },
    { 232, 4, 4, 2, 9 },
    { 232, 5, 4, 2, 9 },
    { 232, 6, 4, 2, 9 },
    { 232, 7, 4, 2, 9 },
    { 234, 1, 0, 4, 9 },
    { 234, 2, 0, 4, 9 },
    { 234, 3, 0, 4, 9 },
    { 234, 4, 0, 4, 9 },
    { 234, 5, 0, 4, 9 },
    { 234, 6, 0, 4, 9 },
    { 234, 1, 1, 4, 9 },
    { 234, 2, 1, 4, 9 },
    { 234, 3, 1, 4, 9 },
    { 234, 4, 1, 4, 9 },
    { 234, 5, 1, 4, 9 },
    { 234, 6, 1, 4, 9 },
    { 234, 1, 2, 3, 9 },
    { 234, 2, 2, 3, 9 },
    { 234, 3, 2, 3, 9 },
    { 234, 4, 2, 3, 9 },
    { 234, 5, 2, 3, 9 },
    { 234, 6, 2, 3, 9 },
    { 234, 1, 3, 3, 9 },
    { 234, 2, 3, 3, 9 },
    { 234, 3, 3, 3, 9 },
    { 234, 4, 3, 3, 9 },
    { 234, 5, 3, 3, 9 },
    { 234, 6, 3, 3, 9 },
    { 234, 1, 4, 2, 9 },
    { 234, 2, 4, 2, 9 },
    { 234, 3, 4, 2, 9 },
    { 234, 4, 4, 2, 9 },
    { 234, 5, 4, 2, 9 },
    { 234, 6, 4, 2, 9 },
    { 406, 3, 2, 2, 9 },
    { 406, 4, 2, 2, 9 },
    { 406, 5, 2, 3, 9 },
    { 406, 6, 2, 3, 9 },
    { 406, 3, 3, 2, 9 },
    { 406, 4, 3, 3, 9 },
    { 406, 5, 3, 3, 9 },
    { 406, 3, 4, 3, 9 },
    { 406, 4, 4, 3, 9 },
    { 407, 3, 2, 3, 9 },
    { 407, 2, 3, 3, 9 },
    { 407, 4, 3, 3, 9 },
    { 407, 1, 4, 3, 9 },
    { 407, 3, 4, 3, 9 },
    { 407, 4, 4, 3, 9 },
};

static const struct TilesetPixelPatch sRustboroWindowTilePatches[] = {
    { 69, 4, 5, 4, 10 },
    { 69, 5, 5, 4, 10 },
    { 69, 6, 5, 4, 10 },
    { 69, 4, 6, 4, 10 },
    { 69, 5, 6, 4, 10 },
    { 69, 6, 6, 4, 10 },
    { 69, 4, 7, 4, 10 },
    { 69, 5, 7, 4, 10 },
    { 69, 6, 7, 4, 10 },
    { 70, 1, 5, 4, 10 },
    { 70, 2, 5, 4, 10 },
    { 70, 3, 5, 4, 10 },
    { 70, 1, 6, 4, 10 },
    { 70, 2, 6, 4, 10 },
    { 70, 3, 6, 4, 10 },
    { 70, 1, 7, 4, 10 },
    { 70, 2, 7, 4, 10 },
    { 70, 3, 7, 4, 10 },
    { 85, 4, 0, 4, 10 },
    { 85, 4, 2, 4, 10 },
    { 85, 4, 3, 4, 10 },
    { 85, 4, 4, 4, 10 },
    { 85, 4, 5, 4, 10 },
    { 160, 5, 7, 4, 10 },
    { 161, 3, 7, 4, 10 },
    { 176, 6, 0, 2, 9 },
    { 176, 7, 0, 2, 9 },
    { 176, 6, 1, 2, 9 },
    { 176, 7, 1, 2, 9 },
    { 176, 7, 2, 2, 9 },
    { 176, 6, 5, 2, 5 },
    { 177, 0, 0, 2, 9 },
    { 177, 1, 0, 4, 10 },
    { 177, 2, 0, 4, 10 },
    { 177, 0, 1, 4, 10 },
    { 177, 1, 1, 4, 10 },
    { 177, 2, 1, 4, 10 },
    { 177, 0, 2, 4, 10 },
    { 177, 1, 2, 4, 10 },
};

static const struct TilesetPixelPatch sMauvilleWindowTilePatches[] = {
    { 64, 5, 7, 4, 10 },
    { 64, 6, 7, 4, 10 },
    { 64, 7, 7, 4, 10 },
    { 80, 5, 0, 4, 10 },
    { 80, 6, 0, 4, 10 },
    { 80, 7, 0, 3, 9 },
};

static const struct TilesetPixelPatch sSlateportWindowTilePatches[] = {
    // Shipyard awning (tile 489, pal 6)
    { 489, 0, 1, 7, 9 }, { 489, 1, 1, 7, 9 }, { 489, 2, 1, 7, 9 }, { 489, 3, 1, 7, 9 },
    { 489, 4, 1, 7, 9 }, { 489, 5, 1, 7, 9 }, { 489, 6, 1, 7, 9 }, { 489, 7, 1, 7, 9 },
    { 489, 0, 2, 7, 9 }, { 489, 1, 2, 7, 9 }, { 489, 2, 2, 7, 9 }, { 489, 3, 2, 7, 9 },
    { 489, 4, 2, 7, 9 }, { 489, 5, 2, 7, 9 }, { 489, 6, 2, 7, 9 }, { 489, 7, 2, 7, 9 },
    { 489, 0, 3, 7, 9 }, { 489, 1, 3, 7, 9 }, { 489, 2, 3, 7, 9 }, { 489, 3, 3, 7, 9 },
    { 489, 4, 3, 7, 9 }, { 489, 5, 3, 7, 9 }, { 489, 6, 3, 7, 9 }, { 489, 7, 3, 7, 9 },
    // Oceanic Museum arched windows (tile 857 -> local 345, pal 8)
    { 345, 3, 0, 8, 10 }, { 345, 4, 0, 8, 10 },
    { 345, 2, 1, 8,  9 }, { 345, 3, 1, 8,  9 }, { 345, 4, 1, 8,  9 }, { 345, 5, 1, 8,  9 },
    { 345, 2, 2, 8,  9 }, { 345, 3, 2, 8,  9 }, { 345, 4, 2, 8,  9 }, { 345, 5, 2, 8,  9 },
    { 345, 2, 3, 8,  9 }, { 345, 3, 3, 8,  9 }, { 345, 4, 3, 8,  9 }, { 345, 5, 3, 8,  9 },
    { 345, 2, 4, 8,  9 }, { 345, 3, 4, 8,  9 }, { 345, 4, 4, 8,  9 }, { 345, 5, 4, 8,  9 },
    // Oceanic Museum entrance doorway top (tile 842 -> local 330, pal 8)
    { 330, 0, 0, 8, 10 }, { 330, 1, 0, 8, 10 }, { 330, 2, 0, 8, 10 }, { 330, 3, 0, 8, 10 },
    { 330, 4, 0, 8, 10 }, { 330, 5, 0, 8, 10 }, { 330, 6, 0, 8, 10 }, { 330, 7, 0, 8, 10 },
    { 330, 0, 1, 8, 10 }, { 330, 1, 1, 8, 10 }, { 330, 2, 1, 8, 10 }, { 330, 3, 1, 8, 10 },
    { 330, 4, 1, 8, 10 }, { 330, 5, 1, 8, 10 }, { 330, 6, 1, 8, 10 }, { 330, 7, 1, 8, 10 },
    { 330, 0, 2, 8,  9 }, { 330, 1, 2, 8,  9 }, { 330, 2, 2, 8,  9 }, { 330, 3, 2, 8,  9 },
    { 330, 4, 2, 8,  9 }, { 330, 5, 2, 8,  9 }, { 330, 6, 2, 8,  9 }, { 330, 7, 2, 8,  9 },
    { 330, 0, 3, 8,  9 }, { 330, 1, 3, 8,  9 }, { 330, 2, 3, 8,  9 }, { 330, 3, 3, 8,  9 },
    { 330, 4, 3, 8,  9 }, { 330, 5, 3, 8,  9 }, { 330, 6, 3, 8,  9 }, { 330, 7, 3, 8,  9 },
    { 330, 0, 4, 8,  9 }, { 330, 1, 4, 8,  9 }, { 330, 2, 4, 8,  9 }, { 330, 3, 4, 8,  9 },
    { 330, 4, 4, 8,  9 }, { 330, 5, 4, 8,  9 }, { 330, 6, 4, 8,  9 }, { 330, 7, 4, 8,  9 },
    { 330, 0, 5, 8,  9 }, { 330, 1, 5, 8,  9 }, { 330, 2, 5, 8,  9 }, { 330, 3, 5, 8,  9 },
    { 330, 4, 5, 8,  9 }, { 330, 5, 5, 8,  9 }, { 330, 6, 5, 8,  9 }, { 330, 7, 5, 8,  9 },
    { 330, 0, 6, 8,  9 }, { 330, 1, 6, 8,  9 }, { 330, 2, 6, 8,  9 }, { 330, 3, 6, 8,  9 },
    { 330, 4, 6, 8,  9 }, { 330, 5, 6, 8,  9 }, { 330, 6, 6, 8,  9 }, { 330, 7, 6, 8,  9 },
    { 330, 0, 7, 8,  9 }, { 330, 1, 7, 8,  9 }, { 330, 2, 7, 8,  9 }, { 330, 3, 7, 8,  9 },
    { 330, 4, 7, 8,  9 }, { 330, 5, 7, 8,  9 }, { 330, 6, 7, 8,  9 }, { 330, 7, 7, 8,  9 },
    // Oceanic Museum entrance doorway bottom (tile 858 -> local 346, pal 6)
    { 346, 0, 0, 8, 9 }, { 346, 1, 0, 8, 9 }, { 346, 2, 0, 8, 9 }, { 346, 3, 0, 8, 9 },
    { 346, 4, 0, 8, 9 }, { 346, 5, 0, 8, 9 }, { 346, 6, 0, 8, 9 }, { 346, 7, 0, 8, 9 },
    { 346, 0, 1, 8, 9 }, { 346, 1, 1, 8, 9 }, { 346, 2, 1, 8, 9 }, { 346, 3, 1, 8, 9 },
    { 346, 4, 1, 8, 9 }, { 346, 5, 1, 8, 9 }, { 346, 6, 1, 8, 9 }, { 346, 7, 1, 8, 9 },
    { 346, 0, 2, 8, 9 }, { 346, 1, 2, 8, 9 }, { 346, 2, 2, 8, 9 }, { 346, 3, 2, 8, 9 },
    { 346, 4, 2, 8, 9 }, { 346, 5, 2, 8, 9 }, { 346, 6, 2, 8, 9 }, { 346, 7, 2, 8, 9 },
    // Slateport Lighthouse lantern room (tiles 537, 552, 553 -> local 25, 40, 41, pal 6)
    { 25, 3, 6, 8, 9 }, { 25, 3, 7, 8, 9 },
    { 41, 0, 1, 8, 9 }, { 41, 0, 2, 8, 9 }, { 41, 0, 3, 8, 9 }, { 41, 0, 4, 8, 9 },
    { 41, 2, 0, 8, 9 }, { 41, 2, 1, 8, 9 }, { 41, 2, 2, 8, 9 },
    { 40, 0, 4, 8, 9 }, { 40, 1, 4, 8, 9 }, { 40, 2, 4, 8, 9 }, { 40, 3, 4, 8, 9 },
    { 40, 0, 5, 8, 9 }, { 40, 1, 5, 8, 9 }, { 40, 2, 5, 8, 9 }, { 40, 3, 5, 8, 9 },
    { 40, 0, 6, 8, 9 }, { 40, 1, 6, 8, 9 }, { 40, 2, 6, 8, 9 }, { 40, 3, 6, 8, 9 },
    { 40, 6, 2, 8, 9 }, { 40, 7, 2, 8, 9 }, { 40, 6, 3, 8, 9 }, { 40, 7, 3, 8, 9 },
    { 40, 6, 4, 8, 9 }, { 40, 7, 4, 8, 9 }, { 40, 6, 5, 8, 9 }, { 40, 7, 5, 8, 9 },
    // Slateport Lighthouse tower window (tiles 584, 600 -> local 72, 88, pal 6)
    { 72, 0, 5, 8, 9 }, { 72, 1, 5, 8, 9 },
    { 72, 0, 6, 8, 9 }, { 72, 1, 6, 8, 9 },
    { 72, 0, 7, 8, 9 }, { 72, 1, 7, 8, 9 },
    { 88, 0, 0, 8, 9 },
};

static const struct TilesetPixelPatch sFortreeWindowTilePatches[] = {
    // Treehouse doorway (tiles 551, 567 -> local 39, 55, pal 10 -> index 15)
    { 39, 0, 0, 8, 15 }, { 39, 1, 0, 8, 15 }, { 39, 2, 0, 8, 15 }, { 39, 3, 0, 8, 15 },
    { 39, 4, 0, 8, 15 }, { 39, 5, 0, 8, 15 }, { 39, 6, 0, 8, 15 }, { 39, 7, 0, 8, 15 },
    { 39, 0, 1, 8, 15 }, { 39, 1, 1, 8, 15 }, { 39, 2, 1, 8, 15 }, { 39, 3, 1, 8, 15 },
    { 39, 4, 1, 8, 15 }, { 39, 5, 1, 8, 15 }, { 39, 6, 1, 8, 15 }, { 39, 7, 1, 8, 15 },
    { 39, 0, 2, 8, 15 }, { 39, 1, 2, 8, 15 }, { 39, 2, 2, 8, 15 }, { 39, 3, 2, 8, 15 },
    { 39, 4, 2, 8, 15 }, { 39, 5, 2, 8, 15 }, { 39, 6, 2, 8, 15 }, { 39, 7, 2, 8, 15 },
    { 39, 0, 3, 8, 15 }, { 39, 1, 3, 8, 15 }, { 39, 2, 3, 8, 15 }, { 39, 3, 3, 8, 15 },
    { 39, 4, 3, 8, 15 }, { 39, 5, 3, 8, 15 }, { 39, 6, 3, 8, 15 }, { 39, 7, 3, 8, 15 },
    { 39, 0, 4, 8, 15 }, { 39, 1, 4, 8, 15 }, { 39, 2, 4, 8, 15 }, { 39, 3, 4, 8, 15 },
    { 39, 4, 4, 8, 15 }, { 39, 5, 4, 8, 15 }, { 39, 6, 4, 8, 15 }, { 39, 7, 4, 8, 15 },
    { 39, 0, 5, 8, 15 }, { 39, 1, 5, 8, 15 }, { 39, 2, 5, 8, 15 }, { 39, 3, 5, 8, 15 },
    { 39, 4, 5, 8, 15 }, { 39, 5, 5, 8, 15 }, { 39, 6, 5, 8, 15 }, { 39, 7, 5, 8, 15 },
    { 39, 0, 6, 8, 15 }, { 39, 1, 6, 8, 15 }, { 39, 2, 6, 8, 15 }, { 39, 3, 6, 8, 15 },
    { 39, 4, 6, 8, 15 }, { 39, 5, 6, 8, 15 }, { 39, 6, 6, 8, 15 }, { 39, 7, 6, 8, 15 },
    { 39, 0, 7, 8, 15 }, { 39, 1, 7, 8, 15 }, { 39, 2, 7, 8, 15 }, { 39, 3, 7, 8, 15 },
    { 39, 4, 7, 8, 15 }, { 39, 5, 7, 8, 15 }, { 39, 6, 7, 8, 15 }, { 39, 7, 7, 8, 15 },
    { 55, 0, 0, 8, 15 }, { 55, 1, 0, 8, 15 }, { 55, 2, 0, 8, 15 }, { 55, 3, 0, 8, 15 },
    { 55, 4, 0, 8, 15 }, { 55, 5, 0, 8, 15 }, { 55, 6, 0, 8, 15 }, { 55, 7, 0, 8, 15 },
    { 55, 0, 1, 8, 15 }, { 55, 1, 1, 8, 15 }, { 55, 2, 1, 8, 15 }, { 55, 3, 1, 8, 15 },
    { 55, 4, 1, 8, 15 }, { 55, 5, 1, 8, 15 }, { 55, 6, 1, 8, 15 }, { 55, 7, 1, 8, 15 },
    { 55, 0, 2, 8, 15 }, { 55, 1, 2, 8, 15 }, { 55, 2, 2, 8, 15 }, { 55, 3, 2, 8, 15 },
    { 55, 4, 2, 8, 15 }, { 55, 5, 2, 8, 15 }, { 55, 6, 2, 8, 15 }, { 55, 7, 2, 8, 15 },
    { 55, 0, 3, 8, 15 }, { 55, 1, 3, 8, 15 }, { 55, 2, 3, 8, 15 }, { 55, 3, 3, 8, 15 },
    { 55, 4, 3, 8, 15 }, { 55, 5, 3, 8, 15 }, { 55, 6, 3, 8, 15 }, { 55, 7, 3, 8, 15 },
    { 55, 0, 4, 8, 15 }, { 55, 1, 4, 8, 15 }, { 55, 2, 4, 8, 15 }, { 55, 3, 4, 8, 15 },
    { 55, 4, 4, 8, 15 }, { 55, 5, 4, 8, 15 }, { 55, 6, 4, 8, 15 }, { 55, 7, 4, 8, 15 },
    // Treehouse left window (tiles 533, 549 -> local 21, 37, pal 10 -> index 15)
    { 21, 4, 5, 7, 15 }, { 21, 4, 6, 7, 15 }, { 21, 5, 6, 7, 15 }, { 21, 4, 7, 7, 15 }, { 21, 5, 7, 7, 15 },
    { 37, 4, 0, 7, 15 }, { 37, 5, 0, 7, 15 }, { 37, 4, 1, 7, 15 }, { 37, 5, 1, 7, 15 },
    { 37, 4, 2, 7, 15 }, { 37, 5, 2, 7, 15 }, { 37, 4, 3, 7, 15 }, { 37, 5, 3, 7, 15 },
    { 37, 4, 4, 7, 15 }, { 37, 5, 4, 7, 15 },
    // Treehouse right window (tiles 536, 552 -> local 24, 40, pal 10 -> index 15)
    { 24, 3, 4, 7, 15 }, { 24, 2, 5, 7, 15 }, { 24, 3, 5, 7, 15 }, { 24, 2, 6, 7, 15 },
    { 24, 3, 6, 7, 15 }, { 24, 2, 7, 7, 15 }, { 24, 3, 7, 7, 15 },
    { 40, 2, 0, 7, 15 }, { 40, 3, 0, 7, 15 }, { 40, 2, 1, 7, 15 }, { 40, 3, 1, 7, 15 },
    { 40, 2, 2, 7, 15 }, { 40, 3, 2, 7, 15 }, { 40, 2, 3, 7, 15 }, { 40, 3, 3, 7, 15 },
    { 40, 2, 4, 7, 15 }, { 40, 3, 4, 7, 15 }, { 40, 2, 5, 7, 15 },
};

static const struct TilesetPixelPatch sLilycoveWindowTilePatches[] = {
    // Fan Club lower window panes (tile 547 -> local 35, pal 8)
    { 35, 3, 3, 3, 9 }, { 35, 4, 3, 3, 9 }, { 35, 5, 3, 3, 9 }, { 35, 6, 3, 3, 9 },
    { 35, 3, 4, 3, 9 }, { 35, 4, 4, 3, 9 }, { 35, 5, 4, 3, 9 }, { 35, 6, 4, 3, 9 },
    { 35, 3, 5, 5, 9 }, { 35, 4, 5, 5, 9 }, { 35, 5, 5, 5, 9 }, { 35, 6, 5, 5, 9 },
    // Dept Store display window lower panes (tiles 551, 552 -> local 39, 40, pal 1)
    { 39, 4, 4, 3, 9 }, { 39, 5, 4, 3, 9 }, { 39, 6, 4, 3, 9 }, { 39, 7, 4, 3, 9 },
    { 39, 4, 5, 3, 9 }, { 39, 5, 5, 3, 9 }, { 39, 6, 5, 3, 9 }, { 39, 7, 5, 3, 9 },
    { 40, 0, 4, 3, 9 }, { 40, 1, 4, 3, 9 }, { 40, 2, 4, 3, 9 }, { 40, 3, 4, 3, 9 },
    { 40, 0, 5, 3, 9 }, { 40, 1, 5, 3, 9 }, { 40, 2, 5, 3, 9 }, { 40, 3, 5, 3, 9 },
    // Museum upper windows (tile 662 -> local 150, pal 8)
    { 150, 4, 3,  2,  9 }, { 150, 5, 3,  2,  9 }, { 150, 6, 3,  2,  9 },
    { 150, 4, 5,  8,  9 }, { 150, 5, 5,  8,  9 }, { 150, 6, 5,  8,  9 },
    { 150, 4, 6, 11, 10 }, { 150, 5, 6, 11, 10 }, { 150, 6, 6, 11, 10 },
    // Museum lower wing windows (tile 665 -> local 153, pal 8)
    { 153, 3, 3,  2,  9 }, { 153, 4, 3,  2,  9 }, { 153, 5, 3,  2,  9 }, { 153, 6, 3,  2,  9 },
    { 153, 3, 4,  2,  9 }, { 153, 4, 4,  2,  9 }, { 153, 5, 4,  2,  9 }, { 153, 6, 4,  2,  9 },
    { 153, 3, 5,  8,  9 }, { 153, 4, 5,  8,  9 }, { 153, 5, 5,  8,  9 }, { 153, 6, 5,  8,  9 },
    { 153, 3, 6,  8,  9 }, { 153, 4, 6,  8,  9 }, { 153, 5, 6,  8,  9 }, { 153, 6, 6,  8,  9 },
    { 153, 3, 7, 11, 10 }, { 153, 4, 7, 11, 10 }, { 153, 5, 7, 11, 10 }, { 153, 6, 7, 11, 10 },
    // Dept Store entrance lower glass panes (tiles 553..556 -> local 41..44, pal 5)
    { 41, 4, 0, 4, 9 }, { 41, 5, 0, 4, 9 }, { 41, 6, 0, 4, 9 },
    { 41, 4, 1, 4, 9 }, { 41, 5, 1, 4, 9 }, { 41, 6, 1, 4, 9 },
    { 41, 4, 2, 3, 9 }, { 41, 5, 2, 3, 9 }, { 41, 6, 2, 3, 9 },
    { 41, 4, 3, 3, 9 }, { 41, 5, 3, 3, 9 }, { 41, 6, 3, 3, 9 },
    { 41, 4, 4, 2, 10 }, { 41, 5, 4, 2, 10 }, { 41, 6, 4, 2, 10 },
    { 42, 0, 0, 4, 9 }, { 42, 1, 0, 4, 9 }, { 42, 2, 0, 4, 9 }, { 42, 3, 0, 4, 9 },
    { 42, 4, 0, 4, 9 }, { 42, 5, 0, 4, 9 }, { 42, 6, 0, 4, 9 },
    { 42, 0, 1, 4, 9 }, { 42, 1, 1, 4, 9 }, { 42, 2, 1, 4, 9 }, { 42, 3, 1, 4, 9 },
    { 42, 4, 1, 4, 9 }, { 42, 5, 1, 4, 9 }, { 42, 6, 1, 4, 9 },
    { 42, 0, 2, 3, 9 }, { 42, 1, 2, 3, 9 }, { 42, 2, 2, 3, 9 }, { 42, 3, 2, 3, 9 },
    { 42, 4, 2, 3, 9 }, { 42, 5, 2, 3, 9 }, { 42, 6, 2, 3, 9 },
    { 42, 0, 3, 3, 9 }, { 42, 1, 3, 3, 9 }, { 42, 2, 3, 3, 9 }, { 42, 3, 3, 3, 9 },
    { 42, 4, 3, 3, 9 }, { 42, 5, 3, 3, 9 }, { 42, 6, 3, 3, 9 },
    { 42, 0, 4, 2, 10 }, { 42, 1, 4, 2, 10 }, { 42, 2, 4, 2, 10 }, { 42, 3, 4, 2, 10 },
    { 42, 4, 4, 2, 10 }, { 42, 5, 4, 2, 10 }, { 42, 6, 4, 2, 10 },
    { 43, 1, 0, 4, 9 }, { 43, 2, 0, 4, 9 }, { 43, 3, 0, 4, 9 }, { 43, 4, 0, 4, 9 },
    { 43, 5, 0, 4, 9 }, { 43, 6, 0, 4, 9 }, { 43, 7, 0, 4, 9 },
    { 43, 1, 1, 4, 9 }, { 43, 2, 1, 4, 9 }, { 43, 3, 1, 4, 9 }, { 43, 4, 1, 4, 9 },
    { 43, 5, 1, 4, 9 }, { 43, 6, 1, 4, 9 }, { 43, 7, 1, 4, 9 },
    { 43, 1, 2, 3, 9 }, { 43, 2, 2, 3, 9 }, { 43, 3, 2, 3, 9 }, { 43, 4, 2, 3, 9 },
    { 43, 5, 2, 3, 9 }, { 43, 6, 2, 3, 9 }, { 43, 7, 2, 3, 9 },
    { 43, 1, 3, 3, 9 }, { 43, 2, 3, 3, 9 }, { 43, 3, 3, 3, 9 }, { 43, 4, 3, 3, 9 },
    { 43, 5, 3, 3, 9 }, { 43, 6, 3, 3, 9 }, { 43, 7, 3, 3, 9 },
    { 43, 1, 4, 2, 10 }, { 43, 2, 4, 2, 10 }, { 43, 3, 4, 2, 10 }, { 43, 4, 4, 2, 10 },
    { 43, 5, 4, 2, 10 }, { 43, 6, 4, 2, 10 }, { 43, 7, 4, 2, 10 },
    { 44, 1, 0, 4, 9 }, { 44, 2, 0, 4, 9 }, { 44, 3, 0, 4, 9 },
    { 44, 1, 1, 4, 9 }, { 44, 2, 1, 4, 9 }, { 44, 3, 1, 4, 9 },
    { 44, 1, 2, 3, 9 }, { 44, 2, 2, 3, 9 }, { 44, 3, 2, 3, 9 },
    { 44, 1, 3, 3, 9 }, { 44, 2, 3, 3, 9 }, { 44, 3, 3, 3, 9 },
    { 44, 1, 4, 2, 10 }, { 44, 2, 4, 2, 10 }, { 44, 3, 4, 2, 10 },
};

static const struct TilesetPixelPatch sMossdeepWindowTilePatches[] = {
    // Mossdeep house window upper glass (tile 0x384 -> local 388, pal 9: 7 -> 15 warm orange)
    { 388, 2, 3, 7, 15 }, { 388, 3, 3, 7, 15 }, { 388, 4, 3, 7, 15 }, { 388, 5, 3, 7, 15 }, { 388, 6, 3, 7, 15 }, { 388, 7, 3, 7, 15 },
    { 388, 1, 4, 7, 15 }, { 388, 2, 4, 7, 15 }, { 388, 3, 4, 7, 15 }, { 388, 4, 4, 7, 15 }, { 388, 5, 4, 7, 15 }, { 388, 6, 4, 7, 15 }, { 388, 7, 4, 7, 15 },
    { 388, 1, 5, 7, 15 }, { 388, 2, 5, 7, 15 }, { 388, 3, 5, 7, 15 }, { 388, 4, 5, 7, 15 }, { 388, 5, 5, 7, 15 }, { 388, 6, 5, 7, 15 }, { 388, 7, 5, 7, 15 },
    { 388, 1, 6, 7, 15 }, { 388, 2, 6, 7, 15 }, { 388, 3, 6, 7, 15 }, { 388, 4, 6, 7, 15 }, { 388, 5, 6, 7, 15 }, { 388, 6, 6, 7, 15 }, { 388, 7, 6, 7, 15 },
    { 388, 1, 7, 7, 15 }, { 388, 2, 7, 7, 15 }, { 388, 3, 7, 7, 15 }, { 388, 4, 7, 7, 15 }, { 388, 5, 7, 7, 15 }, { 388, 6, 7, 7, 15 }, { 388, 7, 7, 7, 15 },
    // Mossdeep house window lower glass (tile 0x394 -> local 404, pal 9: 7 -> 15 warm orange)
    { 404, 1, 0, 7, 15 }, { 404, 2, 0, 7, 15 }, { 404, 3, 0, 7, 15 }, { 404, 4, 0, 7, 15 }, { 404, 5, 0, 7, 15 }, { 404, 6, 0, 7, 15 }, { 404, 7, 0, 7, 15 },
    { 404, 1, 1, 7, 15 }, { 404, 2, 1, 7, 15 }, { 404, 3, 1, 7, 15 }, { 404, 4, 1, 7, 15 }, { 404, 5, 1, 7, 15 }, { 404, 6, 1, 7, 15 }, { 404, 7, 1, 7, 15 },
    { 404, 2, 2, 7, 15 }, { 404, 3, 2, 7, 15 }, { 404, 4, 2, 7, 15 }, { 404, 5, 2, 7, 15 }, { 404, 6, 2, 7, 15 }, { 404, 7, 2, 7, 15 },
    // Mossdeep house door diamond (tiles 0x3B3, 0x3C3, 0x3C4 -> local 435, 451, 452, pal 1: 7 -> 15 warm yellow)
    { 435, 7, 7, 7, 15 },
    { 451, 6, 0, 7, 15 }, { 451, 7, 0, 7, 15 },
    { 451, 5, 1, 7, 15 }, { 451, 6, 1, 7, 15 }, { 451, 7, 1, 7, 15 },
    { 451, 4, 2, 7, 15 }, { 451, 5, 2, 7, 15 }, { 451, 6, 2, 7, 15 }, { 451, 7, 2, 7, 15 },
    { 451, 5, 3, 7, 15 }, { 451, 6, 3, 7, 15 }, { 451, 7, 3, 7, 15 },
    { 451, 6, 4, 7, 15 }, { 451, 7, 4, 7, 15 },
    { 451, 7, 5, 7, 15 },
    { 452, 0, 0, 7, 15 },
    { 452, 0, 1, 7, 15 }, { 452, 1, 1, 7, 15 },
    { 452, 0, 2, 7, 15 }, { 452, 1, 2, 7, 15 }, { 452, 2, 2, 7, 15 },
    { 452, 0, 3, 7, 15 }, { 452, 1, 3, 7, 15 },
    { 452, 0, 4, 7, 15 },
    // Mossdeep house roof corners (tiles 0x3E0, 0x390, 0x3E2, 0x392 -> local 480, 400, 482, 402, pal 9: 15 -> 12)
    { 480, 1, 4, 15, 12 }, { 480, 1, 5, 15, 12 },
    { 400, 1, 1, 15, 12 }, { 400, 1, 2, 15, 12 },
    { 482, 6, 4, 15, 12 }, { 482, 6, 5, 15, 12 },
    { 402, 6, 1, 15, 12 }, { 402, 6, 2, 15, 12 },
    // Space Center door bottom glass (tiles 0x2A8..0x2AB -> local 168..171, y <= 4, pal 8: 3->9, 4/5->10)
    { 168, 2, 2, 3, 9 }, { 168, 3, 2, 3, 9 }, { 168, 4, 2, 3, 9 }, { 168, 5, 2, 3, 9 }, { 168, 6, 2, 3, 9 },
    { 168, 2, 3, 5, 10 }, { 168, 3, 3, 5, 10 }, { 168, 4, 3, 5, 10 }, { 168, 5, 3, 5, 10 }, { 168, 6, 3, 5, 10 },
    { 168, 2, 4, 5, 10 }, { 168, 3, 4, 5, 10 }, { 168, 4, 4, 5, 10 }, { 168, 5, 4, 5, 10 }, { 168, 6, 4, 5, 10 },
    { 169, 0, 2, 3, 9 }, { 169, 1, 2, 3, 9 }, { 169, 2, 2, 3, 9 }, { 169, 3, 2, 4, 10 }, { 169, 4, 2, 4, 10 }, { 169, 5, 2, 4, 10 }, { 169, 6, 2, 4, 10 },
    { 169, 0, 3, 5, 10 }, { 169, 1, 3, 5, 10 }, { 169, 2, 3, 4, 10 }, { 169, 3, 3, 4, 10 }, { 169, 4, 3, 4, 10 }, { 169, 5, 3, 4, 10 }, { 169, 6, 3, 5, 10 },
    { 169, 0, 4, 5, 10 }, { 169, 1, 4, 4, 10 }, { 169, 2, 4, 4, 10 }, { 169, 3, 4, 4, 10 }, { 169, 4, 4, 4, 10 }, { 169, 5, 4, 5, 10 }, { 169, 6, 4, 5, 10 },
    { 170, 1, 2, 3, 9 }, { 170, 2, 2, 3, 9 }, { 170, 3, 2, 3, 9 }, { 170, 4, 2, 3, 9 }, { 170, 5, 2, 3, 9 }, { 170, 6, 2, 3, 9 }, { 170, 7, 2, 3, 9 },
    { 170, 1, 3, 5, 10 }, { 170, 2, 3, 5, 10 }, { 170, 3, 3, 5, 10 }, { 170, 4, 3, 5, 10 }, { 170, 5, 3, 5, 10 }, { 170, 6, 3, 5, 10 }, { 170, 7, 3, 5, 10 },
    { 170, 1, 4, 5, 10 }, { 170, 2, 4, 5, 10 }, { 170, 3, 4, 5, 10 }, { 170, 4, 4, 5, 10 }, { 170, 5, 4, 5, 10 }, { 170, 6, 4, 5, 10 }, { 170, 7, 4, 5, 10 },
    { 171, 1, 2, 3, 9 }, { 171, 2, 2, 4, 10 }, { 171, 3, 2, 3, 9 }, { 171, 4, 2, 4, 10 }, { 171, 5, 2, 4, 10 }, { 171, 6, 2, 4, 10 },
    { 171, 1, 3, 4, 10 }, { 171, 2, 3, 5, 10 }, { 171, 3, 3, 4, 10 }, { 171, 4, 3, 4, 10 }, { 171, 5, 3, 4, 10 }, { 171, 6, 3, 4, 10 },
    { 171, 1, 4, 5, 10 }, { 171, 2, 4, 4, 10 }, { 171, 3, 4, 4, 10 }, { 171, 4, 4, 4, 10 }, { 171, 5, 4, 4, 10 }, { 171, 6, 4, 4, 10 },
    // Mossdeep octagon house windows (tiles 0x353, 0x363 -> local 339, 355, pal 9: 7 -> 15)
    { 339, 5, 3, 7, 15 }, { 339, 6, 3, 7, 15 }, { 339, 7, 3, 7, 15 }, { 339, 4, 4, 7, 15 }, { 339, 5, 4, 7, 15 }, { 339, 6, 4, 7, 15 }, { 339, 7, 4, 7, 15 }, { 339, 3, 5, 7, 15 }, { 339, 4, 5, 7, 15 }, { 339, 5, 5, 7, 15 }, { 339, 6, 5, 7, 15 }, { 339, 7, 5, 7, 15 }, { 339, 3, 6, 7, 15 }, { 339, 4, 6, 7, 15 }, { 339, 5, 6, 7, 15 }, { 339, 6, 6, 7, 15 }, { 339, 7, 6, 7, 15 }, { 339, 3, 7, 7, 15 }, { 339, 4, 7, 7, 15 }, { 339, 5, 7, 7, 15 }, { 339, 6, 7, 7, 15 }, { 339, 7, 7, 7, 15 },
    { 355, 3, 0, 7, 15 }, { 355, 4, 0, 7, 15 }, { 355, 5, 0, 7, 15 }, { 355, 6, 0, 7, 15 }, { 355, 7, 0, 7, 15 }, { 355, 3, 1, 7, 15 }, { 355, 4, 1, 7, 15 }, { 355, 5, 1, 7, 15 }, { 355, 6, 1, 7, 15 }, { 355, 7, 1, 7, 15 }, { 355, 4, 2, 7, 15 }, { 355, 5, 2, 7, 15 }, { 355, 6, 2, 7, 15 }, { 355, 7, 2, 7, 15 },
};

static void ApplyTilesetPixelPatches(u8 *tileData, const struct TilesetPixelPatch *patches, u32 count, bool8 reverse)
{
    u32 i;

    for (i = 0; i < count; i++)
    {
        u32 offset = (u32)patches[i].tile * 32 + (u32)patches[i].y * 4 + ((u32)patches[i].x >> 1);
        u8 byte = tileData[offset];
        u8 shift = (patches[i].x & 1) * 4;
        u8 pixel = (byte >> shift) & 0x0F;
        u8 expected = reverse ? patches[i].replacement : patches[i].expected;
        u8 target = reverse ? patches[i].expected : patches[i].replacement;

        if (pixel == expected)
            tileData[offset] = (u8)((byte & ~(0x0Fu << shift)) | ((u32)target << shift));
    }
}

static const struct TilesetPixelPatch sSootopolisWindowTilePatches[] = {
    // tile 0x267 (local 103)
    { 103, 7, 3, 13, 15 }, { 103, 6, 4, 13, 15 }, { 103, 7, 4, 13, 15 }, { 103, 7, 5, 13, 15 }, { 103, 5, 6, 13, 15 }, { 103, 7, 6, 13, 15 }, { 103, 4, 7, 12, 10 }, { 103, 5, 7, 12, 10 }, { 103, 7, 7, 13, 15 },
    // tile 0x268 (local 104)
    { 104, 0, 3, 14, 15 }, { 104, 0, 4, 14, 15 }, { 104, 1, 4, 13, 15 }, { 104, 0, 5, 14, 15 }, { 104, 0, 6, 14, 15 }, { 104, 2, 6, 13, 15 }, { 104, 0, 7, 14, 15 }, { 104, 2, 7, 12, 10 }, { 104, 3, 7, 12, 10 },
    // tile 0x277 (local 119)
    { 119, 2, 0, 12, 10 }, { 119, 3, 0, 13, 15 }, { 119, 4, 0, 13, 15 }, { 119, 5, 0, 13, 15 }, { 119, 7, 0, 13, 15 }, { 119, 3, 1, 13, 15 }, { 119, 4, 1, 14, 15 }, { 119, 5, 1, 14, 15 }, { 119, 7, 1, 13, 15 }, { 119, 3, 2, 12, 10 }, { 119, 4, 2, 12, 10 }, { 119, 5, 2, 12, 10 }, { 119, 7, 2, 13, 15 }, { 119, 3, 3, 13, 15 }, { 119, 4, 3, 14, 15 }, { 119, 5, 3, 14, 15 }, { 119, 7, 3, 13, 15 }, { 119, 3, 4, 12, 10 }, { 119, 4, 4, 12, 10 }, { 119, 5, 4, 12, 10 }, { 119, 7, 4, 13, 15 }, { 119, 3, 5, 13, 15 }, { 119, 4, 5, 14, 15 }, { 119, 5, 5, 14, 15 }, { 119, 7, 5, 13, 15 }, { 119, 2, 6, 13, 15 }, { 119, 3, 6, 13, 15 }, { 119, 4, 6, 13, 15 }, { 119, 5, 6, 13, 15 }, { 119, 6, 6, 13, 15 }, { 119, 7, 6, 13, 15 },
    // tile 0x278 (local 120)
    { 120, 0, 0, 14, 15 }, { 120, 2, 0, 13, 15 }, { 120, 3, 0, 13, 15 }, { 120, 4, 0, 13, 15 }, { 120, 5, 0, 12, 10 }, { 120, 0, 1, 14, 15 }, { 120, 2, 1, 14, 15 }, { 120, 3, 1, 14, 15 }, { 120, 4, 1, 13, 15 }, { 120, 0, 2, 14, 15 }, { 120, 2, 2, 12, 10 }, { 120, 3, 2, 12, 10 }, { 120, 4, 2, 12, 10 }, { 120, 0, 3, 14, 15 }, { 120, 2, 3, 14, 15 }, { 120, 3, 3, 14, 15 }, { 120, 4, 3, 13, 15 }, { 120, 0, 4, 14, 15 }, { 120, 2, 4, 12, 10 }, { 120, 3, 4, 12, 10 }, { 120, 4, 4, 12, 10 }, { 120, 0, 5, 14, 15 }, { 120, 2, 5, 14, 15 }, { 120, 3, 5, 14, 15 }, { 120, 4, 5, 13, 15 }, { 120, 0, 6, 14, 15 }, { 120, 1, 6, 13, 15 }, { 120, 2, 6, 13, 15 }, { 120, 3, 6, 13, 15 }, { 120, 4, 6, 13, 15 }, { 120, 5, 6, 13, 15 },
    // tile 0x269 (local 105)
    { 105, 6, 4, 12, 15 }, { 105, 5, 5, 12, 15 }, { 105, 6, 5, 5, 10 }, { 105, 4, 6, 12, 15 }, { 105, 5, 6, 5, 10 }, { 105, 6, 6, 5, 10 }, { 105, 4, 7, 5, 10 }, { 105, 6, 7, 5, 10 },
    // tile 0x26A (local 106)
    { 106, 1, 4, 12, 15 }, { 106, 1, 5, 5, 10 }, { 106, 2, 5, 12, 15 }, { 106, 1, 6, 5, 10 }, { 106, 2, 6, 5, 10 }, { 106, 3, 6, 12, 15 }, { 106, 1, 7, 5, 10 }, { 106, 3, 7, 5, 10 },
    // tile 0x279 (local 121)
    { 121, 4, 0, 5, 10 }, { 121, 5, 0, 13, 15 }, { 121, 6, 0, 5, 10 }, { 121, 4, 1, 5, 10 }, { 121, 5, 1, 5, 10 }, { 121, 6, 1, 5, 10 }, { 121, 5, 2, 5, 10 }, { 121, 6, 2, 5, 10 }, { 121, 6, 3, 12, 15 },
    // tile 0x27A (local 122)
    { 122, 1, 0, 5, 10 }, { 122, 2, 0, 13, 15 }, { 122, 3, 0, 5, 10 }, { 122, 1, 1, 5, 10 }, { 122, 2, 1, 5, 10 }, { 122, 3, 1, 5, 10 }, { 122, 1, 2, 5, 10 }, { 122, 2, 2, 5, 10 }, { 122, 1, 3, 12, 15 },
    // Sootopolis door slots (tiles 0x265, 0x266 y=6..7 & 0x275, 0x276 y=0 -> local 101, 102, 117, 118)
    { 101, 2, 6, 7, 15 }, { 101, 3, 6, 7, 15 }, { 101, 4, 6, 7, 15 }, { 101, 5, 6, 7, 15 }, { 101, 6, 6, 7, 15 },
    { 101, 2, 7, 7, 15 }, { 101, 3, 7, 7, 15 }, { 101, 4, 7, 7, 15 }, { 101, 5, 7, 7, 15 }, { 101, 6, 7, 7, 15 },
    { 102, 1, 6, 7, 15 }, { 102, 2, 6, 7, 15 }, { 102, 3, 6, 7, 15 }, { 102, 4, 6, 7, 15 }, { 102, 5, 6, 7, 15 },
    { 102, 1, 7, 7, 15 }, { 102, 2, 7, 7, 15 }, { 102, 3, 7, 7, 15 }, { 102, 4, 7, 7, 15 }, { 102, 5, 7, 7, 15 },
    { 117, 2, 0, 14, 15 }, { 117, 3, 0, 14, 15 }, { 117, 4, 0, 14, 15 }, { 117, 5, 0, 14, 15 }, { 117, 6, 0, 14, 15 },
    { 118, 1, 0, 14, 15 }, { 118, 2, 0, 14, 15 }, { 118, 3, 0, 14, 15 }, { 118, 4, 0, 14, 15 }, { 118, 5, 0, 14, 15 },
};

static const struct TilesetPixelPatch sPacifidlogWindowTilePatches[] = {
    // Pacifidlog house door slits (tiles 0x315, 0x316 y=7 & 0x325, 0x326 y=0..7 -> local 277, 278, 293, 294, pal 9: 12 -> 15)
    { 277, 4, 7, 12, 15 }, { 277, 5, 7, 12, 15 }, { 277, 7, 7, 12, 15 },
    { 278, 0, 7, 12, 15 }, { 278, 2, 7, 12, 15 }, { 278, 3, 7, 12, 15 },
    { 293, 4, 0, 12, 15 }, { 293, 5, 0, 12, 15 }, { 293, 7, 0, 12, 15 },
    { 293, 4, 1, 12, 15 }, { 293, 5, 1, 12, 15 }, { 293, 7, 1, 12, 15 },
    { 293, 4, 2, 12, 15 }, { 293, 5, 2, 12, 15 }, { 293, 7, 2, 12, 15 },
    { 293, 4, 3, 12, 15 }, { 293, 5, 3, 12, 15 }, { 293, 7, 3, 12, 15 },
    { 293, 4, 4, 12, 15 }, { 293, 5, 4, 12, 15 }, { 293, 7, 4, 12, 15 },
    { 293, 4, 5, 12, 15 }, { 293, 5, 5, 12, 15 }, { 293, 7, 5, 12, 15 },
    { 293, 4, 6, 12, 15 }, { 293, 5, 6, 12, 15 }, { 293, 7, 6, 12, 15 },
    { 293, 4, 7, 12, 15 }, { 293, 5, 7, 12, 15 }, { 293, 7, 7, 12, 15 },
    { 294, 0, 0, 12, 15 }, { 294, 2, 0, 12, 15 }, { 294, 3, 0, 12, 15 },
    { 294, 0, 1, 12, 15 }, { 294, 2, 1, 12, 15 }, { 294, 3, 1, 12, 15 },
    { 294, 0, 2, 12, 15 }, { 294, 2, 2, 12, 15 }, { 294, 3, 2, 12, 15 },
    { 294, 0, 3, 12, 15 }, { 294, 2, 3, 12, 15 }, { 294, 3, 3, 12, 15 },
    { 294, 0, 4, 12, 15 }, { 294, 2, 4, 12, 15 }, { 294, 3, 4, 12, 15 },
    { 294, 0, 5, 12, 15 }, { 294, 2, 5, 12, 15 }, { 294, 3, 5, 12, 15 },
    { 294, 0, 6, 12, 15 }, { 294, 2, 6, 12, 15 }, { 294, 3, 6, 12, 15 },
    { 294, 0, 7, 12, 15 }, { 294, 2, 7, 12, 15 }, { 294, 3, 7, 12, 15 },
    // Pacifidlog house door bottom slits (tiles 0x335, 0x336 y=0..2 -> local 309, 310, pal 9: 12 -> 15)
    { 309, 4, 0, 12, 15 }, { 309, 5, 0, 12, 15 }, { 309, 7, 0, 12, 15 },
    { 309, 4, 1, 12, 15 }, { 309, 5, 1, 12, 15 }, { 309, 7, 1, 12, 15 },
    { 309, 4, 2, 12, 15 }, { 309, 5, 2, 12, 15 }, { 309, 7, 2, 12, 15 },
    { 310, 0, 0, 12, 15 }, { 310, 2, 0, 12, 15 }, { 310, 3, 0, 12, 15 },
    { 310, 0, 1, 12, 15 }, { 310, 2, 1, 12, 15 }, { 310, 3, 1, 12, 15 },
    { 310, 0, 2, 12, 15 }, { 310, 2, 2, 12, 15 }, { 310, 3, 2, 12, 15 },
};

void DayNight_PatchTilesetData(const struct Tileset *tileset, u8 *tileData)
{
    if (tileset == NULL || tileData == NULL)
        return;

    if (tileset == &gTileset_General)
        ApplyTilesetPixelPatches(tileData, sGeneralWindowTilePatches, ARRAY_COUNT(sGeneralWindowTilePatches), FALSE);
    else if (tileset == &gTileset_Rustboro)
        ApplyTilesetPixelPatches(tileData, sRustboroWindowTilePatches, ARRAY_COUNT(sRustboroWindowTilePatches), FALSE);
    else if (tileset == &gTileset_Mauville)
        ApplyTilesetPixelPatches(tileData, sMauvilleWindowTilePatches, ARRAY_COUNT(sMauvilleWindowTilePatches), FALSE);
    else if (tileset == &gTileset_Slateport)
        ApplyTilesetPixelPatches(tileData, sSlateportWindowTilePatches, ARRAY_COUNT(sSlateportWindowTilePatches), !DayNight_IsLitWindowActive());
    else if (tileset == &gTileset_Fortree)
        ApplyTilesetPixelPatches(tileData, sFortreeWindowTilePatches, ARRAY_COUNT(sFortreeWindowTilePatches), !DayNight_IsLitWindowActive());
    else if (tileset == &gTileset_Lilycove)
        ApplyTilesetPixelPatches(tileData, sLilycoveWindowTilePatches, ARRAY_COUNT(sLilycoveWindowTilePatches), !DayNight_IsLitWindowActive());
    else if (tileset == &gTileset_Mossdeep)
        ApplyTilesetPixelPatches(tileData, sMossdeepWindowTilePatches, ARRAY_COUNT(sMossdeepWindowTilePatches), !DayNight_IsLitWindowActive());
    else if (tileset == &gTileset_Sootopolis)
        ApplyTilesetPixelPatches(tileData, sSootopolisWindowTilePatches, ARRAY_COUNT(sSootopolisWindowTilePatches), !DayNight_IsLitWindowActive());
    else if (tileset == &gTileset_Pacifidlog)
        ApplyTilesetPixelPatches(tileData, sPacifidlogWindowTilePatches, ARRAY_COUNT(sPacifidlogWindowTilePatches), !DayNight_IsLitWindowActive());
}

void DayNight_EnsureTilesetVramPatched(void)
{
    u8 *base;

    if (gMapHeader.mapLayout == NULL)
        return;

    base = Bg_GetCharSheetPtr(0, NUM_TILES_TOTAL * TILE_SIZE_4BPP);
    if (base == NULL)
        return;

    DayNight_PatchTilesetData(gMapHeader.mapLayout->primaryTileset, base);
    DayNight_PatchTilesetData(gMapHeader.mapLayout->secondaryTileset, base + NUM_TILES_IN_PRIMARY * TILE_SIZE_4BPP);
}
