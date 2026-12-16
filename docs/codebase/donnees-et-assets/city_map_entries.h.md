# `city_map_entries.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/region_map/city_map_entries.h`, aucun fichier `.h` associé supplémentaire
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — l'historique disponible conserve surtout les modifications upstream/pret de normalisation des noms de régions (`MAPSEC_*`) et du nom typographique `Lavaridge`; aucun changement SDL2 propre n'est identifiable pour ce catalogue.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier définit `sPokenavCityMaps`, le catalogue de 22 vues agrandies de villes disponibles dans le Pokénav. Chaque ligne associe une section de carte Hoenn (`mapSecId`), une position/variante locale (`index`) et un pointeur vers le tilemap compressé correspondant.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le fichier est inclus directement dans `src/pokenav_region_map.c:151`, après la définition de `struct CityMapEntry`; le tableau reste interne à cette unité de compilation.
- **Structures & état global :** `struct CityMapEntry` est défini dans `src/pokenav_region_map.c:46-51` avec `mapsec_u16_t mapSecId`, `u16 index` et `const u32 *tilemap`. `NUM_CITY_MAPS` vaut 22 dans `src/pokenav_region_map.c:23`; il contrôle aussi `cityZoomPics[NUM_CITY_MAPS][200]` dans `src/pokenav_region_map.c:43`.
- **Fonctions clés :** `LoopedTask_DecompressCityMaps` (`src/pokenav_region_map.c:634-645`) décompresse en séquence tous les `tilemap` vers les slots `cityZoomPics[taskState]`. `DrawCityMap` (`src/pokenav_region_map.c:648-659`) recherche une entrée selon `(mapSecId, index)`, puis copie son buffer décompressé dans la fenêtre d'information.
- **Interactions avec le reste du dépôt :** Les pointeurs référencent les 22 tableaux compressés déclarés dans `src/data/region_map/city_map_tilemaps.h:1-22`. Les constantes `MAPSEC_*` proviennent des constantes Hoenn utilisées par la carte régionale. Le catalogue n'est référencé que depuis `src/pokenav_region_map.c`.

```mermaid
flowchart LR
    A[city_map_entries.h] -->|mapSecId/index/tilemap| B[sPokenavCityMaps]
    C[city_map_tilemaps.h] -->|LZ77 tilemap| B
    B --> D[LoopedTask_DecompressCityMaps]
    D --> E[cityZoomPics]
    B --> F[DrawCityMap]
    E --> F
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les 22 initialisateurs correspondent à `NUM_CITY_MAPS`, chaque pointeur possède une déclaration dans `city_map_tilemaps.h`, et les lectures de `sPokenavCityMaps` sont bornées par `NUM_CITY_MAPS` dans les deux boucles concernées (`src/pokenav_region_map.c:638-653`).

## 5. Oublis & parties incomplètes
Rien à signaler. Toutes les villes/vues du catalogue ont un identifiant de section, un index et un tilemap explicites.

## 6. Code bizarre / à revoir
Rien à signaler. L'inclusion d'un fichier de données depuis `pokenav_region_map.c` suit le modèle historique du dépôt pour les tables de données et le catalogue est cohérent avec sa taille statique.
