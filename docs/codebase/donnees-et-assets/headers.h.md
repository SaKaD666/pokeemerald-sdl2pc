# `headers.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/tilesets/headers.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ajout des pointeurs `palettesSummer`, `palettesAutumn` et `palettesWinter` à 16 tilesets extérieurs et au tileset General.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier assemble les 77 structures `struct Tileset` centrales du jeu. Chaque structure relie compression, rôle primaire/secondaire, tiles, palettes, métatiles, attributs et callback d'animation d'un tileset utilisé par les cartes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/tilesets.c:7` puis consommé via les pointeurs des layouts de cartes. Les map headers utilisent ces structures comme primaire ou secondaire.
- **Structures & état global :** 77 variables `gTileset_*` représentent les tilesets; deux pointeurs spécialisent Secret Base et Secret Base Red Cave. `struct Tileset` dans `include/global.fieldmap.h:64-76` contient les nouveaux champs saisonniers.
- **Fonctions clés :** `GetTilesetPalettesForSeason` dans `src/fieldmap.c:866-882` choisit une palette saisonnière selon `sLoadedSeason`; si le champ est NULL, elle retombe sur la palette de base.
- **Interactions avec le reste du dépôt :** Dépend de `graphics.h`, `seasonal_graphics.h`, `metatiles.h`, `tile_animations.h`/`tileset_anims.c`, et alimente `fieldmap.c`, `decoration.c`, `day_night.c` et les layouts de cartes.

```mermaid
flowchart LR
    A[MapLayout primary/secondary] --> B[gTileset_*]
    B --> C[tiles]
    B --> D[palettes]
    B --> E[metatiles]
    B --> F[metatileAttributes]
    B --> G[callback]
    H[Season loaded] --> I[GetTilesetPalettesForSeason]
    I --> D
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié. Vérification croisée des 77 structures: les références tiles/palettes/métatiles utilisées existent dans les fichiers graphics, seasonal_graphics, graphics.c, metatiles.h ou tileset_anims.c. Le tileset General est complet: sa tile, ses quatre palettes, ses métadonnées et son callback sont définis dans `src/graphics.c:1431-1511`, `src/data/tilesets/metatiles.h:1-2` et `src/tileset_anims.c:688`.

## 5. Oublis & parties incomplètes
Rien à signaler. Les 50 callbacks explicitement NULL sont une initialisation intentionnelle; les autres pointeurs renvoient vers les fonctions d'animation correspondantes.

## 6. Code bizarre / à revoir
Le fichier duplique beaucoup de structures presque identiques, mais ce modèle est explicite et conforme au moteur pret; les ajouts saisonniers restent opt-in via le pointeur NULL et la repli vers `palettes`.