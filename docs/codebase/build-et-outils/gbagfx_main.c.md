# `tools/gbagfx/main.c`

## 1. Carte d'identité
- **Fichier :** `tools/gbagfx/main.c`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — correctifs issus de `pret/pokeemerald` (sécurité lecture hors bornes `#2162`, support `-plain`, `-num_tiles`, tilemaps)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Point d'entrée CLI de `gbagfx`, l'outil de build qui convertit les assets graphiques (`.png` ↔ `.1bpp`/`.4bpp`/`.8bpp`), palettes (`.png`/`.pal` ↔ `.gbapal`), polices (`.latfont`, `.hwjpnfont`, `.fwjpnfont`) et compressions GBA (`lz`, `rl`, `huff`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `make` via `graphics_file_rules.mk` lors de la génération des ressources graphiques.
- **Structures & état global :**
  - `struct CommandHandler` (`tools/gbagfx/main.c:17-22`) : table de dispatch `{ inputFileExtension, outputFileExtension, function }` définie dans `main()` (`tools/gbagfx/main.c:599-624`).
  - `struct GbaToPngOptions` / `struct PngToGbaOptions` (définies dans `tools/gbagfx/options.h`).
- **Fonctions clés :**
  - `main()` (`tools/gbagfx/main.c:592-680`) : résout les extensions d'entrée/sortie, reconstruit `outputPath` si seule l'extension de sortie est fournie (ex. `.png`), puis dispatche vers le handler correspondant.
  - `HandleGbaToPngCommand` / `HandlePngToGbaCommand` (`tools/gbagfx/main.c:94-290`) : parsent les options CLI (`-palette`, `-object`, `-width`, `-mwidth`, `-mheight`, `-tilemap`, `-affine`, `-plain`, `-data_width`, `-num_tiles`, `-Wnum_tiles`, `-Werror=num_tiles`).
  - `HandleLZCompressCommand` (`tools/gbagfx/main.c:428-490`) : compresse en LZ77 avec support de `-overflow` (reproduction d'un quirk Ruby/Sapphire) et `-search`.
- **Interactions avec le reste du dépôt :**
  - Appelle `gfx.c`, `convert_png.c`, `jasc_pal.c`, `lz.c`, `rl.c`, `font.c`, `huff.c`, `util.c`.
  - Invoqué par [graphics_file_rules.mk](graphics_file_rules.mk.md).

## 4. Défauts, bugs & risques techniques
- **Moyenne — Dépassement de tampon tas (off-by-one) :** `tools/gbagfx/main.c:644-657` (`main`). Lorsque `outputFileExtension == NULL` (ex. `gbagfx foo.4bpp .png`), `newOutputPathSize = strlen(inputPath) - strlen(inputFileExtension) + strlen(outputFileExtension)` omet le `+ 1` pour le caractère nul `'\0'`. `strcpy(&outputPath[i + 1], outputFileExtension)` écrit 1 octet au-delà du buffer alloué par `malloc(newOutputPathSize)`.
- **Faible — Chemin avec plusieurs points :** `tools/gbagfx/main.c:650-658` (`main`). La boucle s'arrête au premier `'.'` trouvé dans `inputPath` (`if (outputPath[i] == '.')`) au lieu du point d'extension, ce qui corrompt `outputPath` si un dossier parent contient un point.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- `tools/gbagfx/main.c:481-483` (`HandleLZCompressCommand`) : écrit directement `compressedData[1..3]` sans vérifier `compressedSize >= 4` (sûr en pratique car `LZCompress` écrit toujours l'en-tête 4 octets).
