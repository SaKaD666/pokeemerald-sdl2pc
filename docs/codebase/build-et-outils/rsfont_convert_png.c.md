# `tools/rsfont/convert_png.c`

## 1. Carte d'identité
- **Fichiers :** `tools/rsfont/convert_png.c`, `tools/rsfont/convert_png.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (code d'origine `pokeruby` / `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Couche d'entrée/sortie PNG basée sur `libpng` pour l'outil `rsfont`. Permet de lire un PNG (niveaux de gris ou palettisé, profondeur attendue 8 bits) dans une `struct Image` (`ReadPng`) et d'écrire une `struct Image` vers un fichier PNG (`WritePng`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `main()` dans [`tools/rsfont/main.c`](rsfont_main.c.md) selon le sens de conversion (`toPng`).
- **Structures & état global :** Aucun état global. Manipule `struct Image` et `struct Palette` (`tools/rsfont/gfx.h`).
- **Fonctions clés :**
  - `ReadPng(char *path, struct Image *image)` (`tools/rsfont/convert_png.c:10-83`) : vérifie la signature PNG, contrôle `bit_depth == image->bitDepth` et `color_type` (`PNG_COLOR_TYPE_GRAY` ou `PNG_COLOR_TYPE_PALETTE`), alloue `image->pixels` et lit l'image.
  - `SetPngPalette(...)` (`tools/rsfont/convert_png.c:85-101`) : convertit `struct Palette` en `png_color[]` et appelle `png_set_PLTE`.
  - `WritePng(char *path, struct Image *image)` (`tools/rsfont/convert_png.c:103-169`) : écrit l'en-tête IHDR, la palette/transparence éventuelle, puis les pixels via `png_write_image`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`tools/rsfont/main.c`](rsfont_main.c.md).
  - Dépend de `libpng` (`<png.h>`), `tools/rsfont/gfx.h` et `tools/rsfont/global.h` (`FATAL_ERROR`).

## 4. Défauts, bugs & risques techniques
- **Multiplication `int * int` sans contrôle (`tools/rsfont/convert_png.c:61`) :** `malloc(image->height * rowbytes)` pourrait déborder sur un PNG malformé de très grande taille (risque négligeable pour un outil de build).

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler.
