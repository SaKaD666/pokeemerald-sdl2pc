# `contest_effect.c`

## 1. Carte d'identité
- **Fichiers :** `src/contest_effect.c`, `include/contest_effect.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu — aucun changement fonctionnel identifiable dans les commits récents disponibles; les modifications historiques concernent surtout le style des accolades.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente les effets de moves Contest après qu’un move a été choisi: modification des appeals, jam des adversaires, nervosité, attention du juge, condition, combos, excitation du public et ordre des prochains turns.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `contest.c` calcule l’ID d’effet du move courant, initialise appeal/jam, puis invoque `gContestEffectFuncs[effect]()`. Les fonctions peuvent écrire immédiatement dans `eContestantStatus`/`eContestAppealResults` et sont suivies du calcul de combo/bonus dans `contest.c`.
- **Structures & état global :** utilise `eContestantStatus`, `eContestAppealResults`, `eContest`, `eContestExcitement`, `gContestMoves`, `gContestEffects`, `gContestantTurnOrder` et les tables de noms/strings Contest.
- **Fonctions clés :** `AreMovesContestCombo` vérifie les quatre move de combo; les groupes `Startle*` remplissent la jam queue; `JamByMoveCategory` applique le jam selon la catégorie; `CanUnnerveContestant` et `WasAtLeastOneOpponentJammed` appliquent les immunités/réductions; les fonctions « BetterIf… » modifient les appeals; `NextAppealEarlier/Later` et `ScrambleNextTurnOrder` modifient l’ordre suivant.
- **Interactions avec le reste du dépôt :** dispatché depuis `contest.c`, les tables de noms/effects viennent de `src/data/contest_moves.h`, les helpers IA lisent les mêmes structures, et les fonctions écrivent les strings via les helpers Contest.

```mermaid
flowchart TD
    A[Move Contest choisi] --> B[Effet ID depuis gContestMoves]
    B --> C[gContestEffectFuncs[effect] ]
    C --> D[Modifier appeal / jam / état]
    D --> E{Adversaire touché ?}
    E -->|oui| F[Immune / resistant / condition]
    F --> G[Jam / nervous / attention]
    E -->|non| H[Message aucun effet]
```

## 4. Défauts, bugs & risques techniques
- **Indices move sans borne dans `AreMovesContestCombo`.** Les paramètres `lastMove`/`nextMove` servent directement à indexer `gContestMoves[]`; aucune validation contre `MOVES_COUNT`. `src/contest_effect.c:60-79`, symbole `AreMovesContestCombo`.
- **Accès move/currMove sans borne dans les handlers.** Plusieurs handlers indexent `gContestMoves[eContestantStatus[i].currMove]` ou `[move]` après des données link/script; une valeur corrompue peut lire hors du tableau. Exemples: `src/contest_effect.c:315-351,646-715,964-980`.
- **Jam queue parcourue sans borne locale.** `WasAtLeastOneOpponentJammed` parcourt `jamQueue[i]` jusqu’à `CONTESTANT_NONE` sans vérifier la capacité du tableau. `src/contest_effect.c:1008-1046`, symbole `WasAtLeastOneOpponentJammed`.
- **Boucles figées sur 4 contestants.** Plusieurs handlers utilisent `for (i = 0; i < 4; i++)` au lieu de `CONTESTANT_COUNT`, même si les structures sont définies pour 4; un changement futur de constante devient dangereux. Exemples: `src/contest_effect.c:247-274,277-304,390-471`.

## 5. Oublis & parties incomplètes
- `ContestEffect_MakeScramblingTurnOrderEasier` est explicitement dummied/no-op. `src/contest_effect.c:838-841`.
- Certains effets dupliquent des mécanismes similaires (`StartleFrontMon`/`StartlePrevMons`, plusieurs startles par catégorie) dans une grande table de callbacks; aucune garde centrale ne vérifie la couverture exacte des 48 IDs.

## 6. Code bizarre / à revoir
- `gContestEffectFuncs` est une table de pointeurs définie dans `src/data/contest_moves.h` mais appelée depuis `contest.c`; l’indice dépend de la continuité numérique des constantes effects. `src/data/contest_moves.h:3198-3248`, appel dans `src/contest.c:4503-4507`.
- Plusieurs effets utilisent des boucles imbriquées, queues et `CONTESTANT_NONE` comme sentinelle, rendant les terminators dépendants du remplissage correct des tableaux. `src/contest_effect.c:136-304,390-471,1008-1046`.
