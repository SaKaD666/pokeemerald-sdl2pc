# `pokedex_area_glow.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokedex_area_glow.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ajoutée comme donnée du nettoyage Pokedex, puis complétée avec `GLOW_TILE_EMPTY` dans `713cd6616`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier définit les 48 numéros de tuiles du halo Pokédex et la table complète de 256 conversions reliant un masque de bord/corner à un tile 8×8 issu de `graphics/pokedex/area_glow.png`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/pokedex_area_screen.c:139` inclut la table. `BuildAreaGlowTilemap` construit les flags dans `areaGlowTilemap[]`, puis utilise `sAreaGlowTilemapMapping[]` pour remplacer chaque masque par son identifiant de tile: `src/pokedex_area_screen.c:430-505`.
- **Structures & état global :** la carte runtime est `u16 areaGlowTilemap[32*20]` dans l’état EWRAM du Pokedex: `src/pokedex_area_screen.c:50-90`. Les constantes GLOW_EDGE_* et GLOW_CORNER_* sont des bits sur 8 bits dans `src/pokedex_area_screen.c:39-46`.
- **Fonctions clés :** l’enum fournit les IDs correspondant aux tuiles du PNG. `sAreaGlowTilemapMapping` contient une entrée désignée pour chaque combinaison des 8 bits, de 0 à 255; elle applique aussi les cas redondants après simplification des bords/corners.
- **Interactions avec le reste du dépôt :** consommée uniquement par `src/pokedex_area_screen.c`, lors de la construction du halo des rencontres route/ville. Les flags proviennent de `GetRegionMapSecIdAt` et des rectangles associés aux MAPSEC.
- **Historique du fork :** introduite par le nettoyage historique `23f5c9fd5` puis étendue avec la tuile vide dans `713cd6616`.

```mermaid
flowchart LR
    A[MAPSEC rencontrés] --> B[areaGlowTilemap flags]
    B --> C[Edges + corners]
    C --> D[sAreaGlowTilemapMapping]
    D --> E[Tile 8x8 + palette 10]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après vérification: les 256 masques possibles sont présents comme entrées désignées, les 48 noms d’enum sont alignés avec les 48 cases distinctes prévues par l’image, et les usages restent dans la plage 32×20.

## 5. Oublis & parties incomplètes
- Rien à signaler. `GLOW_TILE_FULL` est utilisé directement à `src/pokedex_area_screen.c:487-488`; les cases d’enum notées dans le commentaire matériel sont toutes présentes dans la table ou sont des combinaisons représentées indirectement.

## 6. Code bizarre / à revoir
- L’entrée `GLOW_TILE_T_B_L_R` porte explicitement une remarque « misplaced pixel in the top-left corner »: `src/data/pokedex_area_glow.h:19`. Aucun défaut dynamique associé n’est confirmé sans comparaison visuelle de `graphics/pokedex/area_glow.png`.
- Le scan retire les flags corner après avoir déclaré cela inutile lorsque la table sait gérer les overlaps: `src/pokedex_area_screen.c:492-501`. C’est un legacy/hack défensif, pas un défaut démontré.
