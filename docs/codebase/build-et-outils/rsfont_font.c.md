# `tools/rsfont/font.c`

## 1. Carte d'identité
- **Fichiers :** `tools/rsfont/font.c`, `tools/rsfont/font.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (code d'origine `pokeruby` / `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Module de conversion des polices de caractères GBA (`1bpp` et `4bpp`) pour l'outil `rsfont`. Il encode une image indexée (largeur fixe 128 px, 16 glyphes par ligne) vers le format de tuiles GBA (`WriteFont`) et décode les tuiles GBA vers une `struct Image` (`ReadFont`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé uniquement par `main()` dans [`tools/rsfont/main.c`](rsfont_main.c.md).
- **Structures & état global :**
  - `gFontPalette[][3]` (`tools/rsfont/font.c:30-35`) : palette 3 couleurs par défaut (blanc, gris foncé, gris clair) appliquée lors du décodage vers PNG (`SetFontPalette`).
  - Manipule `struct Image` (`tools/rsfont/gfx.h:40-48`).
- **Fonctions clés :**
  - `ReadFont` / `WriteFont` (`tools/rsfont/font.c:397-455`) : orchestrent la lecture/écriture fichier (`ReadWholeFile`, `WriteWholeFile`), le calcul de taille attendue (`CalcFileSize`) et la conversion 1bpp/4bpp.
  - `ConvertFromTiles1Bpp` / `ConvertToTiles1Bpp` (`tools/rsfont/font.c:37-163`) : conversion 1 bit/pixel pour `layout` 0 (8×8) et 1 (8×16, 2 tuiles consécutives).
  - `ConvertFromTiles4Bpp` / `ConvertToTiles4Bpp` (`tools/rsfont/font.c:165-356`) : conversion 4 bits/pixel pour `layout` 0, 1 et 2 (8×16 avec tuile haute et tuile basse espacées de 512 octets par ligne de 16 glyphes).
  - `CalcFileSize` (`tools/rsfont/font.c:374-395`) : calcule la taille exacte du fichier binaire de police selon `numGlyphs`, `bpp` et `layout`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`tools/rsfont/main.c`](rsfont_main.c.md).
  - Dépend de `tools/rsfont/util.h` (`ReadWholeFile`, `WriteWholeFile`), `tools/rsfont/gfx.h` et `tools/rsfont/global.h` (`FATAL_ERROR`).

## 4. Défauts, bugs & risques techniques
- **Comportement indéfini sur décalage 24 bits (`tools/rsfont/font.c:180,214,232`) :** `(src[offset + 3] << 24)` effectue un décalage à gauche sur un `int` signé (promotion de `unsigned char`). Si le bit de poids fort est à 1 (`>= 0x80`), c'est un comportement indéfini en C (même si toléré par la plupart des compilateurs).
- **Aucune garde sur `numGlyphs <= 0` (`tools/rsfont/font.c:374-416,440-445`) :** Si `main.c` transmet `numGlyphs <= 0`, `CalcFileSize` et `numRows * rowHeight` produisent `0` ou des valeurs négatives passées à `calloc`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Duplication de boucles (`tools/rsfont/font.c:59-85,119-160,212-246,305-353`) :** Les boucles de traitement de la tuile haute (`tile1Offset`) et de la tuile basse (`tile2Offset`) sont copiées-collées dans chacune des 4 fonctions de conversion.
