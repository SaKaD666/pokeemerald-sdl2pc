# `battle_controller_player.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controller_player.c` (aucun header dédié; déclarations via `include/battle_controllers.h`)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — offsets/menu battle SDL2, viewport native étendue, graphique d'icône physique/spéciale moderne ajouté, destruction de l'icône à la fin des commandes et usages de `UBFIX`/plateforme portables.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Contrôleur côté joueur du moteur battle. Il reçoit les commandes de `gBattleBufferA`, pilote les écrans d'action, attaque, cible, sac, équipe et yes/no, lit les entrées du joueur, met à jour le rendu des sprites/barres/textes, puis écrit les résultats dans `gBattleBufferB` via les émetteurs battle.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetControllerToPlayer` affecte `PlayerBufferRunCommand` à `gBattlerControllerFuncs[gActiveBattler]`. Chaque tick, `PlayerBufferRunCommand` dépêche l'opcode de `gBattleBufferA[gActiveBattler][0]` vers `sPlayerBufferCommands`; les handlers asynchrones remplacent le callback puis `PlayerBufferExecCompleted` remet la boucle idle et informe le lien.
- **Structures & état global :** `gBattleBufferA/B`, `gActionSelectionCursor`, `gMoveSelectionCursor`, `gNumberOfMovesToChoose`, `gMultiUsePlayerCursor`, `gBattlerPartyIndexes`, `gPlayerParty`, sprites/healthboxes, `gBattleSpritesDataPtr`, `gBattleStruct`, `gBattleControllerData` et les tasks d'exp/sélection.
- **Fonctions clés :** `PlayerBufferRunCommand`, `PlayerHandleGet/SetMonData`, `PlayerHandleChooseAction/Move/Item/Pokemon`, `HandleInputChooseAction/Move/Target`, `MoveSelectionDisplay*`, `OpenPartyMenuToChooseMon`, `WaitForMonSelection`, `PlayerHandleMoveAnimation`, `PlayerHandlePrintString`, `PlayerHandleHealthBarUpdate/ExpUpdate`, `PlayerHandleSwitchInAnim/ReturnMonToBall` et `PlayerBufferExecCompleted`.
- **Interactions avec le reste du dépôt :** dépend de `battle_controllers.c` pour buffers/émission/link, `battle_main.c` pour boucle/VBlank, `party_menu.c`, `item_menu.c`, `battle_interface.c`, `battle_anim.c`, `battle_message.c`, les fonctions Pokemon et les tables de moves/types.

```mermaid
flowchart TD
    Core[battle_script / battle_controllers] --> BufferA[gBattleBufferA[player]]
    BufferA --> Dispatch[sPlayerBufferCommands]
    Dispatch --> Handler[PlayerHandle*]
    Handler --> Input[HandleInputChoose*]
    Input --> Result[BtlController_Emit*]
    Result --> BufferB[gBattleBufferB]
    Handler --> Anim[sprites/tasks/textures]
    Anim --> Done[PlayerBufferExecCompleted]
    Done --> Dispatch
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_controller_player.c:410-413` : même avec `UBFIX`, le parcourt de cibles ajuste `i` à `MAX_BATTLERS_COUNT - 1`; hors `UBFIX`, il conserve explicitement `i = MAX_BATTLERS_COUNT`, puis indexe `identities[i]`. Ce symbole est `HandleInputChooseTarget`, et le chemin sans UBFIX provoque une lecture hors tableau.
- Moyenne — `src/battle_controller_player.c:1360-1382` : `OpenPartyMenuToChooseMon` lit `gTasks[gBattleControllerData[gActiveBattler]].data[0]` sans vérifier que l'entrée task existe encore, puis détruit la task. Une notification tardive ou une palette/reset inattendu peut déréférencer une entrée task invalide.
- Faible — `src/battle_controller_player.c:1559-1589` : l'icône catégorie moderne est conservée dans `sCategoryIconSpriteId`; `MoveSelectionDestroyCursorAt` et `PlayerBufferExecCompleted` peuvent chacune tenter sa destruction. Le sprite est remis à `SPRITE_NONE` après destruction à deux endroits, mais un ordre d'appel/réentrée doit être vérifié.
- Faible — `src/battle_controller_player.c:485-632` : `HandleInputChooseMove` prend directement un `ChooseMoveStruct` depuis `gBattleBufferA` sans vérifier sa taille; un packet corrompu peut fournir un curseur hors 0-3 ou des attaques hors table.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_controller_player.c:342-348,632` : `UnusedEndBounceEffect` et `HandleMoveInputUnused` sont conservés avec `UNUSED` et ne participent pas au dispatch actif.
- Faible — `src/battle_controller_player.c:190-193` : `BattleControllerDummy` ne fait rien et sert de callback placeholder avant l'installation du vrai contrôleur joueur.

## 6. Code bizarre / à revoir
- Faible — `src/battle_controller_player.c:226-632` : la sélection action/move/cible utilise plusieurs fonctions qui partagent des globals `gMoveSelectionCursor`, `gMultiUsePlayerCursor`, `gPlayerDpadHoldFrames`, `gBattleControllerData`; les transitions d'état sont implicites par changement de pointeur callback.
- Faible — `src/battle_controller_player.c:1548-1605` : le fork ajoute une icône catégorie moderne dans la sélection move, chargée par tag 30010 et animée selon `category`, avec un nouveau sprite global à synchroniser avec les destructions de curseur/menu.
- Faible — `src/battle_controller_player.c:2640-2710` : les transitions SDL2 utilisent un ordre DMA3/viewport explicitement ajouté, rendant la synchronisation avec `gBattle_BG0_X/Y` différente du chemin GBA historique mais supprimant maintenant les branches `#ifdef PLATFORM_SDL2` grâce au fork.
