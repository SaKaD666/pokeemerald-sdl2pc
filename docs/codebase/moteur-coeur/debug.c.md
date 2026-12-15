# `debug.c`

## 1. Carte d'identité
- **Fichiers :** `src/debug.c`, `include/debug.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajout complet par le fork, conditionné par `#ifdef BOTIS_DEBUG_TOOLS`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Implémente le menu de débogage en jeu (`Debug_ShowMainMenu`) activé par la macro `BOTIS_DEBUG_TOOLS` (`Makefile:300`). Il permet de tester rapidement le jeu : soigner l'équipe, maxer l'argent, donner des objets de test, débloquer les badges et les chaussures de course, remplir le Pokédex National et se téléporter vers les villes principales ou la Zone de Combat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé depuis `src/field_control_avatar.c:208` lors d'une combinaison d'entrée en overworld. Crée une fenêtre (`AddWindow`) et une `Task` (`DebugTask_HandleMainMenuInput` à priorité `3`) pilotant un `ListMenu`.
- **Structures & état global :**
  - `struct DebugWarpTarget` (`src/debug.c:147-153`) : couple `(mapGroup, mapNum, x, y)` pour les 17 destinations de `sDebugWarpTargets`.
  - `sDebugMenuWindowTemplate` et `sDebugWarpWindowTemplate` (`src/debug.c:176-196`) : fenêtres sur `bg = 0`, `paletteNum = 15`, `baseBlock = 0x0030`.
- **Fonctions clés :**
  - `Debug_ShowMainMenu` (`src/debug.c:242-263`) : masque la popup de nom de carte, charge les graphismes de bordure, initialise le `ListMenu` et la tâche d'entrée.
  - `Debug_DestroyMenu` (`src/debug.c:265-271`) : détruit le `ListMenu`, nettoie la fenêtre et détruit la `Task`.
  - Actions (`src/debug.c:293-415`) : `DebugAction_HealParty`, `DebugAction_FillPokedex` (débloque le Pokédex National et marque tous les Pokémon vus/capturés), `DebugAction_MaxMoney`, `DebugAction_GiveTestItems`, `DebugAction_UnlockBadgesAndShoes`, `DebugAction_QuickWarp` (ouvre le sous-menu `DebugTask_HandleWarpMenuInput` qui appelle `SetWarpDestination` + `DoWarp`), `DebugAction_Cancel`.
- **Interactions avec le reste du dépôt :**
  - `src/field_control_avatar.c:208` (appelant).
  - `window.c`, `list_menu.c`, `task.c`, `overworld.c`, `pokedex.c`, `item.c`, `money.c`, `event_data.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
