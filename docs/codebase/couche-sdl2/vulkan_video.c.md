# `src/platform/vulkan_video.c` + `include/platform/vulkan_video.h`

## 1. Carte d'identité
- **Fichiers :** `src/platform/vulkan_video.c`, `include/platform/vulkan_video.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — Ajouté par le fork + modifié dans la branche `battle` (pipeline compute PPU `gba_render.comp`, pipeline fragment LCD-perfect `lcd_perfect.{vert,frag}` avec paramètres live `LcdShaderParams`, 12 SSBOs double-bufferisés, intégration `gfx.c`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Backend de rendu Vulkan du portage SDL2 (compilé sous `#ifdef PLATFORM_VULKAN`). Il remplace le rendu logiciel GBA par un **compute shader PPU** (`gba_render_spv`) qui lit l'état PPU/VRAM/OAM/Palettes/Atlas depuis 12 buffers de stockage (`SSBO`) double-bufferisés (`VULKAN_FRAMES_IN_FLIGHT = 2`), écrit dans `frameImage` (`DISPLAY_WIDTH x DISPLAY_HEIGHT` RGBA8), puis présente l'image à l'écran soit via le **shader LCD-perfect** (`lcdPipeline`), soit par blit `VK_FILTER_NEAREST` (`RecordFrameBlit`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `PlatformVulkan_Init(window)` appelé depuis `src/platform/sdl2.c:332` ([`sdl2.c`](sdl2.c.md)).
  - `PlatformVulkan_RenderFrame(pixels)` appelé à chaque frame depuis `src/platform/sdl2.c:656`.
  - `PlatformVulkan_Shutdown()` appelé à la fermeture depuis `src/platform/sdl2.c:741`.
  - `Video_SetShaderParams` / `Video_GetShaderParams` / `Video_ResetShaderParams` exposent les réglages du shader LCD.
- **Structures & état global :**
  - `sVulkan` (`struct VulkanVideo`) : instance, surface, device, swapchain, `frameImage`, 12 tableaux de `VkBuffer`/`VkDeviceMemory`/`void *` (mapping persistant) × 2 frames en vol, pipelines compute et LCD, sémaphores/fences.
  - `sLcdShaderParams` (`LcdShaderParams`) : paramètres poussés en *push constants* au fragment shader LCD.
- **Fonctions clés :**
  - `CreateFrameResources()` : alloue `frameImage` et les 12 × 2 SSBOs mappés.
  - `CreateComputePipeline()` : charge `gba_render_spv` et lie les 13 descripteurs (12 SSBOs + 1 `storageImage`).
  - `CreateLcdPerfectPipeline()` / `UpdateLcdTile2D()` : génère la texture de grille sous-pixel 4×4 ou 6×6 et configure le render pass LCD.
  - `PlatformVulkan_RenderFrame()` : attend la fence, acquiert l'image swapchain, copie les 12 buffers (`PLTT`, `OAM`, `gGpuScanlineStates`, `gFieldUiUpperTiles`, `FillGpuFieldSecBuffer`, `Gfx_GetPaletteFadeBuffer`, `Gfx_GetLayerBuffer`, `Gfx_GetAtlasBuffer`, `OAM handles/matrices`, `DayNight_FillGpuGlowData`, `GetPublishedBgTilemapPackedBanks`), dispatche le compute shader, appelle `Gfx_ResetArena(GFX_ARENA_FRAME)`, puis dessine le quad LCD ou blitte.
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/platform/sdl2.c` ([`sdl2.c`](sdl2.c.md)).
  - Consomme `src/platform/gfx.c` ([`gfx.c`](gfx.c.md)), `src/platform/dma.c` ([`dma.c`](dma.c.md)), `src/day_night.c`, `src/bg.c`, `src/sprite.c`.

## 4. Défauts, bugs & risques techniques
- **Fuite de `VkBuffer` / `VkDeviceMemory` sur chemin d'erreur :**
  - `CreateMappedBuffer` (`src/platform/vulkan_video.c:321-345`) ne détruit pas `*outBuffer` ni `*outMemory` si `FindMemoryType`, `vkAllocateMemory`, `vkBindBufferMemory` ou `vkMapMemory` échoue.
  - `UpdateLcdTile2D` (`src/platform/vulkan_video.c:862-875`) ne détruit pas `stagingBuf` si `FindMemoryType` ou `vkAllocateMemory` échoue.
- **Copie sans borne explicite de l'atlas (`src/platform/vulkan_video.c:1823-1826`) :** `memcpy(sVulkan.gpuGfxAtlasMapping[frameIdx], atlasSrc, atlasUpload)` suppose `atlasUpload <= GFX_ATLAS_BYTES` sans garde.

## 5. Oublis & parties incomplètes
- **Dirty tracking désactivé (`src/platform/vulkan_video.c:1786-1805`) :** `sPlttDirty[frameIdx]` et `sOamDirty[frameIdx]` sont forcés à `true` à chaque frame (commentaire `TODOMOMORY.md`).
- **Retour de `CreateLcdPerfectPipeline()` ignoré (`src/platform/vulkan_video.c:1630`) :** En cas d'échec partiel de création du pipeline LCD, les ressources déjà créées ne sont nettoyées qu'au `PlatformVulkan_Shutdown()`.

## 6. Code bizarre / à revoir
- **Fichier monolithique (3234 lignes) :** Mélange l'initialisation Vulkan, le calcul mathématique de la grille LCD (`BuildLcdTile2D`), la gestion des 12 SSBOs spécifiques au jeu et le readback debug (`VulkanVideo_ReadbackFrameRGBA8`).
