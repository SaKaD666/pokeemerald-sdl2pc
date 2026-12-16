# `battle_ai_script_commands.c` + `battle_ai_script_commands.h`

## 1. Carte d'identité
- **Fichiers :** `include/battle_ai_script_commands.h`, `src/battle_ai_script_commands.c`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui (remplacements portage natif/BUGFIX/UBFIX, notamment lecture hold effect et pointeurs 16 bits/scripts)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Interprète bytecode et fonctions utilitaires du Battle AI historique. Il initialise les scores, parcourt les scripts associés aux flags d'entraînement, exécute les commandes, choisit une action ou un move en singles/doubles, et conserve l'historique des moves/abilities/items utilisés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `BattleAI_HandleItemUseBeforeAISetup()` est appelé au début des contrôleurs battle pour préparer `BattleHistory`; `BattleAI_SetupAIData()` initialise les scores et flags; `BattleAI_ChooseMoveOrAction()` exécute les scripts via `BattleAI_DoAIProcessing()` puis retourne move, flee ou watch.
- **Structures & état global :** `AI_ThinkingStruct` vient de `gBattleResources->ai`, `BattleHistory` de `gBattleResources->battleHistory`, la stack depuis `gBattleResources->AI_ScriptsStack`. `gAIScriptPtr` pointe le prochain opcode/argument et `sBattler_AI` garde l'utilisateur courant.
- **Fonctions clés :** `ChooseMoveOrAction_Singles/Doubles()` sélectionnent les meilleurs moves; `BattleAI_DoAIProcessing()` machine à états parcourant les scripts; `sBattleAICmdTable[99]` associe les bytecodes aux handlers; `Cmd_call/Cmd_goto/Cmd_end` exécutent les pointeurs/stack; `Cmd_*` évaluent HP, status, terrain, moves, types, targets et scores.
- **Interactions avec le reste du dépôt :** Appelé directement par les contrôleurs opponent/player_partner, Battle Palace, battle_controllers et battle_gfx_sfx_util. Lit les scripts de `data/battle_ai_scripts.s`, les structures battle, les parties, les histories, les tables move/ability/item et les helpers battle.

```mermaid
flowchart LR
  A[Battle controller] --> B[BattleAI_SetupAIData]
  B --> C[BattleAI_ChooseMoveOrAction]
  C --> D{Singles/Doubles}
  D --> E[BattleAI_DoAIProcessing]
  E --> F[gAIScriptPtr + sBattleAICmdTable]
  F --> G[Scores / aiAction]
  G --> H[Move/Flee/Watch]
```

## 4. Défauts, bugs & risques techniques
- **Opcode non borné:** `sBattleAICmdTable[*gAIScriptPtr]()` indexe directement avec un octet non vérifié (`src/battle_ai_script_commands.c:593-595`). Un script malformé peut lire hors de la table de 99 handlers.
- **Pointeurs bytecode natifs non validés:** `Cmd_call()`, `Cmd_goto()`, branches ptr utilisent `T1_READ_PTR()` pour charger des pointeurs 32/64 bits dans `gAIScriptPtr` sans validation d'alignement/adresse (`src/battle_ai_script_commands.c:2218-2221`). Un script corrompu peut produire un appel ou goto hors zone prévue.
- **Bug cible avec effect move:** dans `Cmd_if_has_move_with_effect()`, hors `BUGFIX`, la boucle vérifie `gBattleMons[sBattler_AI].moves[i]` pour la cible adverse au lieu de `gBattlerTarget` (`src/battle_ai_script_commands.c:1918-1927`). Le fork peut conserver volontairement le glitch si BUGFIX est désactivé.
- **Pile AI non bornée:** `AIStackPushVar()` écrit dans `ptr[size++]` sans vérifier `size < tailleStack` (`src/battle_ai_script_commands.c:2286-2290`). Des scripts récursifs ou malformés avec trop d'appels peuvent dépasser la stack.
- **Division par HP maximum potentiellement nul:** plusieurs commandes HP utilisent `100 * hp / maxHP` sans garde visible sur `maxHP` (`src/battle_ai_script_commands.c:680-760`). Le battler considéré peut avoir déjà 0 HP dans certains chemins.
- **NO-OP historiques nombreux:** opcodes 0x32,0x33,0x52–0x57 sont conservés comme fonctions vides dans la table (`src/battle_ai_script_commands.c:212-249,1560-1566,2186-2208`). Ils peuvent être sémantiquement non supportés dans les scripts modernes.

## 5. Oublis & parties incomplètes
- `AIStackPushVar_cursor()` est explicitement UNUSED et sans chemin actif identifié (`src/battle_ai_script_commands.c:2291-2294`).
- Plusieurs opcodes sont des NOP conservés sans implémentation réelle (`src/battle_ai_script_commands.c:1560-1566,2186-2208`).
- `BattleAI_ChooseMoveOrAction()` restaure `gCurrentMove` mais certains handlers peuvent modifier davantage d'état global battle pendant le calcul; aucune transaction complète n'est effectuée.
- `Cmd_get_weather()` initialise seulement sous BUGFIX; sans BUGFIX, un ancien `funcResult` peut rester après une weather inconnue (`src/battle_ai_script_commands.c:1650-1668`).

## 6. Code bizarre / à revoir
- Le fichier contient les deux chemins `BUGFIX`/`UBFIX`/historique, créant des différences entre port 32/64 bits et bug vanilla (lectures HWORD, immunity glitch, party status): `src/battle_ai_script_commands.c:1450-1510,1803-1861,1918-1927`.
- L'interpréteur utilise macros taille native (`DSIZEPTR`) et pointeurs littéraux dans des tableaux bytecode générés `.s`; le typage 64-bit fork doit être vérifié avec chaque script enregistré.
- `AI_THINKING_STRUCT->score` est un tableau 4 slots mais les doubles exécutent un setup complet par cible puis réutilisent les états sans reseter le contexte directement dans les branches; la machine peut mélanger scores/targets sans une séparation stricte (`src/battle_ai_script_commands.c:448-540`).
