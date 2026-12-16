# `region_map_entries.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/region_map/region_map_entries.h`, généré depuis `src/data/region_map/region_map_sections.json` via `src/data/region_map/region_map_sections.json.txt`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — le tableau est généré; les modifications du fork viennent surtout de la génération JSON/Inja et de l'ajout du typedef `mapsec_u8_t`/table indexée par les constantes `MAPSEC_*`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit `gRegionMapEntries`, la table centrale des 213 sections cartographiques. Chaque entrée donne les coordonnées `(x,y)`, les dimensions `(width,height)` et le nom affiché d'une map section.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus dans `src/region_map.c:141`; déclaré en externe dans `include/region_map.h:118` et consulté par `region_map.c`, `pokedex_area_screen.c` et leurs fonctions de positionnement/affichage.
- **Structures & état global :** `struct RegionMapLocation` contient `u8 x`, `u8 y`, `u8 width`, `u8 height` et `const u8 *name`. `gRegionMapEntries[]` est indexé par les constantes `MAPSEC_*` dans l'ordre du JSON.
- **Fonctions clés :** `GetMapSecDimensions` (`src/region_map.c:1674-1681`) retourne x/y/width/height; les calculs de curseur utilisent ces champs dans `src/region_map.c:1107-1126,1162-1165,1198-1215`; l'affichage du nom copie `gRegionMapEntries[regionMapId].name` dans `src/region_map.c:1632`.
- **Interactions avec le reste du dépôt :** La source de vérité JSON contient exactement 213 entrées uniques, toutes présentes dans le header généré comme indices `[MAPSEC_*]`. Le template Inja produit les noms statiques et la table; le header porte explicitement l'avertissement de ne pas le modifier directement.

```mermaid
flowchart LR
    A[region_map_sections.json] --> B[region_map_sections.json.txt]
    B --> C[region_map_entries.h]
    C --> D[gRegionMapEntries]
    D --> E[region_map.c]
    D --> F[pokedex_area_screen.c]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. La vérification croisée trouve 213 identifiants JSON uniques et 213 entrées désignées dans le header, sans ID JSON absent. Les accès sont réalisés avec des IDs `MAPSEC_*` dans les plages prévues par les constantes.

## 5. Oublis & parties incomplètes
Rien à signaler. Le fichier contient aussi des sections Kanto/FRLG hors carte Hoenn, mais elles restent des entrées explicites avec coordonnées 0/0 ou des coordonnées dédiées selon leur usage.

## 6. Code bizarre / à revoir
- Le fichier porte un avertissement « DO NOT MODIFY » (`src/data/region_map/region_map_entries.h:2-3`) et dépend entièrement de ses deux générateurs JSON; toute correction doit être faite dans la source JSON ou le template pour survivre à une régénération.
