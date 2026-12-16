# `battle_controller_wally.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controller_wally.c`, `include/battle_controllers.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — déplacement/centrage du sprite Wally et viewport d'action/move adaptés au UI 16:9 SDL2; gestion étendue des palettes/handles sprite et OAM.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante le contrôleur spécialisé du tutoriel Wally. Il reçoit les commandes battle pour son Pokémon unique, pilote l'introduction du trainer, affiche les menus Wally, choisit automatiquement l'action/move/item selon une séquence scriptée et émet les valeurs de retour au moteur.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetControllerToWally` installe `WallyBufferRunCommand` pour le battler actif; la table `sWallyBufferCommands` distribue les `CONTROLLER_*` depuis `gBattleBufferA`.
- **Structures & état global :** `gBattleStruct->wallyBattleState/wallyMovesState/wallyWaitFrames/wallyMoveFrames`, `gActiveBattler`, buffers battle, `gPlayerParty`, party indexes, sprites battler/trainer, palettes, healthboxes et menus.
- **Fonctions clés :** `WallyHandleActions` impose la séquence moves puis lancer Poké Ball puis item; `WallyHandleChooseMove` attend 80 frames et émet move 0; `WallyHandleChooseItem` ouvre le sac tutoriel; `CopyWallyMonData/SetWallyMonData` sérialisent les données du groupe; les handlers intro chargent Wally/Pokémon et lancent les tasks d'envoi.
- **Interactions avec le reste du dépôt :** voisin de [battle_controller_player.c](battle_controller_player.c.md), [battle_controller_player_partner.c](battle_controller_player_partner.c.md), [battle_controller_opponent.c](battle_controller_opponent.c.md), dépend de `battle_controllers.c`, `battle_interface.c`, `party_menu.c`, `item_menu.c`, `battle_intro.c`, `pokemon.c`, `pokeball.c` et des scripts battle.

```mermaid
flowchart TD
  Engine[Battle engine] --> Buffer[gBattleBufferA]
  Buffer --> Dispatch[sWallyBufferCommands]
  Dispatch --> Tutorial[Wally actions/moves/items]
  Dispatch --> Sprite[Trainer/Pokemon/intro]
  Dispatch --> Mon[Party copy/set]
  Tutorial --> Reply[BtlController return]
  Sprite --> Reply
  Mon --> Reply
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_controller_wally.c:427-758,785-1002` : les handlers copy/set utilisent `monId`, les masques party et des champs BattlePokemon/MovePPInfo sans vérification uniforme du slot ou de la demande; un masque/corruption peut viser hors `PARTY_SIZE` ou interpréter un opcode hors plage.
- Moyenne — `src/battle_controller_wally.c:1003-1018,1304-1319,1532-1540` : plusieurs handlers sont des stubs complets de sortie immédiate; `SetRawMonData`, load/switch, status Xor, sprite invisibility n'appliquent aucune modification attendue dans ce contrôleur, ce qui peut casser un scénario hors tutoriel exact.
- Moyenne — `src/battle_controller_wally.c:1437-1509` : l'envoi intro crée plusieurs sprites et accède ensuite directement à `gSprites[gBattlerSpriteIds[battler]]` sans vérifier `SPRITE_NONE` ni les retours de `CreateSprite`/palette.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_controller_wally.c:1003-1018,1223-1269,1314-1319,1532-1540` : load/switch/RAW, yes/no, choose Pokémon/item, status, invisibilité et link standby sont incomplets ou no-op pour ce contrôleur spécialisé.
- Faible — `src/battle_controller_wally.c:165,421,1574` : fonctions/handler terminator explicitement UNUSED ou vides sont conservés pour compatibilité du dispatch historique.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_controller_wally.c:189-239,1228-1247` : la séquence Wally fixe les actions/moves dans des états numériques et un timer 80 frames; elle émane d'un tutoriel historique sans modèle de choix ou validation du move disponible.
- Faible — `src/battle_controller_wally.c:1036-1068,1437-1509` : l'introduction combine création trainer, allocation palette, translation, task d'envoi et bascule de battler actif en plusieurs buffers avec état implicite.
