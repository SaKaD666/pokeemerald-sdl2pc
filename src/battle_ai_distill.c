#include "global.h"
#include "battle.h"
#include "battle_ai_distill.h"
#include "battle_ai_util.h"
#include "battle_controllers.h"
#include "constants/battle.h"
#include "constants/battle_ai.h"
#include "constants/moves.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "battle_util.h"
#include "item.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/hold_effects.h"
#include "constants/species.h"

#define MOVES_COUNT_ALL MOVES_COUNT
#define GetSpeciesBaseAttack(s)    (gSpeciesInfo[s].baseAttack)
#define GetSpeciesBaseDefense(s)   (gSpeciesInfo[s].baseDefense)
#define GetSpeciesBaseSpeed(s)     (gSpeciesInfo[s].baseSpeed)
#define GetSpeciesBaseSpAttack(s)  (gSpeciesInfo[s].baseSpAttack)
#define GetSpeciesBaseSpDefense(s) (gSpeciesInfo[s].baseSpDefense)
#define GetSpeciesBaseHP(s)        (gSpeciesInfo[s].baseHP)
#define GetSpeciesAbility(s, idx)  (gSpeciesInfo[s].abilities[idx])
#define GetBattlerParty(b)         (((gBattlerPositions[b] & BIT_SIDE) == B_SIDE_PLAYER) ? gPlayerParty : gEnemyParty)
#define AI_THINKING_STRUCT         (gBattleResources->ai)
#define IsBattlerAlly(a, b)        ((gBattlerPositions[a] & BIT_SIDE) == (gBattlerPositions[b] & BIT_SIDE))
#define GetMovePower(m)            (gBattleMoves[m].power)
#define GetMoveType(m)             (gBattleMoves[m].type)
#define GetMoveEffect(m)           (gBattleMoves[m].effect)
#define GetMoveAccuracy(m)         (gBattleMoves[m].accuracy)
#define GetMoveCategory(m)         (gBattleMoves[m].category)
#define GetBattleMovePriority(b, a, m) (gBattleMoves[m].priority)
#define GetBattlerAbility(b)       (gBattleMons[b].ability)
#define IsSpeciesOfType(s, t)      (gSpeciesInfo[s].types[0] == (t) || gSpeciesInfo[s].types[1] == (t))
#define UQ_4_12(x)                 ((u16)((x) * 4096))
#define AI_FLAG_OMNISCIENT         0
#define AI_FLAG_MOVE_OMNISCIENCE   0
#define AI_FLAG_ABILITY_OMNISCIENCE 0
#define AI_FLAG_ITEM_OMNISCIENCE   0
#define AI_FLAG_KNOW_OPPONENT_PARTY 0
#define AI_FLAG_ASSUME_STAB        0
#define AI_FLAG_ASSUME_STATUS_MOVES 0
#define IsBattleMoveStatus(m)      (gBattleMoves[m].category == CATEGORY_STATUS)
#define ASSUME_STAB_SEES_ABILITY   0
#define GetBattlerAbilityIgnoreMoldBreaker(b) (gBattleMons[b].ability)
#define DAMAGE_CATEGORY_STATUS     CATEGORY_STATUS
#define IsDoubleBattle()           ((gBattleTypeFlags & BATTLE_TYPE_DOUBLE) != 0)
#define AI_GetWeather()            (gBattleWeather)

bool32 AiDistill_IsStudentBattler(u8 battler)
{
#if AI_DISTILL_STUDENT
    return (AI_THINKING_STRUCT->aiFlags & AI_FLAG_DISTILL_STUDENT) != 0;
#else
    return FALSE;
#endif
}

// ---------------------------------------------------------------------------
// Clean reveal tracking & blind-by-default observation
// ---------------------------------------------------------------------------

struct AiDistillMonReveal
{
    u8  wasSeen;
    u8  level;
    u8  moveKnownMask;
    u8  pad;
    u16 species;
    u16 lastHp;
    u16 maxHp;
    u16 moves[MAX_MON_MOVES];
    u16 ability;
    u16 item;
    u16 holdEffect;
};

static EWRAM_DATA struct AiDistillMonReveal sReveal[2][AI_DISTILL_PARTY_SIZE];

static u8 AiDistill_SideIndex(u8 battler)
{
    return (gBattlerPositions[battler] & BIT_SIDE) == B_SIDE_PLAYER ? 0 : 1;
}

void AiDistill_ResetReveals(void)
{
    memset(sReveal, 0, sizeof(sReveal));
}

void AiDistill_NoteRevealSwitchIn(u8 battler)
{
    u8 side, slot;
    struct BattlePokemon *mon;
    struct AiDistillMonReveal *rv;

    if (battler >= MAX_BATTLERS_COUNT)
        return;
    side = AiDistill_SideIndex(battler);
    slot = gBattlerPartyIndexes[battler];
    if (slot >= AI_DISTILL_PARTY_SIZE)
        return;
    mon = &gBattleMons[battler];
    if (mon->species == SPECIES_NONE)
        return;
    rv = &sReveal[side][slot];
    rv->wasSeen = 1;
    rv->species = mon->species;
    rv->level = mon->level;
    rv->lastHp = mon->hp;
    rv->maxHp = mon->maxHP;
}

void AiDistill_NoteRevealMove(u8 battler, u16 move)
{
    u8 side, slot;
    u32 i;
    struct AiDistillMonReveal *rv;

    if (battler >= MAX_BATTLERS_COUNT || move == MOVE_NONE || move >= MOVES_COUNT_ALL)
        return;
    side = AiDistill_SideIndex(battler);
    slot = gBattlerPartyIndexes[battler];
    if (slot >= AI_DISTILL_PARTY_SIZE)
        return;
    AiDistill_NoteRevealSwitchIn(battler);
    rv = &sReveal[side][slot];
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (rv->moves[i] == move)
        {
            rv->moveKnownMask |= (u8)(1u << i);
            return;
        }
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (rv->moves[i] == MOVE_NONE)
        {
            rv->moves[i] = move;
            rv->moveKnownMask |= (u8)(1u << i);
            return;
        }
    }
}

void AiDistill_NoteRevealAbility(u8 battler, u16 ability)
{
    u8 side, slot;

    if (battler >= MAX_BATTLERS_COUNT || ability == ABILITY_NONE || ability >= ABILITIES_COUNT)
        return;
    side = AiDistill_SideIndex(battler);
    slot = gBattlerPartyIndexes[battler];
    if (slot >= AI_DISTILL_PARTY_SIZE)
        return;
    AiDistill_NoteRevealSwitchIn(battler);
    sReveal[side][slot].ability = ability;
}

void AiDistill_NoteRevealItem(u8 battler, u16 item, u16 holdEffect)
{
    u8 side, slot;

    if (battler >= MAX_BATTLERS_COUNT)
        return;
    side = AiDistill_SideIndex(battler);
    slot = gBattlerPartyIndexes[battler];
    if (slot >= AI_DISTILL_PARTY_SIZE)
        return;
    AiDistill_NoteRevealSwitchIn(battler);
    if (item != ITEM_NONE && item < ITEMS_COUNT)
        sReveal[side][slot].item = item;
    if (holdEffect != HOLD_EFFECT_NONE)
        sReveal[side][slot].holdEffect = holdEffect;
}

// Computes canonical stat estimates purely from (species, level, statIndex, spreadKind),
// never reading an opponent's hidden IVs, EVs or Nature.
// statIndex: 0=Atk, 1=Def, 2=Spe, 3=SpA, 4=SpD, 5=HP
// spreadKind: 0=balanced (IV=31, EV=84, neutral), 1=sweeper/fast, 2=bulky/anchor, 3=low
u16 AiDistill_EstimateCanonicalStat(u16 species, u8 level, u8 statIndex, u8 spreadKind)
{
    u32 base = 80;
    u32 iv = 31;
    u32 ev4 = 0;
    u32 naturePct = 100;
    u32 val;

    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return 50;
    if (level == 0)
        level = 50;

    switch (statIndex)
    {
    case 0: base = GetSpeciesBaseAttack(species); break;
    case 1: base = GetSpeciesBaseDefense(species); break;
    case 2: base = GetSpeciesBaseSpeed(species); break;
    case 3: base = GetSpeciesBaseSpAttack(species); break;
    case 4: base = GetSpeciesBaseSpDefense(species); break;
    default: base = GetSpeciesBaseHP(species); break;
    }

    if (spreadKind == 0) // Canonical standard spread (252 Spe, split Atk/SpA, 0 Def/SpD)
    {
        if (statIndex == 2)
            ev4 = 63;
        else if (statIndex == 0 || statIndex == 3)
            ev4 = 32;
        else if (statIndex == 5)
            ev4 = 1;
        else
            ev4 = 0;
    }
    else if (spreadKind == 1) // Offensive / Sweeper
    {
        if (statIndex == 2)
        {
            ev4 = 63;
            naturePct = 110;
        }
        else if (statIndex == 0 && GetSpeciesBaseAttack(species) >= GetSpeciesBaseSpAttack(species))
        {
            ev4 = 63;
            naturePct = 105;
        }
        else if (statIndex == 3 && GetSpeciesBaseSpAttack(species) > GetSpeciesBaseAttack(species))
        {
            ev4 = 63;
            naturePct = 105;
        }
        else
        {
            ev4 = 0;
        }
    }
    else if (spreadKind == 2) // Bulky / Anchor
    {
        if (statIndex == 1 || statIndex == 4 || statIndex == 5)
        {
            ev4 = 48;
            if (statIndex == 1 || statIndex == 4)
                naturePct = 108;
        }
        else
        {
            ev4 = 0;
        }
    }
    else if (spreadKind == 3) // Uninvested
    {
        iv = 15;
        ev4 = 0;
    }

    if (statIndex == 5)
    {
        if (species == SPECIES_SHEDINJA)
            return 1;
        return (u16)(((2 * base + iv + ev4) * level) / 100 + level + 10);
    }
    val = ((2 * base + iv + ev4) * level) / 100 + 5;
    val = (val * naturePct) / 100;
    return (u16)(val > 0 ? val : 1);
}

static u16 AiDistill_SingleSpeciesAbility(u16 species)
{
    u16 a0, a1, a2;
    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return ABILITY_NONE;
    a0 = GetSpeciesAbility(species, 0);
    a1 = GetSpeciesAbility(species, 1);
    a2 = GetSpeciesAbility(species, 2);
    if (a0 != ABILITY_NONE && (a1 == ABILITY_NONE || a1 == a0) && (a2 == ABILITY_NONE || a2 == a0))
        return a0;
    return ABILITY_NONE;
}

static void AiDistill_FillMonObs(struct AiDistillMonObs *obs, u8 battler, u8 viewer)
{
    struct BattlePokemon *mon = &gBattleMons[battler];
    struct Pokemon *party = GetBattlerParty(battler);
    u64 viewerFlags = AI_THINKING_STRUCT->aiFlags;
    bool32 isOwn = IsBattlerAlly(battler, viewer);
    bool32 knowAll = isOwn || ((viewerFlags & AI_FLAG_OMNISCIENT) != 0);
    bool32 knowMoves = knowAll || ((viewerFlags & AI_FLAG_MOVE_OMNISCIENCE) != 0);
    bool32 knowAbility = knowAll || ((viewerFlags & AI_FLAG_ABILITY_OMNISCIENCE) != 0);
    bool32 knowItem = knowAll || ((viewerFlags & AI_FLAG_ITEM_OMNISCIENCE) != 0);
    bool32 knowParty = knowAll || ((viewerFlags & AI_FLAG_KNOW_OPPONENT_PARTY) != 0);
    bool32 assumeStab = !isOwn && ((viewerFlags & AI_FLAG_ASSUME_STAB) != 0);
    bool32 assumeStatus = !isOwn && ((viewerFlags & AI_FLAG_ASSUME_STATUS_MOVES) != 0);
    u8 side = AiDistill_SideIndex(battler);
    u8 partyIdx = gBattlerPartyIndexes[battler];
    const struct AiDistillMonReveal *rv;
    u32 i, j;

    if (IsBattlerAlive(battler))
        AiDistill_NoteRevealSwitchIn(battler);
    rv = (partyIdx < AI_DISTILL_PARTY_SIZE) ? &sReveal[side][partyIdx] : &sReveal[side][0];

    memset(obs, 0, sizeof(*obs));
    obs->species = mon->species;
    obs->level = mon->level;
    obs->hp = mon->hp;
    obs->maxHp = mon->maxHP;
    if (knowAll)
    {
        obs->stats[0] = mon->attack;
        obs->stats[1] = mon->defense;
        obs->stats[2] = mon->speed;
        obs->stats[3] = mon->spAttack;
        obs->stats[4] = mon->spDefense;
    }
    else
    {
        for (i = 0; i < 5; i++)
            obs->stats[i] = AiDistill_EstimateCanonicalStat(mon->species, mon->level, (u8)i, 0);
    }

    obs->boosts[0] = mon->statStages[STAT_ATK];
    obs->boosts[1] = mon->statStages[STAT_DEF];
    obs->boosts[2] = mon->statStages[STAT_SPEED];
    obs->boosts[3] = mon->statStages[STAT_SPATK];
    obs->boosts[4] = mon->statStages[STAT_SPDEF];
    obs->typeCount = 1 + (mon->types[1] != mon->types[0]);
    obs->types[0] = mon->types[0];
    obs->types[1] = mon->types[1];
    obs->types[2] = mon->types[2];
    obs->status1 = mon->status1;
    obs->onField = IsBattlerAlive(battler);
    obs->partyIndex = partyIdx;

    if (knowMoves)
    {
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            u16 mv = (mon->moves[i] < MOVES_COUNT_ALL) ? mon->moves[i] : MOVE_NONE;
            obs->moveIds[i] = mv;
            if (mv != MOVE_NONE)
                obs->moveKnownMask |= (u8)(1u << i);
        }
    }
    else
    {
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            if ((rv->moveKnownMask & (1u << i)) && rv->moves[i] != MOVE_NONE && rv->moves[i] < MOVES_COUNT_ALL)
            {
                obs->moveIds[i] = rv->moves[i];
                obs->moveKnownMask |= (u8)(1u << i);
            }
        }
        if (assumeStab || assumeStatus)
        {
            for (i = 0; i < MAX_MON_MOVES; i++)
            {
                u16 mv = mon->moves[i];
                bool32 include = FALSE;
                if (mv == MOVE_NONE || mv >= MOVES_COUNT_ALL)
                    continue;
                if (assumeStab && GetMovePower(mv) != 0 && IsSpeciesOfType(mon->species, GetMoveType(mv)))
                    include = TRUE;
                if (assumeStatus && IsBattleMoveStatus(mv))
                    include = TRUE;
                if (include)
                {
                    bool32 present = FALSE;
                    for (j = 0; j < MAX_MON_MOVES; j++)
                    {
                        if (obs->moveIds[j] == mv)
                        {
                            present = TRUE;
                            break;
                        }
                    }
                    if (!present)
                    {
                        for (j = 0; j < MAX_MON_MOVES; j++)
                        {
                            if (obs->moveIds[j] == MOVE_NONE)
                            {
                                obs->moveIds[j] = mv;
                                obs->moveKnownMask |= (u8)(1u << j);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    if (knowAbility || (assumeStab && ASSUME_STAB_SEES_ABILITY))
    {
        obs->ability = GetBattlerAbilityIgnoreMoldBreaker(battler);
        obs->abilityKnown = 1;
    }
    else if (rv->ability != ABILITY_NONE)
    {
        obs->ability = rv->ability;
        obs->abilityKnown = 1;
    }
    else
    {
        u16 singleAb = AiDistill_SingleSpeciesAbility(mon->species);
        obs->ability = singleAb;
        obs->abilityKnown = (singleAb != ABILITY_NONE);
    }

    if (knowItem)
    {
        obs->item = mon->item;
        obs->itemKnown = 1;
    }
    else if (rv->item != ITEM_NONE)
    {
        obs->item = rv->item;
        obs->itemKnown = 1;
    }
    else
    {
        obs->item = ITEM_NONE;
        obs->itemKnown = 0;
    }

    for (i = 0; i < AI_DISTILL_PARTY_SIZE; i++)
    {
        u16 realSpec = GetMonData(&party[i], MON_DATA_SPECIES);
        u16 realHp = GetMonData(&party[i], MON_DATA_HP);
        u16 realMax = GetMonData(&party[i], MON_DATA_MAX_HP);
        bool32 slotOnField = FALSE;

        if (realSpec != SPECIES_NONE && realHp != 0)
            obs->partyAlive++;

        for (j = 0; j < gBattlersCount && j < AI_DISTILL_MAX_BATTLERS; j++)
        {
            if (AiDistill_SideIndex(j) == side && IsBattlerAlive(j) && gBattlerPartyIndexes[j] == i)
            {
                slotOnField = TRUE;
                break;
            }
        }

        if (knowParty || slotOnField)
        {
            obs->partySpecies[i] = realSpec;
            obs->partyHp[i] = realHp;
            obs->partyMaxHp[i] = realMax;
        }
        else if (sReveal[side][i].wasSeen)
        {
            obs->partySpecies[i] = sReveal[side][i].species;
            obs->partyMaxHp[i] = sReveal[side][i].maxHp;
            obs->partyHp[i] = (realHp == 0) ? 0 : sReveal[side][i].lastHp;
        }
        else
        {
            obs->partySpecies[i] = SPECIES_NONE;
            obs->partyHp[i] = 0;
            obs->partyMaxHp[i] = 0;
        }
    }

    if (gDisableStructs[battler].isFirstTurn == 0 && (gBattleMons[battler].status2 & STATUS2_SUBSTITUTE))
        obs->volSubstitute = TRUE;
    obs->volConfused = (mon->status2 & STATUS2_CONFUSION) != 0;
    obs->volFlinch = (mon->status2 & STATUS2_FLINCHED) != 0;
    obs->volSubstitute = (mon->status2 & STATUS2_SUBSTITUTE) != 0;
    obs->volLeechSeed = (gStatuses3[battler] & STATUS3_LEECHSEED) != 0;
    obs->volTrapped = (mon->status2 & STATUS2_ESCAPE_PREVENTION) != 0;
    obs->volTaunt = gDisableStructs[battler].tauntTimer;
    obs->volEncore = gDisableStructs[battler].encoreTimer;
    obs->volProtectUses = gDisableStructs[battler].protectUses;
    obs->volYawn = (gStatuses3[battler] & STATUS3_YAWN) != 0;
    obs->volPerishTimer = (gStatuses3[battler] & STATUS3_PERISH_SONG) ? gDisableStructs[battler].perishSongTimer : 0;
    obs->volCursed = (mon->status2 & STATUS2_CURSED) != 0;
    obs->volFocusEnergy = (mon->status2 & STATUS2_FOCUS_ENERGY) != 0;
    obs->volBide = (mon->status2 & STATUS2_BIDE) != 0;
    obs->volDestinyBond = (mon->status2 & STATUS2_DESTINY_BOND) != 0;
    obs->volDisableTimer = gDisableStructs[battler].disableTimer;
    obs->volEncoreTimer = gDisableStructs[battler].encoreTimer;
}

void AiDistill_BuildObservation(struct AiDistillObs *obs, u8 battler)
{
    u32 i, j;
    u64 viewerFlags = AI_THINKING_STRUCT->aiFlags;
    bool32 knowAll = (viewerFlags & AI_FLAG_OMNISCIENT) != 0;

    memset(obs, 0, sizeof(*obs));
    obs->turn = gBattleResults.battleTurnCounter;
    obs->battler = battler;
    obs->battlersCount = gBattlersCount;
    obs->doubles = IsDoubleBattle();
    obs->weather = AI_GetWeather();
    obs->terrain = gBattleStruct->fieldStatuses & FIELD_STATUS_TERRAIN_ANY;
    obs->moveLimitations = 0;
    obs->usableGimmick = 0;
    obs->sideStatus[0] = gSideStatuses[B_SIDE_PLAYER];
    obs->sideStatus[1] = gSideStatuses[B_SIDE_OPPONENT];

    for (i = 0; i < gBattlersCount && i < AI_DISTILL_MAX_BATTLERS; i++)
    {
        if (IsBattlerAlive(i))
            obs->presence |= 1u << i;
        AiDistill_FillMonObs(&obs->mons[i], i, battler);
        obs->speedOrder[i] = 0;
    }

    for (i = 0; i < gBattlersCount && i < AI_DISTILL_MAX_BATTLERS; i++)
    {
        u8 rank = 0;
        for (j = 0; j < gBattlersCount && j < AI_DISTILL_MAX_BATTLERS; j++)
            if (j != i && obs->mons[j].stats[2] > obs->mons[i].stats[2])
                rank++;
        obs->speedOrder[i] = rank;
    }

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        struct AiDistillMoveObs *m = &obs->moves[i];
        u16 move = gBattleMons[battler].moves[i];
        u32 targetCount = 0;

        m->move = move;
        m->usable = !(move == MOVE_NONE || gBattleMons[battler].pp[i] == 0);
        if (move == MOVE_NONE)
            continue;
        m->category = GetMoveCategory(move);
        m->isStatus = m->category == DAMAGE_CATEGORY_STATUS;
        m->effect = GetMoveEffect(move);
        m->priority = GetBattleMovePriority(battler, GetBattlerAbility(battler), move);

        for (j = 0; j < MAX_BATTLERS_COUNT; j++)
        {
            if (j == battler || !IsBattlerAlive(j))
                continue;
            if (!IsBattlerAlly(j, battler))
            {
                m->targets[targetCount] = j;
                if (m->isStatus)
                {
                    m->dmgMin[targetCount] = 0;
                    m->dmgMedian[targetCount] = 0;
                    m->dmgMax[targetCount] = 0;
                    m->effectiveness[targetCount] = UQ_4_12(1.0);
                    m->accuracy[targetCount] = GetMoveAccuracy(move) > 0 ? min(100, GetMoveAccuracy(move)) : 100;
                }
                else
                {
                    s32 baseDmg = CalculateBaseDamage(&gBattleMons[battler], &gBattleMons[j], move,
                                                      gSideStatuses[gBattlerPositions[j] & BIT_SIDE],
                                                      0, gBattleMoves[move].type, battler, j);
                    m->dmgMin[targetCount] = (baseDmg * 85) / 100;
                    m->dmgMedian[targetCount] = (baseDmg * 92) / 100;
                    m->dmgMax[targetCount] = baseDmg;
                    m->effectiveness[targetCount] = UQ_4_12(1.0);
                    m->accuracy[targetCount] = GetMoveAccuracy(move) > 0 ? min(100, GetMoveAccuracy(move)) : 100;
                }
                targetCount++;
                if (targetCount >= 2)
                    break;
            }
        }
        m->targetCount = targetCount;
    }
}
