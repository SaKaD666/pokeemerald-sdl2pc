# `mystery_gift_link.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_gift_link.c`, `include/mystery_gift_link.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Ajouté (fork)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier transporte les paquets Mystery Gift entre client et serveur Link/RFU. Il segmente les données en blocs 252 octets, transmet un header avec identifiant/taille/CRC, vérifie l’identité, la taille et le CRC, puis signale la fin de l’opération.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `MysteryGiftLink_Init` configure send/recv player IDs et les callbacks; `MysteryGiftLink_InitSend/InitRecv` initialisent les états pour un identifiant; les client/server appellent `Recv/Send` chaque tick jusqu’à TRUE.
- **Structures & état global :** `struct MysteryGiftLink` porte state, IDs joueur, identifiant attendu, compteur, CRC, taille, buffers send/recv et callbacks. `SendRecvHeader` contient ident, crc, size sur 6 octets. `gBlockRecvBuffer` est fourni par Link/RFU.
- **Fonctions clés :** `MysteryGiftLink_Init` installe callbacks MGL; `MysteryGiftLink_InitSend/Recv` reset state et compteurs; `MGL_Receive` reçoit header, puis blocs, puis vérifie CRC; `MGL_Send` envoie header/blocs, vérifie CRC local puis attend acknowledgment; `MGL_ReceiveBlock/ResetReceived/HasReceived` encapsulent Link.
- **Interactions avec le reste du dépôt :** utilisé exclusivement par `mystery_gift_client.c` et `mystery_gift_server.c`, dépend de `link.c`, `link_rfu.c`, `overworld.c`, `util.c` CRC et buffers Link bloqués.

```mermaid
sequenceDiagram
    participant Sender
    participant Link
    participant Receiver
    Sender->>Link: SendRecvHeader(ident,size,crc)
    Link->>Receiver: Header
    loop Blocs 252 octets
        Sender->>Link: SendBlock(payload)
        Link->>Receiver: gBlockRecvBuffer
    end
    Receiver->>Receiver: CalcCRC16WithTable
    Receiver->>Sender: ACK
```

## 4. Défauts, bugs & risques techniques
- **Header peut être écrasé avant ack.** `MGL_Send` vérifie CRC puis passe state=3 et attend encore un bloc reçu, mais aucun retour d’erreur en cas de timeout/absence d’ACK; la Task peut rester indéfiniment. `src/mystery_gift_link.c:171-216`, symbole `MGL_Send`.
- **Réception sans timeout.** `MGL_Receive` bloque indéfiniment en state 0/1/2 tant que le bloc attendu n’arrive pas ou que le CRC/ident n’est jamais corrigé. `src/mystery_gift_link.c:75-119`, symbole `MGL_Receive`.
- **Arithmétique modulo une taille hostile.** En state 1, `recvSize - blocksize` est calculée sur `u16` sans vérifier que `blocksize <= recvSize`. Avec un header ayant recvSize décrété et un counter qui progresse, le test peut wrapper après `recvSize`. `src/mystery_gift_link.c:92-108`, symbole `MGL_Receive`. Toutefois recvSize est bornée à 1024 à la réception du header.
- **Buffer recv/send sans garde.** `MysteryGiftLink_InitRecv` accepte `dest=NULL`, `InitSend` accepte `src=NULL`, puis MGL accède au buffer via memcpy/CRC sans validation. `src/mystery_gift_link.c:56-72`, symboles init.
- **Bloc reçus en lecture directe.** `MGL_ReceiveBlock` copie `size` octets depuis `gBlockRecvBuffer[playerId]` sans vérifier que cette taille dépasse le bloc reçu ni que l’ID joueur est valide. `src/mystery_gift_link.c:51-54,79-108`, symboles `MGL_ReceiveBlock`/`MGL_Receive`.

## 5. Oublis & parties incomplètes
- Aucun timeout, compteur d’essais ou état fatal récupérable n’est implémenté côté `MysteryGiftLink`; toute erreur appelle `LinkRfu_FatalError` puis laisse les callers tester FALSE. `src/mystery_gift_link.c:75-119,171-216`.
- `sendCRC/recvCRC` sont conservés mais le receveur vérifie le CRC reçu via table, pas une comparaison avec une copie cohérente côté peer. `src/mystery_gift_link.c:21-25,113-119`.
- Aucun TODO/FIXME explicite n’est présent.

## 6. Code bizarre / à revoir
- Le header est 6 octets mais envoyé avec `SendBlock`, qui reçoit des blocs multiples de 252; il est traité comme un bloc spécial avant les payload. `src/mystery_gift_link.c:19-23,151-158`.
- Envoi/réception utilisent des joueurs et ACK implicites (`sendPlayerId=0`, `recvPlayerId`) sans constat central de la topologie Link. `src/mystery_gift_link.c:39-54,141-216`.
- Les états 0/1/2/3 sont numériques sans enum nommé. `src/mystery_gift_link.c:75-119,143-216`.
