#include "global.h"
#include "heal_location.h"
#include "constants/heal_locations.h"
#ifdef PLATFORM_SDL2
#include "platform/rom_assets_bpee.h"
#endif

#include "data/heal_locations.h"

static const struct HealLocation *GetHealLocationsTable(void)
{
#ifdef PLATFORM_SDL2
    const struct HealLocation *bpee = (const struct HealLocation *)RomData_GetPtr(ROM_DATA_HEAL_LOCATIONS);
    if (bpee != NULL)
        return bpee;
#endif
    return sHealLocations;
}

u32 GetHealLocationIndexByMap(u16 mapGroup, u16 mapNum)
{
    u32 i;

    const struct HealLocation *healLocations = GetHealLocationsTable();

    for (i = 0; i < ARRAY_COUNT(sHealLocations); i++)
    {
        if (healLocations[i].mapGroup == mapGroup && healLocations[i].mapNum == mapNum)
            return i + 1;
    }
    return HEAL_LOCATION_NONE;
}

const struct HealLocation *GetHealLocationByMap(u16 mapGroup, u16 mapNum)
{
    u32 index = GetHealLocationIndexByMap(mapGroup, mapNum);

    if (index == HEAL_LOCATION_NONE)
        return NULL;
    else
        return &GetHealLocationsTable()[index - 1];
}

const struct HealLocation *GetHealLocation(u32 index)
{
    if (index == HEAL_LOCATION_NONE)
        return NULL;
    else if (index > ARRAY_COUNT(sHealLocations))
        return NULL;
    else
        return &GetHealLocationsTable()[index - 1];
}
