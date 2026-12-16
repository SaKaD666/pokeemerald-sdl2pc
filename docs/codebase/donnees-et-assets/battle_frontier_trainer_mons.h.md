# `src/data/battle_frontier/battle_frontier_trainer_mons.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_frontier/battle_frontier_trainer_mons.h`, `include/constants/battle_frontier_mons.h`, `src/data/battle_frontier/battle_frontier_mons.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — modifié historiquement pour aligner les macros, nettoyer les commentaires et normaliser les données; aucune modification SDL2 explicite identifiée dans les commits récents.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier définit les ensembles possibles de Pokémon pour les trainers Battle Frontier. Il contient 120 macros de groupes de Pokémon, puis 300 tableaux individuels `gBattleFrontierTrainerMons_*` terminés par `0xFFFF` (`-1` dans les données source). Ces ensembles sont affectés aux structures de trainer via leur pointeur `monSet`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/battle_tower.c:149` avec les données Battle Frontier. `FillTrainerParty()` lit `gFacilityTrainers[...].monSet` et choisit aléatoirement jusqu’à remplir l’équipe ([src/battle_tower.c:1638](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tower.c:1638), [src/battle_tower.c:1686](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tower.c:1686)).
- **Structures & état global :** `BattleFrontierTrainer` contient `const u16 *monSet` ([include/battle_tower.h:18](/home/sakad/Botis/pokeemerald-sdl2pc/include/battle_tower.h:18)). Les macros développent des listes d’indices `FRONTIER_MON_*`; les valeurs sont ensuite résolues dans `gBattleFrontierMons[]`.
- **Fonctions clés :** aucune fonction dans ce fichier. `GetRandomFrontierMonFromSet()` parcourt jusqu’au sentinel puis choisit un index aléatoire; en mode Level 50 elle rejette les index supérieurs à `FRONTIER_MONS_HIGH_TIER` ([src/battle_tower.c:1793](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tower.c:1793)).
- **Interactions avec le reste du dépôt :** dépend de `battle_frontier_mons.h` pour la résolution des espèces et des paramètres des Pokémon; dépend des constantes `FRONTIER_MON_*`; ses tableaux sont connectés aux structures trainers définies dans `battle_frontier_trainers.h`.
- Vérification automatique: 120 macros de groupes, 300 tableaux de trainer et 877 symboles FRONTIER_MON uniques référencés; aucune référence vers un identifiant absent des 882 constantes du catalogue n’a été trouvée.

```mermaid
flowchart LR
    G[Macros FRONTIER_MONS_*] --> A[Tableaux gBattleFrontierTrainerMons_*]
    T[battle_frontier_trainers.h] --> P[monSet]
    A --> P
    P --> BT[FillTrainerParty / GetRandomFrontierMonFromSet]
    BT --> M[gBattleFrontierMons[]]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut confirmé après vérification croisée des noms référencés avec les 882 constantes `FRONTIER_MON_*` et du parcours sentinel utilisé par le moteur.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Une variante `FRONTIER_MONS_YOUNGSTER_LASS_2_NO_DUGTRIO` est explicitement séparée parce qu’un trainer « Youngster/Lass » n’utilise pas Dugtrio ([src/data/battle_frontier/battle_frontier_trainer_mons.h:1824](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_frontier/battle_frontier_trainer_mons.h:1824)). Cette exception est nommée puis recomposée dans `_2`, ce qui est lisible mais fragile lors d’ajouts futurs: il faut éviter qu’une variante ignore accidentellement le sentinel final. La combinaison est actuellement cohérente.
