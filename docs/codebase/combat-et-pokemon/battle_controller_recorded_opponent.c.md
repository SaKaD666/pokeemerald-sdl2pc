# `battle_controller_recorded_opponent.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controller_recorded_opponent.c` (aucun header dédié; API via `include/battle_controllers.h`)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adaptation SDL2/portable des graphismes et suppression des branches GBA obsolètes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Contrôleur de l'adversaire pendant la lecture d'un combat enregistré. Il affiche les Pokémon adverses, anime les actions et lit les décisions déjà enregistrées dans `recorded_battle.c` pour renvoyer action, move/cible ou switch au moteur battle sans lancer d'IA interactive.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetControllerToRecordedOpponent` affecte `RecordedOpponentBufferRunCommand` à `gBattlerControllerFuncs[gActiveBattler]`. À chaque commande active, le contrôleur dépêche `gBattleBufferA[gActiveBattler][0]` vers `sRecordedOpponentBufferCommands`. Les choix lisent `RecordedBattle_GetBattlerAction`.
- **Structures & état global :** `gEnemyParty`, `gBattlerPartyIndexes`, `gBattleBufferA/B`, `gBattleStruct`, `gBattleControllerExecFlags`, sprites/healthboxes, records dans `recorded_battle.c`.
- **Fonctions clés :** dispatch et fin, handlers Get/Set mon data, sprites/switch/animation/bar/text/status, `RecordedOpponentHandleChooseAction`, `RecordedOpponentHandleChooseMove`, `RecordedOpponentHandleChoosePokemon`, `RecordedBattle_GetBattlerAction`.
- **Interactions avec le reste du dépôt :** dépend de `battle_controllers.c`, `recorded_battle.c`, `battle_main.c`, `battle_interface.c`, `battle_anim.c`, `battle_message.c`, `pokemon.c`, sprites/tasks.

```mermaid
flowchart TD
    Playback[recorded_battle] --> Action[RecordedBattle_GetBattlerAction]
    Core[battle_main / scripts] --> BufferA[gBattleBufferA[recorded opponent]]
    BufferA --> Dispatch[sRecordedOpponentBufferCommands]
    Dispatch --> Choice[RecordedOpponentHandleChoose*]
    Choice --> Action
    Choice --> BufferB[BtlController_Emit*]
    Dispatch --> Visual[sprites / health / text]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_controller_recorded_opponent.c:1091-1097` : `RecordedOpponentHandleSetRawMonData` utilise offset/size du buffer sans bornes pour écrire dans `gEnemyParty`.
- Moyenne — `src/battle_controller_recorded_opponent.c:848-850` : `RecordedOpponentHandleGetRawMonData` est un stub sans lecture ni réponse de données.
- Moyenne — `src/battle_controller_recorded_opponent.c:517-540` : tampon fixe de données mon prévu pour deux Pokémon mais plusieurs slots peuvent être ajoutés via le masque; le cumul n'est pas borné.
- Faible — `src/battle_controller_recorded_opponent.c:1415-1431` : move index et target sont lus comme deux octets indépendants sans bornes; un record malformé peut produire un move hors table ou une cible hors battlers.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_controller_recorded_opponent.c:848-850` : GET raw mon data absent.
- Faible — `src/battle_controller_recorded_opponent.c:190` : `CompleteOnBankSpriteCallbackDummy2` est conservée avec `UNUSED`.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_controller_recorded_opponent.c:517-1097` : duplication du mapping exhaustif `REQUEST_*` pour la lecture/écriture des Pokémon ennemis.
- Faible — `src/battle_controller_recorded_opponent.c:1406-1431` : replay action/move mélange des appels successifs à `RecordedBattle_GetBattlerAction`, dont toute fin de flux déclenche une sortie automatique du combat via [recorded_battle.c:208](/home/sakad/Botis/pokeemerald-sdl2pc/src/recorded_battle.c:208).
