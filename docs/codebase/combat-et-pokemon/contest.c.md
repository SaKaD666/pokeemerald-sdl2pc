# `contest.c`

## 1. Carte d'identité
- **Fichiers :** `src/contest.c`, `include/contest.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — migrations Gfx/DMA et suppression des usages de VRAM fixe/gHeap central identifiables dans l’historique récent. La logique métier principale reste issue du moteur `pret`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier orchestre les competitions Contest locales et reliées: création des participants, interface, sélection des moves, appeals, deux rounds, calcul des points et classements, affichage des résultats, récompenses/réputation, mise à jour de la TV et retour au monde.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les callbacks entrent par `CB2_StartContest`; les ressources sont allouées puis les states de task préparent les écrans, l’input, les rounds et les standings. Le cycle se termine par la restauration du contexte terrain et `CB2_ReturnToField` ou `Task_ContestReturnToField` selon la branche.
- **Structures & état global :** `gContestMons[CONTESTANT_COUNT]`, `gContestResources`, `gContestMonRound1Points`, `gContestMonRound2Points`, `gContestFinalStandings`, `gContestantTurnOrder`, `gNumLinkContestPlayers`, `gContestLinkLeaderIndex` et les buffers scratch et de sauvegarde. `struct ContestResources` rassemble le Contest, les statuts, les appels, l’IA, l’excitation, les tiles, la TV et les ressources graphiques.
- **Fonctions clés :** `AllocContestResources()`/`FreeContestResources()`, `Task_DoAppeals`, `CalculateAppealMoveImpact`, `RankContestants`, `SortContestants`, `DetermineFinalStandings`, les handlers `Task_LinkContest_CommunicateMoveSelections`, `Task_LinkContest_CommunicateAppealsState` et `Task_LinkContest_CommunicateFinalStandings`, ainsi que `SetConestLiveUpdateTVData` pour la TV.
- **Interactions avec le reste du dépôt :** reçoit la préparation de liaison depuis `contest_util.c`, `contest_link.c` et `contest_link_util.c`; lit les données Pokemon/parties et met à jour les récompenses, objets, TV et scripts. Les structures publiques sont déclarées dans `include/contest.h`.

```mermaid
flowchart TD
    A[CB2_StartContest] --> B[Allouer ContestResources]
    B --> C[Setup participant / écran]
    C --> D[Sélection des moves]
    D --> E[Appeals Round 1]
    E --> F[Calcul points / classement]
    F --> G[Appeals Round 2]
    G --> H[Classement final]
    H --> I[Résultats / TV / récompenses]
    I --> J[Libérer ressources / retour terrain]
```

## 4. Défauts, bugs & risques techniques
- **Modulo potentiellement nul dans `SetConestLiveUpdateTVData`.** `count` est initialisé à partir de `winnerFlags`, puis utilisée immédiatement comme diviseur sans contrôle; si aucun drapeau n’est actif, `Random() % count` provoque une division entière par zéro. `src/contest.c:5909-5921`, symbole `SetConestLiveUpdateTVData`, champs `gContestResources->tv[winner].winnerFlags` en `include/contest.h:273`.
- **Modulo potentiellement nul dans `CalculateContestLiveUpdateData`.** `numMoveCandidates` peut rester à zéro, notamment si aucun mouvement supplémentaire ne vaut la même utilisation que la meilleure, puis être utilisé comme diviseur; `src/contest.c:5852-5870`, symbole `CalculateContestLiveUpdateData`.
- **Copie scratch explicitement involontaire.** La phase graphique copie `gContestResources->contestBgTilemaps[2]` vers `eContestTempSave.savedJunk`, dont le champ est documenté comme jamais lu. `src/contest.c:1358-1361`, symbole `SetupContestGraphics`; `include/contest.h:120`.
- **Typos dans le nettoyage des pseudos sans `BUGFIX`.** En dehors de `#ifdef BUGFIX`, le filtre rejette de nouveau `CHAR_DBL_QUOTE_LEFT` au lieu de `CHAR_SGL_QUOTE_RIGHT`. `src/contest.c:6104-6108`, symbole `GetMonNicknameLanguage`.
- **Allocations Contest non vérifiées.** `gContestResources` et ses sous-buffers sont dereferences après `AllocZeroed()` sans contrôle de pointeur. `src/contest.c:1145-1165`, symbole `AllocContestResources`.

## 5. Oublis & parties incomplètes
- `gContestResources->unused` est alloué dans `AllocContestResources()` mais aucune fonctionnalité active n’est confirmée dans le fichier; `src/contest.c:1157`, champ `struct ContestUnused` dans `include/contest.h:138`.
- Plusieurs symboles sont explicitement `UNUSED`, notamment `DrawMoveEffectSymbols`, `ContestDebugTogglePointTotal`, `HideApplauseMeterNoAnim` et `ShowApplauseMeterNoAnim`; `src/contest.c:3290,4268,4925,4931`.
- Des états/sous-types de symbols sont conservés avec les suffixes `_UNUSED` sans rendu actif identifié; `src/contest.c:221-224,4730-4742`.
- `savedJunk` n’est jamais consommé ailleurs que pour recevoir cette copie; `include/contest.h:120`.

## 6. Code bizarre / à revoir
- `TaskDummy1` est un stub sans effet conservé dans le mécanisme de tasks; `src/contest.c:564-587`.
- `GetAppealHeartTileOffset()` est appelée sans effet exploité dans une phase où son résultat est ignoré; `src/contest.c:3758`.
- Une tri/normalisation redondante est effectuée juste avant/pendant le calcul des classements; `src/contest.c:4390-4395`.
- Une palette est copiée dans une zone puis recopiée/corrigée avec des échanges temporaires sans commentaire explicatif suffisant; `src/contest.c:1707-1709`.
- L’audience utilise un état de blend qui semble jamais activé par son case; `src/contest.c:5023-5026`.
