# `qol_field_moves.c`

## 1. Carte d'identité
- **Fichiers :** `src/qol_field_moves.c`, `include/qol_field_moves.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajouté intégralement par le fork dans le commit `5a75a0144`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Implémente le système QoL (*Quality of Life*) de capacités de terrain (CS/CT : Coupe, Éclate-Roc, Force, Surf, Cascade, Plongée, Flash, Vol). Il permet d'utiliser ces capacités directement dans l'overworld ou depuis le menu Start dès qu'un Pokémon de l'équipe connaît l'attaque **ou peut l'apprendre via CT/CS**, sans avoir besoin de lui enseigner la capacité ni même de posséder la CT/CS, sous réserve d'avoir le badge requis.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `CanUseCut`, `UseCut`, `CanUseRockSmash`, `UseRockSmash`, `CanUseStrength`, `UseStrength`, `CanUseSurf`, `UseSurf`, `CanUseWaterfall`, `UseWaterfall`, `CanUseDiveDown`, `CanUseDiveEmerge`, `UseDive` sont appelées lors des interactions dans l'overworld (`src/field_control_avatar.c`, `src/field_player_avatar.c`).
  - `TryUseFlash()` est appelée automatiquement dans `src/overworld.c:1984` lors de l'entrée dans une carte sombre.
  - `CanUseFly()` et `UseFly()` sont appelées depuis le menu Start (`src/start_menu.c:356,388,408,854`) pour afficher l'option Vol et ouvrir la carte (`CB2_OpenFlyMap`).
- **Structures & état global :**
  - Lit `gPlayerParty` (`struct Pokemon`), `gMapHeader.mapType`, `gFieldEffectArguments[0]` (reçoit l'index du Pokémon dans l'équipe), et les flags de badges (`FLAG_BADGE01_GET` à `FLAG_BADGE08_GET`, `FLAG_SYS_USE_STRENGTH`).
- **Fonctions clés :**
  - `GetTmHmIndexForMove(u16 move)` (`src/qol_field_moves.c:22`) : parcourt `ITEM_TM01` à `ITEM_TM01 + NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES - 1` pour trouver l'index CT/CS d'une attaque.
  - `GetPartyIndexForFieldMove(u16 move)` (`src/qol_field_moves.c:35`) : parcourt `gPlayerParty` (en ignorant les emplacements vides et les œufs) et retourne l'index du premier Pokémon qui connaît `move` ou pour lequel `CanMonLearnTMHM(mon, tmIdx)` est vrai.
  - `UseFieldMoveScript(u16 move, const u8 *script)` (`src/qol_field_moves.c:78`) : stocke `partyIndex` dans `gFieldEffectArguments[0]` et retourne le script d'événement associé (`EventScript_Use*` ou `EventScript_QoLUse*`).
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/field_control_avatar.c`, `src/field_player_avatar.c`, `src/overworld.c:1984`, `src/start_menu.c`.
  - Utilise `EventScript_QoLUseSurf` (`data/scripts/surf.inc:16`), `EventScript_QoLUseWaterfall` (`data/scripts/field_move_scripts.inc:207`), `EventScript_QoLUseDive` (`data/scripts/field_move_scripts.inc:247`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Macro commentée inutilisée :** `//#define QOL_NO_MESSAGING` (`include/qol_field_moves.h:4`) est laissée commentée dans le header sans aucune référence dans le code.

## 6. Code bizarre / à revoir
- **Paramètres inutilisés :** `CanUseCut(s16 x, s16 y)` (`src/qol_field_moves.c:89`) et `CanUseRockSmash(s16 x, s16 y)` (`src/qol_field_moves.c:99`) acceptent des coordonnées `x, y` qui ne sont jamais utilisées.
- **Recherche linéaire répétée :** `GetTmHmIndexForMove()` (`src/qol_field_moves.c:22-33`) parcourt toutes les CT/CS à chaque appel et suppose que `ITEM_TM01..ITEM_HM08` sont contigus dans `constants/items.h`.
