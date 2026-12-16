# `battle_arena.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_arena.c`, `include/battle_arena.h`, `include/constants/battle_arena.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui (masques de palette objet/rendu wide SDL2 pour la fenêtre de jugement et conversion des offsets GBA fixes comme `gBattle_WIN0H`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente les règles de notation du Battle Arena et les opérations script/spéciales associées au défi Frontier. Il calcule les points « Mind », « Skill » et « Body », affiche les icônes de verdict, gère le streak/prix Arena et lit/écrit l’état persistant dans `gSaveBlock2Ptr->frontier`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les scripts Frontier appellent le special `CallBattleArenaFunction` via `BATTLE_ARENA_FUNC_*`; `CallBattleArenaFunction` sélectionne une fonction dans `sArenaFunctions`. Pendant le combat, `BattleArena_InitPoints`, `AddMindPoints`, `AddSkillPoints` et `DeductSkillPoints` mettent à jour l’évaluation. `BattleArena_ShowJudgmentWindow` est pilotée étape par étape avec un pointeur `state` depuis le script battle.
- **Structures & état global :** `gBattleStruct->arenaMindPoints[2]`, `arenaSkillPoints[2]` et `arenaStartHp[2]`; compteurs temporaires dans `gBattleTextBuff1/2`; structures sprite du verdict; `gSaveBlock2Ptr->frontier.challengeStatus`, streak, prize et pause; `gSpecialVar_0x8004..8006` pour l’interface script.
- **Fonctions clés :** `CallBattleArenaFunction`/table `sArenaFunctions`; `BattleArena_ShowJudgmentWindow` machine à états du verdict; `ShowJudgmentSprite` compare les catégories et incrémente le score; `BattleArena_InitPoints`, `AddMindPoints`, `AddSkillPoints`, `DeductSkillPoints`; fonctions sauvegarde/prix/nom adversaire.
- **Interactions avec le reste du dépôt :** appelé depuis `battle_util.c`, `battle_script_commands.c` et les contrôleurs joueur/opposant, ainsi que les scripts `data/specials.inc`/macros Frontier. Les constantes sont dans `include/constants/battle_arena.h`; les données visuelles sont les assets Arena définis dans ce fichier.

```mermaid
flowchart TD
  Script[Script Battle Arena] --> Special[CallBattleArenaFunction]
  Special --> Table[sArenaFunctions]
  Battle[battle_util / battle_script_commands] --> Points[BattleArena_Add*Points]
  Points --> State[gBattleStruct arena*]
  Judgment[BattleArena_ShowJudgmentWindow] --> State
  Judgment --> Verdict[gBattleTextBuff1/2]
  Table --> Save[gSaveBlock2Ptr frontier]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_arena.c:378-381` : `CallBattleArenaFunction` utilise `gSpecialVar_0x8004` comme index de `sArenaFunctions` sans borne ni valeur nulle. Une valeur script invalide peut produire un pointeur hors table ou un crash.
- Moyenne — `src/battle_arena.c:583-586` : `BattleArena_AddMindPoints` accède à `sMindRatings[gCurrentMove]` sans vérifier `gCurrentMove < MOVES_COUNT` et `battler` sans borne. Une donnée battle externe peut dépasser les tableaux.
- Faible — `src/battle_arena.c:525-528` : calcul du score Body avec `(gBattleMons[battler].hp * 100) / hpAtStart[battler]` divise par `arenaStartHp` sans garde contre zéro. Si la valeur initiale peut être zéro pour un battler invalide ou un état non initialisé, la division produit une exception en natif ou un comportement indéfini.
- Faible — `src/battle_arena.c:684-766` : `GetArenaData`/`SetArenaData` utilisent des switches sans cas par défaut; une clé inconnue laisse silencieusement la valeur non définie ou ne modifie rien.

## 5. Oublis & parties incomplètes
- `src/battle_arena.c:654-661` : `UpdateHPAtStart` est explicitement `UNUSED`; son rôle potentiellement utile de mise à jour dynamique des HP initiaux n’est appelé nulle part.
- Aucun autre stub ou TODO identifié.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_arena.c:383-503` : `BattleArena_ShowJudgmentWindow` est une machine à états longue pilotée par une variable externe `state`, avec délais palettes/DMA, sprites et scores dépendant de `gBattleCommunication[0]`/callbacks. Les transitions sont séquentielles mais fragiles si une étape est abandonnée ou appelée hors combat.
- Faible — `src/battle_arena.c:511-561` : les scores Mind/Skill/Body sont dupliqués entre joueurs via `BATTLE_OPPOSITE(battler)` et la mise à jour des totaux utilise `battler != 0` pour choisir l’un des deux tampons texte; le code suppose exactement deux entrants et une convention battler 0/1.
- Faible — `src/battle_arena.c:744-750` : le prix est tiré avec `Random() % ARRAY_COUNT`, alors que les streak seuils 41 et les tables courte/longue sont des règles magiques non centralisées dans une constante.
