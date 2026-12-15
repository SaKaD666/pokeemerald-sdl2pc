# `blit.c`

## 1. Carte d'identité
- **Fichiers :** `src/blit.c`, `include/blit.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (déplacé de `gflib/` vers `src/`/`include/` lors du commit `52c2728ff`, sans modification fonctionnelle SDL2)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les primitives bas niveau de copie (blitting) et de remplissage de rectangles sur des surfaces `struct Bitmap` organisées au format **tuiles GBA 8×8 pixels** en mémoire RAM (4 bpp : 32 octets/tuile ; 8 bpp : 64 octets/tuile). Ces fonctions servent à dessiner les glyphes de texte, les cadres et les fenêtres avant leur transfert vers la VRAM.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé à la demande par le gestionnaire de fenêtres (`src/window.c`) et le moteur de texte (`src/text.c`) lors du rendu de texte, du remplissage de fenêtres ou de la copie de bitmaps.
- **Structures & état global :**
  - `struct Bitmap` (`include/blit.h:4-9`) : contient `u8 *pixels`, `u32 width:16`, `u32 height:16`.
  - Aucun état global ; toutes les opérations agissent directement sur les buffers `pixels` passés en paramètre.
- **Fonctions clés :**
  - `BlitBitmapRect4BitWithoutColorKey` (`src/blit.c:4-7`) : wrapper appelant `BlitBitmapRect4Bit` avec `colorKey = 0xFF` (pas de transparence).
  - `BlitBitmapRect4Bit` (`src/blit.c:9-71`) : copie un rectangle d'un `Bitmap` 4bpp vers un `Bitmap` 4bpp avec gestion optionnelle d'une couleur transparente (`colorKey != 0xFF`).
  - `FillBitmapRect4Bit` (`src/blit.c:73-104`) : remplit un rectangle d'un `Bitmap` 4bpp avec un index de couleur 4 bits (`fillValue`).
  - `BlitBitmapRect4BitTo8Bit` (`src/blit.c:106-182`) : convertit et copie un rectangle 4bpp vers une surface 8bpp en appliquant un décalage de palette (`paletteOffset << 4`) et une `colorKey` optionnelle.
  - `FillBitmapRect8Bit` (`src/blit.c:184-209`) : remplit un rectangle d'un `Bitmap` 8bpp avec un octet `fillValue`.
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/window.c` (`BlitBitmapRect4Bit`, `FillBitmapRect4Bit`, `BlitBitmapRect4BitTo8Bit`, `FillBitmapRect8Bit`) et `src/text.c` (`FillBitmapRect4Bit`).

## 4. Défauts, bugs & risques techniques
- **Comportement indéfini (UB) sur décalages signés :**
  - `src/blit.c:42, 43, 58, 59, 97, 139, 142, 149, 166, 172, 175, 205` : l'expression `((u32)(loopY << 0x1d) >> 0x1B)` (et `>> 0x1a`) décale à gauche un `s32` de 29 bits, ce qui déborde dans le bit de signe dès que `loopY & 4 != 0` (UB en C99/C11).
  - `src/blit.c:119-120` : `((u32)(paletteOffset << 0x1C) >> 0x18)` et `((u32)(colorKey << 0x1C) >> 0x18)` décalent un `u8` promu en `int` signé de 28 bits (UB dès que la valeur `>= 8`).
- **Calcul erroné du stride en tuiles pour les largeurs non multiples de 8 :**
  - `src/blit.c:33-34, 89, 132-133, 199` : `(width + (width & 7)) >> 3` donne `1` au lieu de `2` pour `width = 10` (ou `12`), contrairement à `(width + 7) >> 3`. Sans impact tant que les `Bitmap` ont une largeur multiple de 8, mais risqué si un appelant passe une largeur arbitraire.
- **Absence de clipping sur la source :**
  - `src/blit.c:23-31` et `122-130` : `BlitBitmapRect4Bit` et `BlitBitmapRect4BitTo8Bit` bornent `xEnd`/`yEnd` par rapport à `dst->width`/`dst->height`, mais ne vérifient pas que `srcX + width <= src->width` ni `srcY + height <= src->height`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Idiomes de décompilation `agbcc` :** `((u32)(loopY << 0x1d) >> 0x1B)` au lieu de `((loopY & 7) << 2)`, et `(loopX << 0x1F) != 0` (`src/blit.c:98`) au lieu de `(loopX & 1) != 0`.
- **Duplication de code :** `BlitBitmapRect4Bit` (`src/blit.c:36-70`) et `BlitBitmapRect4BitTo8Bit` (`src/blit.c:135-181`) dupliquent leurs boucles complètes entre le cas `colorKey == 0xFF` et le cas avec transparence.
