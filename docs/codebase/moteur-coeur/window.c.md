# `window.c` / `window.h`

## 1. Carte d'identité
- **Fichiers :** `src/window.c`, `include/window.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`WINDOWS_MAX` passé de 32 à 64, intégration de `PpuTilePool` / `PpuAlloc` sous `PLATFORM_SDL2` via `WindowAllocTilesSdl2`, `FreeAllWindowBuffers` réinitialisant les pools `PpuAlloc_Reset`, et nettoyage de logs `BOTIS_DEBUG_TOOLS`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gère le système de fenêtres (windows) du moteur : allocation des buffers de tuiles en WRAM (`tileData`), gestion des buffers de tilemap de fond (`gWindowBgTilemapBuffers`), copie vers la VRAM (`LoadBgTiles`, `CopyBgTilemapBufferToVram`), dessin de bitmaps/rectangles et défilement de texte dans les fenêtres. C'est la couche sur laquelle s'appuient `text.c`, `menu.c` et la quasi-totalité des interfaces.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Initialisation globale d'un écran via `InitWindows(templates)` (tableau terminé par `DUMMY_WIN_TEMPLATE` / `.bg = 0xFF`).
  - Ajout/suppression dynamique via `AddWindow`, `AddWindowWithoutTileMap`, `AddWindow8Bit` et `RemoveWindow`, puis nettoyage complet via `FreeAllWindowBuffers`.
  - Le rendu vers l'écran passe par `PutWindowTilemap` / `PutWindowRectTilemap` (écriture dans le buffer tilemap du BG) puis `CopyWindowToVram` / `CopyWindowRectToVram` (envoi des tuiles et/ou de la tilemap vers le PPU/VRAM via [bg.c](bg.c.md)).
- **Structures & état global :**
  - `struct WindowTemplate` (`include/window.h:29-38`) : `bg`, `tilemapLeft`, `tilemapTop`, `width`, `height`, `paletteNum`, `baseBlock`.
  - `struct Window` (`include/window.h:47-51`) : `window` (`WindowTemplate`) + `u8 *tileData`.
  - `gWindows[WINDOWS_MAX]` (`WINDOWS_MAX = 64` dans `include/window.h:4`) en `EWRAM_DATA`.
  - `gWindowBgTilemapBuffers[NUM_BACKGROUNDS]` en `COMMON_DATA` : pointe vers les tilemaps allouées par `window.c`, ou vers la sentinelle `DummyWindowBgTilemap` si le BG possède déjà un buffer tilemap externe.
  - `sWindowDynAlloc[WINDOWS_MAX]` (sous `PLATFORM_SDL2`) : mémorise si le `baseBlock` d'une fenêtre a été alloué dynamiquement dans `PpuTilePool`.
- **Fonctions clés :**
  - `WindowAllocTilesSdl2` (`src/window.c:31-63`) : sous `PLATFORM_SDL2`, réserve les tuiles des fenêtres actives sur le même `bgLayer` puis alloue (`PpuAlloc_Alloc`) si `baseBlock == WINDOW_BASE_BLOCK_AUTO` ou `gWindowTileAutoAllocEnabled == TRUE`, sinon réserve (`PpuAlloc_Reserve`).
  - `InitWindows`, `AddWindow`, `AddWindowWithoutTileMap`, `AddWindow8Bit` : allouent le buffer tilemap du BG si absent, allouent `tileData` (`32 * width * height` octets en 4bpp, `64 * width * height` en 8bpp).
  - `RemoveWindow` / `FreeAllWindowBuffers` : libèrent `tileData` (après `PreserveDma3CopySources`), les tilemaps BG si plus aucune fenêtre n'est active dessus, et les blocs `PpuAlloc`.
  - `CopyWindowToVram`, `CopyWindowRectToVram`, `CopyWindowToVram8Bit` : transfèrent tuiles et/ou tilemap selon `COPYWIN_MAP`, `COPYWIN_GFX`, `COPYWIN_FULL`.
  - `BlitBitmapToWindow`, `BlitBitmapRectToWindow`, `FillWindowPixelRect`, `FillWindowPixelBuffer`, `ScrollWindow` : manipulation directe des pixels 4bpp/8bpp dans `tileData`.
- **Interactions avec le reste du dépôt :**
  - Appelle [bg.c](bg.c.md) (`GetBgTilemapBuffer`, `SetBgTilemapBuffer`, `LoadBgTiles`, `CopyBgTilemapBufferToVram`, `WriteSequenceToBgTilemapBuffer`, `FillBgTilemapBufferRect`, `BgTileAllocOp`), `blit.c`, `dma3_manager.c`, `malloc.c`.
  - Sous `PLATFORM_SDL2`, interagit avec [ppu_tilepool.c](../couche-sdl2/ppu_tilepool.c.md) et [ppu_alloc.c](../couche-sdl2/ppu_alloc.c.md).

## 4. Défauts, bugs & risques techniques
- **Accès hors bornes potentiel dans `RemoveWindow` (`src/window.c:298-328`) :** Aucune vérification que `windowId < WINDOWS_MAX` ni que `bgLayer != 0xFF`. Si `RemoveWindow` est appelé sur une fenêtre déjà supprimée (`bg == 0xFF`), `gWindowBgTilemapBuffers[bgLayer]` (`src/window.c:317`) lit hors des bornes du tableau de taille `NUM_BACKGROUNDS` (4).
- **Conversion fonction -> `void *` (`src/window.c:102`, `148`, `317`, `336`, `751`) :** `DummyWindowBgTilemap` et `DummyWindowBgTilemap8Bit` sont des pointeurs de fonction stockés et comparés dans `void *gWindowBgTilemapBuffers[]`, ce qui est un comportement indéfini en C ISO strict (toléré sur x86_64/ARM64 POSIX).
- **Strict-aliasing dans `ScrollWindow` (`src/window.c:569-571`, `580-582`) :** Les macros `MOVE_TILES_DOWN` et `MOVE_TILES_UP` castent `u8 *tileData` en `u32 *` pour copier/remplir par mots de 32 bits.

## 5. Oublis & parties incomplètes
- **`InitWindows` non migré vers `WindowAllocTilesSdl2` (`src/window.c:115-120`, `159-163`) :** Contrairement à `AddWindow` et `AddWindowWithoutTileMap`, `InitWindows` utilise encore `BgTileAllocOp` au lieu de `WindowAllocTilesSdl2` sous `PLATFORM_SDL2`, et ne met pas à jour `sWindowDynAlloc[i]`.
- **`ScrollWindow` direction 2 vide (`src/window.c:628-629`) :** Le `case 2:` est un stub vide (`break;`).

## 6. Code bizarre / à revoir
- **Double mise à zéro inutile (`src/window.c:136-137`, `216-217`) :** `InitWindows` et `AddWindow` appellent `AllocZeroed(attrib)` puis bouclent manuellement sur `attrib` pour réécrire `0` dans chaque octet.
- **Duplication `GetNumActiveWindowsOnBg` / `GetNumActiveWindowsOnBg8Bit` (`src/window.c:702-712` et `822-832`) :** Les deux fonctions sont strictement identiques. De plus, `AddWindow8Bit` (`src/window.c:751`) compare avec `DummyWindowBgTilemap8Bit` alors qu'aucune fonction n'assigne `DummyWindowBgTilemap8Bit` à `gWindowBgTilemapBuffers`.
