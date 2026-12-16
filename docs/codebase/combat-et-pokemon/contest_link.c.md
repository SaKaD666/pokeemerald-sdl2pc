# `contest_link.c`

## 1. Carte d'identité
- **Fichiers :** `src/contest_link.c`, `include/contest_link.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — remplacement de `gDecompressionBuffer` par un tampon statique local `sContestLinkSendBuf[0x1000]` dans `LinkContest_SendBlock`, ajouté dans le commit fork `0a4734e4`. Le reste du fichier conserve essentiellement les handlers `pret` pour les variantes RS et Emerald.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les primitives de transfert utilisées par les concours liés: initialisation de la liaison, attente/standby, envoi/réception de blocs, et handlers de task pour partager les Pokémon, le RNG, les catégories, les IDs de leader, les moves, les états d’appeal, les scores, l’ordre des tours et les classements finaux.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `Task_LinkContest_Init` est créé depuis `contest_util.c`, puis attend `gReceivedRemoteLinkPlayers` pour récupérer l’ID local, le nombre de joueurs et les flags de versions. Les handlers sont installés comme fonctions de task avec des fonctions de suivi via `SetTaskFuncWithFollowupFunc`.
- **Structures & état global :** utilise `gTasks`, `gNumLinkContestPlayers`, `gContestPlayerMonIndex`, `gContestLinkLeaderIndex`, `gLinkContestFlags`, `gBlockSendBuffer`, `gBlockRecvBuffer`, `gContestMons`, `gContestMon*`, `gContestantTurnOrder`, `gContestFinalStandings`, `eContestantStatus`, `gContestResources`, les données RNG et les champs `data[0]`, `data[11]`, `data[12]` des tasks.
- **Fonctions clés :** `LinkContest_SendBlock`/`LinkContest_GetBlockReceived*` centralisent les blocs; `LinkContest_TryLinkStandby` synchronise les liens Emerald sans joueur RS; les handlers RS communiquent Pokémon, RNG, catégories, leader et indices; les handlers partagés communiquent moves, round 1, appeals, turn order, standings et points finaux.
- **Interactions avec le reste du dépôt :** appelé depuis `contest_util.c`, `contest.c` et `contest_link_util.c`. Les structures viennent de `include/contest.h`; les primitives matérielles/liées viennent de `link.c`/`link.h` et les transitions de task de `task.c`.

```mermaid
flowchart TD
    A[Task_LinkContest_Init] --> B[Attente RemoteLinkPlayers]
    B --> C[Détection ID / joueurs / versions]
    C -->|Lien RS| D[Handlers RS]
    C -->|Lien Emerald| E[Handlers Emerald]
    D --> F[Moves / Appeals / Scores]
    E --> F
    F --> G[Standing final]
    G --> H[Task_FinalizeConnection]
```

## 4. Défauts, bugs & risques techniques
- **Absence de garde sur la taille du tampon d’envoi.** `LinkContest_SendBlock` copie `size` octets dans `sContestLinkSendBuf[0x1000]` sans vérifier `size <= sizeof(...)`; une taille supérieure à 4096 déborde du tampon. `src/contest_link.c:22-27`, symbole `LinkContest_SendBlock`. Aucun appel actuel connu dans ce fichier ne dépasse ce volume après vérification des structures, mais l’API publique reste non bornée.
- **Sous-module historique avec duplication de protocoles.** Les chemins RS utilisent des états complémentaires (`10`, attentes via `SendBlockRequest`) tandis que les handlers Emerald utilisent un autre standby; aucun garde central ne vérifie que tous les cas sont synchronisés. Risque, pas défaut confirmé. `src/contest_link.c:124-252,462-504`.

## 5. Oublis & parties incomplètes
- Aucun stub dans les fonctions publiques de ce fichier.
- Le standby n’est pas appelé dans plusieurs handlers ponctuels (`CommunicateRngRS`, `CommunicateMonIdxs`, `CommunicateMoveSelections`, `CommunicateFinalStandings`, `CommunicateAppealsState`): ces handlers semblent dépendre du standby déjà établi ailleurs ou du protocole RS, mais cette dépendance n’est pas documentée localement. `src/contest_link.c:179-304,308-456`.
- `[À VÉRIFIER : raison précise]` La compatibilité exacte avec les échanges sans-fil doit être testée hors de cette lecture statique, notamment `SendBlockRequest(BLOCK_REQ_SIZE_100)` dans les branches RS.

## 6. Code bizarre / à revoir
- `0x6E` est envoyé comme `leaderId` dans les deux protocoles; la constante n’est pas nommée dans ce fichier. `src/contest_link.c:462-504`.
- Les états task utilisent des valeurs numériques séparées (`0/1/2/3/10/11`) pour les mêmes machines de communication, et les cases `2/5/8/11` servent uniquement de délais avant les phases suivantes. `src/contest_link.c:308-456`.
- Le tampon `sContestLinkSendBuf` remplace `gDecompressionBuffer` avec une taille fixe 0x1000; la capacité n’est pas liée aux tailles des structures envoyées ni centralisée dans une constante. `src/contest_link.c:22-27`.
