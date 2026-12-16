# `link_rfu_2.c`

## 1. Carte d'identité
- **Fichiers :** `src/link_rfu_2.c`, `include/link_rfu.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — renommage systématique de symboles GBA, constantes nommées, tables formatées, adaptation aux données partagées natives et vérifications du port; la logique RFU principale reste issue du sous-système amont.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente la couche de gestion RFU/GBA utilisée par l’Union Room, les échanges, les commerces, les mystères gifts et les autres activités Wireless Adapter. Elle pilote les connexions parent/enfant, les files de paquets, les échanges de blocs, la déconnexion, la récupération de liens perdus et les machines à états Union Room.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** initialisée par `InitializeRfuLinkManager_LinkLeader()`, `_JoinGroup()` ou `_EnterUnionRoom()` depuis `src/union_room.c:404,998,2515`; avancée par `RfuMain1()`/`RfuMain2()` depuis la boucle de liaison (`src/link.c`) et synchronisée VBlank via `RfuVSync()`.
- **Structures & état global :** `gRfu` contient les files, buffers enfant/parent, slots, compteurs de blocs, partenaires, état de récupération et callbacks; `gHostRfuGameData` transporte activité, compatibilité, genre, infos d’échange et partenaires; les buffers `gBlockSendBuffer/gBlockRecvBuffer`, les files `RfuRecvQueue/RfuSendQueue/RfuBackupQueue` transportent les commandes 14 octets.
- **Fonctions clés :** initialisation/shutdown (`InitRFU`, `ResetLinkRfuGFLayer`, `LinkRfu_Shutdown`); recherche (`Task_ParentSearchForChildren`, `Task_ChildSearchForParent`, `Task_UnionRoomListen`); échanges (`Task_PlayerExchange`, `Task_PlayerExchangeUpdate`, `Task_PlayerExchangeChat`); transport (`Rfu_InitBlockSend`, `HandleBlockSend`, `SendNextBlock`, `SendLastBlock`, `Rfu_SendPacket`); réception (`RfuHandleReceiveCommand`, `RfuMain1/2_*`); gestion des erreurs/déconnexions (`RfuCheckErrorStatus`, `LinkManagerCB_*`, `Rfu_DisconnectPlayerById`).
- **Interactions avec le reste du dépôt :** dépend de `src/AgbRfu_LinkManager.c`, `src/librfu_rfu.c`, `include/link_rfu.h`, `src/link.c`, `src/union_room.c`, `src/trade.c`, `src/cable_club.c`, `src/berry_blender.c` et des écrans de communication. Les routines bas niveau sont remplacées/neutralisées dans certains chemins du port selon `src/stub.c`.

```mermaid
flowchart TD
    Init[Union Room / Link] --> Manager[InitializeRfuLinkManager_*]
    Manager --> Search[Task parent/child/union listen]
    Search --> Exchange[Task_PlayerExchange]
    Exchange --> Block[Rfu_InitBlockSend / SendNextBlock]
    Block --> Queue[RfuSendQueue / RfuRecvQueue]
    Queue --> LMAN[AgbRfu_LinkManager / librfu]
    LMAN --> Receive[RfuHandleReceiveCommand]
    Receive --> App[Trade / Union Room / Berry Blender]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/link_rfu_2.c:1104-1122` : `RFUCMD_SEND_BLOCK_INIT` copie `gRecvCmds[i][1]` directement dans `recvBlock[i].count`, puis l’utilise comme index de `sAllBlocksReceived[gRfu.recvBlock[i].count]` sans borne. Une donnée distante avec count >24 produit une lecture hors tableau; avec count moindre mais incohérente, les mots de bloc peuvent débordement `gBlockRecvBuffer[i]`.
- Moyenne — `src/link_rfu_2.c:1134` : `RFUCMD_SEND_BLOCK_REQ` indexe `sBlockRequests[gRecvCmds[i][1]]` sans valider que l’ID reçu appartient à l’énumération `BLOCK_REQ_SIZE_*`/table; une valeur distante invalide peut lire hors table.
- Moyenne — `src/link_rfu_2.c:1649-1651` : `CheckForLeavingGroupMembers()` utilise `gRfuSlotStatusNI[gRfu.childSlot]` pour vérifier un échec alors que la boucle parcourt l’index `i`; une panne dans un autre slot peut être consultée sur le mauvais enfant ou rfu_clearSlot peut être appliqué à `i` sans état correspondant.
- Moyenne — `src/link_rfu_2.c:1303-1328` : `Rfu_InitBlockSend()` ne borne pas `size/count`; si `size > BLOCK_BUFFER_SIZE`, il conserve un pointeur externe et calcule un nombre de blocs potentiellement très supérieur à la capacité des indices de trames. Aucun contrôle ne garantit la durée de vie du buffer ni le nombre maximal supporté par `sAllBlocksReceived`.

## 5. Oublis & parties incomplètes
- Faible — `src/link_rfu_2.c:218-224` : `Debug_PrintEmpty()` et plusieurs fonctions Debug sont conservées comme no-op ou stubs; les diagnostics RFU historiques sont désactivés dans le port.
- Faible — `src/link_rfu_2.c:178-213` : plusieurs constantes debug et états sont explicitement résiduels/unused; elles restent pour la compatibilité GBA sans contribuer au chemin actif.

## 6. Code bizarre / à revoir
- Faible — `src/link_rfu_2.c:31-49,767-918` : les états RFU sont répartis entre enums, macros et états numériques réutilisés selon parent/child/Union Room; `RFUSTATE_*` nécessite un contexte `parentChild` pour connaître leur sens réel.
- Faible — `src/link_rfu_2.c:50-67,143-213` : les structures debug et tableaux de masques conservent des layouts GBA, offsets et valeurs encodées; leur maintenance est sensible aux tailles natives et à l’ordre des champs.
