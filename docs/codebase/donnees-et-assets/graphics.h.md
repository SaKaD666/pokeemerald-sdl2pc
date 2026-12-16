# `graphics.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/tilesets/graphics.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — le fichier fait partie de la migration `INCBIN` vers `INCGFX` sur la branche battle; les déclarations ont été conservées mais leurs arguments utilisent les nouveaux artefacts `.4bpp.lz`/`.gbapal`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier centralise les données graphiques comprimées des tilesets secondaires: feuilles de tiles 4 bpp et palettes 16 couleurs. Ces symboles sont référencés par `src/data/tilesets/headers.h` pour construire les structures `struct Tileset` utilisées par le moteur de cartes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/tilesets.c:5`, juste avant les headers de métadonnées. `INCGFX_U32`/`INCGFX_U16` produisent les tableaux constants représentant les fichiers générés utilisés au chargement des tilesets.
- **Structures & état global :** 82 déclarations de tiles sont présentes, avec 74 tableaux de 16 palettes. Les chemins pointent vers `data/tilesets/{primary,secondary}/...` et les arguments `-num_tiles` servent notamment à limiter les feuilles de tiles lors de la génération.
- **Fonctions clés :** `gTilesetTiles_<Nom>[]` fournit les données LZ 4 bpp; `gTilesetPalettes_<Nom[][16]` fournit les 16 palettes. Les entrées sont assemblées avec les métadonnées par `gTileset_<Nom>` dans `headers.h`.
- **Interactions avec le reste du dépôt :** Couplé à `headers.h`, `metatiles.h`, `seasonal_graphics.h` et aux map headers qui sélectionnent les ids primaire/secondaire. Les chemins référencés sont présents dans l'arborescence des assets.

```mermaid
flowchart LR
    A[graphics.h] --> B[tiles 4bpp.lz]
    A --> C[palettes 16x]
    D[seasonal_graphics.h] --> E[palettes saisonnières]
    B --> F[struct Tileset]
    C --> F
    E --> F
    F --> G[Chargement cartes / VBlank]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après vérification approfondie. Les références General signalées lors du premier inventaire sont bien définies dans `src/graphics.c:1431-1511`, avec les métadonnées dans `metatiles.h:1-2` et le callback dans `src/tileset_anims.c:688`. Les déclarations spécialisées non référencées directement dans `headers.h` servent les structures spécifiques (Secret Base, Cable Club), et aucun chemin source vérifié n'est manquant.

## 5. Oublis & parties incomplètes
Rien à signaler sur les 1260 chemins uniques vérifiés: ils pointent tous vers un fichier source existant. Le tileset General est complet: tiles, palettes normales/saisonnières, métatiles, attributs et callback sont tous définis.

## 6. Code bizarre / à revoir
- Certaines feuilles secondaires utilisent `.4bpp.lz` avec `-num_tiles`, tandis que d'autres omettent ce paramètre malgré une taille PNG finie. Cette convention doit correspondre aux limites historiques du tileset dans `headers.h`; elle n'a pas été modifiée manuellement par le fork.