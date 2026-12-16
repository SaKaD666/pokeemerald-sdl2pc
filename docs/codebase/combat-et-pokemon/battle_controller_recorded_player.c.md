# `battle_controller_recorded_player.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controller_recorded_player.c` (aucun header dédié; dispatch déclaré via `include/battle_controllers.h`)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — alignement SDL2 des plateformes, trainer/sprites/party summaries; plusieurs ajustements récents de coordonnées en doubles/multi; suppression de branches GBA obsolètes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Contrôleur du joueur pendant la lecture d'un combat enregistré. Il reproduit les commandes du playback côté équipe joueur: affichage Pokémon/trainer, barres, animations, textes, puis lit les décisions enregistrées pour action, attaque/cible, objet ou switch.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetControllerToRecordedPlayer` installe `RecordedPlayerBufferRunCommand` dans `gBattlerControllerFuncs[gActiveBattler]`. Le callback dépêche les opcodes de `gBattleBufferA`; les handlers de choix lisent `RecordedBattle_GetBattlerAction`; les opérations graphiques utilisent les mêmes callbacks asynchrones que les contrôleurs normaux.
- **Structures & état global :** `gPlayerParty`, `gBattlerPartyIndexes`, `gBattleBufferA/B`, `gBattleCommunication`, `gBattleStruct`, `gBattlerControllerFuncs`, `gBattleControllerExecFlags`, sprites/healthboxes/tasks et records de `recorded_battle.c`.
- **Fonctions clés :** dispatch/finish; handlers mon data/sprite/switch/animation/bar/text/status; `ChooseActionInBattlePalace`; `RecordedPlayerHandleChooseAction/Move/Pokemon/Item`; lecture de `RecordedBattle_GetBattlerAction`.
- **Interactions avec le reste du dépôt :** dépend de `battle_controllers.c`, `recorded_battle.c`, `battle_main.c`, `battle_interface.c`, `battle_anim.c`, `battle_message.c`, `pokemon.c`, sprites/tasks.

```mermaid
flowchart TD
    Playback[recorded_battle] --> Read[RecordedBattle_GetBattlerAction]
    Core[battle scripts] --> BufferA[gBattleBufferA[recorded player]]
    BufferA --> Dispatch[sRecordedPlayerBufferCommands]
    Dispatch --> Choice[RecordedPlayerHandleChoose*]
    Choice --> Read
    Choice --> BufferB[BtlController_Emit*]
    Dispatch --> Visual[SDL2/sprites/health/text]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_controller_recorded_player.c:831-833` : `RecordedPlayerHandleGetRawMonData` est un stub qui termine sans lire ni transférer les données demandées.
- Moyenne — `src/battle_controller_recorded_player.c:1076-1082` : `RecordedPlayerHandleSetRawMonData` écrit à partir d'un offset/size issus du buffer sans bornes sur `gPlayerParty`.
- Moyenne — `src/battle_controller_recorded_player.c:1444-1459` : move index et target issus du record sont utilisés sans validation avant indexation/payload battle.
- Faible — `src/battle_controller_recorded_player.c:1416-1438` : `ChooseActionInBattlePalace` attend `gBattleCommunication[4]` puis lit un action sans gardes supplémentaires; une variante Palace mal configurée peut rester bloquée ou lire un record invalide.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_controller_recorded_player.c:831-833` : GET raw mon data non implémenté.
- Faible — `src/battle_controller_recorded_player.c:1459-1461` : item handler est un simple terminateur, tandis que les objets enregistrés sont vraisemblablement communiqués par les autres bytes du stream.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_controller_recorded_player.c:517-1082` : duplication exhaustive des mappings de données mon, identique aux autres contrôleurs; risque de dérive lors d'ajout/modification de champs.
- Faible — `src/battle_controller_recorded_player.c:1215-1226` : offsets SDL2 du trainer dépendent de coordonnées historiques fixes (`xPos/yPos`) avec plusieurs ajustements fork récents, rendant les doubles/multi fragiles sans snapshots visuels.
