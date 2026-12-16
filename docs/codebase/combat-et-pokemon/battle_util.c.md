# `battle_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_util.c`, `include/battle_util.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui. Le fork ajoute les effets d’objets modernes comme Life Orb, Choice Specs/Scarf, Assault Vest et Air Balloon. `git log -p -n 5` confirme une modification récente de `IsBattlerGrounded` pour tenir compte de `HOLD_EFFECT_AIR_BALLOON`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Regroupe une grande partie du moteur utilitaire battle : actions de tour, fuite, choix de moves, limitations, ciblage, effets de talents/objets, transitions de fin de tour, annulation de moves, guérisons et fonctions de mapping des battlers. Presque tous les contrôleurs, scripts battle et modules IA utilisent ses fonctions.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les handlers `HandleAction_*` sont appelés par la boucle d’action battle; `AtkCanceler_UnableToUseMove`, `DoBattlerEndTurnEffects`, `DoFieldEndTurnEffects`, `AbilityBattleEffects` et `ItemBattleEffects` sont déclenchés pendant les scripts battle; `GetMoveTarget` choisit les cibles avant l’exécution.
- **Structures & état global :** `gBattleMons[MAX_BATTLERS_COUNT]`, party indexes, flags absent, `gBattlerAttacker/Target/Active`, `gBattleStruct`, disable/protect/side timers, move/ability/item tables et battle communication. Le fichier manipule aussi directement les stacks/callbacks battle scripts.
- **Fonctions clés :** handlers d’action; `GetBattlerForBattleScript`; `PressurePPLose*`; `MarkBattlerForControllerExec`; `CheckMoveLimitations/AreAllMovesUnusable`; `DoField/BattlerEndTurnEffects`; `HandleFaintedMonActions`; `AtkCanceler_UnableToUseMove`; `AbilityBattleEffects`/`ItemBattleEffects`; `GetMoveTarget`; `IsBattlerGrounded`.
- **Interactions avec le reste du dépôt :** appelé massivement par `battle_main.c`, `battle_script_commands.c`, `battle_controller_*`, `battle_ai_*`, `battle_tv.c`, `battle_anim.c` et les scripts battle; dépend des structs de `battle.h`, des constantes abilities/items/moves/status/hold effects et des tableaux battle scripts.

```mermaid
flowchart TD
  Loop[Boucle battle / action] --> Handler[HandleAction_*]
  Handler --> Target[GetMoveTarget]
  Handler --> Move[AtkCanceler_UnableToUseMove]
  Move --> Scripts[BattleScriptExecute]
  Turn[Fin de tour] --> Field[DoFieldEndTurnEffects]
  Turn --> Battler[DoBattlerEndTurnEffects]
  Battler --> Ability[AbilityBattleEffects]
  Battler --> Item[ItemBattleEffects]
  Ability --> Scripts
  Item --> Scripts
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_util.c:393-401` : en build sans `UBFIX`, `AI_ITEM_GUARD_SPEC` peut affecter `gBattleCommunication[MULTISTRING_CHOOSER] = 2` dans un double battle. Le commentaire du fichier indique que l’index est hors des tables `gMistUsedStringIds/gFocusEnergyUsedStringIds`, produisant un message incorrect/accès hors tableau.
- Moyenne — `src/battle_util.c:3892-3903` : `GetMoveTarget(MOVE_TARGET_SELECTED)` boucle avec `Random() % gBattlersCount` jusqu’à trouver une cible valide, mais ne vérifie pas que le battle contient au moins une cible non-attacker, alliée/opposée et présente. Si aucune cible valide existe, la boucle peut ne jamais terminer.
- Moyenne — `src/battle_util.c:576-589` : `HandleAction_ThrowPokeblock` dérive un index de `sPkblToEscapeFactor` depuis `gBattleCommunication[MULTISTRING_CHOOSER]` sans validation du contenu du buffer. Une valeur hors `[0..2]` indexe hors la sous-table.
- Faible — `src/battle_util.c:4090-4101` : `IsBattlerGrounded` derefère `gBattleMons[battler]` sans borne sur `battler`; un battler invalide peut être utilisé directement par un appelant externe.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_util.c:831-838` : `MarkAllBattlersForControllerExec` est explicitement UNUSED et n’a aucun appel actif identifié.
- Faible — `include/battle_util.h:23` : `ITEMEFFECT_DUMMY` est déclaré « unused, empty » et son handler `ITEMEFFECT_DUMMY` reste sans effet utile.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_util.c:1-35` : le commentaire indique que la première partie du fichier provient historiquement de `battle_main.c`; les sections sont donc mêlées sans frontière source claire.
- Faible — `src/battle_util.c:407-800` : les fonctions battle contiennent de nombreuses boucles et switches pilotes par `gBattlerAttacker/Target/Active`, avec redirections de stack/script difficiles à suivre.
