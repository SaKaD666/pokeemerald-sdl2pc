# `tools/gbagfx/convert_png.c`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/convert_png.c`, `tools/gbagfx/convert_png.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` d'origine ; marqué `Modifié (fork)` dans [l'inventaire de l'audit](../../audit/inventaire-audit.md) par rapport à la référence de l'inventaire)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Couche d'entrée/sortie PNG de l'outil CLI `gbagfx` reposant sur `libpng`. Permet de lire des images PNG (niveaux de gris ou indexées par palette) vers `struct Image`, d'écrire des `struct Image` en PNG (avec palette et transparence `tRNS` sur l'index 0), et d'extraire la palette d'un PNG vers `struct Palette`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé uniquement par `tools/gbagfx/main.c` lors des conversions impliquant des fichiers `.png`.
- **Structures & état global :** Aucun état global. Manipule `struct Image` et `struct Palette` définis dans `tools/gbagfx/gfx.h`.
- **Fonctions clés :**
  - `PngReadOpen` (`convert_png.c:10`) : ouvre le fichier, vérifie la signature PNG (8 octets), initialise `png_structp`/`png_infop` et lit les métadonnées (`png_read_info`).
  - `ConvertBitDepth` (`convert_png.c:48`) : convertit les pixels entre profondeurs 1, 2, 4 et 8 bpp lorsque la profondeur du PNG diffère de `image->bitDepth`.
  - `ReadPng` (`convert_png.c:79`) : lit un PNG `GRAY` ou `PALETTE`, alloue `image->pixels`, lit les lignes et convertit la profondeur si nécessaire (sauf si un tilemap est présent).
  - `ReadPngPalette` (`convert_png.c:136`) : extrait le chunk `PLTE` d'un PNG indexé (max 256 couleurs).
  - `WritePng` (`convert_png.c:184`) : écrit l'en-tête `IHDR`, la palette `PLTE` et le chunk `tRNS` (index 0 transparent) si `image->hasPalette && image->hasTransparency`, puis écrit les pixels.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`gbagfx_main.c`](gbagfx_main.c.md).
  - Complète [`gfx.c`](gfx.c.md) qui gère les formats bruts GBA.

## 4. Défauts, bugs & risques techniques
- **Allocation non vérifiée (`tools/gbagfx/convert_png.c:53`, `ConvertBitDepth`) :** `calloc(destSize, 1)` n'est pas vérifié contre `NULL` avant d'écrire `*dest |= ...` à la ligne 66.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Visibilité (`tools/gbagfx/convert_png.c:166`, `SetPngPalette`) :** Fonction non `static` alors qu'elle n'est pas déclarée dans `convert_png.h` et n'est utilisée que localement dans `WritePng`.
- **Modulo au lieu de masque binaire (`tools/gbagfx/convert_png.c:65`, `ConvertBitDepth`) :** `% (1 << srcBitDepth)` et `% (1 << destBitDepth)` au lieu de masques `&`.
