# `include/constants/battle_tent_trainers.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_tent_trainers.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — les noms ont été ajoutés au fork en 2020 pour identifier les tables de trainers des trois Battle Tents; aucune modification SDL2 propre n’est visible.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header fournit les indices nommés des 30 adversaires de chaque Battle Tent. Les IDs servent d’index commun dans les tableaux Slateport, Verdanturf et Fallarbor et dans les sélections aléatoires qui empêchent de refaire le même adversaire dans un défi.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `GetBattleTentTrainerId` choisit 0–29 selon `VAR_FRONTIER_FACILITY`, puis `SetNextBattleTentOpponent` configure le sprite et mémorise l’adversaire; dans Slateport, `GenerateOpponentMons` choisit aussi un trainer sans répétition sur la durée du challenge.
- **Structures & état global :** les macros n’ajoutent aucune structure. Elles indexent `gSlateportBattleTentTrainers`, `gVerdanturfBattleTentTrainers` et `gFallarborBattleTentTrainers`, des tableaux `struct BattleFrontierTrainer` contenant nom, classe, discours et monset.
- **Fonctions clés :** aucune fonction déclarée; `NUM_BATTLE_TENT_TRAINERS=30` dimensionne les trois tableaux et borne les tirages aléatoires dans `battle_tent.c` et `battle_tower.c`.
- **Interactions avec le reste du dépôt :** [`src/data/battle_frontier/battle_tent.h`](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_frontier/battle_tent.h:510) définit les données; [`src/battle_tent.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tent.c:356) utilise le compteur pour Slateport; [`src/battle_tower.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tower.c:3312) utilise les tables selon le facility.

```mermaid
flowchart LR
  A[VAR_FRONTIER_FACILITY] --> B[GetBattleTentTrainerId]
  B --> C[Random % 30]
  C --> D{Tente}
  D -->|Factory| E[gSlateportBattleTentTrainers]
  D -->|Palace| F[gVerdanturfBattleTentTrainers]
  D -->|Arena| G[gFallarborBattleTentTrainers]
  E --> H[Trainer / monset]
  F --> H
  G --> H
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte: les trois familles ont exactement 30 IDs continus de 0 à 29, et une comparaison automatisée confirme les 30 labels de chaque famille dans les trois tableaux correspondants sans manque ni entrée extra.

## 5. Oublis & parties incomplètes
- Rien à signaler: `NUM_BATTLE_TENT_TRAINERS=30` correspond bien aux trois dimensions des tableaux; aucun TODO ou stub n’est présent dans ce header.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_tent_trainers.h:4-95` — les trois ensembles réutilisent exactement les valeurs 0–29 pour des trainers différents sans espace de nom numérique global; une constante Slateport ne doit pas être passée à une table Verdanturf/Fallarbor malgré la même valeur.
- Faible — `include/constants/battle_tent_trainers.h:97` — un seul compteur partagé suppose que les trois catalogues restent identiquement dimensionnés à 30; une modification future de l’un impose une divergence structurelle ou une sentinelle séparée.
