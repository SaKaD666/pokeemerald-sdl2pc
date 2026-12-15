# `gba_render.comp`

## 1. Carte d'identité
- **Fichiers :** `src/platform/gba_render.comp`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (ajouté par le fork ; compilé en SPIR-V via `glslangValidator` puis embarqué dans `embedded_gba_compute.h` par le `Makefile:530-533`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Shader compute GLSL (`#version 450`) qui implémente le rendu PPU matériel complet du jeu en `320×180` sur GPU via Vulkan. Il remplace l'ancien renderer CPU et produit directement l'image `rgba8` (`outImage`, binding 4) présentée ensuite par le pipeline `lcd_perfect`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Compilé en `gba_render.spv` au build, chargé dans [`vulkan_video.c`](vulkan_video.c.md) (`src/platform/vulkan_video.c:500-501`) et dispatché à chaque frame par `PlatformVulkan_RenderFrame()` avec des workgroups de `32×8` threads (`local_size_x = 32, local_size_y = 8`).
- **Structures & état global :**
  - **Bindings :** `PlttBuffer` (1), `OamBuffer` (2), `ScanlineBuffer` (`ScanlineState`, 3), `outImage` (4), `BankBuffer` (5), `FieldUiBuffer` (6), `FieldSecBuffer` (7), `OamHandleBuffer` (8), `OamMatrixBuffer` (9), `GlowBuffer` (10), `GfxPaletteFadeBuffer` (11), `GfxLayerBuffer` (13), `GfxAtlasBuffer` (14).
  - **Mémoire partagée (`shared`) :** `sPltt[512]` (cache palette), `sTileSpriteMask[4][8]` et `sPrioWordMask[4]` (culling OAM par priorité), `sTileObjWinMask[8]` et `sObjWinWordMask` (OBJ Window), `sTileGlowMask[2]` (lumières/glow par tuile), `sViewFlags`, `sWgMosaic`, `sWgBounds`.
- **Pipeline par workgroup (`main()`, `gba_render.comp:673-944`) :**
  1. Chargement coopératif de `pltt` dans `sPltt` et initialisation des masques `shared`.
  2. Culling des `GlowEntry` (`tid < min(glowCount, 64u)`) et des entrées OAM (`tid < 255u`) contre `sWgBounds`.
  3. Pour chaque pixel `(pos.x, pos.y)` dans `320×180` : mapping de vue (`GBA_VIEW`, `GBA_ZOOM`, ou `320×180`), calcul du masque de fenêtre (`ComputeWindowMask`), parcours des priorités `0..3` (sprites via `SampleSpritesAt` + BGs texte/affines via `SampleBgText`/`SampleBgAffine`), application du glow (`ApplyGlow`) et blending GBA (`BlendColors`), puis écriture dans `outImage`.
- **Interactions avec le reste du dépôt :**
  - Consomme `ScanlineState` défini côté C dans [`gpu_renderer.h`](gpu_renderer.h.md).
  - Alimenté en descripteurs et push constants par [`vulkan_video.c`](vulkan_video.c.md).

## 4. Défauts, bugs & risques techniques
- **OAM #255 ignoré lors du culling (`src/platform/gba_render.comp:734`) :** La boucle de culling utilise `if (tid < 255u)` alors que le workgroup fait 256 threads (`32×8`) et que le fork étend l'OAM à 256 entrées (`OAM_ENTRY_COUNT`). L'entrée OAM d'index `255` n'est jamais ajoutée aux masques `sTileSpriteMask`/`sTileObjWinMask`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Champs `pad0`/`pad1` détournés pour les fenêtres (`src/platform/gba_render.comp:36-37, 579, 581`) :** `ComputeWindowMask()` lit `scanlines[sy].pad0` et `scanlines[sy].pad1` (déclarés comme padding dans [`gpu_renderer.h`](gpu_renderer.h.md)) pour les bornes horizontales 16-bit de WIN0/WIN1, tandis que `win0h` et `win1h` ne sont jamais lus.
- **Code mort (`src/platform/gba_render.comp:80-88, 166-175, 215, 294`) :** `struct GfxSpriteInstance`, `ReadGfxLayerTileU8()` et `ReadPaletteU16()` ne sont jamais utilisés ; `screenBase` est calculé dans `SampleBgText()` et `SampleBgAffine()` sans être utilisé.
