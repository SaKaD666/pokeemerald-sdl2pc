# `image_processing_effects.c`

## 1. Carte d'identité
- **Fichiers :** `src/image_processing_effects.c`, `include/image_processing_effects.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Applique des effets de traitement d'image (pointillisme, flou, contour noir, inversion, niveaux de gris, effet fusain) et la quantification de palettes/tuiles 4bpp GBA pour les tableaux de Concours (Musée de Nénucrique).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `src/contest_painting.c:658` (`ApplyImageProcessingEffects(&gImageProcessingContext)`), ainsi que `ApplyImageProcessingQuantization()` et `ConvertImageProcessingToGBA()`.
- **Structures & état global :**
  - `struct ImageProcessingContext` (`include/image_processing_effects.h:30-47`) : contexte d'entrée (effet, pixels canvas 15-bit RGB, palette, bornes `columnStart/End`, `rowStart/End`, dimensions, `personality`).
  - Variables globales `COMMON_DATA` (`src/image_processing_effects.c:7-16`) : `gCanvasPixels`, `gCanvasPalette`, dimensions et bornes courantes.
- **Fonctions clés :**
  - `ApplyImageProcessingEffects()` (`src/image_processing_effects.c:58+`) : dispatch sur `context->effect` (`IMAGE_EFFECT_*`).
  - `ApplyImageProcessingQuantization()` : quantifie les couleurs vers la palette cible (`QUANTIZE_EFFECT_*`).
  - `ConvertImageProcessingToGBA()` : convertit le canvas en tuiles 4bpp GBA.
- **Interactions avec le reste du dépôt :** Appelé par `contest_painting.c`.

## 4. Défauts, bugs & risques techniques
- **Fallthrough dans `ApplyImageProcessingEffects` (`src/image_processing_effects.c:81-87`) :** Le `case IMAGE_EFFECT_INVERT_BLACK_WHITE:` ne possède pas de `break;` et enchaîne dans `case IMAGE_EFFECT_INVERT:`, appelant `ApplyImageEffect_Invert()` une seconde fois (bug d'origine Game Freak / `pret`).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Padding de struct conservé (`include/image_processing_effects.h:35`) :** `u8 fillerC[0x4];` dans `struct ImageProcessingContext`, vestige de la décompilation `pret`.
