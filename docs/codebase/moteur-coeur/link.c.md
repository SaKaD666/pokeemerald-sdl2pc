# `link.c`

## 1. Carte d'identité
- **Fichiers :** `src/link.c`, `include/link.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (court-circuit `return FALSE;` dans `IsWirelessAdapterConnected()`, adaptation de l'écran d'erreur `CB2_LinkError` au 16:9, migration de `LinkTest` vers l'API `Gfx_*`, suppression de `gDecompressionBuffer` et `gHeap`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gère la communication multijoueur filaire (câble Link GBA via SIO Multi-Player) et sert de façade vers le module sans fil (`link_rfu_2.c`) lorsque `gWirelessCommType != 0`. Il orchestre la connexion (handshake maître/esclave), l'envoi et la réception de paquets de commandes (`CMD_LENGTH = 8` `u16`), le transfert de gros blocs (`SendBlock` / `gBlockRecvBuffer`), la synchronisation des joueurs (`gLinkPlayers`) et l'écran d'erreur de communication (`CB2_LinkError`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `OpenLink()` / `OpenLinkTimed()` initialisent le port série (`EnableSerial()`) et lancent `Task_TriggerHandshake` (`src/link.c:405-412`).
  - `LinkMain1()` (`src/link.c:1921`) fait avancer la machine à états (`LINK_STATE_START0` → `START1` → `HANDSHAKE` → `INIT_TIMER` → `CONN_ESTABLISHED`) et gère les files circulaires `gLink.sendQueue` et `gLink.recvQueue`.
  - `LinkMain2()` (`src/link.c:536`) traite les commandes reçues (`ProcessRecvCmds()`), exécute `gLinkCallback()` et surveille les erreurs (`TrySetLinkErrorBuffer()`).
  - `LinkVSync()` (`src/link.c:2117`), `Timer3Intr()` (`src/link.c:2163`) et `SerialCB()` (`src/link.c:2169`) gèrent le cadencement matériel et les interruptions VBlank/Timer3/Serial (appelés depuis [main.c](main.c.md)).
- **Structures & état global :**
  - `gLink` (`struct Link`, `src/link.c:105`) : état de connexion, `localId`, `playerCount`, `handshakeBuffer`, flags d'erreur (`hardwareError`, `badChecksum`, `queueFull`, `lag`) et files `sendQueue` / `recvQueue` (`QUEUE_CAPACITY = 50`).
  - `gLinkPlayers[MAX_RFU_PLAYERS]` (`src/link.c:118`) et `gLocalLinkPlayer` (`src/link.c:117`) : métadonnées des joueurs (`trainerId`, `name`, `version`, `linkType`, `language`).
  - `gBlockSendBuffer[BLOCK_BUFFER_SIZE]` (`0x100` octets) et `gBlockRecvBuffer[MAX_RFU_PLAYERS][BLOCK_BUFFER_SIZE / 2]`.
  - `gLinkCallback` (`src/link.c:97`) : callback actif (envoi de touches, transfert de bloc, standby, fermeture du link).
- **Fonctions clés :**
  - `OpenLink()`, `CloseLink()`, `LinkMain1()`, `LinkMain2()` : cycle de vie principal du link.
  - `SendBlock()`, `SendBlockRequest()`, `GetBlockReceivedStatus()`, `ResetBlockReceivedFlags()` : transfert de blocs de données.
  - `SetCloseLinkCallback()`, `SetLinkStandbyCallback()`, `StartSendingKeysToLink()` : synchronisation haut niveau entre joueurs.
  - `CB2_LinkError()`, `CB2_PrintErrorMessage()` : affichage de l'écran d'erreur de connexion.
- **Interactions avec le reste du dépôt :**
  - Appelé par [main.c](main.c.md) (`LinkVSync`, `Timer3Intr`, `RestoreSerialTimer3IntrHandlers`), `overworld.c`, `trade.c`, `battle_main.c`, `berry_blender.c`, `union_room.c`.
  - Délègue au module RFU (`link_rfu_2.c`, `librfu.h`) quand `gWirelessCommType != 0`.

## 4. Défauts, bugs & risques techniques
- **Fuite mémoire potentielle (`src/link.c:1664`) :** `CB2_LinkError()` alloue `sLinkErrorBgTilemapBuffer = Alloc(BG_SCREEN_SIZE * 2)` sans jamais appeler `Free()`, reposant sur la réinitialisation globale lors de `ReloadSave()` ou `DoSoftReset()`.
- **Écriture vers `NULL` sans `UBFIX` (`src/link.c:1377-1389`, `ClearSavedLinkPlayers`) :** Sous `#ifndef UBFIX`, la boucle appelle `CpuSet(&sSavedLinkPlayers[i], NULL, sizeof(struct LinkPlayer))` (comportement indéfini / crash sur PC si `UBFIX` n'est pas défini).
- **Dépassement potentiel dans `ProcessRecvCmds` (`src/link.c:620-640`) :** Lors de `LINKCMD_CONT_BLOCK`, aucune vérification de bornes n'empêche `sBlockRecv[i].pos` de dépasser `sizeof(sLinkRecvScratch)` (`0x1000` `u16`) ou `BLOCK_BUFFER_SIZE` (`0x100` octets) si un paquet malformé arrive.

## 5. Oublis & parties incomplètes
- **Adaptateur sans fil désactivé (`src/link.c:241-256`, `IsWirelessAdapterConnected`) :** Retourne `FALSE` immédiatement à la ligne 243 ; le reste de la fonction (lignes 244-255) est inaccessible.
- **Dépendance matérielle GBA (`src/link.c:1884-2364`) :** Manipulation directe des registres `REG_SIOCNT`, `REG_SIOMLT_SEND`, `REG_SIOMLT_RECV`, `REG_TM3CNT_L`, `REG_TM3CNT_H` et des interruptions `INTR_FLAG_SERIAL` / `INTR_FLAG_TIMER3`, sans backend réseau PC/SDL2.
- **Appels `COPYWIN_NONE` inutiles (`src/link.c:1706,1718`) :** `CopyWindowToVram(..., COPYWIN_NONE); // Does nothing`.

## 6. Code bizarre / à revoir
- **Code mort abondant :** Variables inutilisées (`sDummy1`, `sDummy2`, `sDummy3`, `gLinkDummy1`, `gLinkDummy2`, `gReadyCloseLinkType`, `sReadyCloseLinkAttempts`, `sUnusedTransparentWhite`, `sUnusedData`) et fonctions `UNUSED` (`LoadLinkTestBgGfx`, `LinkTestScreen`, `IsFullLinkGroupWithNoRS`, `GetBerryBlenderKeySendAttempts`, `SendBerryBlenderNoSpaceForPokeblocks`, `LinkTest_PrintInt`, `GetSavedMultiplayerId`, `GetDummy2`, `GetWirelessCommType`).
- **Fonctions dupliquées :** `ClearLinkCallback()` et `ClearLinkCallback_2()` (`src/link.c:785-799`), ainsi que `SetWirelessCommType0_Internal()` et `SetWirelessCommType0()` (`src/link.c:1844-1854`), sont strictement identiques.
- **Boucle étrange dans `LinkTest_PrintString` (`src/link.c:1245`) :** `for (i = 0; str[i] != 0; str++)` incrémente `str` au lieu de `i`.
