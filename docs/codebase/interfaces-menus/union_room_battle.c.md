# `union_room_battle.c`

## 1. Carte d'identité
- **Fichiers :** `src/union_room_battle.c`, `include/union_room_battle.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — la migration SDL2 retire les chemins GBA de VRAM/palette et conserve l'écran d'attente via les callbacks modernes; aucune restructuration complète de la machine d'état.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Cet écran reçoit les deux Pokémon choisis depuis le menu de partie Union Room, affiche l'attente de l'autre joueur, envoie/compare les réponses Accept/Refuse sur le lien sans fil, puis lance le combat ou retourne au champ. Il prépare les parties locale/enemie avant `CB2_InitBattle`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `union_room.c:1663-1667` installe `gMain.savedCallback = CB2_UnionRoomBattle` puis ouvre `InitChooseHalfPartyForBattle(3)` dans le menu de partie. Après le menu, `CB2_UnionRoomBattle()` prend le relais avec `gSelectedOrderFromParty` déjà rempli.
- **Structures & état global :** `UnionRoomBattle` ne contient que `textState` pour la frappe du texte. `gMain.state` porte la machine d'attente. Les entrées importantes sont `gSelectedOrderFromParty[]`, `gBlockSendBuffer/RecvBuffer`, `gReceivedRemoteLinkPlayers`, `GetMultiplayerId()`, `gEnemyParty`, `gPlayerParty` et les deux flags Battle.
- **Fonctions clés :** `CB2_UnionRoomBattle()` initialise BG/fenêtre puis envoie la réponse accept/refuse; `CB2_SetUpPartiesAndStartBattle()` copie deux Pokémon vers l'équipe ennemie, reconstruit l'équipe joueur, enregistre la statistique et lance `CB2_InitBattle`; `PrintUnionRoomBattleMessage()` gère l'impression différée des messages.
- **Interactions avec le reste du dépôt :** Dépend de [`union_room.c`](union_room.c.md) pour `StartUnionRoomBattle()` et `gMain.savedCallback`, de `party_menu.c` pour la sélection, de `link.c/link_rfu.c` pour les blocs, de [`battle_main.c`](../combat-et-pokemon/battle_main.c.md) pour `CB2_InitBattle`, de `cable_club.c` pour le retour post-combat.

```mermaid
flowchart LR
  Union[union_room.c: activité battle] --> Party[InitChooseHalfPartyForBattle]
  Party --> Screen[CB2_UnionRoomBattle]
  Screen --> Block[SendBlock Accept/Decline]
  Block -->|2 accept| Battle[CB2_SetUpPartiesAndStartBattle]
  Block -->|decline| Refuse[message/refus puis field]
  Battle --> Main[battle_main CB2_InitBattle]
```

## 4. Défauts, bugs & risques techniques
- **Critique — allocation non vérifiée** : `src/union_room_battle.c:120` fait `sBattle = AllocZeroed(...)`, puis `sBattle->textState` est déréférencé aux lignes 141,211,223. Un échec heap provoque un crash immédiat sans message ni rollback.
- **Critique — accès à `gSelectedOrderFromParty` sans validation** : `src/union_room_battle.c:155-161,59-67` lit les deux premiers choix et les indexe dans `gPlayerParty`; `party_menu.c:5624-5628` annonce 3 Pokémon en paramètre mais deux sont utilisés. Si le menu est annulé ou retourne sans remplir la sélection, les valeurs peuvent être 0, négatives ou hors plage et l'index `-1` peut arriver avant le vérificateur.
- **Moyenne — état de retour peut laisser le lien ouvert** : aux lignes 213/225, la transition vers `CB2_ReturnToField` intervient après les écrans refusés sans appeler `LinkRfu_Shutdown()` ou `SetCloseLinkCallback()` localement. Cela dépend entièrement du callback RFU déjà installé, qui n'est pas vérifié ici.
- **Faible — nettoyage de `sBattle` absent** : `src/union_room_battle.c:114-229` ne libère jamais `sBattle` avant les nombreux retours vers la bataille/champ. Le pointeur reste alloué jusqu'au prochain reset/zone heap, potentiellement reconstruit sans `Free` par le suivant.

## 5. Oublis & parties incomplètes
- L'écran ne vérifie pas `InitWindows()` avant d'utiliser la fenêtre 0 malgré `!InitWindows()` qui retourne simplement du callback sans passer à un état d'erreur; cela laisse la machine `gMain.state` bloquée à 0 sur échec.
- Rien à signaler comme TODO/FIXME interne. Les retours sont entièrement codés par états, mais sans garde de timeout/sync complète en cas de silence RFU prolongé.

## 6. Code bizarre / à revoir
- **Envoi `0x20` avec un seul octet rempli** : `src/union_room_battle.c:154-163` envoie 32 octets, mais `memset` puis ne définit que `gBlockSendBuffer[0]`; le reste est intentionnellement zéro, peu lisible mais cohérent avec le protocole Block.
- **Double machine de retour** : l'écran gère directement les refus tandis que `cable_club.c:946-1018` possède aussi une machine post-battle; les deux étages peuvent être difficiles à suivre.
