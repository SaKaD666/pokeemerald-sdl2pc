# `data/maps/`

## 1. Carte d'identité
- **Fichiers :** `data/maps/map_groups.json`, 518 répertoires `data/maps/*/map.json`, fichiers `.inc` associés, `data/maps/headers.inc`, `groups.inc`, `connections.inc`, `events.inc`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — l’historique récent contient notamment des modifications de scripts/événements sous `data/maps/`, mais les structures JSON d’agrégation restent celles du pipeline mapjson. Les 518 fichiers `map.json` sont cohérents avec les 518 cartes du groupe.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce répertoire contient la description source de toutes les cartes overworld : identifiant, layout, musique, section de carte, météo, type, flags, évènements, scripts, warps, connexions et appartenance à un groupe. Le générateur `mapjson` transforme ces JSON en structures assembleur incluses par `data/maps.s` et en constantes C de groupes/cartes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `map_data_rules.mk:30-37` régénère les sorties lorsqu’un `map.json`, `map_groups.json` ou `layouts.json` change. Pour chaque carte, `process_map` génère `header.inc`, `events.inc` et `connections.inc` (`tools/mapjson/mapjson.cpp:372-389`). `process_groups` construit les agrégateurs globaux, les connexions ordonnées et `include/constants/map_groups.h` (`tools/mapjson/mapjson.cpp:438-592`).
- **Structures & état global :** `map_groups.json` définit l’ordre des 34 groupes et la liste des 518 cartes. Chaque `map.json` fournit les champs du header, les objets, warps, coordonnées, événements de décor, scripts partagés et connexions. Les sorties alimentent `struct MapHeader`, `struct MapLayout`, `struct MapEvents` et les tables `gMapGroups`/`gMapGroup_*`.
- **Fonctions clés :** `generate_map_header_text` vérifie qu’un layout JSON correspond exactement une fois puis génère les pointeurs layout/events/scripts/connections (`tools/mapjson/mapjson.cpp:122-187`). `generate_map_events_text` encode les object/warp/coord/bg events (`tools/mapjson/mapjson.cpp:214-280`). `generate_map_connections_text` encode les tables de connexion (`tools/mapjson/mapjson.cpp:189-212`). `generate_groups_text` produit les tables de groupes (`tools/mapjson/mapjson.cpp:438-476`).
- **Interactions avec le reste du dépôt :** les inclusions agrégées sont utilisées par `data/maps.s:16-18`, puis compilées dans `maps.o`. Les headers de cartes sont consommés par `src/overworld.c` et `src/fieldmap.c`; les layouts viennent du catalogue audité dans [layouts.md](layouts.md). La règle Make est documentée dans [map_data_rules.mk.md](../build-et-outils/map_data_rules.mk.md) et le générateur dans [mapjson.cpp.md](../build-et-outils/mapjson.cpp.md).

```mermaid
flowchart LR
    A[518 map.json] --> B[mapjson map]
    C[layouts.json] --> B
    B --> D[header.inc]
    B --> E[events.inc]
    B --> F[connections.inc]
    G[map_groups.json] --> H[mapjson groups]
    H --> I[groups.inc]
    H --> J[headers.inc/events.inc/connections.inc]
    H --> K[include/constants/map_groups.h]
    I --> L[data/maps.s]
    J --> L
    D --> J
    E --> J
    F --> J
    L --> M[maps.o]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique ou bogue confirmé après validation des 518 `map.json` et des agrégateurs JSON/INC: aucun layout manquant, aucune carte annoncée en groupe absente de son `map.json`, aucun doublon de nom/carte, aucun `shared_events_map` ni `shared_scripts_map` ciblant une carte absente.

## 5. Oublis & parties incomplètes
- Aucun oubli détecté dans le catalogue: les 518 répertoires sont listés exactement une fois dans `map_groups.json`; les 518 layouts référencés correspondent à un ID unique du catalogue `layouts.json`.
- Les cartes utilisant `shared_events_map` ou `shared_scripts_map` sont une fonctionnalité intentionnelle du générateur: l’absence d’événements locaux distincts ne constitue pas un fichier incomplet.

## 6. Code bizarre / à revoir
- Les sorties `.inc` portent toutes un avertissement « DO NOT MODIFY »: `data/maps/headers.inc`, `data/maps/groups.inc`, `data/maps/connections.inc`, `data/maps/events.inc`. Elles doivent rester dérivées de `map_groups.json` et des `map.json` par `mapjson`.
- L’ordre des cartes dans `connections.inc` peut être différent de l’ordre naturel grâce à `connections_include_order` dans `map_groups.json` (`tools/mapjson/mapjson.cpp:450-470`). C’est une spécialisation documentée du générateur, pas une incohérence.
