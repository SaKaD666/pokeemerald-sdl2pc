# `bg.c`

## 1. Carte d'identité
- **Fichiers :** `src/bg.c`, `include/bg.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (remplacement de la VRAM GBA fixe par des *tile sheets* et *tilemaps* dynamiques via `Gfx_*` sous `PLATFORM_SDL2`, ajout de `Bg_ResetDynamicResources`, `Bg_GetCharSheetPtr`, `Bg_WriteCharSheet`, `Bg_GetLayerTilemapPtr`, `UpdateBgTilesetFromVramOffset`, `GetBgExtTilesAtlasOffset`, gestion des tuiles étendues `sBgExtTilesSheet` et des *banks* de tilemap)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gestionnaire des 4 couches d'arrière-plan (BG0 à BG3) du moteur : configuration des attributs matériels (`charBase`, `mapBase`, taille, priorité, mode palette), chargement des tilesets et tilemaps, gestion du scrolling (`ChangeBgX`/`ChangeBgY`) et des transformations affines (`SetBgAffine`), ainsi que manipulation des buffers de tilemap en WRAM.

Sous `PLATFORM_SDL2`, `bg.c` fait le pont entre l'API historique `pret` et le renderer moderne (`gfx.c`) en allouant dynamiquement les *tile sheets* par `charBase` (`sBgCharSheet[4]`) et les tilemaps par couche (`sBgLayerTilemap[4]`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Initialisé par les écrans/scènes via `ResetBgsAndClearDma3BusyFlags()`, `InitBgsFromTemplates()`, `InitBgFromTemplate()`.
  - Mis à jour à chaque frame ou changement d'état via `ShowBg()`/`HideBg()`, `LoadBgTiles()`, `LoadBgTilemap()`, `CopyBgTilemapBufferToVram()`, `ChangeBgX()`/`ChangeBgY()`.
  - Les publications différées de tilemaps (avec gestion des *banks* étendus) sont traitées par `ProcessPendingBgTilemapPublications()`.
- **Structures & état global :**
  - `sGpuBgConfigs` (`struct BgControl`) : état des 4 BGs (visibilité, `charBaseIndex`, `mapBaseIndex`, `screenSize`, `paletteMode`, `priority`, `mosaic`, `wraparound`) et `bgVisibilityAndMode`.
  - `sGpuBgConfigs2[NUM_BACKGROUNDS]` (`struct BgConfig2`) : `baseTile`, `basePalette`, pointeur `tilemap` en WRAM, coordonnées `bg_x`/`bg_y`.
  - `sBgCharSheet[4]` / `sBgLayerTilemap[4]` (`GfxHandle`) : handles graphiques SDL2/Vulkan alloués dans `GFX_ARENA_SCENE`.
  - `sBgExtTilesSheet` (`GfxHandle`) : feuille de tuiles étendue (`BG_VRAM_EXT_SIZE`) pour l'overworld et les messages de combat.
  - `gFieldUiUpperTiles[BG_CHAR_SIZE]` : buffer dédié aux tuiles 512–1023 de BG0 en overworld (`IsWideFieldUi()`).
  - `sBgTilemapBanks[4]` et `sPublishedBgTilemapBanks[4]` : suivi bit-à-bit (2 bits par entrée) des banques de tuiles/palettes étendues.
- **Fonctions clés :**
  - `InitBgsFromTemplates` / `InitBgFromTemplate` : configurent les registres internes et réinitialisent les buffers.
  - `LoadBgTiles` / `LoadBgTilemap` / `LoadBgVram` : chargent les tuiles/tilemaps ; sous `PLATFORM_SDL2`, allouent via `PpuAlloc_Alloc` si `destOffset == 0xFFFF`, mettent à jour `sBgCharSheet` / `sBgLayerTilemap` et appellent `UpdateBgGfxLayer`.
  - `CopyBgTilemapBufferToVram` / `PublishFieldBgTilemaps` : publient les tilemaps WRAM vers la VRAM/GPU en respectant les dépendances DMA3 et les banques étendues.
  - `Bg_ResetDynamicResources` : libère les `GfxHandle` dynamiques et annule les écritures DMA3 en attente.
- **Interactions avec le reste du dépôt :**
  - Appelle [`gpu_regs.c`](gpu_regs.c.md) (`SetGpuReg`, `GetGpuReg`), [`dma3_manager.c`](dma3_manager.c.md) (`RequestDma3Copy`, `CancelPendingDma3Writes`, etc.), [`gfx.c`](../couche-sdl2/gfx.c.md) (`Gfx_CreateTileSheet`, `Gfx_UpdateTileSheet`, `Gfx_SetLayer`, etc.), [`ppu_alloc.c`](../couche-sdl2/ppu_alloc.c.md) et [`ppu_tilepool.c`](../couche-sdl2/ppu_tilepool.c.md).

## 4. Défauts, bugs & risques techniques
- **`SetBgAffineInternal` (`src/bg.c:1093-1101`) :** Bug d'origine `pret` : écrit deux fois `REG_OFFSET_BG2PA` (lignes 1093 et 1097) et écrit systématiquement dans les registres `BG2*` même lorsque `bg == 3` en mode 2.
- **`ChangeBgX` / `ChangeBgY` (`src/bg.c:1723`, `src/bg.c:1803`) :** Décalage à droite (`>> 0x8`, `>> 0x10`) sur un entier signé `s32` (`bg_x` / `bg_y`), ce qui est *implementation-defined* en C si la valeur est négative.

## 5. Oublis & parties incomplètes
- **`BgTileAllocOp` (`src/bg.c:1113-1116`) :** Fonction vide (stub hérité de FRLG), appelée conditionnellement dans `LoadBgTiles` (`src/bg.c:1545-1546`) lorsque `gWindowTileAutoAllocEnabled == TRUE`.
- **`Unused_ResetBgControlStruct` (`src/bg.c:828`), `Unused_LoadBgPalette` (`src/bg.c:1569`), `Unused_AdjustBgMosaic` (`src/bg.c:1929`) :** Fonctions marquées inutilisées conservées de `pret`.

## 6. Code bizarre / à revoir
- **`LoadBgVram` sous `PLATFORM_SDL2` (`src/bg.c:994-998`, `1005-1009`) :** Retourne `0` directement sans passer par `RequestDma3Copy` pour les modes 1 et 2 standards, tout en laissant `LoadBgTiles`/`LoadBgTilemap` marquer le bit 0 de `sDmaBusyBitfield[0]` (`src/bg.c:1543`, `1564`).
- **`struct BgConfig` (`src/bg.c:37-38`) :** Champs `unknown_2` et `unknown_3` assignés à `0` dans `SetBgControlAttributes` (`src/bg.c:894-895`) mais jamais lus.
