# `include/constants/rematches.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/rematches.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajouté lors du commit `3f49c5cba Fix trainer match call flags`, issu de `pret/pokeemerald`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit l'énumération des identifiants de revanches de dresseurs (`REMATCH_ROSE` à `REMATCH_WALLACE`, et la borne `REMATCH_TABLE_ENTRIES`) ainsi que les seuils `REMATCH_SPECIAL_TRAINER_START` (`REMATCH_WALLY_VR`) et `REMATCH_ELITE_FOUR_ENTRIES` (`REMATCH_SIDNEY`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par `src/battle_setup.c`, `src/match_call.c`, `src/pokenav_match_call_data.c` et les scripts de revanches.
- **Structures & état global :** Énumération anonyme (`include/constants/rematches.h:4-84`) + 2 `#define` de bornes (`86-87`).
- **Interactions avec le reste du dépôt :** Indexe `gRematchTable` et les flags de revanches dans `SaveBlock1`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
