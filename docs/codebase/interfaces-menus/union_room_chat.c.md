# `union_room_chat.c`

## 1. Carte d'identité
- **Fichiers :** `src/union_room_chat.c`, `include/union_room_chat.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration SDL2 des BG/tilemaps, fenêtres et scanlines vers les helpers modernes GFX/DMA; ajout de contraintes de viewport wide sur plusieurs écrans, sans réécriture des protocoles chat.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit l'interface de chat de l'Union Room: clavier virtuel multi-pages, historique des messages, textes enregistrés, envoi/reception de blocs RFU, notification d'arrivée/départ/disband, sauvegarde optionnelle des textes enregistrés et sortie propre vers le champ.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** [`EnterUnionRoomChat()`](/home/sakad/Botis/pokeemerald-sdl2pc/src/union_room_chat.c:906) est appelé depuis `union_room.c` après l'établissement du lien chat. Il alloue la session, installe `CB2_LoadInterface`, puis crée les tasks input/réception après chargement graphique.
- **Structures & état global :** `UnionRoomChat` porte l'état fonctionnel, compteur joueurs, IDs task, page/colonne/ligne clavier, buffers message/reçu, noms hôtes et textes enregistrés. `UnionRoomChatDisplay` porte les sous-tâches et buffers BG/fenêtres. `UnionRoomChatSprites` contient les pointeurs des cinq sprites visuels. Les trois pointeurs sont globals EWRAM.
- **Fonctions clés :** `Chat_Join/HandleInput/Switch/Send/Register/Exit/Drop/Disbanded/SaveAndExit` constituent la machine principale; `Task_ReceiveChatMessage` traite les blocs reçus et les changements du nombre de joueurs; `TryAllocDisplay/TryAllocSprites` chargent les ressources; `FreeUnionRoomChat/FreeDisplay/FreeSprites` réalisent le cleanup.
- **Interactions avec le reste du dépôt :** Appelé par [`union_room.c`](union_room.c.md) pour démarrer le chat, dépend de `link.c`/`link_rfu.c` pour `SendBlock`, `GetBlockReceivedStatus` et déconnexion, de `save.c` pour les textes enregistrés, de `bg.c`, `window.c`, `sprite.c`, `scanline_effect.c`, `dynamic_placeholder_text_util.c` et des assets `graphics/union_room_chat`.

```mermaid
flowchart LR
  UnionRoom[union_room.c: ACTIVITY_CHAT] --> Enter[EnterUnionRoomChat]
  Enter --> Load[CB2_LoadInterface]
  Load --> Session[Task HandlePlayerInput]
  Load --> Receive[Task ReceiveChatMessage]
  Session --> Send[SendBlock JOIN/CHAT/LEAVE/DROP/DISBAND]
  Receive --> Blocks[gBlockRecvBuffer]
  Blocks --> Display[StartDisplaySubtask/scroll history]
  Session --> Exit[save + link shutdown]
  Exit --> Field[CB2_ReturnToField]
```

## 4. Défauts, bugs & risques techniques
- **Critique — allocations principales non vérifiées** : `src/union_room_chat.c:906-912` alloue `sChat` sans contrôle puis appelle `InitUnionRoomChat(sChat)` qui déréférence la structure; `sDisplay` et `sSprites` ont le même problème aux lignes 2150-2165/3251-3260.
- **Critique — créations de sprites sans contrôle MAX_SPRITES** : `src/union_room_chat.c:3271-3274,3336-3341,3368-3374` prend les IDs retournés par `CreateSprite()` et les stocke directement dans `&gSprites[spriteId]` sans vérifier `MAX_SPRITES`. En saturation, l'index pointe hors/le tableau peut contenir une entrée invalide puis être déréférencé.
- **Moyenne — `TryAllocDisplay()` peut continuer après échec** : `src/union_room_chat.c:944-954` appelle `TryAllocDisplay()` puis incrémente l'état sans vérifier son booléen. `TryAllocDisplay()` peut échouer à l'allocation de `sDisplay` ou `sSprites`, mais l'état passe à 1 et lance des sous-tâches sur des pointeurs NULL.
- **Moyenne — sortie attend 150 frames puis sauvegarde sans timeout de lien plus strict** : `src/union_room_chat.c:1267-1296,1324-1360` implémente plusieurs timers 150/120 mais dépend fortement de `GetBlockReceivedStatus()`, `IsLinkTaskFinished()` et RFU; un partenaire muet peut atteindre les transitions seulement via timers locaux ou rester bloqué selon l'état.
- **Faible — buffer reçu supposé 40 octets mais traité sans borne** : `src/union_room_chat.c:1868-1900,2034-2099` lit l'identifiant et avance de `PLAYER_NAME_LENGTH + 1` sans validation globale de `sendMessageBuffer[40]` vs taille reçue. Un bloc malformé peut dépasser le format attendu.

## 5. Oublis & parties incomplètes
- Le cleanup final appelle `FreeUnionRoomChat()` puis `FreeDisplay()`, mais ne vérifie pas explicitement les pointeurs/inégalités des tasks; les tasks sont détruites par ID sans consultation d'existence.
- Aucun `TODO`/`FIXME` fonctionnel n'a été trouvé. Un palette `sUnusedPalette` est chargée explicitement mais commentée comme jamais utilisée.

## 6. Code bizarre / à revoir
- **Palette explicitement inutile** : `src/union_room_chat.c:530,3178` charge `sUnusedPalette` et ne semble avoir aucun effet de rendu documenté, comme l'indique le commentaire local.
- **État triple** : `sChat`, `sDisplay` et `sSprites` sont trois allocations séparées reliées par globals EWRAM, rendant les transitions de sortie dépendantes d'un ordre précis de libération.
