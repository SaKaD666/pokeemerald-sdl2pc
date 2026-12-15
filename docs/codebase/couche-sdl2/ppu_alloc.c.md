# `ppu_alloc.c`

## 1. Carte d'identité
- **Fichiers :** `src/platform/ppu_alloc.c`, `include/platform/ppu_alloc.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — ajouté par le fork (`0a192664c Add dynamic PPU tile allocator for BG and OBJ`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Allocateur générique de tuiles PPU par bitmap pour les pools de tuiles BG et OBJ du portage SDL2/Vulkan. Il permet d'allouer dynamiquement des plages contiguës de tuiles (first-fit), de réserver des plages fixes (ex. tuiles système ou fenêtres), et de les libérer sans fragmenter les zones réservées.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Initialisé via `PpuTilePool_Init()` dans `src/main.c:150` (qui appelle `PpuAlloc_Init` pour les 4 BG et le pool OBJ). Utilisé à la demande par `src/bg.c`, `src/window.c`, `src/menu.c`, `src/text_window.c` et `src/sprite.c`.
- **Structures & état global :**
  - `struct PpuTilePool` (`include/platform/ppu_alloc.h:9-14`) : contient un bitmap statique `u8 bitmap[PPU_ALLOC_MAX_TILES / 8u]` (soit 1024 octets pour `PPU_ALLOC_MAX_TILES = 8192u`), `u32 totalTiles` et `u32 usedTiles`.
  - Aucun état global propre dans `ppu_alloc.c` : les instances sont gérées par `src/platform/ppu_tilepool.c`.
- **Fonctions clés :**
  - `PpuAlloc_Init` (`src/platform/ppu_alloc.c:19`) : borne `totalTiles` à `PPU_ALLOC_MAX_TILES` (8192) et appelle `PpuAlloc_Reset`.
  - `PpuAlloc_Reset` (`src/platform/ppu_alloc.c:31`) : remet le bitmap et `usedTiles` à 0, puis réserve la tuile `0` dans le bitmap (tuile transparente par défaut, non comptabilisée dans `usedTiles`).
  - `PpuAlloc_Alloc` (`src/platform/ppu_alloc.c:44`) : recherche linéaire *first-fit* à partir de la tuile `1` pour trouver `tileCount` tuiles contiguës libres. Retourne `PPU_ALLOC_INVALID` (`0xFFFFFFFFu`) en cas d'échec ou de paramètres invalides.
  - `PpuAlloc_Reserve` (`src/platform/ppu_alloc.c:78`) : marque une plage `[firstTile, firstTile + tileCount)` comme utilisée (en ignorant la tuile `0`), de manière idempotente sur `usedTiles`.
  - `PpuAlloc_Free` (`src/platform/ppu_alloc.c:103`) : libère une plage `[firstTile, firstTile + tileCount)` (en ignorant la tuile `0`) et décrémente `usedTiles` pour les tuiles effectivement occupées.
  - `PpuAlloc_GetUsedTiles` (`src/platform/ppu_alloc.c:130`) : retourne `pool->usedTiles`.
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/platform/ppu_tilepool.c` (gestionnaire des pools BG/OBJ), `src/bg.c`, `src/window.c`, `src/menu.c`, `src/text_window.c`, `src/sprite.c`.
  - Consulté en lecture par `src/platform/sdl2.c:219-223` pour le debug HUD.

## 4. Défauts, bugs & risques techniques
- **Dépassement d'entier (`u32`) dans `PpuAlloc_Reserve`** (`src/platform/ppu_alloc.c:85`) : `firstTile + tileCount > pool->totalTiles` peut déborder sur `u32` si `tileCount` est très grand, contournant la vérification de bornes et provoquant un dépassement de tampon dans `pool->bitmap` (à remplacer par `tileCount > pool->totalTiles - firstTile`).
- **Dépassement d'entier (`u32`) dans `PpuAlloc_Free`** (`src/platform/ppu_alloc.c:113`) : `firstTile + tileCount > pool->totalTiles` peut également déborder sur `u32`, empêchant le bornage de `tileCount` et provoquant une boucle hors-limites sur `pool->bitmap`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Recherche linéaire bit-à-bit** (`src/platform/ppu_alloc.c:53-73`) : `PpuAlloc_Alloc` parcourt les tuiles une par une via `IsTileUsed` ($O(N)$ jusqu'à 8192 itérations) au lieu de sauter les octets/mots pleins (`0xFF`). Acceptable vu la taille max (8192 tuiles), mais améliorable si les allocations deviennent fréquentes.
