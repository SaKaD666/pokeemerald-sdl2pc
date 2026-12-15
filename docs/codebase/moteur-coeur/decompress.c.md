# `decompress.c`

## 1. Carte d'identité
- **Fichiers :** `src/decompress.c`, `include/decompress.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — remplacement de `gDecompressionBuffer` par `static sDecompressTmpBuf[0x4000]`, retour de `u16` (tile start) pour `LoadCompressedSpriteSheetOverrideBuffer` et `LoadCompressedSpriteSheetUsingHeap`, vérification `NULL` après `AllocZeroed()`, et retour `bool8` réel dans `LoadCompressedSpritePaletteUsingHeap`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les wrappers de décompression LZ77 (`LZDecompressWram`, `LZDecompressVram`) et les utilitaires de chargement de spritesheets, palettes de sprites et sprites Pokémon (y compris les cas spéciaux Zarbi, Spinda et Deoxys) vers les buffers temporaires ou le tas (`AllocZeroed`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé à la demande lors du chargement d'écrans, de menus, de combats ou d'animations (`LoadCompressedPalette`, `LoadCompressedSpriteSheet`, `HandleLoadSpecialPokePic`, etc.).
- **Structures & état global :**
  - `sDecompressTmpBuf[0x4000]` (`static EWRAM_DATA ALIGNED(4)`) : buffer temporaire de 16 Ko utilisé par `LoadCompressedSpriteSheet` et `LoadCompressedSpritePalette`.
- **Fonctions clés :**
  - `LZDecompressWram`, `LZDecompressVram` : délèguent à `LZ77UnCompWram` / `LZ77UnCompVram`.
  - `LoadCompressedSpriteSheet`, `LoadCompressedSpriteSheetOverrideBuffer`, `LoadCompressedSpriteSheetUsingHeap` : décompressent puis appellent `LoadSpriteSheet()` ([`sprite.c`](sprite.c.md)).
  - `LoadCompressedSpritePalette`, `LoadCompressedSpritePaletteOverrideBuffer`, `LoadCompressedSpritePaletteUsingHeap` : décompressent puis appellent `LoadSpritePalette()` ([`sprite.c`](sprite.c.md)).
  - `DecompressPicFromTable*`, `HandleLoadSpecialPokePic*`, `LoadSpecialPokePic*` : décompressent les sprites Pokémon depuis `gMonFrontPicTable` / `gMonBackPicTable`, gèrent les formes Zarbi (`GET_UNOWN_LETTER`), les taches Spinda (`DrawSpindaSpots`) et la duplication de tuiles Deoxys (`DuplicateDeoxysTiles`).
  - `GetDecompressedDataSize(const u32 *ptr)` : lit la taille décompressée sur 24 bits depuis l'en-tête LZ77.
- **Interactions avec le reste du dépôt :**
  - Appelle `LoadSpriteSheet` / `LoadSpritePalette` ([`sprite.c`](sprite.c.md)), `AllocZeroed` / `Free` ([`malloc.c`](malloc.c.md)), `DrawSpindaSpots` (`pokemon.c`), `LZ77UnCompWram` / `LZ77UnCompVram` (couche plateforme/BIOS).
  - Appelé par [`palette.c`](palette.c.md) (`LoadCompressedPalette` -> `LZDecompressWram`), les écrans, le combat et l'overworld.

## 4. Défauts, bugs & risques techniques
- **Symbole `extern` orphelin :** `include/decompress.h:6` déclare `extern u8 ALIGNED(4) gDecompressionBuffer[0x4000];`, mais `src/decompress.c:8` a remplacé `gDecompressionBuffer` par `static sDecompressTmpBuf[0x4000]` sans retirer la déclaration du header.
- **Arithmétique sur `void *` :** `DuplicateDeoxysTiles()` (`src/decompress.c:416`) effectue `pointer + MON_PIC_SIZE` sur un `void *` (extension GCC non standard en C strict).

## 5. Oublis & parties incomplètes
- **Code mort hérité :** `Unused_LZDecompressWramIndirect` (`src/decompress.c:115`) et `StitchObjectsOn8x8Canvas` (`src/decompress.c:120`, marqué `UNUSED`) ne sont jamais utilisés.

## 6. Code bizarre / à revoir
- **Duplication de fonctions :** `DecompressPicFromTable_2` (`src/decompress.c:313`), `LoadSpecialPokePic_2` (`src/decompress.c:322`) et `HandleLoadSpecialPokePic_2` (`src/decompress.c:352`) sont des copies exactes de `DecompressPicFromTable`, `LoadSpecialPokePic` et `HandleLoadSpecialPokePic` (héritage `pret`).
- **Lecture directe d'en-tête little-endian :** `LoadCompressedSpritePaletteUsingHeap()` (`src/decompress.c:301`) utilise `src->data[0] >> 8` au lieu de `GetDecompressedDataSize(src->data)` utilisé dans `LoadCompressedSpriteSheetUsingHeap()` (`src/decompress.c:281`).
