# `ppu_tilepool.c`

## 1. Carte d'identité
- **Fichiers :** `src/platform/ppu_tilepool.c`, `include/platform/ppu_tilepool.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — ajouté par le fork (`9c2e2ddc0 Add Phase 0 debug instrumentation and remove unused PPU modules`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit et initialise les instances statiques de `struct PpuTilePool` pour les 4 couches de fond (BG0–BG3, 2048 tuiles chacune) et la couche des sprites (OBJ, 8192 tuiles). Sert de point d'accès centralisé aux pools d'allocation dynamique de tuiles PPU.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `PpuTilePool_Init()` est appelé une fois au démarrage dans `src/main.c:150` (et peut être rappelé lors d'un reset).
- **Structures & état global :**
  - `sBgTilePools[PPU_TILEPOOL_BG_COUNT]` (`src/platform/ppu_tilepool.c:4`) : 4 instances de `struct PpuTilePool` de `2048` tuiles (`PPU_TILEPOOL_BG_TILES`).
  - `sObjTilePool` (`src/platform/ppu_tilepool.c:5`) : 1 instance de `struct PpuTilePool` de `8192` tuiles (`PPU_TILEPOOL_OBJ_TILES`).
- **Fonctions clés :**
  - `PpuTilePool_Init` (`src/platform/ppu_tilepool.c:7`) : initialise les 4 pools BG et le pool OBJ via `PpuAlloc_Init`. Sous `BOTIS_DEBUG_TOOLS`, logue un message via `DebugLog` si un pool réinitialisé contenait encore des tuiles utilisées.
  - `PpuTilePool_GetBg` (`src/platform/ppu_tilepool.c:27`) : retourne `&sBgTilePools[bg]`, ou `NULL` si `bg >= PPU_TILEPOOL_BG_COUNT` (4).
  - `PpuTilePool_GetObj` (`src/platform/ppu_tilepool.c:35`) : retourne `&sObjTilePool`.
- **Interactions avec le reste du dépôt :**
  - S'appuie sur [`ppu_alloc.c`](ppu_alloc.c.md) (`PpuAlloc_Init`, `struct PpuTilePool`).
  - Appelé par `src/main.c:150`, `src/bg.c`, `src/window.c`, `src/menu.c`, `src/text_window.c`, `src/sprite.c` et [`sdl2.c`](sdl2.c.md) (`src/platform/sdl2.c:219-223` pour le HUD de debug).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
