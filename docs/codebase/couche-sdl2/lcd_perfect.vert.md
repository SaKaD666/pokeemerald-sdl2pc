# `lcd_perfect.vert`

## 1. Carte d'identité
- **Fichiers :** `src/platform/lcd_perfect.vert`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (ajouté par le fork pour le pipeline de présentation Vulkan `lcd_perfect`, remplaçant `librashader`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Vertex shader GLSL (`#version 450`) du pipeline de présentation Vulkan `lcd_perfect`. Il génère un triangle plein écran sans vertex buffer (via `gl_VertexIndex`) et transmet au fragment shader `lcd_perfect.frag` les coordonnées en espace texels `320×180` (`vTileCoord`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Compilé en `lcd_perfect_vert.spv` puis embarqué dans `embedded_lcd_perfect.h` (`Makefile:535-539`), chargé dans [`vulkan_video.c`](vulkan_video.c.md) (`src/platform/vulkan_video.c:1120-1121`) et exécuté lors du render pass de présentation (`vkCmdDraw(..., 3, 1, 0, 0)`).
- **Structures & état global :**
  - Sortie `layout(location = 0) out vec2 vTileCoord` : `pos * vec2(320.0, 180.0)`.
  - `gl_Position` : `vec4(pos * 2.0 - 1.0, 0.0, 1.0)` couvrant `[-1, 1]²` (triangle plein écran pour `gl_VertexIndex` ∈ `{0, 1, 2}`).
- **Interactions avec le reste du dépôt :**
  - Chargé par [`vulkan_video.c`](vulkan_video.c.md).
  - Alimente `src/platform/lcd_perfect.frag`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
