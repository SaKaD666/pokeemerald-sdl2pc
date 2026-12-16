# `link_rfu_3.c`

## 1. Carte d'identité
- **Fichiers :** `src/link_rfu_3.c`, `include/link_rfu.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — remplacement des ressources GBA `INCBIN_*` par `INCGFX_*`, ajout/nommage des tags du sprite sans-fil et nettoyage des symboles; les files, conversions de noms, indicateur et archives trainer restent issus du code amont.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les queues RFU d’envoi/réception/sauvegarde, la conversion des noms RFU, les métadonnées du jeu hôte, l’indicateur graphique de puissance sans-fil et l’archive des entraîneurs rencontrés en liaison.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les fonctions de queue sont appelées par `src/link_rfu_2.c` dans les boucles RFU parent/enfant; les fonctions joueur sont appelées par `src/union_room.c` et les écrans Union Room/Trade; l’indicateur est créé par les écrans battle, trade, berry blender, overworld et Union Room.
- **Structures & état global :** `RfuRecvQueue`, `RfuSendQueue`, `RfuBackupQueue` maintiennent les données de liaison de 32/40/2 slots. `gWirelessStatusIndicatorSpriteId` garde le sprite actif. Les tables ASCII 256 octets convertissent les encodages RSE/GBA et la table de sprite anime 1, 2, 3 barres, recherche et erreur.
- **Fonctions clés :** reset/enqueue/dequeue des trois queues; `InitHostRfuGameData`, `Rfu_GetCompatiblePlayerData`, `Rfu_GetWonderDistributorPlayerData`; création, mise à jour et destruction du sprite sans-fil; `SaveLinkTrainerNames`, `PlayerHasMetTrainerBefore`, `WipeTrainerNameRecords`.
- **Interactions avec le reste du dépôt :** dépend de `gRfu.recvQueue/sendQueue/backupQueue` déclaré dans `include/link_rfu.h` et utilisé par `src/link_rfu_2.c`; appelle `AllocZeroed/Free`, `gSaveBlock1Ptr->trainerNameRecords`, les fonctions sprites/palettes et `gRfuLinkStatus`. Les ressources PNG sont chargées via `INCGFX_*` dans le port SDL2.

```mermaid
flowchart LR
    RFU[link_rfu_2.c] --> Queues[RfuRecv/Send/BackupQueue]
    Queues --> RFU
    RFU --> Metadata[Host/partner RfuGameData]
    Metadata --> UnionRoom[union_room.c / trade.c]
    Indicator[Create/UpdateWirelessStatusIndicator] --> Sprite[Sprite OAM/palette]
    LinkPlayers[gLinkPlayers] --> TrainerNames[SaveLinkTrainerNames]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/link_rfu_3.c:361-463,430-461` : les champs `full` des files réception/envoi sont positionnés lorsqu’une queue déborde, mais ils ne sont jamais remis à `FALSE` lors des déqueues. Après un premier overflow, `RfuRecvQueue_Dequeue()` et `RfuSendQueue_Dequeue()` restent bloqués en retournant faux et ne nettoient plus les entrées stockées; le trafic RFU peut rester saturé même après disponibilité d’espace.
- Moyenne — `src/link_rfu_3.c:912-955` : `SaveLinkTrainerNames()` alloue `newRecords` via `AllocZeroed()` sans vérifier le pointeur nul avant `memcpy`, `CopyTrainerRecord` et `Free`. Une pression mémoire peut produire une déréférence nulle malgré une sauvegarde normale.
- Faible — `src/link_rfu_3.c:684-715` : `Rfu_GetCompatiblePlayerData()` et `Rfu_GetWonderDistributorPlayerData()` utilisent `idx` comme index de `gRfuLinkStatus->partner[idx]` sans garde locale. Les appels Union Room les utilisent normalement avec les indices 0–3, mais une API externe avec 4 peut lire hors table.

## 5. Oublis & parties incomplètes
- Faible — `src/link_rfu_3.c:345,517-544` : `RfuUnusedQueue_*` et `PopulateArrayWithSequence()` sont explicitement `UNUSED`; elles sont conservées comme résidus GBA/de test et aucune voie active ne les invoque.
- Faible — `src/link_rfu_3.c:133-303` : deux tables complètes de conversion ASCII/RSE ne sont appelées que par les fonctions PkmnStrToASCII/ASCIIToPkmnStr, elles-mêmes UNUSED; le bloc reste inerte dans les chemins actuels.

## 6. Code bizarre / à revoir
- Faible — `src/link_rfu_3.c:430-461` : les déqueues évaluent simultanément pointeurs de ring `recvSlot==sendSlot` et le drapeau `full`, alors que les opérations d’enqueue/déqueue ne maintiennent pas systématiquement `full=false`; l’état réel dépend trop du drapeau résiduel.
- Faible — `src/link_rfu_3.c:548-656` : plusieurs fonctions de séquence et conversions utilisent des tableaux locaux de 200/256 éléments ou des casts d’écriture 16 bits dans des buffers; elles sont historiques, majoritairement inertes, et nécessitent une relecture avant réactivation.
