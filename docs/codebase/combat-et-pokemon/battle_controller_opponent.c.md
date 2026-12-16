# `battle_controller_opponent.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controller_opponent.c` (aucun header dédié; déclarations via `include/battle_controllers.h`)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — suppression des branches GBA obsolètes, adaptation des positions graphiques et offsets SDL2, mise à jour des équipes/lectures Pokémon et compatibilité 32/64 bits.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Contrôleur côté Pokémon adversaire et IA. Il reçoit les commandes battle dans `gBattleBufferA`, lit/modifie les données de `gEnemyParty`, charge les sprites/trainers, exécute animations, barres HP, statuts et commandes texte, puis demande les choix d'action/move/switch à l'IA et renvoie le résultat via `gBattleBufferB`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetControllerToOpponent` installe `OpponentBufferRunCommand` dans `gBattlerControllerFuncs[gActiveBattler]`. À chaque tick actif, la fonction dépêche l'opcode de `gBattleBufferA[gActiveBattler][0]` vers `sOpponentBufferCommands`. Les handlers asynchrones changent le callback; `OpponentBufferExecCompleted` remet le dispatch et signale l'état/link.
- **Structures & état global :** `gEnemyParty`, `gBattlerPartyIndexes`, `gBattleBufferA/B`, `gBattleMons`, `gBattlerControllerFuncs`, `gBattleControllerExecFlags`, les tables IA, sprites, healthboxes, tasks et `gBattleStruct`.
- **Fonctions clés :** `OpponentBufferRunCommand`, `OpponentHandleGet/SetMonData`, `OpponentHandleGet/SetRawMonData`, `OpponentHandleChooseAction/Move/Pokemon/Item`, `OpponentDoMoveAnimation`, les handlers sprite/trainer/barres et `OpponentBufferExecCompleted`.
- **Interactions avec le reste du dépôt :** dépend du dispatch dans `battle_controllers.c`, des IA `battle_ai_*`, `battle_main.c`, `battle_message.c`, `battle_anim.c`, `battle_interface.c`, `pokemon.c`, les sprites et les données trainer.

```mermaid
flowchart TD
    Core[battle scripts/controllers] --> BufferA[gBattleBufferA[opponent]]
    BufferA --> Dispatch[sOpponentBufferCommands]
    Dispatch --> Handler[OpponentHandle*]
    Handler --> AI[BattleAI / random]
    Handler --> Enemy[gEnemyParty / sprites]
    AI --> Result[BtlController_Emit*]
    Enemy --> Result
    Result --> BufferB[gBattleBufferB]
    Result --> Done[OpponentBufferExecCompleted]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_controller_opponent.c:1140-1146` : `OpponentHandleSetRawMonData` calcule `dst` à partir d'un offset issu de `gBattleBufferA` et écrit `bytes` octets sans aucune borne sur l'offset ni `bytes`; contrairement à `OpponentHandleGetRawMonData` à `src/battle_controller_opponent.c:872-896`, le handler d'écriture peut sortir de `gEnemyParty`.
- Moyenne — `src/battle_controller_opponent.c:542-564` : `OpponentHandleGetMonData` alloue `monData[sizeof(struct Pokemon)*2+56]`, puis ajoute les tailles produites par jusqu'à six entrées `monToCheck`. Le commentaire admet uniquement deux Pokémon, mais le masque peut demander jusqu'à six parties; sans total cumulé borné, l'écriture peut dépasser le tableau.
- Faible — `src/battle_controller_opponent.c:1634-1684` : `OpponentHandleChoosePokemon` peut laisser `chosenMonId == PARTY_SIZE` si aucune entrée valide n'est trouvée dans la boucle fallback. Il l'écrit quand même dans `gBattleStruct->monToSwitchIntoId` et le renvoie comme choix; le code appelant peut interpréter le sentinel comme un vrai index.
- Faible — `src/battle_controller_opponent.c:1564-1621` : `OpponentHandleChooseMove` indexe `moveInfo->moves[chosenMoveId]` directement après `BattleAI_ChooseMoveOrAction`, sans valider que le choix IA est dans `[0, MAX_MON_MOVES)`. Les valeurs watch/flee/spéciales sont filtrées, mais les résultats inattendus restent possibles.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_controller_opponent.c:170` : `sUnused[]` contient huit valeurs historiques sans lecture identifiée, vraisemblablement un vestige de contrôleur/debug.
- Rien d'autre à signaler dans les sous-systèmes testés : les handlers inconnus terminent proprement via `OpponentBufferExecCompleted` et les fonctions raw read possèdent une validation.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_controller_opponent.c:538-1060` : les fonctions Get/Set mon data dupliquent une longue liste exhaustive de champs `REQUEST_*`, formant un mapping parallèle à `include/battle_controllers.h` et `pokemon.h`; tout nouvel ID nécessite une mise à jour partout.
- Faible — `src/battle_controller_opponent.c:1564-1621` : sélection de move mélange IA entraîeur/safari et choix aléatoire sauvage dans la même fonction, avec magic value `case 6` pour une action spéciale de l'IA.
- Faible — `src/battle_controller_opponent.c:1174-1220` : l'entrée/sorting des Pokémon adverses est une longue machine callbacks/sprites/shiny/healthbox; elle dépend fortement de l'ordre des callbacks, des tasks et de `gBattleControllerData`.
