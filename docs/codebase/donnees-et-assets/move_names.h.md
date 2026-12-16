# `move_names.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/move_names.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — étendu avec les attaques 355–847; les nouveaux noms sont tronqués volontairement/implicitement à 12 caractères afin de respecter `MOVE_NAME_LENGTH`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit le nom affiché de chacune des 848 attaques, indexé directement par `MOVE_*`. Les noms sont utilisés partout dans les scripts, le résumé Pokémon, la tour de combat, les TV et les messages de combat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Tableau statique global chargé avec les données; `gMoveNames` est déclaré dans `include/data.h:140` et exposé via le header ROM dans `src/rom_header_gf.c:111`.
- **Structures & état global :** `gMoveNames[MOVES_COUNT][MOVE_NAME_LENGTH+1]`, avec `MOVES_COUNT=848` et `MOVE_NAME_LENGTH=12`. Les 848 entrées sont toutes désignées par `MOVE_*`.
- **Fonctions clés :** Le tableau est lu directement dans les résumés, scrcmd, battle tower, TV, apprentis, trades et autres affichages. Aucun pointeur descriptif n'est utilisé ici: les noms restent indépendants des descriptions.
- **Interactions avec le reste du dépôt :** Partage les IDs avec `include/constants/moves.h`, `gMovesInfo`, `gBattleMoves` et `gMoveDescriptionPointers`; consommé par de nombreux modules via `gMoveNames[move]`.

```mermaid
flowchart LR
    A[MOVE_* constants] --> B[gMoveNames]
    B --> C[Summary / Move Relearner]
    B --> D[Battle scripts / messages]
    B --> E[TV / Trade / Scripts]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/text/move_names.h:820-850`, symboles attaques modernes: plusieurs nouveaux noms dépassent 12 caractères dans leur écriture officielle et sont tronqués, par exemple `Gigaton Hamm`, `Mighty Cleav`, `Malignant Ch`, `Tachyon Cutt`. Cela peut produire des libellés incompréhensibles mais respectent la taille fixe.
- Faible — `src/data/text/move_names.h:1-851`: les noms modernes sont mélangés à l’orthographe historique compacte sans convention visible (espaces/hyphens/cas); les longueurs restent encadrées mais les abréviations peuvent varier.

## 5. Oublis & parties incomplètes
Rien à signaler sur la couverture: les 848 IDs sont initialisés explicitement. Les noms tronqués sont complets par rapport à la limite de stockage mais incomplets en termes d’écriture officielle.

## 6. Code bizarre / à revoir
- Les noms modernes dépassant la limite sont coupés brutalement (`MIGHTY_CLEAVE`, `TACHYON_CUTTER`, `MALIGNANT_CHAIN`) sans indication localisée de troncature; `src/data/text/move_names.h:840-850`.
