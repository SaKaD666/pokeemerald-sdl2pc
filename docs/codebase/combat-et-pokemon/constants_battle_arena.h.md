# `include/constants/battle_arena.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_arena.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu — l’historique disponible ne montre aucune modification fonctionnelle récente du header; ses changements historiques sont surtout des renames et corrections de typo.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les IDs du dispatch script Battle Arena, les champs de données sauvegardées, les trois catégories de jugement et les états renvoyés par la fenêtre de jugement.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les constantes sont utilisées par `CallBattleArenaFunction`, `Get/SetArenaData`, `BattleArena_ShowJudgmentWindow` et les scripts/macro de la Battle Arena.
- **Structures & état global :** aucune structure n’est déclarée ici. Les données 0–2 sont des discriminants pour `gSaveBlock2Ptr->frontier.arenaPrize/arenaWinStreaks/winStreakActiveFlags`; les résultats pilotent le script de combat.
- **Fonctions clés :** aucune fonction; les familles clés sont `BATTLE_ARENA_FUNC_*`, `ARENA_DATA_*`, `ARENA_CATEGORY_*` et `ARENA_RESULT_*`.
- **Interactions avec le reste du dépôt :** utilisée par [`battle_arena.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_arena.c), les scripts de Battle Frontier Arena et la macro [`asm/macros/battle_frontier/battle_arena.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/battle_arena.inc).

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/battle_arena.h:4-10`, `src/battle_arena.c:378-380` — `BATTLE_ARENA_FUNC_*` couvre 0–6, mais `CallBattleArenaFunction` utilise `gSpecialVar_0x8004` directement comme index sans borne. Un special invalide peut lire hors `sArenaFunctions`.
- Faible — `include/constants/battle_arena.h:12-14`, `src/battle_arena.c:684-731` — `ARENA_DATA_*` est dispatché sans cas `default` dans Get/SetArenaData; une clé script inconnue laisse silencieusement le résultat ou la sauvegarde inchangés.

## 5. Oublis & parties incomplètes
- Rien à signaler: les catégories Mind/Skill/Body et les résultats Running/StepDone/Win/Lost/Tie sont tous utilisés par `BattleArena_ShowJudgmentWindow` et les scripts associés.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_arena.h:20-24` — les états sont numérotés implicitement de 0 à 4 et combinent des états internes (`RUNNING`, `STEP_DONE`) avec des résultats finaux (`PLAYER_WON/LOST/TIE`), sans enum typé ni séparateur de machine à états.
- Faible — `include/constants/battle_arena.h:16-18` — les trois catégories sont des indices 0–2 dans des positions d’affichage fixes; aucun nom de largeur/offset central ne relie ces valeurs aux lignes de la fenêtre.
