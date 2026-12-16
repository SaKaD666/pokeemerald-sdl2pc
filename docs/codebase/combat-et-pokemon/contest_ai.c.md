# `contest_ai.c`

## 1. Carte d'identité
- **Fichiers :** `src/contest_ai.c`, `include/contest_ai.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu — l’historique récent contient surtout des renommages de moveId/moveIndex et un merge PC 64 bits; aucune modification fonctionnelle SDL2 identifiable dans les cinq derniers commits du fichier.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier interprète les scripts AI Contest pour les Pokémon non contrôlés. Il lit les Pokémon, appeals, points, effets, combos, moves utilisés et conditions, ajuste un score 0–255 pour chacun des quatre moves, puis choisit aléatoirement parmi les moves encore à score maximal.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** appelé depuis `contest.c` à chaque move IA via `ContestAI_ResetAI(contestant)` puis `ContestAI_GetActionToUse()`. Les scripts sont lus depuis `gContestAI_ScriptsTable[currentAIFlag]` et appliqués séparément à chacun des `MAX_MON_MOVES` moves.
- **Structures & état global :** `eContestAI` contient l’état, le move courant, les scores, les flags AI, les variables script, la pile de sous-routines et l’ID du contestant. Les lectures utilisent `gContestMons`, `gContestMonRound1Points`, `eContestantStatus`, `eContestAppealResults`, `eContest`, `gContestMoves` et `gContestEffects`.
- **Fonctions clés :** `ContestAI_ResetAI` initialise les scores à 100 et charge les flags du contestant. `ContestAI_GetActionToUse` exécute chaque script AI actif puis tire aléatoirement un move parmi les scores maximaux. `ContestAI_DoAIProcessing` est une petite machine à états. Les commandes `score`, `if_*`, `get_*`, `call/end/goto` implémentent le bytecode des scripts; `GetContestantIdByTurn` résout un joueur depuis son tour.
- **Interactions avec le reste du dépôt :** appelé par `contest.c`; lit les données produites par les autres modules Contest, notamment les structures déclarées dans `include/contest.h`. Le bytecode provient de `data/contest_ai_scripts.s`; les effets/moves viennent de `contest_effect.h` et `constants/moves.h`.

```mermaid
flowchart TD
    A[ContestAI_ResetAI] --> B[Flags AI du contestant]
    B --> C[Pour chaque script actif]
    C --> D[Pour les 4 moves]
    D --> E[Interpréter commandes AI]
    E --> F[Calculer moveScores]
    F --> G[Choisir au hasard parmi score maximal]
```

## 4. Défauts, bugs & risques techniques
- **Pile de sous-routines sans garde de capacité.** `AIStackPushVar` écrit `eContestAI.stack[eContestAI.stackSize++]` sans vérifier que `stackSize < 8`. Huit appels imbriqués ou plus peuvent dépasser `ContestAIInfo.stack[8]`. `src/contest_ai.c:1663-1687`, symboles `ContestAICmd_call`, `AIStackPushVar`, `AIStackPop`; la capacité est déclarée dans `include/contest.h:227-242`.
- **Résolution de turn sans garde.** `GetContestantIdByTurn` parcourt quatre positions et retourne `i == CONTESTANT_COUNT` si aucun turn ne correspond. Les commandes appelantes indexent ensuite des tableaux avec ce résultat sans vérification. `src/contest_ai.c:382-394`, symbole `GetContestantIdByTurn`; consommateurs multiples dans `ContestAICmd_get_condition` et les commandes `*_diff`/`*_used_moves_*`.
- **Dispatch bytecode sans validation d’opcode.** `ContestAI_DoAIProcessing` appelle `sContestAICmdTable[*gAIScriptPtr]` sans vérifier que l’octet est dans la plage du tableau. `src/contest_ai.c:344-363`, symbole `ContestAI_DoAIProcessing`, table `sContestAICmdTable` en `src/contest_ai.c:153-291`.
- **Accès move sans vérification dans plusieurs commandes.** Plusieurs commandes indexent `gContestMons[contestantId].moves[nextMoveIndex]`, `gContestMoves[move]` ou `gContestEffects[...]` après avoir reçu/stocké des IDs; les IDs historiques peuvent être `MOVE_NONE`/hors catalogue moderne. `src/contest_ai.c:713-816,925-1035,1270-1310,1742-1754`.

## 5. Oublis & parties incomplètes
- Aucun stub dans les fonctions publiques de ce fichier.
- Le mode historique UBFIX corrige en dehors de `BUGFIX` la lecture d’un seuil aléatoire; le défaut historique reste visible dans le commentaire de `ContestAICmd_if_random_less_than/greater_than`. `src/contest_ai.c:1634-1653`, `include/config.h:48-55`.
- Le fallback sans `BUGFIX` de `ContestAICmd_check_user_has_move` compare des IDs de move alors que le commentaire indique que les scripts utilisent plutôt des effets. `src/contest_ai.c:1733-1754`.

## 6. Code bizarre / à revoir
- `ContestAICmd_addvar_duplicate` duplique exactement `ContestAICmd_addvar` et n’apporte aucune branche distincte. `src/contest_ai.c:1561-1565`.
- `ContestAICmd_add` combine des chargements signés/non-signés au lieu d’un helper 16 bits nommé, avec un commentaire `wtf?`; `src/contest_ai.c:1544-1559`.
- Plusieurs commentaires `UB:`/`BUG:` documentent des incompatibilités et branches de compatibilité directement dans l’interpréteur au lieu de constants/structures typées. `src/contest_ai.c:1634-1653,1733-1754`.
