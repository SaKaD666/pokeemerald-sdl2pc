# `text_window.c`

## 1. Carte d'identité
- **Fichiers :** `src/text_window.c`, `include/text_window.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (migration `INCGFX_U8`/`INCGFX_U16`, ajout de `PpuAlloc_Reserve` sous `#ifdef PLATFORM_SDL2` dans `LoadMessageBoxGfx` et `LoadWindowGfx`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gère le chargement des tuiles et palettes des 20 cadres de fenêtres (`WINDOW_FRAMES_COUNT = 20`) et de la boîte de dialogue principale (`gMessageBox_Gfx` / `gMessageBox_Pal`), ainsi que le dessin des bordures intérieures/extérieures sur les tilemaps BG.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé lors de l'initialisation des menus, dialogues et interfaces (`LoadMessageBoxGfx`, `LoadUserWindowBorderGfx`, `DrawTextBorderOuter`, `DrawTextBorderInner`).
- **Structures & état global :**
  - `sWindowFrames[WINDOW_FRAMES_COUNT]` (`src/text_window.c:64-86`) : table des 20 paires `{tiles, pal}` (`struct TilesPal`).
  - `sTextWindowPalettes[][16]` (`src/text_window.c:55-62`) : 5 palettes de fenêtres de texte.
- **Fonctions clés :**
  - `LoadMessageBoxGfx` (`src/text_window.c:97`) : réserve 14 tuiles via `PpuAlloc_Reserve` (SDL2), charge `gMessageBox_Gfx` et `gMessageBox_Pal`.
  - `LoadWindowGfx` (`src/text_window.c:112`) / `LoadUserWindowBorderGfx` (`src/text_window.c:122`) : réserve 9 tuiles via `PpuAlloc_Reserve` (SDL2), charge les tuiles et la palette du cadre choisi (`optionsWindowFrameType`).
  - `LoadUserWindowBorderGfxOnBg` (`src/text_window.c:205`) : variante ciblant directement un `bg` sans `windowId`.
  - `DrawTextBorderOuter` (`src/text_window.c:127`), `DrawTextBorderInner` (`src/text_window.c:145`), `rbox_fill_rectangle` (`src/text_window.c:163`).
- **Interactions avec le reste du dépôt :**
  - Appelle `window.c` (`GetWindowAttribute`), `bg.c` (`LoadBgTiles`, `FillBgTilemapBufferRect`), `palette.c` (`LoadPalette`), et sous `PLATFORM_SDL2` `ppu_alloc.c` (`PpuAlloc_Reserve`) / `ppu_tilepool.c` (`PpuTilePool_GetBg`).

## 4. Défauts, bugs & risques techniques
- **Accès hors bornes sur `sWindowFrames` (`src/text_window.c:118-119`, `src/text_window.c:207`) :** `LoadWindowGfx` indexe `sWindowFrames[frameId]` sans vérifier `frameId < WINDOW_FRAMES_COUNT`. De même, `LoadUserWindowBorderGfxOnBg` indexe `sWindowFrames[gSaveBlock2Ptr->optionsWindowFrameType].tiles` directement alors que la ligne suivante (`208`) utilise `GetWindowFrameTilesPal(...)` (qui borne l'index).
- **Oubli de `PpuAlloc_Reserve` dans `LoadUserWindowBorderGfxOnBg` (`src/text_window.c:205-209`) :** Contrairement à `LoadMessageBoxGfx` (`101`) et `LoadWindowGfx` (`116`), `LoadUserWindowBorderGfxOnBg` ne réserve pas les 9 tuiles dans `PpuTilePool_GetBg(bg)` sous `PLATFORM_SDL2`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **`rbox_fill_rectangle` (`src/text_window.c:163-172`) :** Nommage hérité non refactorisé et palette magique `0x11` passée à `FillBgTilemapBufferRect`.
