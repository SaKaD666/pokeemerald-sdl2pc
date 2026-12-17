# `tools/gbagfx/font.c`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/font.c`, `tools/gbagfx/font.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` d'origine ; marqué `Modifié (fork)` dans [l'inventaire de l'audit](../../audit/inventaire-audit.md) par rapport à la référence de l'inventaire)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Convertisseur de polices de caractères GBA 2 bpp (`.latfont`, `.hwjpnfont`, `.fwjpnfont`) pour l'outil CLI `gbagfx`. Permet de convertir les fichiers binaires de polices en `struct Image` (avec une palette 4 couleurs fixe) pour les exporter en PNG, et inversement de réimporter des PNG édités vers les formats binaires GBA lors du build.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `tools/gbagfx/main.c` lors des conversions impliquant `.latfont`, `.hwjpnfont` ou `.fwjpnfont`.
- **Structures & état global :** `gFontPalette[4][3]` (`font.c:12`) définit la palette 2 bpp fixe (fond bleu saturé, texte gris foncé, ombre gris clair, boîte blanche).
- **Fonctions clés :**
  - `ReadLatinFont` / `WriteLatinFont` (`font.c:176`, `203`) : polices latines 16×16 px (4 tuiles/glyphe, largeur image 256 px, 16 glyphes/ligne).
  - `ReadHalfwidthJapaneseFont` / `WriteHalfwidthJapaneseFont` (`font.c:225`, `257`) : polices japonaises demi-chasse 8×16 px (2 tuiles/glyphe, largeur image 128 px).
  - `ReadFullwidthJapaneseFont` / `WriteFullwidthJapaneseFont` (`font.c:279`, `306`) : polices japonaises pleine chasse 16×16 px (4 tuiles/glyphe, largeur image 256 px).
  - `SetFontPalette` (`font.c:161`) : applique `gFontPalette` à `image->palette` sans transparence.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`gbagfx_main.c`](gbagfx_main.c.md).
  - Utilise `ReadWholeFile`, `WriteWholeFile` (`tools/gbagfx/util.h`) et `FATAL_ERROR` (`tools/gbagfx/global.h`).

## 4. Défauts, bugs & risques techniques
- **Profondeur de bits non vérifiée (`tools/gbagfx/font.c:203, 257, 306`, `Write*Font`) :** Aucune vérification que `image->bitDepth == 2` avant de lire `image->pixels` au format 2 bpp.
- **Modulo taille fichier absent (`tools/gbagfx/font.c:181, 284`, `ReadLatinFont` / `ReadFullwidthJapaneseFont`) :** Contrairement à `ReadHalfwidthJapaneseFont:232`, ne vérifie pas `fileSize % 64 == 0`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Visibilité (`tools/gbagfx/font.c:12`, `gFontPalette`) :** Tableau global non `static` et non `const` alors qu'il n'est utilisé que dans `SetFontPalette`.
