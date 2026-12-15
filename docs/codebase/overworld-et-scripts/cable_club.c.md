# `cable_club.c`

## 1. Carte d'identité
- **Fichiers :** `src/cable_club.c`, `include/cable_club.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Inconnu au niveau comportemental — l'historique récent visible contient surtout des synchronisations/merges du port PC avec `pret`; aucune modification ciblée de `cable_club.c` n'apparaît dans les cinq dernières entrées examinées.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module coordonne les activités de liaison dans le Cable Club et les salles liées. Il crée les tâches de linkup pour combats, échanges, mélange d'enregistrements, Berry Blender et concours, confirme les joueurs/connecte les sièges, échange les cartes d'entraînement, démarre les transitions vers les menus de combat/échange, puis rétablit ou ferme la connexion au retour.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les instructions script appellent les spécialités publiques (`TryBattleLinkup`, `TryTradeLinkup`, `TryRecordMixLinkup`, `TryBerryBlenderLinkup`, `TryContest*Linkup`) via `data/specials.inc` ou les scripts `data/scripts/cable_club.inc`. `PlayerEnteredTradeSeat` et `ColosseumPlayerSpotTriggered` démarrent les tâches du siège suivies de la route câblée ou sans fil. `battle_main.c` et `battle_controllers.c` utilisent les tâches de reconnexion/attente. Le retour de combat passe par `CB2_ReturnFromCableClubBattle` puis les callbacks de sauvegarde/champ.
- **Structures & état global :** les machines à états sont principalement des `Task` avec `data[]`/macros `tState`, `tTimer`, `tMinPlayers`, `tMaxPlayers`, `tNumPlayers`, `tWindowId`. Les fonctions manipulent `gLinkType`, `gLinkPlayers`, `gReceivedRemoteLinkPlayers`, `gTrainerCards`, `gBlockSendBuffer/RecvBuffer`, `gSpecialVar_*`, `gWirelessCommType` et les flags Battle/Overworld.
- **Fonctions clés :** `CreateLinkupTask` ouvre `Task_LinkupStart` et borne le nombre de joueurs. La séquence `Task_LinkupStart` → confirmation/échange → `Task_LinkupAwaitTrainerCardData` → `FinishLinkup` valide les activités. `TryBattleLinkup` configure les types de combat; `Task_StartWiredCableClubBattle`/`Task_StartWirelessCableClubBattle` gèrent les entrées différentes en combat. `CreateTask_EnterCableClubSeat` attend que tous les occupants soient prêts, puis bascule vers la fonction followup. `Task_ReconnectWithLinkPlayers` réouvre une liaison de combat existante. `GetLinkTrainerCardColor` fournit la couleur affichée de carte liée.
- **Interactions avec le reste du dépôt :** appelle [`field_message_box.c`](./field_message_box.c.md), [`field_control_avatar.c`](./field_control_avatar.c.md), [`overworld.c`](./overworld.c.md), `link.c`, `link_rfu.c`, `union_room.c`, `trade.c`, `record_mixing.c`, `trainer_card.c`, `battle_main.c`, `battle_controllers.c`, `mystery_gift.c` et les sauvegardes. Les scripts de terrain fournissent les contextes d'appel.

```mermaid
flowchart TD
    A[Script special] --> B[CreateLinkupTask]
    B --> C[Task_LinkupStart]
    C --> D[Await connection]
    D --> E{Link master?}
    E -- oui --> F[Confirmation and exchange]
    E -- non --> G[Exchange data with leader]
    F --> H[Receive trainer cards]
    G --> H
    H --> I{Success and rules?}
    I -- oui --> J[Enable script / start menu]
    I -- non --> K[Stop/connection error]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- **Faible — double destruction possible** (`src/cable_club.c:1220-1241`) : `Task_WaitForLinkPlayerConnection` peut atteindre le timeout puis appeler `DestroyTask(taskId)` avec `SetMainCallback2(CB2_LinkError)`; si `gReceivedRemoteLinkPlayers` est déjà vrai dans le même appel, il détruit une seconde fois la tâche juste après. `DestroyTask` est idempotent dans l'état habituel, mais deux transitions dans une même frame rendent le chemin fragile sans test direct SDL2.
- **Faible — accès carte lié sans garde globale** (`src/cable_club.c:1203-1214`) : `GetLinkTrainerCardColor` indexe `gLinkPlayers[linkPlayerIndex]` et `numStars - 1` sans vérifier `linkPlayerIndex` ni `numStars <= ARRAY_COUNT(sTrainerCardColorNames)`. Les appelants connus passent un index obtenu du lien, et les étoiles sont normalement 0–4, mais la fonction publique n'applique aucune borne explicite.

## 5. Oublis & parties incomplètes
- `CableClubSaveGame` (`src/cable_club.c:806-809`) est explicitement inutile en pratique; il n'a aucun appel source trouvé, sauf son spécial script `CableClubSaveGame` dans `data/specials.inc`.
- `CreateTask_StartWiredTrade` (`src/cable_club.c:1168-1171`) et `Script_StartWiredTrade` (`src/cable_club.c:1173-1177`) sont marqués `UNUSED` et les chemins actifs utilisent `PlayerEnteredTradeSeat`.
- `CreateTask_EnterCableClubSeatNoFollowup` (`src/cable_club.c:1190-1194`) est `UNUSED` et n'est pas relié à un script actif.
- `ExitLinkToScript` (`src/cable_club.c:1253-1257`) est `UNUSED`; son callback reste du code résiduel Ruby/Sapphire.

## 6. Code bizarre / à revoir
- **Faible — logique de nombre de joueurs dupliquée** (`src/cable_club.c:50-66`, `src/cable_club.c:617-703`) : plusieurs fonctions reprennent les mêmes valeurs 2/4 et le même `CreateLinkupTask`, sans table centrale; l'intention est lisible mais le catalogue des modes peut dériver.
- **Faible — branches câblée/sans fil dupliquées** (`src/cable_club.c:826-938`, `src/cable_club.c:1120-1157`) : combats et échanges possèdent deux machines à états quasi parallèles, maintenant différentes couches link; la maintenance exige de garder les deux callbacks synchronisés.
