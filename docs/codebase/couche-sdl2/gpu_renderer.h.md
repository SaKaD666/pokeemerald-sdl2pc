# `gpu_renderer.h`

## 1. Carte d'identité
- **Fichiers :** `include/platform/gpu_renderer.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (ajouté par le fork pour le renderer compute Vulkan ; `gUseGpuComputeRenderer` retiré ultérieurement lors de la suppression du renderer CPU)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit l'interface de données partagée entre le code C de capture d'état PPU (dans `src/platform/vulkan_video.c`) et le shader de rendu compute Vulkan (`src/platform/gba_render.comp`). Il décrit la structure `GpuScanlineState` alignée en `std430`, les drapeaux de vue (`GPU_VIEW_FLAG_*`), ainsi que les déclarations `extern` des buffers de snapshot par frame.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus uniquement par [`vulkan_video.c`](vulkan_video.c.md) (`src/platform/vulkan_video.c:11`). À chaque frame, `CaptureGpuScanlineState()` remplit `gGpuScanlineStates[DISPLAY_HEIGHT]` et `gGpuSnapshot*`, puis ces buffers sont copiés dans la mémoire mappée Vulkan avant le dispatch du compute shader.
- **Structures & état global :**
  - `struct GpuScanlineState` (`include/platform/gpu_renderer.h:16-48`) : 40 champs de 32 bits (`uint32_t` / `int32_t`, soit 160 octets) conçus pour correspondre exactement au layout `std430` du shader :
    - Contrôle & BGs : `dispcnt`, `bgcnt[4]`, `bghofs[4]`, `bgvoffs[4]`
    - Matrices affines BG2/BG3 : `bg2x`, `bg2y`, `bg2pa`, `bg2pb`, `bg2pc`, `bg2pd`, `bg3x`, `bg3y`, `bg3pa`, `bg3pb`, `bg3pc`, `bg3pd`
    - Fenêtres & Blending : `win0h`, `win0v`, `win1h`, `win1v`, `winin`, `winout`, `bldcnt`, `bldalpha`, `bldy`, `mosaic`
    - Rendu étendu fork : `backdropColor`, `viewFlags`, `glowEnabled`, `pad[2]`
  - Constantes `GPU_VIEW_FLAG_GBA_VIEW` (`1u << 0`), `GPU_VIEW_FLAG_GBA_ZOOM` (`1u << 1`), `GPU_VIEW_FLAG_WIDE_FIELD_UI` (`1u << 2`), `GPU_VIEW_FLAG_WEATHER_IDENTITY` (`1u << 3`).
  - Variables `extern` (`include/platform/gpu_renderer.h:50-56`) : `gGpuScanlineStates[180]`, `gGpuSnapshotVram[]`, `gGpuSnapshotPltt[]`, `gGpuSnapshotOam[]`, `gGpuSnapshotOamHandles[]`, `gGpuSnapshotOamMatrices[]`, `gGpuSnapshotValid`.
- **Interactions avec le reste du dépôt :**
  - Définitions et écritures dans [`vulkan_video.c`](vulkan_video.c.md) (`src/platform/vulkan_video.c:2985-2991`, `3118-3231`).
  - Consommation côté GPU par `src/platform/gba_render.comp`.

## 4. Défauts, bugs & risques techniques
- **Taille codée en dur vs macro (`include/platform/gpu_renderer.h:50`) :** `gGpuScanlineStates[180]` utilise la valeur magique `180` alors que sa définition dans `src/platform/vulkan_video.c:2985` utilise `DISPLAY_HEIGHT`. Si `DISPLAY_HEIGHT` changeait, il y aurait désynchronisation de taille entre la déclaration et la définition.

## 5. Oublis & parties incomplètes
- **Déclaration `extern` orpheline (`include/platform/gpu_renderer.h:51`) :** `extern uint8_t gGpuSnapshotVram[];` est déclaré mais n'est défini ni utilisé nulle part dans le dépôt (reliquat probable d'un snapshot VRAM complet remplacé par les buffers publiés/tuiles).

## 6. Code bizarre / à revoir
- **Déclarations `extern` sans taille (`include/platform/gpu_renderer.h:51-55`) :** Les tableaux `gGpuSnapshotPltt[]`, `gGpuSnapshotOam[]`, `gGpuSnapshotOamHandles[]` et `gGpuSnapshotOamMatrices[]` sont déclarés sans dimension explicite, empêchant l'utilisation de `sizeof()` côté appelant si un autre fichier venait à inclure ce header.
