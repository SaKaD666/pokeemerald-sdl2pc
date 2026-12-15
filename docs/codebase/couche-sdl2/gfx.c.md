# `src/platform/gfx.c` + `include/platform/gfx.h`

## 1. Carte d'identité
- **Fichiers :** `src/platform/gfx.c`, `include/platform/gfx.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — Ajouté par le fork + modifié dans la branche `battle` (système d'atlas GPU 8 Mo, handles générationnels pour tilesheets/tilemaps/palettes, modes `GFX_MODE_LEGACY`/`GFX_MODE_MODERN`, pont vers `vulkan_video.c` et `bg.c`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Couche d'abstraction graphique moderne du portage SDL2/Vulkan. Elle gère un **atlas mémoire unifié de 8 Mio** (`GFX_ATLAS_BYTES`) découpé par un allocateur à liste libre (`AtlasAlloc`/`AtlasFree`), ainsi que des tables de slots à handles générationnels (16 bits d'index + 16 bits de génération) pour les `TileSheet`, `Tilemap`, `Palette`, `Layer` (4 couches BG) et `SpriteInstance` (jusqu'à 512 sprites par frame). Elle fournit les buffers uploadés chaque frame vers le backend Vulkan (`vulkan_video.c`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Initialisé une fois au démarrage dans `src/main.c:151` via `Gfx_Init()`.
  - `Gfx_ResetArena(GFX_ARENA_FRAME)` est appelé à chaque fin de frame dans `src/platform/vulkan_video.c:1893` (remet `sSpriteCount = 0`).
  - `Gfx_ResetArena(GFX_ARENA_SCENE)` et `Gfx_ResetLayers()` sont appelés lors des transitions d'écrans (avec `Bg_ResetDynamicResources()` dans `src/bg.c`).
  - `Gfx_GetLayerBuffer()`, `Gfx_GetSpriteBuffer()`, `Gfx_GetAtlasBuffer()` et `Gfx_GetPaletteFadeBuffer()` sont consommés à chaque frame par `vulkan_video.c`.
- **Structures & état global :**
  - `sAtlasBuffer` (`u8 *`, 8 Mio alloués par `calloc(1, GFX_ATLAS_BYTES)` dans `Gfx_Init()`).
  - `sFreeBlocks[]` : liste libre de blocs alignés sur 32 octets (`GFX_ATLAS_ALIGN`), fusionnant les blocs adjacents à la libération.
  - `sSheets[1024]`, `sPalettes[128]`, `sPaletteFades[128]`, `sTilemaps[128]`, `sLayers[4]`, `sSprites[512]`.
  - `sLegacyVramSheet` (tilesheet persistant de 0 octet) et `sLegacyPalettes[64]` réservés dans `Gfx_Init()`.
- **Fonctions clés :**
  - `Gfx_CreateTileSheet` / `Gfx_DestroyTileSheet` / `Gfx_UpdateTiles` / `Gfx_UpdateTileSheet` : gestion des tilesheets 4bpp/8bpp dans l'atlas.
  - `Gfx_CreateTilemap` / `Gfx_CreateTilemapBytes` / `Gfx_DestroyTilemap` / `Gfx_UpdateTilemap` : gestion des tilemaps dans l'atlas.
  - `Gfx_AcquirePalette` / `Gfx_ReleasePalette` / `Gfx_SetPaletteFade` : gestion par comptage de références (`refCount`) et tag.
  - `Gfx_GetLayerBuffer` : synchronise `hofs`/`vofs`/`enabled` depuis les registres GPU (`GetGpuReg`) pour les couches ayant un tileset valide, et prépare le buffer GPU des 4 couches.
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/main.c`, `src/bg.c`, `src/platform/vulkan_video.c`, `src/platform/sdl2.c` ([`sdl2.c`](sdl2.c.md)).
  - Dépend de `gpu_regs.h` (`GetGpuReg`), `palette.h` (`gPlttBufferFaded`, `gPaletteFade`), `platform/debug_tools.h` (`DebugLog`).
  - Note : `include/platform/gfx.h:89-90` déclare `Bg_ResetDynamicResources()` et `Bg_GetCharSheetPtr()`, qui sont implémentées dans `src/bg.c` (et non dans `gfx.c`).

## 4. Défauts, bugs & risques techniques
- **`Gfx_IsLayerModern` court-circuitée (`src/platform/gfx.c:661-666`) :** La fonction commence par `return FALSE;` inconditionnel avant même de tester `Gfx_GetTilemapPtr` / `Gfx_GetSheetPtr`, rendant le code suivant mort et forçant `src/bg.c:1403` à toujours considérer les couches comme non-modernes.
- **Absence de vérification `sAtlasBuffer == NULL` et `GFX_HANDLE_INVALID` :**
  - `Gfx_UpdateTilemap` (`src/platform/gfx.c:544-560`) ne vérifie ni `tilemap == GFX_HANDLE_INVALID` ni `sAtlasBuffer == NULL` avant `memcpy(sAtlasBuffer + ...)`.
  - `Gfx_GetSheetPtr` (`src/platform/gfx.c:580-587`) et `Gfx_GetTilemapPtr` (`src/platform/gfx.c:589-596`) retournent `sAtlasBuffer + offset` même si `sAtlasBuffer == NULL` (arithmétique de pointeur sur `NULL`, comportement indéfini).
- **Wrap de génération à 0 dans `Gfx_ReleasePalette` (`src/platform/gfx.c:386`) :** Utilise `sPalettes[idx].gen++` au lieu de `NextGen(sPalettes[idx].gen)`, permettant à `gen` de passer à `0` après 65535 cycles.
- **Crash brutal sur OOM (`src/platform/gfx.c:128`) :** `AtlasAlloc` fait `assert(0 && "AtlasAlloc out of memory")` en debug ; en release, retourne `0xFFFFFFFFu` (géré par les appelants).
- **Fuite mémoire à la fermeture :** `sAtlasBuffer` alloué par `calloc` dans `Gfx_Init()` (`src/platform/gfx.c:222`) n'a pas de fonction `Gfx_Shutdown()` pour être libéré.

## 5. Oublis & parties incomplètes
- **`Gfx_AcquirePalette` ignore les couleurs (`src/platform/gfx.c:339-342`) :** Le paramètre `const u16 *colors` est explicitement ignoré (`(void)colors;`), la palette acquise ne stocke aucune donnée de couleur côté `gfx.c`.
- **`Gfx_GetFadedColor` et `Gfx_IsFadeActive` (`src/platform/gfx.c:497-508`) :** Lisent encore directement les globales legacy `gPlttBufferFaded` et `gPaletteFade.active` au lieu de `sPaletteFades`.

## 6. Code bizarre / à revoir
- **Bloc `#ifdef BOTIS_DEBUG_TOOLS` vide d'effet (`src/platform/gfx.c:630-640`) :** Met à jour `sLoggedStaleTs` et `sLoggedStaleTm` sans jamais rien logger (vestige d'un nettoyage de logs).
- **Double déclaration dans les headers :** `Bg_ResetDynamicResources` et `Bg_GetCharSheetPtr` sont déclarées dans `include/platform/gfx.h:89-90` alors qu'elles appartiennent à `src/bg.c` et sont déjà déclarées dans `include/bg.h:125-126`.
