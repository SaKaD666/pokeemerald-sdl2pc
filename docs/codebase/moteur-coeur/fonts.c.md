# `fonts.c`

## 1. Carte d'identité
- **Fichiers :** `src/fonts.c`, `include/fonts.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (converti depuis `fonts.s` en C, puis migré vers `INCGFX_U16`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Contient les données binaires des polices de caractères (glyphes 2bpp générés via `INCGFX_U16` avec extension `.latfont` / `.jpnfont` et tables de largeurs en pixels) utilisées par `text.c` pour le rendu de tout le texte du jeu.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Données constantes en lecture seule (`const`, `ALIGNED(4)`), consultées à la demande par `DecompressGlyph_*` et `GetGlyphWidth_*` dans [text.c](text.c.md).
- **Structures & état global :**
  - `gFontSmallNarrowLatinGlyphs` / `gFontSmallNarrowLatinGlyphWidths` (`src/fonts.c:3-37`)
  - `gFontSmallLatinGlyphs` / `gFontSmallLatinGlyphWidths` (`src/fonts.c:39-73`)
  - `gFontNarrowLatinGlyphs` / `gFontNarrowLatinGlyphWidths` (`src/fonts.c:75+`)
  - `gFontNormalLatinGlyphs` / `gFontNormalLatinGlyphWidths`, `gFontShortLatinGlyphs` / `gFontShortLatinGlyphWidths`
  - `gFontNormalJapaneseGlyphs`, `gFontSmallJapaneseGlyphs`, `gFontShortJapaneseGlyphs` / `gFontShortJapaneseGlyphWidths`
- **Fonctions clés :** Aucune fonction (fichier de données pures).
- **Interactions avec le reste du dépôt :** Exclusivement consommé par [text.c](text.c.md) via `include/fonts.h`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
