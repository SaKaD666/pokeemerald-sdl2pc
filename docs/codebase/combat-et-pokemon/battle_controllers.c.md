# `battle_controllers.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_controllers.c`, `include/battle_controllers.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — principalement adaptation du transport battle/link aux buffers SDL2/PC, contrôleurs 32/64 bits, tailles OAM/égalisation graphique et compatibilité des structures de commande.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente la couche commune des contrôleurs de bataille. Elle sélectionne les contrôleurs joueur/opposant/partenaire/Safari/Wally/lien/enregistré selon le type de combat, initialise leurs positions et flags, émet les commandes vers chaque contrôleur, récupère les résultats du contrôleur vers le moteur, et transporte les commandes/réponses en combat link.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetUpBattleVarsAndBirchZigzagoon` initialise les fonctions contrôleur et le contexte; `InitBattleControllers` installe les contrôleurs pour la partie; les commandes `BtlController_Emit*` proviennent des scripts battle et sont écrites dans `gBattleBufferA/B` ou envoyées via le buffer link; `BattleMainCB1` exécute les fonctions marquées actives.
- **Structures & état global :** `gBattlerControllerFuncs[MAX_BATTLERS_COUNT]`, `gBattlerPositions`, `gBattleControllerExecFlags`, `gBattleBufferA/B`, `gLinkBattleSend/RecvBuffer`, les tasks de send/receive link et `sBattleBuffersTransferData[0x100]`.
- **Fonctions clés :** `SetUpBattleVarsAndBirchZigzagoon` réinitialise les contrôleurs; `InitSinglePlayerBtlControllers`/`InitLinkBtlControllers` affectent joueur, partenaire, opposant, recorded; `PrepareBufferDataTransfer` copie vers les buffers locaux/link; `BtlController_Emit*` sérialisent commandes, données Pokémon, animations, choix et résultats; `TryReceiveLinkBattleData`/`Task_HandleCopyReceivedLinkBuffersData` reçoivent les packets; `MarkBattlerForControllerExec` (définie dans battle_util) gère les flags actifs.
- **Interactions avec le reste du dépôt :** consommée par `battle_script_commands.c`, `battle_main.c`, `battle_util.c` et les modules `battle_controller_*.c`; dépend de `battle.h`, de la gestion link/RFU, des tasks et des structures Pokémon/consoles.

```mermaid
flowchart LR
    Script[battle_script_commands] --> Emit[BtlController_Emit*]
    Emit --> Local[PrepareBufferDataTransfer]
    Emit --> Link[PrepareBufferDataTransferLink]
    Local --> BufferA[gBattleBufferA]
    Link --> Send[gLinkBattleSendBuffer]
    Send --> Receive[gLinkBattleRecvBuffer]
    Receive --> Copy[Task_HandleCopyReceivedLinkBuffersData]
    Copy --> BufferA
    BufferA --> Controller[SetControllerTo*]
    Controller --> BufferB[gBattleBufferB]
```

## 4. Défauts, bugs & risques techniques
- Haute — `include/battle_controllers.h:78-79` : `MARK_BATTLE_CONTROLLER_IDLE_ON_LOCAL` utilise `gBitTable(battler)` au lieu de `gBitTable[battler]`. Selon les macro/structure disponibles, cette expression est invalide ou appelle une chose différente d'une indexation tableau, laissant potentiellement le contrôleur marqué actif.
- Moyenne — `src/battle_controllers.c:872-888,923-943` : `Task_HandleCopyReceivedLinkBuffersData` prend `battler` directement du block reçu puis indexe `gBattleBufferA[battler]`, `gBattleBufferB[battler]` et les flags sans borne `battler < MAX_BATTLERS_COUNT`. Une donnée link malformée peut écrire/lire hors tableaux.
- Moyenne — `src/battle_controllers.c:870-923` : `blockSize` vient du packet réseau et est utilisé pour `memcpy`, la taille est alignée à l'envoi mais aucune validation finale de la capacité des buffers n'est présente avant copie.
- Faible — `src/battle_controllers.c:1247-1258` : `BtlController_EmitChoosePokemon` écrit seulement 3 octets en indices 4-6 puis transmet 8 octets, laissant les octets 2 du champ non initialisés dans le buffer sans traitement explicite.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_controllers.c:18,976,997,1070,1095,1254,1308,1329,1346,1361,1417-1442` : plusieurs structures/fonctions sont explicitement `UNUSED` ou débogage jamais lu; elles restent conservées pour compatibilité historique.
- Faible — `src/battle_controllers.c:771-852` : `SENDTASK_STATE_UNUSED_STATE` reste un état enum/utilisé mais ne participe pas au chemin normal identifié; seul son timer/fallback est conservé.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_controllers.c:700-943` : la communication link mélange buffers circulaires, largeurs de bloc, alignement 4 octets et offsets physiques de 9 octets sans structures packées. Une corruption de pointeur/taille peut avancer `tCurrentBlock_*` hors limites.
- Faible — `src/battle_controllers.c:1098-1113` : `BtlController_EmitMoveAnimation` sérialise manuellement move/dmg/weather puis copie `DisableStruct`, mélangeant octets/endianness/native layouts sans validation unique.
- Faible — `include/battle_controllers.h:167-178,225-265` : structures de contrôleur, enum de commandes et demandes de données sont maintenus séparément; l'ajout d'un ordinal nécessite de synchroniser trois tableaux/headers et les fichiers contrôleur spécifiques.
