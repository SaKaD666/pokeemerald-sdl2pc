# `util.c`

## 1. Carte d'identité
- **Fichiers :** `src/util.c`, `include/util.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`INCGFX_U8` pour `gMiscBlank_Gfx`, extraction de `BlendRgbColor`, ajout de `RecordFieldPaletteBlend` dans `BlendPalette`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Boîte à outils utilitaire du moteur cœur regroupant des fonctions transverses : table de masques binaires (`gBitTable`), création de sprites invisibles, sérialisation 32 bits en deux demi-mots, calcul de CRC16 et sommes de contrôle, manipulation de tuiles de sprites 4bpp, configuration affine de BG et mélange de palettes RGB555 (`BlendPalette` / `BlendRgbColor`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fonctions appelées à la demande par de nombreux sous-systèmes (sauvegarde, météo/fondu d'écran, animations, menus, sprites).
- **Structures & état global :**
  - `gBitTable[32]` (`src/util.c:8-42`) : table constante des puissances de 2 (`1 << 0` à `1 << 31`).
  - `sCrc16Table[256]` (`src/util.c:82-116`) : table de lookup CRC-16/CCITT (polynôme `0x8408`).
  - `gMiscBlank_Gfx[]` (`src/util.c:118`) : asset 4bpp migré vers `INCGFX_U8("graphics/interface/blank.png", ".4bpp")` (marqué `// unused in Emerald` dans `include/util.h:6`).
- **Fonctions clés :**
  - `CreateInvisibleSpriteWithCallback` (`src/util.c:120-126`) : crée un sprite invisible hors écran (`DISPLAY_WIDTH + 8`, `DISPLAY_HEIGHT + 8`) avec un callback donné.
  - `StoreWordInTwoHalfwords` / `LoadWordFromTwoHalfwords` (`src/util.c:128-137`) : stocke/recharge un `u32` dans deux `u16` (utile pour `Task.data[]` ou `Sprite.data[]`).
  - `DoBgAffineSet` (`src/util.c:150-156`) : prépare `struct BgAffineSrcData` et appelle le syscall/helper `BgAffineSet`.
  - `CopySpriteTiles` (`src/util.c:158-207`) : copie et retourne (xflip/yflip) des tuiles 4bpp depuis un tilemap vers un buffer de sortie.
  - `CountTrailingZeroBits` (`src/util.c:209-221`) : compte les zéros de poids faible d'un `u32`.
  - `CalcCRC16` / `CalcCRC16WithTable` / `CalcByteArraySum` (`src/util.c:223-263`) : sommes de contrôle.
  - `BlendRgbColor` / `BlendPalette` (`src/util.c:265-286`) : mélange linéaire RGB555 (`coeff` sur 4 bits, `>> 4`) sur `gPlttBufferUnfaded` → `gPlttBufferFaded`, puis notifie `RecordFieldPaletteBlend` (ajout du fork).
- **Interactions avec le reste du dépôt :** Utilise `sprite.h` (`CreateSprite`, `gSprites`), `palette.h` (`gPlttBufferUnfaded`, `gPlttBufferFaded`), `field_weather.h` (`RecordFieldPaletteBlend`).

## 4. Défauts, bugs & risques techniques
- **Boucle infinie potentielle dans `CalcCRC16` et `CalcCRC16WithTable` (`src/util.c:225-228,244-248`) :** Le compteur de boucle `i` est typé `u16` alors que `length` est `s32` / `u32`. Si `length >= 65536`, `i` déborde à `0` et la boucle ne se termine jamais.
- **Comportement indéfini en C dans `LoadWordFromTwoHalfwords` (`src/util.c:136`) :** `(s16)h[1] << 16` effectue un décalage à gauche sur un entier signé potentiellement négatif (si `h[1] >= 0x8000`), ce qui est un *undefined behavior* en C99/C11.
- **Absence de vérification de bornes dans `BlendPalette` (`src/util.c:280-284`) :** Aucun contrôle que `palOffset + numEntries` reste dans les limites de `gPlttBufferFaded` / `gPlttBufferUnfaded`.
- **Absence de vérification de bornes dans `CopySpriteTiles` (`src/util.c:163-164`) :** `sSpriteDimensions[shape][size]` suppose `shape < 3` et `size < 4` sans garde.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `gMiscBlank_Gfx` (`src/util.c:118`, `include/util.h:6`) est conservé bien qu'annoté `// unused in Emerald`.
