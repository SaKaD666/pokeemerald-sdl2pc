# `level_up_learnset_pointers.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/level_up_learnset_pointers.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — commit `23da91b33` étend explicitement la table jusqu'à 1667 espèces; les formes et espèces modernes sont ajoutées, mais pour la plupart reliées à la liste de Bulbizarre.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier est le tableau de dispatch central des attaques apprises par niveau. Il associe chaque ID `SPECIES_*` à une liste `const u16` encodée par `(niveau << 9) | MOVE_*`. `src/pokemon.c` inclut ce fichier avec les données détaillées puis lit `gLevelUpLearnsets[species]` pour apprendre, réapprendre, mémoriser les attaques initiales ou proposer les attaques du menu.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** la table est lue par `GiveBoxMonInitialMoveset`, `MonTryLearningNewMove`, `GetRelearnMovesFromLevelUpMoves`, `GetLevelUpMovesBySpecies` et les fonctions de réapprentissage de `src/pokemon.c:4254-4295,7628-7706`. Elle est aussi utilisée par `src/apprentice.c:346,470`.
- **Structures & état global :** `gLevelUpLearnsets[NUM_SPECIES]` est un tableau de pointeurs `const u16 *const`; `NUM_SPECIES` vaut `SPECIES_EGG` dans `include/constants/species.h:1676`. Les listes viennent de `src/data/pokemon/level_up_learnsets.h`, inclus juste avant les pointeurs dans `src/pokemon.c:2656-2658`.
- **Fonctions clés :** aucune fonction n'est définie dans le fichier. Chaque initialiseur désigné associe un ID d'espèce à une liste. L'encodage des attaques dépend de `LEVEL_UP_MOVE(lvl, move)` et du sentinelle `LEVEL_UP_END` définis dans `src/data/pokemon/level_up_learnsets.h:1-3`.
- **Interactions avec le reste du dépôt :** les consommateurs sont `src/pokemon.c`, `src/apprentice.c` et tout appel indirect via l'API `GetSpeciesLevelUpLearnset`; les dépendances aval sont les listes détaillées, `include/constants/species.h`, `include/constants/moves.h` et les fonctions de données Pokémon.

```mermaid
flowchart LR
  Species[include/constants/species.h] --> PointerTable[gLevelUpLearnsets]
  Learnsets[src/data/pokemon/level_up_learnsets.h] -->|pointeurs statiques| PointerTable
  PointerTable --> Pokemon[src/pokemon.c]
  PointerTable --> Apprentice[src/apprentice.c]
```

## 4. Défauts, bugs & risques techniques
- Critique — `gLevelUpLearnsets` contient 1667 entrées mais 1257 utilisent `sBulbasaurLevelUpLearnset`, y compris toutes les espèces modernes à partir de `SPECIES_TURTWIG` à `src/data/pokemon/level_up_learnset_pointers.h:415`, jusqu'à `SPECIES_CUSTOM_END` à `src/data/pokemon/level_up_learnset_pointers.h:1669`. Ces Pokémon héritent donc du tableau d'apprentissage de Bulbizarre au lieu d'avoir leurs attaques propres; les fonctions `GiveBoxMonInitialMoveset`, `MonTryLearningNewMove` et `GetRelearnMovesFromLevelUpMoves` lisent directement ce pointeur dans `src/pokemon.c:4254-4295,7628-7706`.
- Les formes historiques entre les entrées 411 et 414 utilisent aussi le fallback Bulbizarre, par exemple `SPECIES_DEOXYS_ATTACK/DEFENSE/SPEED` à `src/data/pokemon/level_up_learnset_pointers.h:1110-1112`; si elles ont des listes différentes, elles sont actuellement remplacées par celle de Bulbizarre.

## 5. Oublis & parties incomplètes
- Critique — aucune liste moderne propre n'est associée aux espèces depuis `SPECIES_TURTWIG` dans la table. Les pointeurs restent en place jusqu'à la limite `NUM_SPECIES`, mais les données réelles restent celles de Bulbizarre.
- Faible — les formes particulières ont souvent la même liste par défaut même lorsqu'elles devraient partager celle de leur forme de base; il n'existe pas de garde ou de nommage central pour distinguer les placeholders des vraies listes.

## 6. Code bizarre / à revoir
- Faible — 1257 répétitions littérales de `sBulbasaurLevelUpLearnset` rendent visible qu'une grande partie du bloc fork est une initialisation provisoire. Cette répétition masque les erreurs d'espèce ou de forme et empêche une simple vérification locale entre pointeur nominal et constante de l'espèce.
- Faible — la table utilise `SPECIES_NONE` comme première entrée, avec une liste Bulbizarre, alors que l'espèce nulle ne devrait normalement pas apprendre des attaques; `src/data/pokemon/level_up_learnset_pointers.h:3` dépend du comportement appelant qui doit éviter `SPECIES_NONE`.
