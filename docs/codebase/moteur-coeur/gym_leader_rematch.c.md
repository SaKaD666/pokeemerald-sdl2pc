# `gym_leader_rematch.c`

## 1. Carte d'identité
- **Fichiers :** `src/gym_leader_rematch.c`, `include/gym_leader_rematch.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère le déclenchement aléatoire des revanches (rematches) contre les Champions d'Arène après la Ligue Pokémon (`FLAG_SYS_GAME_CLEAR`), en sélectionnant le prochain champion disponible au palier de revanche le plus bas.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `UpdateGymLeaderRematch()` est appelé après les combats sauvages/dresseurs (`src/battle_setup.c:969, 975`) et à la Tour de Combat (`src/battle_tower.c:1975`).
- **Structures & état global :**
  - Lit/écrit `gSaveBlock1Ptr->trainerRematches[data[i]]` (`src/gym_leader_rematch.c:51, 83`).
  - Utilise `gRematchTable` (`src/gym_leader_rematch.c:99`).
  - Deux listes statiques : `GymLeaderRematches_AfterNewMauville` (8 champions, jusqu'au palier 5) et `GymLeaderRematches_BeforeNewMauville` (7 champions sans Wattson, limité au palier 1).
- **Fonctions clés :**
  - `UpdateGymLeaderRematch()` (`src/gym_leader_rematch.c:32-41`) : vérifie `FLAG_SYS_GAME_CLEAR` et tire une probabilité `(Random() % 100) <= 30` (31 %), puis délègue selon `FLAG_WATTSON_REMATCH_AVAILABLE`.
  - `UpdateGymLeaderRematchFromArray()` (`src/gym_leader_rematch.c:43-92`) : trouve le `lowestRematchIndex` parmi les champions sans revanche active, puis en choisit un aléatoirement à ce palier.
  - `GetRematchIndex(trainerIdx)` (`src/gym_leader_rematch.c:94-105`) : parcourt les 5 paliers dans `gRematchTable[trainerIdx].trainerIds[i]` via `HasTrainerBeenFought()`.
- **Interactions avec le reste du dépôt :** Appelé par `battle_setup.c` et `battle_tower.c` ; dépend de `event_data.c`, `random.c`, `battle_setup.c` (`HasTrainerBeenFought`, `gRematchTable`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
