# `sdl2.c`

## 1. Carte d'identité
- **Fichiers :** `src/platform/sdl2.c`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — Ajouté par le fork (`pokeemerald-sdl2` / `Botis`), puis modifié pour le rendu Vulkan (`PLATFORM_VULKAN`), l'audio `agbplay` depuis la ROM `.gba` en RAM, le chargement Switch, le `SoftReset` via `setjmp`/`longjmp`, le profilage `PERF_PROFILE_LOG` et les outils de debug `BOTIS_DEBUG_TOOLS`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Point d'entrée natif (`main`) du portage PC / Nintendo Switch. Il initialise SDL2 (fenêtre, rendu Vulkan ou SDL_Renderer/Texture, audio Float32 48 kHz, joystick Switch), charge la sauvegarde `botis.sav` en mémoire Flash émulée (`FLASH_BASE`), localise et charge la ROM `BPEE` (`.gba`) en RAM pour `agbplay` et `rom_graphics.c`, puis exécute la boucle principale à pas fixe (60 Hz) qui cadence `MainLoop()`, les transferts DMA / VBlank (`RunDMAsAndVBlank()`), le rendu (`VDraw()` / `PlatformVulkan_RenderFrame()`), l'audio (`AudioUpdate()`), les entrées clavier/manette et l'horloge temps réel (RTC).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  1. `main()` (`src/platform/sdl2.c:276`) initialise `DebugLogInit()`, charge `botis.sav` (`ReadSaveFile`), initialise SDL2, crée la fenêtre `"Botis"`, initialise Vulkan (`PlatformVulkan_Init`) ou le renderer SDL2, cherche un fichier `.gba` avec en-tête `"BPEE"` à `0xAC` pour initialiser `agbplay_init()` et `RomGraphics_Init()`, ouvre l'audio SDL2, puis appelle `AgbMain()`.
  2. La boucle `while (isRunning)` (`src/platform/sdl2.c:514-733`) appelle `ProcessEvents()`, calcule `deltaTime` (borné à `2 * fixedTimestep` et multiplié par `timeScale`), puis exécute un ou plusieurs pas de simulation (`ENTER_VBLANK()`, `BeginDma3Frame()`, `MainLoop()`, `RunDMAsAndVBlank()`, `VDraw()`).
  3. Elle alimente ensuite la file audio SDL2 via `AudioUpdate()` (avec régulation sur `SDL_GetQueuedAudioSize(1) / 8`), présente la frame (`PlatformVulkan_RenderFrame` ou `SDL_RenderPresent`), et attend la fin de la frame via `SDL_Delay` + attente active.
- **Structures & état global :**
  - `videoFrame[DISPLAY_WIDTH * DISPLAY_HEIGHT]` (`u16`) : framebuffer logiciel 15-bit (ABGR1555).
  - `sAgbplayRomBuf` / `sAgbplayRomSize` : buffer RAM contenant la ROM `BPEE` chargée au démarrage.
  - `internalClock` (`struct SiiRtcInfo`) : horloge RTC émulée à partir de `time(NULL)` / `localtime()`.
  - `keys` (`u16`), `speedUp`, `timeScale`, `paused`, `windowPaused`, `isRunning`, `sSoftResetJmp` (`jmp_buf`).
- **Fonctions clés :**
  - `Platform_GetRomData(size_t *outSize)` : expose le buffer ROM `sAgbplayRomBuf` à `src/platform/rom_graphics.c`.
  - `Platform_StoreSaveFile(void)` / `Platform_ReadFlash(...)` : persistance atomique (via `.tmp` + `rename`/`MoveFileExA`) de `FLASH_BASE` vers `botis.sav` et lecture par secteur.
  - `Platform_QueueAudio(float *audioBuffer, s32 samplesPerFrame)` : pousse les échantillons vers le périphérique audio SDL2 (`SDL_QueueAudio(1, ...)`).
  - `Platform_GetKeyInput(void)` : agrège `keys` (clavier), `GetXInputKeys()` (Windows) ou `GetSwitchJoystickKeys()` (Switch).
  - `SoftReset(u32 resetFlags)` : déclenche `longjmp(sSoftResetJmp, 1)` pour réinitialiser les ressources graphiques (`Bg_ResetDynamicResources`, `Gfx_ResetLayers`, `PLTT`, `OAM`) et appeler `PortableSoftReset()`.
  - `VBlankIntrWait(void)` : stub vide (`return;`).
- **Interactions avec le reste du dépôt :**
  - Appelle `AgbMain()`, `MainLoop()`, `PortableSoftReset()` (`src/main.c`), `BeginDma3Frame()`, `RunDMAsAndVBlank()`, `DrawFrame()`, `AudioUpdate()`, `RomGraphics_Init()` (`src/platform/rom_graphics.c`), `PlatformVulkan_*` (`src/platform/vulkan_video.c`), `agbplay_*`.
  - Appelé par `src/main.c` (`Platform_GetKeyInput`, `DoSoftReset`), `src/save.c` et `src/clear_save_data_screen.c` (`Platform_StoreSaveFile`), `src/agb_flash.c` (`Platform_ReadFlash`), `src/music_player.c` (`Platform_QueueAudio`), `src/platform/rom_graphics.c` (`Platform_GetRomData`), `src/credits.c` (`SoftReset`).

## 4. Défauts, bugs & risques techniques
- **Destruction potentielle de sauvegarde sous Switch (`src/platform/sdl2.c:796-798`, `StoreSaveFile`) :** `remove(sSavePath)` est appelé *avant* `rename(tmpPath, sSavePath)`. Si `rename` échoue, la sauvegarde existante est perdue. De plus, aucun contrôle de retour n'est effectué sur `MoveFileExA` / `rename`.
- **Troncature silencieuse de chemin (`src/platform/sdl2.c:411-416`, `main`) :** `char fullPath[1024]` avec `snprintf` peut tronquer silencieusement un chemin long lors du scan des fichiers `.gba`.
- **`SoftReset` par `longjmp` (`src/platform/sdl2.c:555-563, 1327-1332`, `main`, `SoftReset`) :** Saute directement hors de `MainLoop()` / `RunDMAsAndVBlank()` sans dérouler la pile ni libérer d'éventuelles allocations locales en cours.
- **`localtime` non thread-safe et masquage de nom (`src/platform/sdl2.c:1228, 1247`, `UpdateInternalClock`) :** La variable locale `struct tm *time` masque `time(NULL)` et `localtime()` utilise un buffer statique partagé.
- **Redirection console Windows incomplète (`src/platform/sdl2.c:283`, `main`) :** `freopen("CON", "w", stdout)` ne vérifie pas le retour et ne redirige pas `stderr`.

## 5. Oublis & parties incomplètes
- **`Platform_SetAlarm` non implémenté (`src/platform/sdl2.c:1322-1325`) :** Corps vide avec `// TODO`.
- **`VBlankIntrWait` vide (`src/platform/sdl2.c:1195-1198`) :** Stub `return;`, tout code attendant une vraie interruption VBlank ne bloque pas.
- **Logs de profilage désactivés à moitié (`src/platform/sdl2.c:495-512`, `main` sous `PERF_PROFILE_LOG`) :** `FILE *perfFile = NULL;` n'est jamais ouvert, rendant morts les blocs d'écriture `if (perfFile != NULL)`.
- **Pas de support manette sur Linux/macOS (`src/platform/sdl2.c:1030-1178`, `Platform_GetKeyInput`) :** Seuls XInput (`_WIN32`) et `SDL_Joystick` (`__SWITCH__`) sont gérés.

## 6. Code bizarre / à revoir
- **Code mort multi-thread résiduel (`src/platform/sdl2.c:61, 71-72, 371, 1189-1193`) :** `mainLoopThread`, `isFrameAvailable`, `vBlankSemaphore` (créé mais jamais détruit ni attendu) et `DoMain()` ne sont plus utilisés.
- **Organisation des `#include` et `#ifdef` (`src/platform/sdl2.c:43-57, 107-120`) :** `Platform_GetRomData()` est défini au milieu des `#include` ; `#ifdef BOTIS_DEBUG_TOOLS` est imbriqué inutilement à la ligne 112.
- **Nettoyage d'erreur dupliqué/manquant (`src/platform/sdl2.c:310-365`) :** Les retours d'erreur `SDL_CreateWindow`, `SDL_CreateRenderer` et `SDL_CreateTexture` quittent sans appeler `SDL_Quit()`, et le nettoyage Vulkan/agbplay est dupliqué avec la fin de `main()`.
- **Offsets ROM codés en dur (`src/platform/sdl2.c:443-444`, `main`) :** `song_table_pos = 0x6B49F0` et `cry_table_pos = 0x69DCF4` sont figés pour `BPEE`.
