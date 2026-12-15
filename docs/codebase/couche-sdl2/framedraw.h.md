# `framedraw.h`

## 1. Carte d'identité
- **Fichiers :** `include/platform/framedraw.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — Ajouté par le fork (`#ifdef PLATFORM_SDL2` retiré ensuite, puis ajout de `SetFrameViewGbaZoom`, `IsFrameViewGbaSize`, `LcdShaderParams` et `Video_*ShaderParams`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header d'interface entre le code du jeu / la boucle SDL2 et le backend de rendu Vulkan (`src/platform/vulkan_video.c`). Il expose le point d'entrée de présentation d'image (`DrawFrame`), le basculement entre la résolution native GBA (240×160) et le mode widescreen, ainsi que le contrôle en temps réel des paramètres du shader LCD.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `DrawFrame(uint16_t *pixels)` est appelé à chaque frame par `src/platform/sdl2.c` (`sdl2.c:1182`) et implémenté dans `src/platform/vulkan_video.c:3168`.
  - `SetFrameViewToGbaSize`, `SetFrameViewGbaZoom` et `IsFrameViewGbaSize` sont implémentés dans `src/platform/vulkan_video.c:2576-2588` et appelés par `src/platform/sdl2.c:560` ainsi que par une quarantaine d'écrans du jeu (`overworld.c`, `title_screen.c`, `option_menu.c`, `pokedex.c`, etc.).
  - `Video_SetShaderParams`, `Video_GetShaderParams` et `Video_ResetShaderParams` sont implémentés dans `src/platform/vulkan_video.c:36-48` ; `Video_SetShaderParams` est appelé depuis `src/option_menu.c:313`.
- **Structures & état global :**
  - `LcdShaderParams` (6 `float`) : `lcdStrength`, `brightness`, `contrast`, `saturation`, `gamma`, `warmth`.
- **Fonctions clés :**
  - `DrawFrame(uint16_t *pixels)` : envoie le framebuffer 16 bits au pipeline Vulkan.
  - `SetFrameViewToGbaSize(bool8 enabled)` / `SetFrameViewGbaZoom(bool8 enabled)` / `IsFrameViewGbaSize(void)` : gèrent le mode d'affichage GBA vs widescreen.
  - `Video_SetShaderParams` / `Video_GetShaderParams` / `Video_ResetShaderParams` : lisent, appliquent ou réinitialisent les paramètres du shader LCD.
- **Interactions avec le reste du dépôt :**
  - Implémentation : [`vulkan_video.c`](vulkan_video.c.md)
  - Appelant principal : [`sdl2.c`](sdl2.c.md)

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
