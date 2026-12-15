# `rotating_tile_puzzle.c`

## 1. Carte d'identité
- **Fichiers :** `src/rotating_tile_puzzle.c`, `include/rotating_tile_puzzle.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non — aucune modification ciblée du fork n'a été identifiée dans les cinq derniers historiques du fichier.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère les puzzles rotatifs à flèches du gymnase de Mossdeep et de la Trick House. Il détecte les objets placés sur les métatuiles colorées, les déplace selon leur flèche, mémorise lesquels ont bougé puis les fait tourner de direction sur la tuile suivante.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les commandes script `initrotatingtilepuzzle`, `moverotatingtileobjects`, `turnrotatingtileobjects` et `freerotatingtilepuzzle` sont raccordées dans `src/scrcmd.c:2227-2251`. L'état est créé lors de l'initialisation puis détruit à la sortie du puzzle.
- **Structures & état global :** `sRotatingTilePuzzle` est un pointeur EWRAM vers une allocation contenant jusqu'à 64 objets (`OBJECT_EVENTS_COUNT`), leurs IDs de template et leur numéro de tuile précédent, ainsi que `isTrickHouse` et `numObjects`.
- **Fonctions clés :** `InitRotatingTilePuzzle` alloue/choisit le mode; `MoveRotatingTileObjects` parcourt les templates, calcule la tuile depuis les coordonnées et lance les mouvements scriptés; `TurnRotatingTileObjects` compare la tuile précédente à la tuile courante et tourne le visage; `FreeRotatingTilePuzzle` libère l'état et dégèle le joueur.
- **Interactions avec le reste du dépôt :** Consomme `event_object_movement.c`, `script_movement.c`, `fieldmap.c` et les constantes de métatuiles. Il est déclenché exclusivement par les commandes script de `src/scrcmd.c`.

```mermaid
flowchart LR
  A[Command init] --> B[Alloc state]
  B --> C[Move: parcourt templates]
  C --> D[Détecte flèche + couleur]
  D --> E[Script movement objet]
  E --> F[Turn: calcule nouvelle direction]
  F --> G[Free: dégèle + libère]
```

## 4. Défauts, bugs & risques techniques
- **Risque moyen confirmé — allocations non vérifiées :** `InitRotatingTilePuzzle` écrit `sRotatingTilePuzzle->isTrickHouse` dans `src/rotating_tile_puzzle.c:89-95` sans vérifier que `AllocZeroed` a réussi. Une allocation échouée entraîne une déréférence NULL dans cette fonction puis dans `MoveRotatingTileObjects`.
- **Risque moyen confirmé — dépassement de `objects[]` possible :** `SaveRotatingTileObject` écrit à `numObjects` sans borne dans `src/rotating_tile_puzzle.c:252-258`. Si le même puzzle est réactivé sans Free, ou si plus de 64 objets gagnent des mouvements entre deux tours, `numObjects` peut dépasser `OBJECT_EVENTS_COUNT` (64) et écrire hors tableau.
- **Risque faible confirmé — réinitialisation incomplète :** `InitRotatingTilePuzzle` ne remet pas `numObjects` à zéro ni ne vide `objects[]` si l'allocation existait déjà dans `src/rotating_tile_puzzle.c:89-95`. Une réinitialisation d'un puzzle peut reprendre une ancienne liste d'objets.

## 5. Oublis & parties incomplètes
- Rien à signaler comme stub: `TurnUnsavedRotatingTileObject` est explicitement inactive en jeu mais reste une implémentation complète conservée pour compatibilité/hypothèse historique.

## 6. Code bizarre / à revoir
- Une soustraction de `u16` stockée dans `metatile - puzzleTileStart` puis castée en `u8` est utilisée pour détecter les métatuiles hors section dans `src/rotating_tile_puzzle.c:112-130`; le commentaire du fichier reconnaît lui-même que cela peut dépendre d'une conversion négative historique.
- `FreeRotatingTilePuzzle` retrouve le joueur avec `LOCALID_PLAYER, 0, 0` au lieu des coordonnées actuelles de carte dans `src/rotating_tile_puzzle.c:97-105`; les puzzles connus semblent être sur carte `(0,0)`, mais aucune preuve documentaire locale ne confirme que toutes les cartes futures respecteront cette hypothèse.
