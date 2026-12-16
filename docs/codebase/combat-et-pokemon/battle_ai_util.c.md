# `battle_ai_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_ai_util.c`, `include/battle_ai_util.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout complet fork des helpers utilitaires IA et allocation de `gAiLogicData`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les primitives communes utilisées par les systèmes IA modernes/distill du fork: test de battler vivant, capacité, objet tenu, présence de move/effect et types. Il possède aussi l’instance globale centrale `gAiLogicData`, partagée avec `battle_ai_main.c` et les modules IA ajoutés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les fonctions sont appelées directement par les modules `battle_ai_distill.c`, `battle_ai_distill_student.c`, `battle_ai_items.c`, `battle_ai_switch.c` et `battle_ai_field_statuses.c` lors du calcul ou de la simulation IA.
- **Structures & état global :** `sAiLogicData` est une instance statique de `struct AiLogicData`; `gAiLogicData` pointe dessus. Les helpers lisent `gBattlersCount`, `gBattleMons`, `gBattlerPositions` et `gBattleMoves`.
- **Fonctions clés :** `IsBattlerAlive` et `AI_GetAbility` bornent explicitement `battler` via `gBattlersCount`; `AI_GetHoldEffect` retourne un effet d’objet; `AI_IsAbilityOnSide` parcourt les battlers vivants d’une même side; `AI_HasMove`/`AI_HasMoveEffect` inspectent les quatre moves; `AI_GetBattlerType` borne le slot de type; `AI_IsBattlerType` compare les deux types.
- **Interactions avec le reste du dépôt :** dépend de `battle.h`, `battle_ai_main.h`, `battle_util.h`, `battle_main.h`, `item.h` et des constantes capacités/moves. Alimente les modules distill, IA switch/items et scores météo.

```mermaid
flowchart LR
  Distill[AI distill/student/items/switch] --> Util[battle_ai_util.c]
  Util --> Mons[gBattleMons]
  Util --> Count[gBattlersCount]
  Util --> Positions[gBattlerPositions]
  Util --> Moves[gBattleMoves]
  Util --> Logic[gAiLogicData]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_ai_util.c:36-45` : `AI_IsAbilityOnSide` calcule `gBattlerPositions[battler]` sans vérifier `battler < gBattlersCount`. Un battler externe peut provoquer une lecture hors tableaux.
- Moyenne — `src/battle_ai_util.c:48-56` : `AI_HasMove` accède directement à `gBattleMons[battler].moves` sans borne sur `battler`.
- Moyenne — `src/battle_ai_util.c:59-68` : `AI_HasMoveEffect` lit `gBattleMons[battler]` sans borne, puis utilise `gBattleMoves[move].effect` sans vérifier `move < MOVES_COUNT`.
- Moyenne — `src/battle_ai_util.c:78-81` : `AI_IsBattlerType` accède à `gBattleMons[battler]` sans borne, contrairement à `AI_GetBattlerType` qui vérifie son entrée.

## 5. Oublis & parties incomplètes
- `gAiLogicData` est seulement alloué ici; aucun emplacement de ce fichier ne réinitialise explicitement toute la structure avant chaque décision. Les simulations pourront hériter d’anciennes valeurs si les modules appelants ne nettoient pas tous les champs.
- Aucun autre stub ou TODO identifié.

## 6. Code bizarre / à revoir
- Faible — `src/battle_ai_util.c:15-81` : certaines fonctions protègent les battlers et d’autres non, malgré une API homogène. Cette asymétrie facilite les oublis lorsque les helpers seront appelés depuis de nouveaux chemins distill.
- Faible — `include/battle_ai_util.h:7-14` : l’API expose un mélange de noms génériques `IsBattlerAlive` et préfixés `AI_*`, sans groupe documentaire indiquant les bornes garanties.
