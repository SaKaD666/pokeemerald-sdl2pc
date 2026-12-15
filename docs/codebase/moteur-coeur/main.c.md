# `main.c`

## 1. Carte d'identité
- **Fichiers :** `src/main.c`, `include/main.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (séparation `AgbMain` / `MainLoop` pour la boucle SDL2, initialisation `PpuTilePool_Init()` / `Gfx_Init()`, `STATIC_ASSERT` sur `OAM_SIZE == 255 * sizeof(struct OamData)`, suppression de `gHeap[HEAP_SIZE]` au profit de `InitHeap(NULL, 0)`, ajout de `ProcessPendingBgTilemapPublications()` et `TransferFieldTilemaps()` dans `VBlankIntr`, et ajout de `PortableSoftReset()`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Point d'entrée logique du moteur GBA (`AgbMain`, `MainLoop`), gestionnaire de la boucle de frame, des callbacks principaux (`callback1`, `callback2`), des interruptions (`VBlankIntr`, `HBlankIntr`, `VCountIntr`, `SerialIntr`), de la lecture/répétition des touches (`ReadKeys`) et du soft reset (`DoSoftReset` / `PortableSoftReset`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `AgbMain()` (`src/main.c:139`) est appelé une fois au démarrage par `src/platform/sdl2.c:485` (et `src/platform/sdl2.c:1191` sur Switch) pour initialiser le GPU/PPU SDL2, les interruptions, l'audio (`m4aSoundInit`), le RTC, la mémoire flash, les BGs, les polices, le tas (`InitHeap(NULL, 0)`) et `CB2_InitCopyrightScreenAfterBootup`.
  - `MainLoop()` (`src/main.c:102`) est appelé à chaque frame par `src/platform/sdl2.c:574` : lit les touches (`ReadKeys`), vérifie la combinaison de soft reset (`A + B + Start + Select`), gère le link + `callback1`/`callback2` via `UpdateLinkAndCallCallbacks()`, met à jour le temps de jeu et la musique, puis appelle `WaitForVBlank()` (`VBlankIntrWait()`).
  - `VBlankIntr()` (`src/main.c:353`) est enregistré dans `gIntrTable[4]` et exécuté lors du VBlank : synchronise le link/RFU, incrémente `vblankCounter1`/`vblankCounter2`, appelle `gMain.vblankCallback()`, pousse les registres GPU (`CopyBufferedValuesToGpuRegs`), traite les DMA3 (`ProcessDma3Requests`), publie les tilemaps BG en attente (`ProcessPendingBgTilemapPublications`, `TransferFieldTilemaps`), met à jour `gPcmDmaCounter`, avance le RNG (`Random()`) hors combats link/frontier/recorded, et met à jour `INTR_CHECK` / `gMain.intrCheck`.
- **Structures & état global :**
  - `struct Main gMain` (`include/main.h:8-41`, `src/main.c:72`) : regroupe `callback1`, `callback2`, `savedCallback`, les callbacks d'interruption, `vblankCounter1`/`2`, l'état des touches (`heldKeys*`, `newKeys*`, `newAndRepeatedKeys`, `watchedKeys*`), `oamBuffer[OAM_ENTRY_COUNT]` (255 entrées = `0x7F8` octets, vérifié par `STATIC_ASSERT` à `src/main.c:74-77`), `state`, et les flags `oamLoadDisabled`, `inBattle`, `anyLinkBattlerHasFrontierPass`.
  - `gIntrTable[INTR_COUNT]` (`src/main.c:80`), `IntrMain_Buffer[0x200]` (`src/main.c:82`), `gSoftResetDisabled`, `gLinkTransferringData`, `gLinkVSyncDisabled`, `gPcmDmaCounter`, `sTrainerId` (`EWRAM_DATA`).
- **Fonctions clés :**
  - `AgbMain` (`src/main.c:139`) : initialisation complète du moteur.
  - `MainLoop` (`src/main.c:102`) : exécution d'une frame complète.
  - `SetMainCallback2` (`src/main.c:210`) : change `gMain.callback2` et remet `gMain.state = 0`.
  - `ReadKeys` (`src/main.c:263`) : lit `Platform_GetKeyInput()`, calcule `newKeys`/`heldKeys`/`newAndRepeatedKeys` et applique le remapping `L=A`.
  - `DoSoftReset` (`src/main.c:438`) / `PortableSoftReset` (`src/main.c:450`) : déclenchement et réinitialisation portable après `setjmp`/`longjmp` dans `sdl2.c`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`sdl2.c`](../couche-sdl2/sdl2.c.md) (`AgbMain`, `MainLoop`, `PortableSoftReset`).
  - Appelle `PpuTilePool_Init` ([`ppu_tilepool.c`](../couche-sdl2/ppu_tilepool.c.md)), `Gfx_Init` ([`gfx.c`](../couche-sdl2/gfx.c.md)), `InitGpuRegManager` / `CopyBufferedValuesToGpuRegs` (`gpu_regs.c`), `ClearDma3Requests` / `ProcessDma3Requests` (`dma3_manager.c`), `ResetBgs` / `ProcessPendingBgTilemapPublications` (`bg.c`), `InitHeap` (`malloc.c`), `Platform_GetKeyInput` ([`system.c`](../couche-sdl2/system.c.md)).

## 4. Défauts, bugs & risques techniques
- **Bug de répétition de touche avec `L=A` (hérité `pret`) :** Dans `ReadKeys()` (`src/main.c:270-274`), la condition `gMain.heldKeys == keyInput` compare les touches remappées (`heldKeys`, qui peut contenir `A_BUTTON` via `L=A`) avec l'entrée brute `keyInput`. De plus, `newAndRepeatedKeys` n'est pas remappé (`L_BUTTON` -> `A_BUTTON`).
- **`PortableSoftReset()` omet `InitKeys()`, `InitIntrHandlers()` et `SetDefaultFontsPointer()` :** Contrairement à `AgbMain()` (`src/main.c:154-167`), `PortableSoftReset()` (`src/main.c:450-466`) ne réinitialise pas `gMain.heldKeys`/`newKeys` (`InitKeys()`), ne réinitialise pas les handlers d'interruption (`InitIntrHandlers()`) et ne rappelle pas `SetDefaultFontsPointer()`.

## 5. Oublis & parties incomplètes
- **HBlank / VCount / Serial sur SDL2 :** `SetHBlankCallback`, `SetVCountCallback`, `SetSerialCallback` (`src/main.c:332-351`) et `EnableVCountIntrAtLine150` (`src/main.c:234-239`) sont conservés tels quels, mais sur SDL2 seules les interruptions VBlank sont simulées par la boucle principale.

## 6. Code bizarre / à revoir
- **`sUnusedVar` (`src/main.c:67`, `src/main.c:173`) :** Variable statique assignée à `0xFC0` dans `AgbMain()` et jamais lue (vestige `pret`).
- **`IntrMain_Buffer[0x200]` et `DmaCopy32(3, IntrMain, IntrMain_Buffer, ...)` (`src/main.c:82, 314-316`) :** Copie du handler d'interruption GBA en IWRAM/EWRAM conservée dans `InitIntrHandlers()` alors que sur PC `IntrMain` est un stub de `bios.c` / `crt0`.
