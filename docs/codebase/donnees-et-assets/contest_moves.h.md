# `contest_moves.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/contest_moves.h`, `include/contest_effect.h`, `include/constants/moves.h`, `include/constants/contest.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Inconnu — l’historique récent visible ne contient que des changements anciens de permissions/merge; aucune migration SDL2 locale identifiée.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier est le catalogue central des données Contest. Il associe les moves aux effets, catégories, starters et finisseurs de combo, décrit les 48 effets Contest, fournit la table booléenne des starters de combo et associe chaque effet à son handler d’exécution.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les tableaux sont inclus dans `contest_effect.c`, puis lus au choix des moves, au calcul de l’IA, aux descriptions UI et au lancement des handlers Contest. `gContestEffectFuncs` est appelé depuis `contest.c` avec l’ID d’effet du move courant.
- **Structures & état global :** `struct ContestMove` contient `effect`, `contestCategory`, `comboStarterId` et quatre `comboMoves`; `struct ContestEffect` contient `effectType`, `appeal` et `jam`. Les tables globales sont `gContestMoves[MOVES_COUNT]`, `gContestEffects[]`, `gComboStarterLookupTable[]` et `gContestEffectFuncs[]`.
- **Fonctions clés :** `gContestMoves` fournit les métadonnées de tous les moves indexés; `gContestEffects` fournit les valeurs gameplay des effets; `gComboStarterLookupTable` valide un ID de starter; `gContestEffectFuncs` dispatch vers les handlers de `contest_effect.c`.
- **Interactions avec le reste du dépôt :** utilisé par `contest.c`, `contest_ai.c`, `contest_effect.c`, `menu_specialized.c`, `move_relearner.c` et `pokemon_summary_screen.c`; les IDs viennent de `include/constants/moves.h` et les IDs effects/catégories de `include/constants/contest.h`.

```mermaid
flowchart TD
    A[Move ID] --> B[gContestMoves]
    B --> C[Effect ID]
    B --> D[Category]
    B --> E[Combo IDs]
    C --> F[gContestEffects]
    C --> G[gContestEffectFuncs]
    G --> H[Handler Contest effect]
```

## 4. Défauts, bugs & risques techniques
- **493 moves modernes sans données Contest explicites.** `MOVES_COUNT` vaut 848 dans `include/constants/moves.h:854`, tandis que `gContestMoves` ne contient que 355 entrées désignées, de `MOVE_NONE` à `MOVE_PSYCHO_BOOST` dans `src/data/contest_moves.h:1-2835`. Les IDs modernes 355–847 restent à zéro: `effect=0`, `contestCategory=0`, aucun combo. Ainsi les moves modernes sont vus par la fenêtre Contest comme l’effet « Highly Appealing »/catégorie Cool sans données de design. `src/data/contest_moves.h:1-2835`, `include/constants/moves.h:854`.
- **Effet par défaut silencieux sur les gaps.** Toute move moderne absente reçoit les valeurs zéro de `gContestMoves`, donc peut être traitée comme `CONTEST_EFFECT_HIGHLY_APPEALING` et catégorie Cool. `src/data/contest_moves.h:1-2835`, `include/constants/contest.h:100-147`.
- **Le dispatch effect est dépendant d’une continuité 0–47.** `gContestEffectFuncs[]` contient 48 pointeurs correspondant aux IDs 0–47; tout effet hors plage peut provoquer un appel hors tableau. `src/data/contest_moves.h:3198-3248`, `include/constants/contest.h:100-147`.

## 5. Oublis & parties incomplètes
- Les moves modernes ajoutés après `MOVE_PSYCHO_BOOST` n’ont aucune entrée nominative dans cette table. `src/data/contest_moves.h:2828-2835`, `include/constants/moves.h:355-847`.
- Les données des effets 0–47 sont complètes dans `gContestEffects`; aucune sentinelle explicite ne distingue les gaps modernes de moves réellement assignées à ces valeurs par défaut.

## 6. Code bizarre / à revoir
- `gContestMoves` est un tableau designator avec une plage numérique implicite `0..847`; les entrées manquantes sont remplies silencieusement par le binaire zéro au lieu d’être marquées `MOVE_NONE`/incomplètes. `src/data/contest_moves.h:1-2835`.
- `gComboStarterLookupTable` contient 63 valeurs booléennes, directement indexées par des IDs de starter sans garde locale. `src/data/contest_moves.h:3131-3196`.
