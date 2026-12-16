# `contest_opponents.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/contest_opponents.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Modifié (fork) — les commits récents visibles concernent surtout les constantes/structures historiques; aucune modification fonctionnelle SDL2 identifiable dans les cinq derniers commits.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier contient les données statiques des adversaires AI des Contests: 96 participants organisés par rank, espèces/Pokémon, noms, modèle graphique, flags AI, pools de catégories, moves, statistiques individuelles de condition/catégorie, sheen, personnalité et OT ID. Il contient aussi les gagnants par défaut des halls/museum et les filtres post-game.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetContestants` parcourt `ARRAY_COUNT(gContestOpponents)`, filtre par rank puis catégorie/postgame et tire trois adversaires aléatoires. `SetLinkAIContestants` fait la même sélection pour remplir les slots IA d’une liaison, sans dépasser quatre contestants.
- **Structures & état global :** les adversaires utilisent `struct ContestPokemon`; les gagnants utilisent `struct ContestWinner`; `gPostgameContestOpponentFilter` applique `CONTEST_FILTER_NONE`, `CONTEST_FILTER_ONLY_POSTGAME` ou une valeur réservée aux entrants normaux. Les names AI sont indexés par `CONTEST_OPPONENT_*`.
- **Fonctions clés :** `gContestOpponents` fournit les participants; `gDefaultContestWinners` fournit les tableaux gagnants par défaut; `gPostgameContestOpponentFilter` décide de l’ouverture postgame; les macros `CONTEST_AI_SET_*` combinent `CONTEST_AI_COMMON` et des flags dummy/unused.
- **Interactions avec le reste du dépôt :** consommé par `SetContestants` et `SetLinkAIContestants` dans `src/contest.c`, dépend des ranks/categories dans `include/constants/contest.h`, des espèces/moves dans leurs constantes globales et des structures `ContestPokemon/ContestWinner` dans `include/contest.h`/`global.h`.

```mermaid
flowchart TD
    A[SetContestants / SetLinkAIContestants] --> B[Filtrer rank]
    B --> C[Filtrer postgame]
    C --> D[Filtrer catégorie Cool/Beauty/Cute/Smart/Tough]
    D --> E[Tirer trois adversaires sans répétition]
    E --> F[Copier ContestPokemon dans gContestMons]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Rien à signaler: les quatre ranks contiennent chacun 24 entrants; les 96 entrées possèdent un filtre postgame correspondant dans `gPostgameContestOpponentFilter`.
- `[À VÉRIFIER : raison précise]` Les flags AI combinent plusieurs scripts marqués dummy dans le commentaire historique; sans exécution comparative des scripts, l’effet exact des combinaisons reste difficile à confirmer, `src/data/contest_opponents.h:106-139`.

## 6. Code bizarre / à revoir
- Les sets AI sont 33 combinaisons nommées comme `CONTEST_AI_SET_1` à `CONTEST_AI_SET_21`, avec des répétitions et plusieurs flags dummy hérités; cette structure rend les profils difficiles à comparer, `src/data/contest_opponents.h:106-139`.
