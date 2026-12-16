# `battle_controller_link_opponent.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controller_link_opponent.c` (aucun header dédié; API exposée via `include/battle_controllers.h`)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adaptation SDL2/portable des graphismes, suppression de chemins GBA obsolètes et synchronisation des contrôleurs link.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Contrôleur représentant les adversaires humains distants dans un combat link. Il reçoit des commandes dans `gBattleBufferA`, affiche/synchronise les sprites, bars, textes, animations, équipes de `gEnemyParty`, puis signale l'achèvement au transport link. Les choix d'action/move/pokemon sont transmis par la partie distante et arrivent dans le buffer link plutôt que d'être calculés localement.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetControllerToLinkOpponent` affecte `LinkOpponentBufferRunCommand` à `gBattlerControllerFuncs[gActiveBattler]`. Chaque tick actif dépêche `gBattleBufferA[gActiveBattler][0]` vers `sLinkOpponentBufferCommands`; les handlers asynchrones remplacent la fonction callback. `LinkOpponentBufferExecCompleted` remet le dispatch et émet `B_COMM_CONTROLLER_IS_DONE` en lien.
- **Structures & état global :** `gEnemyParty`, `gBattlerPartyIndexes`, `gBattleBufferA/B`, `gBattlerControllerFuncs`, `gBattleControllerExecFlags`, sprites/healthboxes, tasks send-out, buffers link, personnages trainer et états d'animation.
- **Fonctions clés :** `LinkOpponentBufferRunCommand`, `LinkOpponentHandleGet/SetMonData`, `CopyLinkOpponentMonData`, `SetLinkOpponentMonData`, handlers sprite/animation/bar/status/texte, `LinkOpponentHandleChooseAction/Move/Pokemon/Item` stubs de synchronisation, `LinkOpponentBufferExecCompleted`.
- **Interactions avec le reste du dépôt :** dépend de `battle_controllers.c` pour le lien et les buffers, de `battle_main.c`, `battle_interface.c`, `battle_anim.c`, `battle_message.c`, `pokemon.c`, `battle_tv.c`, tasks/sprites. Les commandes de choix reçues viennent des autres clients et sont finalisées sans logique IA locale.

```mermaid
flowchart LR
    Remote[Adversaire link] --> Receive[gLinkBattleRecvBuffer]
    Receive --> BufferA[gBattleBufferA[link opponent]]
    BufferA --> Dispatch[sLinkOpponentBufferCommands]
    Dispatch --> Handler[LinkOpponentHandle*]
    Handler --> Enemy[gEnemyParty / sprites]
    Handler --> Done[LinkOpponentBufferExecCompleted]
    Done --> LinkOut[B_COMM_CONTROLLER_IS_DONE]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_controller_link_opponent.c:1105-1111` : `LinkOpponentHandleSetRawMonData` écrit depuis un offset issu du buffer link sans validation offset/size; une donnée malformée peut dépasser `gEnemyParty`.
- Moyenne — `src/battle_controller_link_opponent.c:862-864` : `LinkOpponentHandleGetRawMonData` est un stub qui termine sans répondre aux données brutes demandées.
- Moyenne — `src/battle_controller_link_opponent.c:417-440` : `LinkOpponentHandleGetMonData` ajoute les données de plusieurs slots dans un tampon fixe commenté comme prévu pour seulement deux Pokémon, sans contrôle du total cumulé.
- Faible — `src/battle_controller_link_opponent.c:1474-1496` : les handlers action/move/item/pokemon terminent immédiatement sans logique locale ni extraction d'une réponse reçue; une désynchronisation du lien peut rester invisible.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_controller_link_opponent.c:862-864` : handler GET raw non implémenté.
- Faible — les handlers choix sont des stubs passifs; ils n'ont pas de chemin actif identifiable pour produire une réponse de battle locale.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_controller_link_opponent.c:417-1113` : mapping exhaustif des `REQUEST_*`, identique aux autres contrôleurs, dupliqué pour les données Pokémon adverses; toute évolution du format exige une synchronisation multi-fichiers.
- Faible — `src/battle_controller_link_opponent.c:1300-1314` : `LinkOpponentHandleTrainerSlide` planifie la fin via un callback puis appelle immédiatement `LinkOpponentBufferExecCompleted`, ce qui rend les lignes suivantes annotées redondantes et potentiellement sujettes à un double état.
