# `city_map_tilemaps.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/region_map/city_map_tilemaps.h`, aucun `.h` associé séparé
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — l’historique montre un déplacement des assets depuis `graphics/pokenav/city_maps/` vers `graphics/pokenav/region_map/city_maps/` et, dans le fork actuel, la migration de `INCBIN_U32` vers `INCGFX_U32` avec génération `.lz`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier expose 22 blobs LZ77 `const u32` utilisés comme tilemaps de vues détaillées de villes dans le Pokénav. Il sert de pont entre les noms symboliques du catalogue `city_map_entries.h` et les assets binaires compressés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le fichier est inclus par `src/pokenav_region_map.c:87`, juste avant les templates d’arrière-plan. Les variables sont référencées uniquement par `src/data/region_map/city_map_entries.h:1-113`.
- **Structures & état global :** Chaque symbole est un tableau `const u32` dont les données sont fournies par `INCGFX_U32(".../city_maps/<nom>.bin", ".lz")`. Les 22 noms correspondent exactement aux 22 `.tilemap` du catalogue.
- **Fonctions clés :** Les macros de prétraitement résolvent les sources `.bin` vers les ressources compressées `.lz`; `LZ77UnCompWram()` dans `LoopedTask_DecompressCityMaps` (`src/pokenav_region_map.c:634-645`) décompresse chaque blob vers `cityZoomPics[taskState]`, une matrice de 22×200 octets.
- **Interactions avec le reste du dépôt :** Dépend des assets de `graphics/pokenav/region_map/city_maps/` selon les chemins exprimés; ces sources sont générées/compressées dans le pipeline INCGFX. Les 22 sorties présentes dans `build/assets/graphics/pokenav/region_map/city_maps/*.bin.lz` possèdent chacune un en-tête LZ indiquant une taille décompressée de 200 octets.

```mermaid
flowchart LR
    A[city_map_entries.h] --> B[gPokenavCityMap_*]
    C[city_map_tilemaps.h] --> B
    D[INCGFX source .bin] --> E[.bin.lz]
    E --> B
    B --> F[LoopedTask_DecompressCityMaps]
    F --> G[cityZoomPics 22 x 200]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les 22 symboles du header ont tous un récepteur correspondant dans `city_map_entries.h`, et les 22 sorties compressées observées dans `build/assets/graphics/pokenav/region_map/city_maps/` déclarent chacune 200 octets décompressés, cohérents avec le buffer de destination 200 octets.

## 5. Oublis & parties incomplètes
Rien à signaler. Les chemins sont uniformes et tous les assets attendus ont une sortie `.bin.lz` dans le build généré actuellement vérifié.

## 6. Code bizarre / à revoir
Rien à signaler. L’ordre des déclarations n’est pas celui du catalogue: cela reste sans effet fonctionnel tant que chaque pointeur est associé explicitement dans `city_map_entries.h`.
