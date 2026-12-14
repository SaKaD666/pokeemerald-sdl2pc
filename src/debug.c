#ifdef BOTIS_DEBUG_TOOLS

#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_screen_effect.h"
#include "item.h"
#include "list_menu.h"
#include "main.h"
#include "map_name_popup.h"
#include "menu.h"
#include "money.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "script.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "strings.h"
#include "task.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/songs.h"

#define DEBUG_MAIN_MENU_HEIGHT 6
#define DEBUG_MAIN_MENU_WIDTH 15
#define DEBUG_WARP_MENU_HEIGHT 7
#define DEBUG_WARP_MENU_WIDTH 16

void Debug_ShowMainMenu(void);
static void Debug_DestroyMenu(u8 taskId);
static void DebugTask_HandleMainMenuInput(u8 taskId);
static void DebugTask_HandleWarpMenuInput(u8 taskId);
static void DebugAction_HealParty(u8 taskId);
static void DebugAction_MaxMoney(u8 taskId);
static void DebugAction_GiveTestItems(u8 taskId);
static void DebugAction_UnlockBadgesAndShoes(u8 taskId);
static void DebugAction_FillPokedex(u8 taskId);
static void DebugAction_QuickWarp(u8 taskId);
static void DebugAction_Cancel(u8 taskId);

enum
{
    DEBUG_MENU_ITEM_HEAL_PARTY,
    DEBUG_MENU_ITEM_MAX_MONEY,
    DEBUG_MENU_ITEM_GIVE_ITEMS,
    DEBUG_MENU_ITEM_BADGES_SHOES,
    DEBUG_MENU_ITEM_FILL_POKEDEX,
    DEBUG_MENU_ITEM_QUICK_WARP,
    DEBUG_MENU_ITEM_CANCEL,
};

enum
{
    DEBUG_WARP_LITTLEROOT,
    DEBUG_WARP_OLDALE,
    DEBUG_WARP_PETALBURG,
    DEBUG_WARP_RUSTBORO,
    DEBUG_WARP_DEWFORD,
    DEBUG_WARP_SLATEPORT,
    DEBUG_WARP_MAUVILLE,
    DEBUG_WARP_VERDANTURF,
    DEBUG_WARP_FALLARBOR,
    DEBUG_WARP_LAVARIDGE,
    DEBUG_WARP_FORTREE,
    DEBUG_WARP_LILYCOVE,
    DEBUG_WARP_MOSSDEEP,
    DEBUG_WARP_SOOTOPOLIS,
    DEBUG_WARP_PACIFIDLOG,
    DEBUG_WARP_EVER_GRANDE,
    DEBUG_WARP_BATTLE_FRONTIER,
    DEBUG_WARP_BACK,
};

static const u8 sDebugText_HealParty[] = _("Heal Party");
static const u8 sDebugText_MaxMoney[] = _("Max Money");
static const u8 sDebugText_GiveItems[] = _("Give Test Items");
static const u8 sDebugText_BadgesShoes[] = _("Badges & Shoes");
static const u8 sDebugText_FillPokedex[] = _("Fill Pokedex");
static const u8 sDebugText_QuickWarp[] = _("Quick Warp");
static const u8 sDebugText_Cancel[] = _("Cancel");

static const u8 sDebugText_WarpLittleroot[] = _("Littleroot Town");
static const u8 sDebugText_WarpOldale[] = _("Oldale Town");
static const u8 sDebugText_WarpPetalburg[] = _("Petalburg City");
static const u8 sDebugText_WarpRustboro[] = _("Rustboro City");
static const u8 sDebugText_WarpDewford[] = _("Dewford Town");
static const u8 sDebugText_WarpSlateport[] = _("Slateport City");
static const u8 sDebugText_WarpMauville[] = _("Mauville City");
static const u8 sDebugText_WarpVerdanturf[] = _("Verdanturf Town");
static const u8 sDebugText_WarpFallarbor[] = _("Fallarbor Town");
static const u8 sDebugText_WarpLavaridge[] = _("Lavaridge Town");
static const u8 sDebugText_WarpFortree[] = _("Fortree City");
static const u8 sDebugText_WarpLilycove[] = _("Lilycove City");
static const u8 sDebugText_WarpMossdeep[] = _("Mossdeep City");
static const u8 sDebugText_WarpSootopolis[] = _("Sootopolis City");
static const u8 sDebugText_WarpPacifidlog[] = _("Pacifidlog Town");
static const u8 sDebugText_WarpEverGrande[] = _("Ever Grande");
static const u8 sDebugText_WarpBattleFrontier[] = _("Battle Frontier");
static const u8 sDebugText_WarpBack[] = _("Back");

static const struct ListMenuItem sDebugMenuItems[] =
{
    [DEBUG_MENU_ITEM_HEAL_PARTY] = {sDebugText_HealParty, DEBUG_MENU_ITEM_HEAL_PARTY},
    [DEBUG_MENU_ITEM_MAX_MONEY] = {sDebugText_MaxMoney, DEBUG_MENU_ITEM_MAX_MONEY},
    [DEBUG_MENU_ITEM_GIVE_ITEMS] = {sDebugText_GiveItems, DEBUG_MENU_ITEM_GIVE_ITEMS},
    [DEBUG_MENU_ITEM_BADGES_SHOES] = {sDebugText_BadgesShoes, DEBUG_MENU_ITEM_BADGES_SHOES},
    [DEBUG_MENU_ITEM_FILL_POKEDEX] = {sDebugText_FillPokedex, DEBUG_MENU_ITEM_FILL_POKEDEX},
    [DEBUG_MENU_ITEM_QUICK_WARP] = {sDebugText_QuickWarp, DEBUG_MENU_ITEM_QUICK_WARP},
    [DEBUG_MENU_ITEM_CANCEL] = {sDebugText_Cancel, DEBUG_MENU_ITEM_CANCEL},
};

static const struct ListMenuItem sDebugWarpItems[] =
{
    [DEBUG_WARP_LITTLEROOT] = {sDebugText_WarpLittleroot, DEBUG_WARP_LITTLEROOT},
    [DEBUG_WARP_OLDALE] = {sDebugText_WarpOldale, DEBUG_WARP_OLDALE},
    [DEBUG_WARP_PETALBURG] = {sDebugText_WarpPetalburg, DEBUG_WARP_PETALBURG},
    [DEBUG_WARP_RUSTBORO] = {sDebugText_WarpRustboro, DEBUG_WARP_RUSTBORO},
    [DEBUG_WARP_DEWFORD] = {sDebugText_WarpDewford, DEBUG_WARP_DEWFORD},
    [DEBUG_WARP_SLATEPORT] = {sDebugText_WarpSlateport, DEBUG_WARP_SLATEPORT},
    [DEBUG_WARP_MAUVILLE] = {sDebugText_WarpMauville, DEBUG_WARP_MAUVILLE},
    [DEBUG_WARP_VERDANTURF] = {sDebugText_WarpVerdanturf, DEBUG_WARP_VERDANTURF},
    [DEBUG_WARP_FALLARBOR] = {sDebugText_WarpFallarbor, DEBUG_WARP_FALLARBOR},
    [DEBUG_WARP_LAVARIDGE] = {sDebugText_WarpLavaridge, DEBUG_WARP_LAVARIDGE},
    [DEBUG_WARP_FORTREE] = {sDebugText_WarpFortree, DEBUG_WARP_FORTREE},
    [DEBUG_WARP_LILYCOVE] = {sDebugText_WarpLilycove, DEBUG_WARP_LILYCOVE},
    [DEBUG_WARP_MOSSDEEP] = {sDebugText_WarpMossdeep, DEBUG_WARP_MOSSDEEP},
    [DEBUG_WARP_SOOTOPOLIS] = {sDebugText_WarpSootopolis, DEBUG_WARP_SOOTOPOLIS},
    [DEBUG_WARP_PACIFIDLOG] = {sDebugText_WarpPacifidlog, DEBUG_WARP_PACIFIDLOG},
    [DEBUG_WARP_EVER_GRANDE] = {sDebugText_WarpEverGrande, DEBUG_WARP_EVER_GRANDE},
    [DEBUG_WARP_BATTLE_FRONTIER] = {sDebugText_WarpBattleFrontier, DEBUG_WARP_BATTLE_FRONTIER},
    [DEBUG_WARP_BACK] = {sDebugText_WarpBack, DEBUG_WARP_BACK},
};

static void (*const sDebugMenuActions[])(u8) =
{
    [DEBUG_MENU_ITEM_HEAL_PARTY] = DebugAction_HealParty,
    [DEBUG_MENU_ITEM_MAX_MONEY] = DebugAction_MaxMoney,
    [DEBUG_MENU_ITEM_GIVE_ITEMS] = DebugAction_GiveTestItems,
    [DEBUG_MENU_ITEM_BADGES_SHOES] = DebugAction_UnlockBadgesAndShoes,
    [DEBUG_MENU_ITEM_FILL_POKEDEX] = DebugAction_FillPokedex,
    [DEBUG_MENU_ITEM_QUICK_WARP] = DebugAction_QuickWarp,
    [DEBUG_MENU_ITEM_CANCEL] = DebugAction_Cancel,
};

struct DebugWarpTarget
{
    u8 mapGroup;
    u8 mapNum;
    s16 x;
    s16 y;
};

static const struct DebugWarpTarget sDebugWarpTargets[] =
{
    [DEBUG_WARP_LITTLEROOT] = {MAP_GROUP(MAP_LITTLEROOT_TOWN), MAP_NUM(MAP_LITTLEROOT_TOWN), 10, 10},
    [DEBUG_WARP_OLDALE] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), 10, 10},
    [DEBUG_WARP_PETALBURG] = {MAP_GROUP(MAP_PETALBURG_CITY), MAP_NUM(MAP_PETALBURG_CITY), 15, 17},
    [DEBUG_WARP_RUSTBORO] = {MAP_GROUP(MAP_RUSTBORO_CITY), MAP_NUM(MAP_RUSTBORO_CITY), 16, 39},
    [DEBUG_WARP_DEWFORD] = {MAP_GROUP(MAP_DEWFORD_TOWN), MAP_NUM(MAP_DEWFORD_TOWN), 2, 11},
    [DEBUG_WARP_SLATEPORT] = {MAP_GROUP(MAP_SLATEPORT_CITY), MAP_NUM(MAP_SLATEPORT_CITY), 19, 19},
    [DEBUG_WARP_MAUVILLE] = {MAP_GROUP(MAP_MAUVILLE_CITY), MAP_NUM(MAP_MAUVILLE_CITY), 22, 6},
    [DEBUG_WARP_VERDANTURF] = {MAP_GROUP(MAP_VERDANTURF_TOWN), MAP_NUM(MAP_VERDANTURF_TOWN), 16, 4},
    [DEBUG_WARP_FALLARBOR] = {MAP_GROUP(MAP_FALLARBOR_TOWN), MAP_NUM(MAP_FALLARBOR_TOWN), 14, 8},
    [DEBUG_WARP_LAVARIDGE] = {MAP_GROUP(MAP_LAVARIDGE_TOWN), MAP_NUM(MAP_LAVARIDGE_TOWN), 9, 7},
    [DEBUG_WARP_FORTREE] = {MAP_GROUP(MAP_FORTREE_CITY), MAP_NUM(MAP_FORTREE_CITY), 5, 7},
    [DEBUG_WARP_LILYCOVE] = {MAP_GROUP(MAP_LILYCOVE_CITY), MAP_NUM(MAP_LILYCOVE_CITY), 24, 15},
    [DEBUG_WARP_MOSSDEEP] = {MAP_GROUP(MAP_MOSSDEEP_CITY), MAP_NUM(MAP_MOSSDEEP_CITY), 28, 17},
    [DEBUG_WARP_SOOTOPOLIS] = {MAP_GROUP(MAP_SOOTOPOLIS_CITY), MAP_NUM(MAP_SOOTOPOLIS_CITY), 43, 32},
    [DEBUG_WARP_PACIFIDLOG] = {MAP_GROUP(MAP_PACIFIDLOG_TOWN), MAP_NUM(MAP_PACIFIDLOG_TOWN), 8, 16},
    [DEBUG_WARP_EVER_GRANDE] = {MAP_GROUP(MAP_EVER_GRANDE_CITY), MAP_NUM(MAP_EVER_GRANDE_CITY), 27, 49},
    [DEBUG_WARP_BATTLE_FRONTIER] = {MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST), MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST), 19, 25},
};

static const struct WindowTemplate sDebugMenuWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = DEBUG_MAIN_MENU_WIDTH,
    .height = 2 * DEBUG_MAIN_MENU_HEIGHT,
    .paletteNum = 15,
    .baseBlock = 0x0030,
};

static const struct WindowTemplate sDebugWarpWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = DEBUG_WARP_MENU_WIDTH,
    .height = 2 * DEBUG_WARP_MENU_HEIGHT,
    .paletteNum = 15,
    .baseBlock = 0x0030,
};

static const struct ListMenuTemplate sDebugMenuListTemplate =
{
    .items = sDebugMenuItems,
    .moveCursorFunc = ListMenuDefaultCursorMoveFunc,
    .itemPrintFunc = NULL,
    .totalItems = ARRAY_COUNT(sDebugMenuItems),
    .maxShowed = DEBUG_MAIN_MENU_HEIGHT,
    .windowId = 0,
    .header_X = 0,
    .item_X = 8,
    .cursor_X = 0,
    .upText_Y = 1,
    .cursorPal = 2,
    .fillValue = 1,
    .cursorShadowPal = 3,
    .lettersSpacing = 1,
    .itemVerticalPadding = 0,
    .scrollMultiple = LIST_NO_MULTIPLE_SCROLL,
    .fontId = FONT_NORMAL,
    .cursorKind = CURSOR_BLACK_ARROW,
};

static const struct ListMenuTemplate sDebugWarpListTemplate =
{
    .items = sDebugWarpItems,
    .moveCursorFunc = ListMenuDefaultCursorMoveFunc,
    .itemPrintFunc = NULL,
    .totalItems = ARRAY_COUNT(sDebugWarpItems),
    .maxShowed = DEBUG_WARP_MENU_HEIGHT,
    .windowId = 0,
    .header_X = 0,
    .item_X = 8,
    .cursor_X = 0,
    .upText_Y = 1,
    .cursorPal = 2,
    .fillValue = 1,
    .cursorShadowPal = 3,
    .lettersSpacing = 1,
    .itemVerticalPadding = 0,
    .scrollMultiple = LIST_NO_MULTIPLE_SCROLL,
    .fontId = FONT_NORMAL,
    .cursorKind = CURSOR_BLACK_ARROW,
};

void Debug_ShowMainMenu(void)
{
    struct ListMenuTemplate menuTemplate;
    u8 windowId;
    u8 menuTaskId;
    u8 inputTaskId;

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplate);
    DrawStdWindowFrame(windowId, FALSE);

    menuTemplate = sDebugMenuListTemplate;
    menuTemplate.windowId = windowId;
    menuTaskId = ListMenuInit(&menuTemplate, 0, 0);

    inputTaskId = CreateTask(DebugTask_HandleMainMenuInput, 3);
    gTasks[inputTaskId].data[0] = menuTaskId;
    gTasks[inputTaskId].data[1] = windowId;

    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Debug_DestroyMenu(u8 taskId)
{
    DestroyListMenuTask(gTasks[taskId].data[0], NULL, NULL);
    ClearStdWindowAndFrame(gTasks[taskId].data[1], TRUE);
    RemoveWindow(gTasks[taskId].data[1]);
    DestroyTask(taskId);
}

static void DebugTask_HandleMainMenuInput(u8 taskId)
{
    void (*func)(u8);
    u32 input = ListMenu_ProcessInput(gTasks[taskId].data[0]);

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (input < ARRAY_COUNT(sDebugMenuActions) && (func = sDebugMenuActions[input]) != NULL)
            func(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Debug_DestroyMenu(taskId);
        UnfreezeObjectEvents();
        ScriptContext_Enable();
    }
}

static void DebugAction_HealParty(u8 taskId)
{
    HealPlayerParty();
    PlaySE(SE_USE_ITEM);
    Debug_DestroyMenu(taskId);
    UnfreezeObjectEvents();
    ScriptContext_Enable();
}

static void DebugAction_FillPokedex(u8 taskId)
{
    u16 i;

    FlagSet(FLAG_SYS_POKEDEX_GET);
    EnableNationalPokedex();
    for (i = 1; i <= NATIONAL_DEX_COUNT; i++)
    {
        GetSetPokedexFlag(i, FLAG_SET_SEEN);
        GetSetPokedexFlag(i, FLAG_SET_CAUGHT);
    }
    PlaySE(SE_SUCCESS);
    Debug_DestroyMenu(taskId);
    UnfreezeObjectEvents();
    ScriptContext_Enable();
}

static void DebugAction_MaxMoney(u8 taskId)
{
    SetMoney(&gSaveBlock1Ptr->money, 999999999);
    PlaySE(SE_SHOP);
    Debug_DestroyMenu(taskId);
    UnfreezeObjectEvents();
    ScriptContext_Enable();
}

static void DebugAction_GiveTestItems(u8 taskId)
{
    AddBagItem(ITEM_RARE_CANDY, 50);
    AddBagItem(ITEM_MASTER_BALL, 50);
    AddBagItem(ITEM_MAX_REPEL, 50);
    AddBagItem(ITEM_FULL_RESTORE, 50);
    PlaySE(SE_SUCCESS);
    Debug_DestroyMenu(taskId);
    UnfreezeObjectEvents();
    ScriptContext_Enable();
}

static void DebugAction_UnlockBadgesAndShoes(u8 taskId)
{
    FlagSet(FLAG_SYS_B_DASH);
    FlagSet(FLAG_BADGE01_GET);
    FlagSet(FLAG_BADGE02_GET);
    FlagSet(FLAG_BADGE03_GET);
    FlagSet(FLAG_BADGE04_GET);
    FlagSet(FLAG_BADGE05_GET);
    FlagSet(FLAG_BADGE06_GET);
    FlagSet(FLAG_BADGE07_GET);
    FlagSet(FLAG_BADGE08_GET);
    PlaySE(SE_SUCCESS);
    Debug_DestroyMenu(taskId);
    UnfreezeObjectEvents();
    ScriptContext_Enable();
}

static void DebugAction_QuickWarp(u8 taskId)
{
    struct ListMenuTemplate menuTemplate;
    u8 windowId;
    u8 menuTaskId;
    u8 inputTaskId;

    Debug_DestroyMenu(taskId);

    windowId = AddWindow(&sDebugWarpWindowTemplate);
    DrawStdWindowFrame(windowId, FALSE);

    menuTemplate = sDebugWarpListTemplate;
    menuTemplate.windowId = windowId;
    menuTaskId = ListMenuInit(&menuTemplate, 0, 0);

    inputTaskId = CreateTask(DebugTask_HandleWarpMenuInput, 3);
    gTasks[inputTaskId].data[0] = menuTaskId;
    gTasks[inputTaskId].data[1] = windowId;

    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void DebugTask_HandleWarpMenuInput(u8 taskId)
{
    u32 input = ListMenu_ProcessInput(gTasks[taskId].data[0]);

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (input < ARRAY_COUNT(sDebugWarpTargets))
        {
            const struct DebugWarpTarget *target = &sDebugWarpTargets[input];
            Debug_DestroyMenu(taskId);
            UnfreezeObjectEvents();
            SetWarpDestination(target->mapGroup, target->mapNum, WARP_ID_NONE, target->x, target->y);
            DoWarp();
            ResetInitialPlayerAvatarState();
        }
        else if (input == DEBUG_WARP_BACK)
        {
            Debug_DestroyMenu(taskId);
            Debug_ShowMainMenu();
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Debug_DestroyMenu(taskId);
        Debug_ShowMainMenu();
    }
}

static void DebugAction_Cancel(u8 taskId)
{
    Debug_DestroyMenu(taskId);
    UnfreezeObjectEvents();
    ScriptContext_Enable();
}

#endif // BOTIS_DEBUG_TOOLS
