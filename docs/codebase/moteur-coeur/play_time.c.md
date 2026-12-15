# `play_time.c`

## 1. Carte d'identité
- **Fichiers :** `src/play_time.c`, `include/play_time.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — Uniquement les permissions de `include/play_time.h` passées à `100755` dans le commit `40d09fdcf` (code identique à `pret`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère le compteur de temps de jeu affiché dans la sauvegarde et le menu (`playTimeHours`, `playTimeMinutes`, `playTimeSeconds`, `playTimeVBlanks` dans `gSaveBlock2Ptr`), cadencé à 60 VBlanks par seconde et plafonné à `999:59:59`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `PlayTimeCounter_Reset()` est appelé dans [`src/new_game.c:170`](new_game.c.md) lors de l'initialisation d'une nouvelle partie.
  - `PlayTimeCounter_Start()` est appelé dans `src/overworld.c:1686, 1914` à l'entrée en jeu ou au chargement d'une sauvegarde.
  - `PlayTimeCounter_Update()` est appelé à chaque frame dans `src/main.c:134`.
- **Structures & état global :**
  - `sPlayTimeCounterState` (`static u8`, `STOPPED` / `RUNNING` / `MAXED_OUT`).
  - Champs `playTimeHours`, `playTimeMinutes`, `playTimeSeconds`, `playTimeVBlanks` de `gSaveBlock2Ptr`.
- **Fonctions clés :**
  - `PlayTimeCounter_Reset()` : passe l'état à `STOPPED` et remet les 4 compteurs à 0.
  - `PlayTimeCounter_Start()` : passe l'état à `RUNNING` (ou `MAXED_OUT` via `PlayTimeCounter_SetToMax()` si `playTimeHours > 999`).
  - `PlayTimeCounter_Stop()` : passe l'état à `STOPPED`.
  - `PlayTimeCounter_Update()` : incrémente `playTimeVBlanks` (0–59) → `playTimeSeconds` (0–59) → `playTimeMinutes` (0–59) → `playTimeHours` (plafonné à 999).
  - `PlayTimeCounter_SetToMax()` : fige le compteur à `999:59:59` (59 VBlanks) et passe l'état à `MAXED_OUT`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `include/play_time.h` possède les permissions exécutables (`100755`) depuis le commit `40d09fdcf`.
