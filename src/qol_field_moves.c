#include "global.h"
#include "battle_pyramid.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_control_avatar.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "fldeff.h"
#include "item.h"
#include "main.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "qol_field_moves.h"
#include "region_map.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/map_types.h"
#include "constants/moves.h"

static s32 GetTmHmIndexForMove(u16 move)
{
    u32 i;
    u32 total = NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES;

    for (i = 0; i < total; i++)
    {
        if (ItemIdToBattleMoveId(ITEM_TM01 + i) == move)
            return i;
    }
    return -1;
}

static s32 GetPartyIndexForFieldMove(u16 move)
{
    u32 i, j;
    s32 tmIdx = GetTmHmIndexForMove(move);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (GetMonData(mon, MON_DATA_IS_EGG))
            continue;

        for (j = 0; j < MAX_MON_MOVES; j++)
        {
            if (GetMonData(mon, MON_DATA_MOVE1 + j) == move)
                return i;
        }

        if (tmIdx >= 0 && CanMonLearnTMHM(mon, tmIdx))
            return i;
    }

    return -1;
}

bool32 PartyHasMonLearnsKnowsFieldMove(u16 move)
{
    return GetPartyIndexForFieldMove(move) >= 0;
}

static bool32 CanUseFieldMoveOnObject(u32 badgeFlag, u8 graphicsId, u16 move)
{
    if (!FlagGet(badgeFlag))
        return FALSE;

    if (!CheckObjectGraphicsInFrontOfPlayer(graphicsId))
        return FALSE;

    return PartyHasMonLearnsKnowsFieldMove(move);
}

static const u8 *UseFieldMoveScript(u16 move, const u8 *script)
{
    s32 partyIndex = GetPartyIndexForFieldMove(move);

    if (partyIndex < 0)
        return NULL;

    gFieldEffectArguments[0] = partyIndex;
    return script;
}

bool32 CanUseCut(s16 x, s16 y)
{
    return CanUseFieldMoveOnObject(FLAG_BADGE01_GET, OBJ_EVENT_GFX_CUTTABLE_TREE, MOVE_CUT);
}

const u8 *UseCut(void)
{
    return UseFieldMoveScript(MOVE_CUT, EventScript_UseCut);
}

bool32 CanUseRockSmash(s16 x, s16 y)
{
    return CanUseFieldMoveOnObject(FLAG_BADGE03_GET, OBJ_EVENT_GFX_BREAKABLE_ROCK, MOVE_ROCK_SMASH);
}

const u8 *UseRockSmash(void)
{
    return UseFieldMoveScript(MOVE_ROCK_SMASH, EventScript_UseRockSmash);
}

bool32 CanUseStrength(void)
{
    if (FlagGet(FLAG_SYS_USE_STRENGTH))
        return FALSE;

    return CanUseFieldMoveOnObject(FLAG_BADGE04_GET, OBJ_EVENT_GFX_PUSHABLE_BOULDER, MOVE_STRENGTH);
}

const u8 *UseStrength(void)
{
    return UseFieldMoveScript(MOVE_STRENGTH, EventScript_UseStrength);
}

bool32 CanUseSurf(void)
{
    if (!FlagGet(FLAG_BADGE05_GET))
        return FALSE;

    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        return FALSE;

    if (!IsPlayerFacingSurfableFishableWater())
        return FALSE;

    return PartyHasMonLearnsKnowsFieldMove(MOVE_SURF);
}

const u8 *UseSurf(void)
{
    return UseFieldMoveScript(MOVE_SURF, EventScript_QoLUseSurf);
}

bool32 CanUseWaterfall(void)
{
    if (!FlagGet(FLAG_BADGE08_GET))
        return FALSE;

    if (!IsPlayerSurfingNorth())
        return FALSE;

    return PartyHasMonLearnsKnowsFieldMove(MOVE_WATERFALL);
}

const u8 *UseWaterfall(void)
{
    return UseFieldMoveScript(MOVE_WATERFALL, EventScript_QoLUseWaterfall);
}

bool32 CanUseDiveDown(void)
{
    if (!FlagGet(FLAG_BADGE07_GET))
        return FALSE;

    if (TrySetDiveWarp() != 2)
        return FALSE;

    return PartyHasMonLearnsKnowsFieldMove(MOVE_DIVE);
}

bool32 CanUseDiveEmerge(void)
{
    if (!FlagGet(FLAG_BADGE07_GET))
        return FALSE;

    if (gMapHeader.mapType != MAP_TYPE_UNDERWATER || TrySetDiveWarp() != 1)
        return FALSE;

    return PartyHasMonLearnsKnowsFieldMove(MOVE_DIVE);
}

const u8 *UseDive(void)
{
    return UseFieldMoveScript(MOVE_DIVE, EventScript_QoLUseDive);
}

bool32 CanUseFlash(void)
{
    if (!FlagGet(FLAG_BADGE02_GET))
        return FALSE;

    if (InBattlePyramid_())
        return FALSE;

    if (GetFlashLevel() == 0)
        return FALSE;

    return PartyHasMonLearnsKnowsFieldMove(MOVE_FLASH);
}

void TryUseFlash(void)
{
    if (CanUseFlash())
        SetFlashLevel(0);
}

bool32 CanUseFly(void)
{
    if (!FlagGet(FLAG_BADGE06_GET))
        return FALSE;

    if (!Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType))
        return FALSE;

    return PartyHasMonLearnsKnowsFieldMove(MOVE_FLY);
}

void UseFly(void)
{
    s32 partyIndex = GetPartyIndexForFieldMove(MOVE_FLY);

    if (partyIndex < 0)
        return;

    gFieldEffectArguments[0] = partyIndex;
    SetMainCallback2(CB2_OpenFlyMap);
}
