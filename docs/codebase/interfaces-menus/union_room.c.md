# `union_room.c`

## 1. Carte d'identité
- **Fichiers :** `src/union_room.c`, `include/union_room.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — modifications principalement portables/SDL2 autour des BG, fenêtres, OAM et DMA; le moteur RFU et les machines d'état Union Room restent issus du code GBA adapté. Le tableau de données externe a aussi reçu Fairy.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier implémente la logique sans fil de l'Union Room et des activités liées aux groupes RFU: découverte des candidats, création/reprise de groupes, connexion parent/enfant, distribution de cartes/news, échange, combat, chat, carte du club câblé et board d'échanges. Il gère aussi les tâches de démonstration/écoute utilisées par l'écran de statut sans fil.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `InitUnionRoom()` initialise `sWirelessLinkMain.uRoom` et lance `Task_InitUnionRoom`; les scripts/specials appellent `CreateTask_TryBecomeLinkLeader`, `CreateTask_TryJoinLinkGroup`, `CreateTask_ListenToWireless`, les tâches Mystery Gift et les transitions vers Union Room. Les tasks stockent leurs structures dans `gTasks[].data` puis gardent les pointeurs dans `sWirelessLinkMain`.
- **Structures & état global :** `union_room.h` définit `RfuPlayer`, `RfuPlayerList`, `WirelessLink_Leader`, `WirelessLink_Group` et `WirelessLink_URoom`. `MAX_RFU_PLAYER_LIST_SIZE` vaut 16; `RFU_CHILD_MAX` vaut 4. `sWirelessLinkMain` est une union de pointeurs vers ces trois structures. `gPlayerCurrActivity`, `gRfuPartnerCompatibilityData`, `gUnionRoomOfferedSpecies` et `gUnionRoomRequestedMonType` portent l'état visible hors des tasks.
- **Fonctions clés :** `CreateTask_ListenToWireless()/Task_ListenToWireless()` crée la liste de 16 joueurs, initialise RFU et écoute les partenaires compatibles; `LeaderUpdateGroupMembership()` ajoute/met à jour les membres; `ClearRfuPlayerList()` initialise jusqu'à 16 entrées; `Task_InitUnionRoom()` construit l'état de l'Union Room, ses listes enfants/parents et son affichage; les tâches leader/join/gift gèrent les états de liaison et la restitution de scripts.
- **Interactions avec le reste du dépôt :** Les appelants comprennent [`wireless_communication_status_screen.c`](wireless_communication_status_screen.c.md), les scripts/specials, `union_room_chat.c`, `union_room_battle.c`, `union_room_player_avatar.c`, `mystery_gift.c`, `link_rfu.c`, `librfu.c`, `overworld.c`, `trade.c` et les données `data/union_room.h`.

```mermaid
flowchart LR
  Script[script/special] --> Init[Init / CreateTask]
  Init --> Listen[Task_ListenToWireless]
  Listen --> Incoming[Incoming RfuPlayerList]
  Incoming --> Leader[Leader/Group Membership]
  Leader --> UI[List/Union Room UI]
  UI --> Activity[Battle/Trade/Chat/Card]
  Activity --> ScriptReturn[script callback / field return]
```

## 4. Défauts, bugs & risques techniques
- **Critique — écoute sans-fil expose une liste de 16 mais l'écran en lit 32** : `src/union_room.c:1296-1331` alloue `MAX_RFU_PLAYER_LIST_SIZE` (`16`) structures `RfuPlayer`, puis la remplit; `include/union_room.h:21,39-42` confirme que `RfuPlayerList` contient 16 joueurs. Cependant `src/wireless_communication_status_screen.c:475-483` parcourt `NUM_TASK_DATA` (`32`) entrées après avoir obtenu `playerList`, donc les indices 16-31 sont hors tableau.
- **Critique — allocations de toutes les machines RFU non vérifiées** : `src/union_room.c:408-413,999-1013,1324-1331,1899-1903,2102-2113,2270-2281,2494-2518,3302` allouent plusieurs `RfuPlayerList`, listes entrantes, backup, UnionRoom, spawn player et buffers. Le code déréférence les pointeurs immédiatement sans vérifier `NULL`, pouvant crasher après pression mémoire faible.
- **Moyenne — représentation des structures directement dans les buffers Task** : `src/union_room.c:1296-1309,400-413,940-1000,1888-1903` convertit `gTasks[].data` en pointeurs fortement typés par cast. Ces buffers sont faits pour `32 × s16`; les pointeurs/structs doivent rester cohérents en taille/layout, rendant la portabilité 64 bits sensible aux alignements et aux offsets.
- **Faible — helper de nettoyage ignore son paramètre `count`** : `src/union_room.c:3818-3826` reçoit `count` mais boucle toujours sur `RFU_CHILD_MAX`. Ce n'est pas erroné aux appelants actuels où le nombre vaut aussi `RFU_CHILD_MAX`, mais rend l'API incohérente.

## 5. Oublis & parties incomplètes
- Plusieurs chemins de destruction libèrent `playerList`, `incomingPlayerList` et tasks d'écoute sans vérifier que les allocations ont réussi; un échec précoce peut atteindre un `Free(NULL)` ou une task inexistante selon le chemin.
- `Rien à signaler.` Aucun TODO/FIXME bloquant n'a été ajouté par le fork dans les machines examinées; les commentaires `BUG` originaux sont conservés.

## 6. Code bizarre / à revoir
- **Union via trois pointeurs** : `src/union_room.c:197-205` conserve `leader/group/uRoom` dans une union globale en plus de pointeurs séparés `sLeader/sGroup/sURoom`, reliant plusieurs tasks et callbacks à des globals mutables.
- **BUGFIX d'origine** : `src/union_room.c:344-351,507-510` contient des branches `BUGFIX/!BUGFIX` sur les buffers textuels et les tailles de groupe; ces écarts historiques doivent être conservés jusqu'à validation comportementale.
