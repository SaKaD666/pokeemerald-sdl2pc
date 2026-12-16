# `src/data/battle_frontier/battle_tent.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_frontier/battle_tent.h`, `include/constants/battle_tent.h`, `include/constants/battle_tent_mons.h`, `include/constants/battle_tent_trainers.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — données historiques Battle Tent maintenues et modifiées par l’intégration de documentation/normalisation; aucune modification SDL2 spécifique confirmée.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les données des trois Battle Tents: Slateport, Verdanturf et Fallarbor. Pour chaque tent, il contient 30 ensembles de Pokémon de trainer, 30 structures de trainer avec classe, nom et discours, puis une table locale `FacilityMon` pour les espèces disponibles.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** le fichier est inclus dans `src/battle_tower.c:800` et utilisé directement par `src/battle_tent.c` pour sélectionner les tables de facility, puis les salles Slateport/Verdanturf/Fallarbor ([src/battle_tent.c:300](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tent.c:300), [src/battle_tent.c:359](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tent.c:359)).
- **Structures & état global :** chaque Pokémon tent est un `FacilityMon` (`species`, `moves`, `itemTableId`, `evSpread`, `nature`). Les structures trainer utilisent `BattleFrontierTrainer`, avec un pointeur vers son tableau `g...TrainerMons_*`.
- **Fonctions clés :** aucune fonction locale. Les fonctions consommatrices choisissent les trainers/opponents, génèrent les équipes et les locations de location/rentals.
- **Interactions avec le reste du dépôt :** les compteurs et constantes viennent de `include/constants/battle_tent_mons.h` et `include/constants/battle_tent_trainers.h`; les fonctions viennent de `src/battle_tent.c` et les handlers Battle Tower.
- Vérification quantitative: 30 trainer mon arrays et 30 trainer entries pour chaque tent (90 au total), avec 70/45/45 `FacilityMon` entries correspondant exactement aux compteurs constants. Les 90 tableaux de monSet se terminent tous par `-1`.

```mermaid
flowchart LR
    S[Scripts/handlers Battle Tent] --> T[Tables trainer Battle Tent]
    T --> P[monSet des 30 trainers]
    P --> M[Tables FacilityMon Slateport/Verdanturf/Fallarbor]
    M --> G[Génération rental/opponent]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après vérification des compteurs, des 90 tableaux `monSet` et des tables `FacilityMon`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- De nombreuses phrases utilisent `-1` dans les tableaux Easy Chat au lieu de `EC_EMPTY_WORD` ([src/data/battle_frontier/battle_tent.h:524](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_frontier/battle_tent.h:524)); `EC_EMPTY_WORD` vaut `0xFFFF` ([include/constants/easy_chat.h:1129](/home/sakad/Botis/pokeemerald-sdl2pc/include/constants/easy_chat.h:1129)), donc `-1` est de type équivalent sur `u16` dans ces initialisateurs. Cette notation compacte est cohérente mais moins lisible et répétitive.
