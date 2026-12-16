# `data/tilesets/`

## 1. Carte d'identité
- **Fichiers :** `data/tilesets/` (1780 fichiers actuellement : 1398 `.pal`, 226 `.png`, 140 `.bin`, 16 `.4bpp`) — 249 répertoires
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ajout massif de palettes saisonnières, de nouvelles données d’animation/graphisme et migration des anciennes inclusions vers `src/data/tilesets/{graphics,seasonal_graphics,metatiles,headers}.h`. L’historique récent ajoute notamment les palettes `summer`, `autumn` et `winter` aux tilesets secondaires extérieurs.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce répertoire fournit les fichiers binaires/source graphiques des tilesets primaires et secondaires: tuiles 4bpp, métatiles, attributs de métatiles, palettes normales et palettes saisonnières, ainsi que les frames d’animation. Les structures `struct Tileset` les exposent au moteur overworld pour remplir les grilles de cartes, palettes, collisions et animations.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les `.png`, `.pal` et `.bin` sont transformés/référencés lors de la compilation via les macros `INCGFX_*`/`INCBIN_*`. `src/tilesets.c:5-8` rassemble les graphiques, palettes saisonnières, métatiles et headers. Les layouts JSON référencent les symboles `gTileset_*`, puis `src/fieldmap.c` utilise leurs métatiles/attributs et `src/overworld.c` copie les tuiles/palettes VRAM.
- **Structures & état global :** `struct Tileset` dans `include/global.fieldmap.h:65-75` contient compression, caractère primaire/secondaire, pointeur de tuiles, palettes, métatiles, attributs, callback d’animation et trois palettes saisonnières optionnelles. Les attributs suivent le format comportant behavior sur les octets faibles et layer type sur les bits 12–15 (`include/global.fieldmap.h:38-52`).
- **Fonctions clés :** `gTileset_*` dans `src/data/tilesets/headers.h` relient les ressources; `gMetatiles_*`/`gMetatileAttributes_*` viennent de `metatiles.h`; les textures/palettes viennent de `graphics.h` et `seasonal_graphics.h`; les callbacks d’animation sont définis dans `src/tileset_anims.c`.
- **Interactions avec le reste du dépôt :** les layouts sont générés depuis `data/layouts/layouts.json` vers les pointeurs `gTileset_*` incluant les noms utilisés dans `src/data/tilesets/headers.h`. Le moteur overworld copie les tilesets et charge les palettes en entrant dans une carte (`src/overworld.c:649-655,938-952`). Le script `tools/gen_seasonal_palettes.py` maintient les palettes saisonnières des tilesets secondaires extérieurs.

```mermaid
flowchart LR
    A[data/layouts/layouts.json] --> B[Pointeurs gTileset_*]
    C[PNG 4bpp] --> D[INCGFX .4bpp.lz]
    E[PAL] --> F[INCGFX .gbapal]
    G[Metatile BIN] --> H[INCBIN]
    D --> I[src/data/tilesets/graphics.h]
    F --> J[graphics.h/seasonal_graphics.h]
    H --> K[metatiles.h]
    I --> L[headers.h struct Tileset]
    J --> L
    K --> L
    L --> M[src/tilesets.c]
    M --> N[VRAM/palettes/grille overworld]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique confirmé. Validation complète des 1729 chemins `data/tilesets/...` référencés dans `graphics.h`, `seasonal_graphics.h`, `metatiles.h` et `src/tileset_anims.c`: aucun fichier absent.
- `UnusedOutdoorArea_Layout` est l’unique layout avec `secondary_tileset: 0` (`data/layouts/layouts.json`); dans `generate_layout_headers_text`, cela devient littéralement le pointeur `0` (`tools/mapjson/mapjson.cpp:609-617`). Le runtime vérifie/use ce pointeur pour les métatiles secondaires; comme il s’agit d’un layout explicitement unused/outdoor, aucun accès normal n’est confirmé. [À VÉRIFIER : comportement exact si ce layout est chargé dynamiquement.] 

## 5. Oublis & parties incomplètes
- Aucun fichier référencé n’est absent. `gTileset_Unused1` et `gTileset_Unused2` sont conservés avec callback `NULL` dans `src/data/tilesets/headers.h:288-296,475-483`; ils sont explicitement nommés unused et ne constituent pas un manque détecté.
- Le suivi global déclarait initialement 1764 fichiers alors que le contenu réel contient 1780 fichiers dans les types comptés (`1398 pal + 226 png + 140 bin + 16 4bpp`). Il s’agit d’une sous-estimation du suivi, pas d’un asset manquant.

## 6. Code bizarre / à revoir
- Le fork maintient des données d’animation précompilées `.4bpp` sous `secondary/sootopolis/anim/stormy_water/` aux côtés des sources `.png`; elles sont incluses directement par `src/tileset_anims.c:496+`, ce qui est valide pour leur variante Groudon/Kyogre mais rend la source originale moins lisible.
- Plusieurs palettes saisonnières sont générées/copées par `tools/gen_seasonal_palettes.py` plutôt que maintenues uniquement à la main. Le script possède des chemins de génération importants à conserver synchronisés avec `seasonal_graphics.h` lors d’une modification de palette.
