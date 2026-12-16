# `src/data/pokemon/egg_moves.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/egg_moves.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Non — table historique Egg Moves conservée telle quelle; aucune expansion moderne locale visible dans les cinq derniers commits du chemin.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier stocke les attaques héritables par espèce pour le système de pension. Chaque bloc commence par un marqueur `SPECIES_* + 20000`, suivi des `MOVE_*` compatibles. Une sentinelle finale termine la table.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/pokemon.c:2654` via le regroupement des données Pokémon; `GetEggMoves()` dans `src/daycare.c:601-629` recherche l’espèce puis copie jusqu’à 10 mouvements.
- **Structures & état global :** `gEggMoves[]` est un tableau `u16` compact; `EGG_MOVES_SPECIES_OFFSET=20000` distingue les marqueurs d’espèces des IDs d’attaques, `EGG_MOVES_TERMINATOR=0xFFFF` termine la table.
- **Fonctions clés :** macro `egg_moves(species, moves...)`; `GetEggMoves()` recherche le marqueur puis copie les attaques tant que la valeur reste sous 20000 ou jusqu’à `EGG_MOVES_ARRAY_COUNT`.
- **Interactions avec le reste du dépôt :** consommé par `daycare.c` avec les buffers d’œufs, puis transmis à `GiveMoveToMon()`/`DeleteFirstMoveAndGiveMoveToMon()` lors de la construction du moveset héréditaire.

```mermaid
flowchart LR
    Egg[Pokémon œuf] --> Species[Species ID]
    Species --> Search[GetEggMoves]
    Search --> Table[gEggMoves]
    Table --> EggMoves[Liste <=10]
    EggMoves --> Build[BuildEggMoveset]
    Parents[Moves parents] --> Build
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/pokemon/egg_moves.h:1-1309`, symbole `gEggMoves`: la table contient 165 espèces et s’arrête à Chimecho, tandis que le fork étend `NUM_SPECIES` jusqu’à 1667 (`include/constants/species.h:1676`). Les espèces modernes ne disposent pas de données Egg Moves locales confirmées.
- Faible — `src/daycare.c:620-627`, symbole `GetEggMoves`: si un espèce est absente de la table, `eggMoveIdx` reste à 0, mais la première valeur est immédiatement supérieure à `EGG_MOVES_SPECIES_OFFSET`, donc aucun move n’est copié. Ce comportement est sûr mais implicite.

## 5. Oublis & parties incomplètes
- Moyenne — `src/data/pokemon/egg_moves.h:1-1309`, symbole `gEggMoves`: aucune couverture explicite des espèces après Chimecho n’est présente dans ce fichier.
- Faible — `src/data/pokemon/egg_moves.h:1309`, symbole `EGG_MOVES_TERMINATOR`: la sentinelle est centrale pour `GetEggMoves`, mais aucune `_Static_assert` ou vérification du compteur ne garantit que les listes ne dépassent pas 10 valeurs.

## 6. Code bizarre / à revoir
- Faible — `src/data/pokemon/egg_moves.h:3`, macro `egg_moves(species, moves...)`: les marques espèce sont encodées par une addition 20000 sans type enum dédié; lisible avec les constantes, mais dépend d’un invariant fragile avec les IDs de moves.
