# `include/constants/game_stat.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/game_stat.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (changement de permissions dans `40d09fdcf` + merges `pret` ; contenu issu de `pret/pokeemerald`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les identifiants des statistiques de jeu (`GAME_STAT_SAVED_GAME` = `0` à `GAME_STAT_PLAYED_BERRY_CRUSH` = `51`) stockées dans `gSaveBlock1Ptr->gameStats[NUM_GAME_STATS]`, ainsi que les bornes `NUM_USED_GAME_STATS` (`52`) et `NUM_GAME_STATS` (`64`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par `src/overworld.c`, `src/save.c`, `src/scrcmd.c`, `src/battle_main.c` et les écrans de statistiques / Trainer Card.
- **Structures & état global :** Aucune structure ni variable globale ; uniquement des `#define` (`0..51`, `NUM_USED_GAME_STATS = 52`, `NUM_GAME_STATS = 64`).
- **Interactions avec le reste du dépôt :** Indexe le tableau `gameStats` de `SaveBlock1` via `IncrementGameStat()` / `GetGameStat()`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `include/constants/game_stat.h:26,35` : `GAME_STAT_UNKNOWN_22` (`22`) et `GAME_STAT_UNKNOWN_31` (`31`) non nommés (héritage `pret/pokeemerald`).

## 6. Code bizarre / à revoir
Rien à signaler.
