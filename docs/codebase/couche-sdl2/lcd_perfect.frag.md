# `lcd_perfect.frag`

## 1. Carte d'identité
- **Fichiers :** `src/platform/lcd_perfect.frag`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (ajouté par le fork pour le pipeline de présentation Vulkan `lcd_perfect`, avec paramètres ajustables en jeu)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fragment shader GLSL (`#version 450`) du pipeline de présentation Vulkan `lcd_perfect`. Il applique la grille sous-pixel LCD (`uTile`) et la correction colorimétrique configurable (`uParams`) sur la texture `320×180` (`uTex`) produite par [`gba_render.comp`](gba_render.comp.md).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Compilé en `lcd_perfect_frag.spv` puis embarqué dans `embedded_lcd_perfect.h` (`Makefile:535-539`), chargé dans [`vulkan_video.c`](vulkan_video.c.md) (`src/platform/vulkan_video.c:1125-1126`) et exécuté lors du render pass de présentation.
- **Structures & état global :**
  - Entrée `layout(location = 0) in vec2 vTileCoord` depuis [`lcd_perfect.vert`](lcd_perfect.vert.md).
  - Samplers : `uTex` (binding 0, image `320×180` lue via `texelFetch` pour un rendu pixel-perfect) et `uTile` (binding 1, texture 2D `REPEAT` du masque LCD).
  - Push constants `ShaderParams uParams` (`lcdStrength`, `brightness`, `contrast`, `saturation`, `gamma`, `warmth`).
- **Interactions avec le reste du dépôt :**
  - Alimenté par [`lcd_perfect.vert`](lcd_perfect.vert.md) et [`vulkan_video.c`](vulkan_video.c.md) (qui met à jour `ShaderParams` depuis les options de `SaveBlock2`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
