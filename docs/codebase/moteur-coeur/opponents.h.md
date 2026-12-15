# `opponents.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/opponents.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (identique au fichier de la base `pokeemerald` comparée dans le workspace)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Déclare les identifiants numériques des dresseurs ordinaires, utilisés à la fois comme indices dans `gTrainers` et pour leurs flags de défaite. Le fichier définit 855 macros contiguës, `TRAINER_NONE` à 0 puis les dresseurs 1 à 854; `TRAINERS_COUNT` vaut 855. `MAX_TRAINERS_COUNT` réserve 864 positions pour le calcul des flags.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header de constantes inclus par `include/constants/trainers.h:4`, lui-même importé par les sources de combat et par les scripts (`data/battle_scripts_1.s:12`, `data/event_scripts.s:54`). À la compilation, `src/data.c:327` inclut `src/data/trainers.h`, où les entrées de `gTrainers` sont désignées par ces macros (`src/data/trainers.h:1,16`).
- **Structures & état global :** Aucun état ni fonction dans ce header. Il définit les macros `TRAINER_*`, le compteur `TRAINERS_COUNT` et la capacité `MAX_TRAINERS_COUNT` (`include/constants/opponents.h:864-865`).
- **Fonctions clés :** Sans fonction. `GetTrainerAFlag` / `GetTrainerBFlag` et `HasTrainerBeenFought`, `SetTrainerFlag`, `ClearTrainerFlag` transforment un ID en flag en ajoutant `TRAINER_FLAGS_START` (`src/battle_setup.c:999-1006,1320-1332`).
- **Interactions avec le reste du dépôt :** `include/constants/trainers.h` ajoute les identifiants spéciaux et ceux du Battle Frontier; `src/data/trainers.h` fournit la table de données indexée par les IDs ordinaires. La plage des flags est définie par `include/constants/flags.h:1340-1348`. Fiches liées : [trainers.h](trainers.h.md), [flags.h](flags.h.md).
- **Historique du fork :** Le fichier est identique à `../pokeemerald/include/constants/opponents.h`; son historique dans ce dépôt remonte aux changements upstream sur les identifiants et les flags.

## 4. Défauts, bugs & risques techniques
- **Risque de dépassement futur, non observé actuellement :** les IDs ordinaires vont jusqu'à 854 et `MAX_TRAINERS_COUNT` vaut 864, laissant neuf indices (855-863). Les fonctions de flags ajoutent l'ID sans vérifier cette borne (`src/battle_setup.c:1001,1006,1322,1327,1332`). Un nouvel ID 864 produirait le flag `0x860`, qui est `SYSTEM_FLAGS` (`include/constants/flags.h:1343-1348`); toute hausse doit donc synchroniser le compte, la capacité et la disposition des flags.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.