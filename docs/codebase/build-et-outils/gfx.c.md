# `tools/gbagfx/gfx.c`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/gfx.c`, `tools/gbagfx/gfx.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` d'origine ; marqué `Modifié (fork)` dans [l'inventaire de l'audit](../../audit/inventaire-audit.md) par rapport à la référence de l'inventaire)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Cœur de la logique de conversion graphique de l'outil CLI `gbagfx`, utilisé lors du build (via `graphics_file_rules.mk`) pour convertir les assets graphiques entre les formats bruts GBA (`.1bpp`, `.4bpp`, `.8bpp`, `.gbapal`) et les images manipulées par `convert_png.c` / `main.c`.

Il gère :
- Le tuilage et détuilage 1 bpp, 4 bpp et 8 bpp avec support des métatuiles et de l'inversion des couleurs.
- Le décodage de tilemaps affines (8 bits) et non-affines (16 bits avec `hflip`, `vflip` et `palno`).
- Les images non tuilées (« plain », ex. motifs de Spinda).
- La lecture et l'écriture des palettes GBA 15 bits BGR555 (`.gbapal`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé uniquement par `tools/gbagfx/main.c` lors de l'exécution de `gbagfx` pendant la phase de génération des assets (`make generated`).
- **Structures & état global :** Aucun état global. Manipule `struct Image`, `struct Palette`, `struct Tilemap`, `struct NonAffineTile` et `struct Color` définis dans `tools/gbagfx/gfx.h`.
- **Fonctions clés :**
  - `ReadTileImage` / `WriteTileImage` (`gfx.c:360`, `411`) : lit/écrit des tuiles 1/4/8 bpp depuis/vers un fichier, avec décodage optionnel de tilemap et gestion de `-num_tiles` (`NUM_TILES_IGNORE`, `NUM_TILES_WARN`, `NUM_TILES_ERROR`).
  - `ReadPlainImage` / `WritePlainImage` (`gfx.c:482`, `508`) : lit/écrit des données de pixels brutes non tuilées par blocs de largeur `dataWidth`.
  - `DecodeTilemap` (`gfx.c:346`) : alloue un buffer décodé, applique `DecodeAffineTilemap` ou `DecodeNonAffineTilemap` (avec `HflipTile`/`VflipTile` et remappage de `palno` en 8 bpp si palette > 16 couleurs), puis libère l'ancien buffer.
  - `ReadGbaPalette` / `WriteGbaPalette` (`gfx.c:544`, `570`) : convertit entre BGR555 (5 bits par canal) et RGB888 (8 bits par canal).
  - `FreeImage` (`gfx.c:533`) : libère `image->tilemap.data.affine` et `image->pixels`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`gbagfx_main.c`](gbagfx_main.c.md).
  - S'appuie sur `tools/gbagfx/util.h` (`ReadWholeFile`, `WriteWholeFile`) et `tools/gbagfx/global.h` (`FATAL_ERROR`).

## 4. Défauts, bugs & risques techniques
- **Allocation non vérifiée (`tools/gbagfx/gfx.c:350`, `DecodeTilemap`) :** `calloc(numTiles, outTileSize)` n'est pas vérifié contre `NULL` avant d'être passé à `DecodeAffineTilemap` / `DecodeNonAffineTilemap`.
- **Lecture hors bornes sur tilemap (`tools/gbagfx/gfx.c:223`, `319`, `DecodeAffineTilemap` / `DecodeNonAffineTilemap`) :** Aucune vérification que `tilemap[i] * tileSize` ou `tilemap[i].index * tileSize` reste dans les limites du buffer `input` (`fileSize`).
- **Débordement de tampon sur palette (`tools/gbagfx/gfx.c:552-565`, `ReadGbaPalette`) :** `palette->numColors = fileSize / 2` n'est pas borné à `256`. Un fichier `.gbapal` > 512 octets provoque une écriture hors bornes dans `palette->colors[256]` et un `memset` avec taille négative convertie en `size_t` à la ligne 563.

## 5. Oublis & parties incomplètes
- **Scanlines PNG non alignées (`tools/gbagfx/gfx.c:490-491`, `515-516`, `ReadPlainImage` / `WritePlainImage`) :** Les largeurs dont les scanlines ne s'alignent pas sur des frontières d'octets ne sont pas gérées (rejetées par `FATAL_ERROR`).

## 6. Code bizarre / à revoir
- **Extensions GCC (`tools/gbagfx/gfx.c:227-250`) :** Les macros `REVERSE_BIT_ORDER`, `SWAP_BYTES`, `NSWAP` et `SWAP_NYBBLES` utilisent des *statement expressions* `({ ... })` non standard.
- **Bitfields packed (`tools/gbagfx/gfx.h:20-25`, `struct NonAffineTile`) :** L'ordre des bits dépend de l'endianness et de l'ABI du compilateur.
