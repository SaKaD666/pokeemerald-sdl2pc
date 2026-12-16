# `contest_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/contest_util.c`, `include/contest_util.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — migrations modernes Gfx/DMA et remplacement de décompression/VRAM fixes par allocations temporaires, notamment `LoadContestResultsBgGfx`; modifications visibles dans l’historique récent, sans remplacement du protocole Contest historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les écrans et utilitaires de Contest: préparation des résultats, affichage des points/barres/tiles, sprites des Pokémon et confettis, images de résultats, gestion du lien RS/Emerald, génération du RNG lié, finalisation/disconnexion et interfaces appelées par les scripts.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `StartContest` lance les écrans de contest; `ShowContestResults` lance `CB2_StartShowContestResults` et des tasks pour annoncer les points, tours, winner et sortir des résultats. `ContestLinkTransfer` est appelé par `ScrCmd_contestlinktransfer` et crée une task `Task_LinkContest_Init` suivie du routage RS/Emerald.
- **Structures & état global :** `sContestResults` contient les buffers des résultats et une structure `ContestResultsInternal`; utilise `gContestMons`, `gContestFinalStandings`, `gContestMonRound1Points`, `gContestMonRound2Points`, `gContestMonTotalPoints`, `gContestMonAppealPointTotals`, `gContestLinkLeaderIndex`, `gNumLinkContestPlayers`, `gLinkContestFlags`, `gContestRngValue`, `gTasks`, les sprites et les buffers Gfx/BG.
- **Fonctions clés :** `LoadContestResultsBgGfx`, `AllocContestResults`/`FreeContestResults`, `Task_ShowContestResults`, `CalculateContestantsResultData`, `UpdateContestResultBars`, `ContestLinkTransfer`, `Task_StartCommunication`, `Task_LinkContest_SetUpContestRS`, `LinkContest_GetLeaderIndex`, `Task_LinkContest_FinalizeConnection`, `GenerateContestRand`, `GetContestRand`.
- **Interactions avec le reste du dépôt :** reçoit les scripts via `scrcmd.c`; utilise `contest.c`, `contest_link.c`, `contest_link_util.c`, `pokemon_icon.c`, `palette.c`, `window.c`, `task.c`, `sprite.c`, `tv.c` et les helpers SDL2/Gfx/DMA. Les déclarations publiques sont dans `include/contest_util.h`.

```mermaid
flowchart TD
    A[Script contestlinktransfer] --> B[ContestLinkTransfer]
    B --> C[Task_LinkContest_Init]
    C --> D[Task_StartCommunication]
    D -->|RS détecté| E[Chaîne RS]
    D -->|Emerald seul| F[Chaîne Emerald]
    E --> G[Setup catégories/leader]
    F --> G
    G --> H[Round 1 / ordre des tours]
    H --> I[Finalisation ou déconnexion]
```

## 4. Défauts, bugs & risques techniques
- **Modulo potentiellement nul dans `GenerateContestRand`.** `*result` est utilisé comme diviseur sans contrôle; si le script appelle avec `gSpecialVar_Result == 0`, `random % *result` déclenche une division entière par zéro. `src/contest_util.c:2705-2724`, symbole `GenerateContestRand`.
- **Allocation de résultats non vérifiée.** `sContestResults` et tous ses sous-pointeurs sont déréférencés ou reçus sans vérifier les retours de `AllocZeroed`; une allocation échouée peut produire des crashs. `src/contest_util.c:1938-1947`, symbole `AllocContestResults`.
- **Decompression temporaire SDL2 sans contrôle de taille/capacité Gfx.** `LoadContestResultsBgGfx` obtient une taille, alloue puis décompresse avant `LoadBgTiles`; elle vérifie uniquement `size > 0`, pas les limites du contexte Gfx ni le succès de décompression. `src/contest_util.c:453-464`, symbole `LoadContestResultsBgGfx`.

## 5. Oublis & parties incomplètes
- `unusedBg` et `unused` sont explicitement alloués puis détruits sans usage actif; `src/contest_util.c:123-125,1938-1947,1952-1960`.
- Le leader RS est choisi par maximum de `leaderIds`, mais la fonction ne vérifie pas que `gNumLinkContestPlayers > 0`; `src/contest_util.c:2263-2275`, symbole `LinkContest_GetLeaderIndex`.
- Aucun chemin d’annulation distinct n’est documenté localement si `Task_LinkContest_InitFlags` échoue à recevoir les joueurs avant `Task_StartCommunication`; la task reste dépendante de `gReceivedRemoteLinkPlayers`.

## 6. Code bizarre / à revoir
- `GetNumPreliminaryPoints`/`GetNumRound2Points` utilisent des conversions relatives des points vers un nombre de barres/étoiles; les limites exactes sont dispersées dans plusieurs cas numériques. `src/contest_util.c:132-133, différentes fonctions de rendu`.
- `GenerateContestRand` réutilise `gSpecialVar_Result` à la fois comme borne RNG et comme sortie; le contrat n’est pas visible dans `contest_util.h`. `src/contest_util.c:2705-2724`.
- `Task_LinkContest_FinalizeConnection` détruit la task et réactive les scripts immédiatement au succès, tandis que le cas divergent passe par une seconde machine de déconnexion avec peu d’information d’erreur. `src/contest_util.c:2277-2312`.
