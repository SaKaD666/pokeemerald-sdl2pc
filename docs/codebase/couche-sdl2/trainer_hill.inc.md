# `trainer_hill.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/trainer_hill.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — conflits résolus lors du merge `pret` (`4f06d8c2d`) ; aucune divergence fonctionnelle spécifique au portage SDL2.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`trainerhill_*`) pour la Tour des Dresseurs (Trainer Hill), afin d'appeler les fonctions C correspondantes via `special CallTrainerHillFunction`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:7`. Chaque macro prépare `VAR_0x8004` (`TRAINER_HILL_FUNC_*`), éventuellement `VAR_0x8005` (`trainerhill_setmode`), puis appelle `special CallTrainerHillFunction` (`src/trainer_hill.c:273`).
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005` (et `VAR_RESULT`, `STR_VAR_1`–`STR_VAR_3` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `trainerhill_start`, `trainerhill_resumetimer`, `trainerhill_finaltime`, `trainerhill_gettime`, `trainerhill_lost`, `trainerhill_getstatus`, `trainerhill_getwon`, `trainerhill_setmode` (`asm/macros/trainer_hill.inc:2-47`, `98-108`) : chronomètre, état et mode du challenge.
  - `trainerhill_getownerstate`, `trainerhill_giveprize`, `trainerhill_allfloorsused`, `trainerhill_inchallenge`, `trainerhill_postbattletext`, `trainerhill_settrainerflags` (`asm/macros/trainer_hill.inc:8-17`, `50-77`) : récompenses, étages et dresseurs.
  - `trainerhill_getsaved`, `trainerhill_setsaved`, `trainerhill_clearsaved` (`asm/macros/trainer_hill.inc:80-95`) : état de sauvegarde du challenge.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:7`.
  - Dispatché côté C par `CallTrainerHillFunction` dans `src/trainer_hill.c:273` (déclaré dans `include/trainer_hill.h:46`, enregistré dans `data/specials.inc:524`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `trainerhill_getusingereader` (`asm/macros/trainer_hill.inc:56-59`) est documentée comme neutralisée (`Unknown, dummied`), ne faisant que mettre `VAR_RESULT` à `0`.

## 6. Code bizarre / à revoir
Rien à signaler.
