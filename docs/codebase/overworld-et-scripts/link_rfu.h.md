# `link_rfu.h`

## 1. Carte d'identité
- **Fichiers :** `include/link_rfu.h`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui — ajout de `WIRELESS_STATUS_OAM_INDEX`, de `IsWirelessStatusIndicatorActive`, modification du prototype de l'indicateur pour accepter des coordonnées `s16`, synchronisation de signatures historiques.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit l'interface publique du sous-système Wireless Adapter/RFU: commandes de liaison, états d'erreur, compatibilité de jeu, données du groupe, files de paquets, gestion des enfants/parents, récupération, indicateur graphique sans-fil et APIs de connexion pour l'Union Room et les activités multijoueur.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le header est inclus par les modules de liaison, Union Room, commerce, événements, minijeux, combats et écrans de statut. Le moteur appelle les APIs RFU depuis les boucles de liaison et les callbacks GFLayer; les fonctions de haut niveau sont implémentées notamment dans `src/link_rfu_2.c`, `src/link_rfu_3.c`, `src/AgbRfu_LinkManager.c` et les anciens modules `librfu_*.c`.
- **Structures & état global :** `RfuGameData` transporte compatibilité, partenaires, espèce/niveau/type d'échange, activité et genre. `RfuRecvQueue`, `RfuSendQueue` et `RfuBackupQueue` maintiennent les tampons de paquets. `RfuManager` conserve l'état parent/enfant, les buffers de bloc, les files, le statut d'erreur, les compteurs de récupération, les slots et les identifiants de joueurs. `gRfu`, `gHostRfuGameData`, `gHostRfuUsername` et `gWirelessStatusIndicatorSpriteId` sont les principaux états exportés.
- **Fonctions clés :** Initialisation et shutdown (`InitRFU`, `InitRFUAPI`, `LinkRfu_Shutdown`), machine principale (`RfuMain1/2`), connexion/standby (`InitializeRfuLinkManager_*`, `LinkRfu_CreateConnectionAsParent`), échange de blocs/paquets (`Rfu_InitBlockSend`, `Rfu_SendPacket`, files), détection de partenaires (`Rfu_GetCompatiblePlayerData`, `Rfu_GetWonderDistributorPlayerData`) et indicateur graphique (`Load/Create/Update/DestroyWirelessStatusIndicatorSprite`).
- **Interactions avec le reste du dépôt :** Inclut `librfu.h`, `link.h` et `AgbRfu_LinkManager.h`; utilisé dans `src/union_room.c`, `src/cable_club.c`, `src/trade.c`, `src/record_mixing.c`, les mini-jeux et écrans sans-fil. Les offsets et bits doivent rester cohérents avec les structures de `librfu.h` et `AgbRfu_LinkManager.h`.

## 4. Défauts, bugs & risques techniques
- **Risque majeur confirmé sur PC :** `src/stub.c:23` remplace `InitRFUAPI` par un stub et de nombreuses routines RFU basses sont neutralisées dans les blocs commentés `src/stub.c:24-110`. Les déclarations restent très nombreuses dans `include/link_rfu.h:255-331`, mais les fonctionnalités de transport réelles ne sont pas fournies dans le port. Les écrans peuvent conserver des chemins sans-fil actifs et rencontrer des états simulés ou sans communication réelle.
- `RfuManager` contient plusieurs chevauchements/offsets apparemment historiquement fragiles dans `include/link_rfu.h:171-207`, notamment `parentSlots` et `disconnectSlots` déclarés toutes deux à `0xce2`, puis `acceptSlot_flag` placé après `newChildQueue` au même offset précédent. Ils sont des descriptions GBA historiques à vérifier contre l'implémentation/ABI native.
- `RfuBlockSend.payload` est un pointeur `const u8 *` vers les données de bloc dans `include/link_rfu.h:111-120`; l'API n'impose pas de durée de vie ou de copie visible dans le header. Les appels externes doivent préserver le buffer pendant l'envoi.

## 5. Oublis & parties incomplètes
- `WIRELESS_STATUS_OAM_INDEX` est ajouté comme constante dans `include/link_rfu.h:260` sans implémentation de remplacement SDL2 dédiée visible: l'indicateur reste défini par les sprites GBA et les fonctions des fichiers RFU.
- Plusieurs fonctions d'état sont déclarées mais leur version active dépend fortement du sous-système RFU stub/portatif; `RfuMain1`, `RfuMain2`, `RfuVSync` et l'API basse ne doivent pas être supposées fonctionnelles sur PC sans vérifier leurs implémentations réelles.

## 6. Code bizarre / à revoir
- `RfuManager` mélange des champs nommés, des champs `unused1..5`, des offsets manuels, des `volatile` et des unions implicites dans `include/link_rfu.h:171-207`. C'est une représentation historique du modèle GBA, fragile à maintenir sur 32/64 bits.
- Le header expose des commandes, flags et états en doubles niveaux (`RFUCMD_*`, `RFU_STATUS_*`, `RFU_ERROR_STATE_*`, `F_RFU_ERROR_*`) sans type enum fort dans plusieurs parties, ce qui facilite les valeurs hors domaine.
- `RfuRecvQueue_Dequeue` et `RfuSendQueue_Dequeue` prennent `u8 *src` dans `include/link_rfu.h:320-321`, même si la destination est la donnée réception; le nom de paramètre est trompeur et pourrait être corrigé pour de la clarté.
