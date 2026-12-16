# `metatile_behaviors.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/metatile_behaviors.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Modifié — aucun changement de fork détecté face à `origin/battle`; l'historique récent contient surtout des renoms/reverts de noms. L'énumération reste synchronisée avec `pret`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header centralise les codes u8 des comportements de métatiles: terrain, eau, glace, escaliers, sauts, courants, portes, ponts, bases secrètes, rails et étagères. Ces ordinals sont stockés dans les données de map/tileset et interprétés par `src/metatile_behavior.c` et les systèmes de terrain.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les tilesets fournissent les 8 bits de comportement associés à chaque métatile; `fieldmap.c` lit ces données et `metatile_behavior.c` compare l'ordinal aux prédicats. Les constantes sont aussi utilisées directement par les scripts et les machines de terrain.
- **Structures & état global :** L'énumération couvre `0` à `NUM_METATILE_BEHAVIORS - 1` (valeur terminale). `sTileBitAttributes` utilise cet intervalle comme taille dans `src/metatile_behavior.c:9-128`; `MB_INVALID == UCHAR_MAX` représente un comportement absent/non valide.
- **Fonctions clés :** Il n'y a pas de fonctions dans ce header. Les fonctions importantes consommatrices sont `MetatileBehavior_IsEncounterTile()`, `MetatileBehavior_IsSurfableWaterOrUnderwater()`, les prédicats de collision/mouvement, les transitions warp et les tests de type eau/glace/sol.
- **Interactions avec le reste du dépôt :** Ce catalogue est utilisé massivement par `src/metatile_behavior.c`, `src/fieldmap.c`, `src/field_control_avatar.c`, `src/field_player_avatar.c`, `src/bike.c`, `src/field_tasks.c`, `src/secret_base.c`, `src/overworld.c` et les scripts map. Il est la base numérique partagée entre les tilesets et le moteur de mouvement.

```mermaid
flowchart LR
    A[Tileset/Map behavior byte] --> B[MB_* ordinal]
    B --> C[metatile_behavior.c predicates]
    C --> D[Field movement/collision]
    C --> E[Encounters/surf/diving]
    C --> F[Warps/bridges/secret bases]
```

## 4. Défauts, bugs & risques techniques
- La sentinelle `MB_INVALID == UCHAR_MAX` peut être lue comme index hors table dans `sTileBitAttributes[metatileBehavior]` lorsque une métatile invalide arrive à `MetatileBehavior_IsEncounterTile()` ou `MetatileBehavior_IsSurfableWaterOrUnderwater()` (`include/constants/metatile_behaviors.h:248`, `src/metatile_behavior.c:135-140,280-285`). Ce risque est déjà documenté dans la fiche du `.c` et peut produire une lecture hors tableau.

## 5. Oublis & parties incomplètes
- La numérotation contient de nombreuses valeurs nominalement `MB_UNUSED_*` ou réservées tout au long du catalogue (`include/constants/metatile_behaviors.h:9-244`). Plusieurs restent préservées pour conserver les ordinals historiques de tilesets; certaines sont néanmoins citées par quelques fonctions spécifiques, donc "unused" ne signifie pas toujours sans consommateur.

## 6. Code bizarre / à revoir
- Faible — le catalogue est un enum numérique de 240 ordinals sans enum nommé ni espaces de valeurs par famille; les gaps sont préservés par des dozens de symboles `MB_UNUSED_*` (`include/constants/metatile_behaviors.h:4-245`). Cet arrangement est nécessaire pour préserver les bytes des assets, mais fragilise les ajouts: une insertion décale tous les comportements suivants.
- Faible — `MB_INTERIOR_DEEP_WATER` est commenté comme fonctionnellement identique à `MB_DEEP_WATER` (`include/constants/metatile_behaviors.h:22-27`) tout en restant une valeur distincte et consommée par plusieurs prédicats. La redondance est probable historique plutôt qu'une différence de gameplay actuelle.
