# `heal_locations.json`

## 1. Carte d'identité
- **Fichiers :** `src/data/heal_locations.json`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui/Modifié — ce fichier a été ajouté lors de la génération automatique des constantes/heal-locations en remplacement des tables historiques.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce JSON est la source de données des 22 lieux de soin/respawn connus du jeu. Il associe un ID stable à une map, une coordonnée X et une coordonnée Y, utilisées pour les warp de soins, retours après évanouissement et navigation Fly.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** au build, `jsonproc` traite le JSON avec `heal_locations.json.txt` pour produire `src/data/heal_locations.h`, et avec `heal_locations.constants.json.txt` pour produire `include/constants/heal_locations.h`.
- **Structures & état global :** tableau `heal_locations` contenant 22 objets `{id,map,x,y}`; les index générés commencent à 1 et `HEAL_LOCATION_NONE` vaut 0.
- **Fonctions clés :** `sHealLocations[]` est indexée par `healLocationId - 1`; `GetHealLocationIndexByMap`, `GetHealLocationByMap` et `GetHealLocation` de `src/heal_location.c:7-36` utilisent cette table.
- **Interactions avec le reste du dépôt :** les cartes sont définies dans `include/constants/map_groups.h`; les IDs sont utilisés par les scripts, `overworld.c`, `post_battle_event_funcs.c`, `field_specials.c` et `region_map.c`.

```mermaid
flowchart LR
    A[heal_locations.json] --> B[heal_locations.json.txt]
    A --> C[heal_locations.constants.json.txt]
    B --> D[src/data/heal_locations.h]
    C --> E[include/constants/heal_locations.h]
    D --> F[src/heal_location.c]
    E --> F
    F --> G[Overworld warp/respawn]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Vingt entrées utilisent une map unique, tandis que `MAP_LITTLEROOT_TOWN` apparaît pour les deux résidences extérieure et `MAP_EVER_GRANDE_CITY` apparaît pour la ville et le lieu Pokémon League: `src/data/heal_locations.json:94-129`. Les IDs distincts sont nécessaires pour conserver les coordonnées X/Y différentes sur la même map.
