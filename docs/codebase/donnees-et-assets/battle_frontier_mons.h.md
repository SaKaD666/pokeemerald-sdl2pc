# `src/data/battle_frontier/battle_frontier_mons.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_frontier/battle_frontier_mons.h`, `include/constants/battle_frontier_mons.h`, `include/battle_tower.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Non / principalement remonté depuis le projet de base — les commits récents visibles sont anciens travaux de documentation/données Battle Frontier, sans modification SDL2 identifiable.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier contient le catalogue central `gBattleFrontierMons`, avec les Pokémon disponibles aux installations Battle Frontier. Chaque entrée décrit une espèce, quatre attaques, un objet issu d’une table commune, une distribution EV et une nature. Le catalogue est sélectionné par les facilities dans `battle_tower.c`, `battle_factory.c` et `battle_dome.c`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** le fichier est inclus dans `src/battle_tower.c:151` puis les pointeurs `gFacilityTrainerMons` sont basculés vers `gBattleFrontierMons` selon la facility ([src/battle_tower.c:3242](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tower.c:3242), [src/battle_factory.c:540](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_factory.c:540)).
- **Structures & état global :** `struct FacilityMon` possède `species`, `moves[4]`, `itemTableId`, `evSpread` et `nature` ([include/battle_tower.h:27](/home/sakad/Botis/pokeemerald-sdl2pc/include/battle_tower.h:27)). `gBattleFrontierMons[]` est déclaré externe avec un tableau indexé par `NUM_FRONTIER_MONS`.
- **Fonctions clés :** aucune fonction dans ce fichier; les données sont consommées par la génération des équipes Frontier, notamment `FillFrontierTrainerParty()` et les chemins Battle Factory/Dome.
- **Interactions avec le reste du dépôt :** les constantes `FRONTIER_MON_*` viennent de `include/constants/battle_frontier_mons.h`; les IDs objets sont traduits par `gBattleFrontierHeldItems`; les trainers sélectionnent des IDs dans ce catalogue.
- Vérification quantitative: le nombre attendu est `NUM_FRONTIER_MONS == 882` ([include/constants/battle_frontier_mons.h:897](/home/sakad/Botis/pokeemerald-sdl2pc/include/constants/battle_frontier_mons.h:897)); le fichier comporte exactement 882 entrées indexées et 882 occurrences de chaque champ principal (`species`, `moves`, `itemTableId`, `evSpread`, `nature`).

```mermaid
flowchart LR
    C[Constantes FRONTIER_MON_*] --> T[gBattleFrontierMons]
    T --> BT[battle_tower.c]
    T --> BF[battle_factory.c]
    T --> BD[battle_dome.c]
    BT --> P[Équipe adversaire]
    BF --> P
    BD --> P
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture intégrale de la table, vérification du nombre d’entrées et des champs obligatoires.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler. Le fichier est une grande table répétitive, ce qui est normal pour les données originales de Battle Frontier; les dénominations `_1`, `_2`, etc. représentent des variantes d’une même espèce avec différents ensembles de données et ne constituent pas une anomalie sans preuve d’erreur d’index.
