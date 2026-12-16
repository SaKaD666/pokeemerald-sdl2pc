# `union_room_player_avatar.c`

## 1. Carte d'identité
- **Fichiers :** `src/union_room_player_avatar.c`, `include/union_room_player_avatar.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — adaptation aux limites/structures modernes de l'object movement et aucun changement majeur du moteur d'avatars Union Room identifié dans l'historique récent.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère les objets visibles des leaders et membres de groupes dans l'Union Room. Il calcule les positions, fait apparaître/disparaître les avatars, choisit graphiques/orientations, bloque les cases du groupe comme impassables et détecte l'interaction du joueur local avec un membre.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `InitUnionRoomPlayerObjects()` est appelé par `union_room.c` à l'initialisation, puis `CreateUnionRoomPlayerSprites()` crée les 40 objets virtuels répartis sur 8 leaders × 5 positions. `Schedule/HandleUnionRoomPlayerRefresh()` synchronise l'affichage avec `RfuPlayerList` et `DestroyUnionRoomPlayerObjects/Sprites()` nettoie l'état à la sortie.
- **Structures & état global :** `sUnionObjWork` pointe vers les 8 `UnionRoomObject`; `sUnionObjRefreshTimer` cadence le refresh. `sUnionRoomPlayerCoords` donne les centres, `sUnionRoomGroupOffsets` les quatre directions autour du leader, `sMemberFacingDirections` leurs orientations et les flags locaux cachent les object events leaders.
- **Fonctions clés :** `UpdateUnionRoomPlayerSprites()` applique `groupScheduledAnim` à tous les leaders; `SpawnGroupLeaderAndMembers()` fabrique ou assemble les membres; `TryInteractWithUnionRoomMember()` compare la case devant le joueur aux positions; `SetUnionRoomObjectFacingDirection()` tourne l'objet virtuel; `DestroyUnionRoomPlayerSprites()` détruit les 40 sprites virtuels associés.
- **Interactions avec le reste du dépôt :** Appelé principalement par [`union_room.c`](union_room.c.md) et dépend de `event_object_movement.c` pour les virtual objects, de `field_player_avatar.c` pour position/facing, de `fieldmap.c` pour les impassables, de `union_room.h` pour les tailles RFU et des classes graphiques GFX.

```mermaid
flowchart LR
  Union[union_room.c] --> Init[InitUnionRoomPlayerObjects]
  Init --> Task[Task animate 8 leaders]
  Union --> Refresh[UpdateUnionRoomPlayerSprites]
  Refresh --> Spawn[Spawn/Assemble group]
  Spawn --> Virtual[CreateVirtualObject / Set positions]
  Player[local player] --> Interact[TryInteractWithUnionRoomMember]
  Interact --> Facing[SetUnionRoomObjectFacingDirection]
```

## 4. Défauts, bugs & risques techniques
- **Critique — destruction sans vérification des IDs virtual/sprite** : `src/union_room_player_avatar.c:408-413` appelle `DestroySprite(&gSprites[spriteIds[i]])` pour les 40 entrées sans vérifier que la création correspondante a réussi ni que l'entrée est différente de `MAX_SPRITES`/`SPRITE_NONE`. Une saturation de sprites peut donc stocker 255 puis indexer hors tableau, bien que `CreateVirtualObject()` masque ses échecs en retour.
- **Critique — formule de virtual ID ambiguë** : `src/union_room_player_avatar.c:13-17,397-404` calcule `UR_SPRITE_START_ID = MAX_SPRITES - 8`, puis passe `id - UR_SPRITE_START_ID` à `CreateVirtualObject()`. Avec `MAX_SPRITES == 0xFF`, ce cast u8 produit des IDs négatifs modulo 256 (actuellement 9 à 48 pour les 40 objets), au lieu d'une plage directement justifiable. Tout conflit avec un autre virtual object doit être vérifié dans le dépôt; `[À VÉRIFIER : cohérence de `MAX_SPRITES` et collisions avec les IDs virtuels déjà utilisés]`.
- **Moyenne — refresh timer reste activé après chaque vérification** : `src/union_room_player_avatar.c:533-539` fixe puis incrémente un timer global et appelle `UpdateUnionRoomPlayerSprites()` dès qu'il dépasse 300 après toute initialisation. `UpdateUnionRoomPlayerSprites()` remet le timer à zéro, mais les conditions ne vérifient pas que `uroom->playerList` est valide.
- **Faible — groupe hors bornes de position** : `src/union_room_player_avatar.c:65-79,101-115` autorise les positions des membres à sortir du plan si le leader est sur une bordure de map (ex. leader x=1 avec offset -1); aucune validation des coordonnées après ajout des offsets.

## 5. Oublis & parties incomplètes
- `sHidePlayerFlags` à `src/union_room_player_avatar.c:103-112` est explicitement conservée comme tableau Unused et aucun appelant ne l'utilise; le fichier utilise directement `FLAG_HIDE_UNION_ROOM_PLAYER_1 + player_idx`.
- `sMemberFacingDirections[0]` est commentée leader jamais lu; aucun cas de leader dans le tableau n'est lu par `GetNewFacingDirection...` grâce à la branche memberId.

## 6. Code bizarre / à revoir
- **Cas d'état commenté incorrect** : `src/union_room_player_avatar.c:276` contient `case 3: // incorrect?` dans `AnimateUnionRoomPlayerSpawn`, avec passage au cas 3 puis traitement comme mouvement entry. C'est un reliquat de correspondance dont le rôle exact doit être conservé jusqu'à test comportemental.
- **Ordre d'appel facing explicitement corrigé** : `src/union_room_player_avatar.c:594-597` contient une ligne commentée indiquant que l'ordre leader/membre est inversé; l'appel actif passe `memberId, leaderId` à une fonction qui inverse l'appel interne, ce qui rend facile une régression.
