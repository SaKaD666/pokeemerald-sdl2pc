# `tilesets.c`

## 1. Carte d'identité
- **Fichiers :** `src/tilesets.c`, `include/tilesets.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout de l'inclusion `data/tilesets/seasonal_graphics.h` et des déclarations/exportations des palettes saisonnières du tileset général. Les structures principales restent intégrées dans `src/data/tilesets/headers.h`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier est le point d'assemblage des données compilées des tilesets. Il inclut les graphiques compressés, les palettes saisonnières, les métatuiles/attributs et les headers qui instancient tous les `struct Tileset`; il fournit aussi les pointeurs utilisés par le décorateur pour la base secrète.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les constantes sont déclarées au chargement du programme et référencées par les `MapLayout` chargées depuis les données de carte. `fieldmap.c` utilise leur données pour charger tuiles, métatuiles, palettes et callbacks; `tileset_anims.c` utilise le callback associé.
- **Structures & état global :** `struct Tileset` décrit compression, primaire/secondaire, pointeur 4bpp/tuiles, palette, métatuiles, attributs, callback d'animation et trois palettes saisonnières optionnelles. `src/data/tilesets/headers.h` instancie les tilesets nominaux.
- **Fonctions clés :** ce fichier n'exporte aucune fonction; ses rôles sont les inclusions de tables et de déclarations. `gTileset_General` et les autres tilesets servent de données statiques; `gTilesetPointer_SecretBase`/`RedCave` exposent les deux tilesets utilisés par les décorations.
- **Interactions avec le reste du dépôt :** consommé par `fieldmap.c`, `field_camera.c`, `tileset_anims.c`, `day_night.c`, `decoration.c`, `overworld.c`, `platform/vulkan_video.c` et les headers/maps. Les données proviennent de `src/data/tilesets/graphics.h`, `metatiles.h`, `seasonal_graphics.h` et `headers.h`.

```mermaid
flowchart TD
    A[tilesets.c includes] --> B[graphics.h / palettes]
    A --> C[seasonal_graphics.h]
    A --> D[metatiles.h]
    A --> E[headers.h]
    E --> F[struct Tileset constants]
    F --> G[MapLayout primary/secondary]
    F --> H[tileset_anims callbacks]
    F --> I[fieldmap palette/tiles/metatiles]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte. Les champs saisonniers sont optionnels dans `struct Tileset` et `GetTilesetPalettesForSeason` retombe sur `palettes` lorsqu'une palette saisonnière est NULL à `src/fieldmap.c:865-879`.

## 5. Oublis & parties incomplètes
- Plusieurs tilesets restent sans palettes saisonnières; ce n'est pas une incompletude silencieuse puisque `GetTilesetPalettesForSeason` utilise explicitement la palette standard comme fallback.
- Rien d'autre à signaler.

## 6. Code bizarre / à revoir
- Faible — `src/tilesets.c` contient seulement quatre inclusions et délègue toute la définition des dizaines de tilesets à des headers sous `src/data/tilesets/`; le fichier ressemble à un stub mais constitue pourtant la TU qui compile toutes les données. Cela augmente surtout la difficulté de navigation.
