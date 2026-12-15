# `rotating_gate.c`

## 1. Carte d'identité
- **Fichiers :** `src/rotating_gate.c`, `include/rotating_gate.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`a735b6e58` : suppression de `RotatingGate_DestroyGatesOutsideViewport` et du culling caméra dans `RotatingGate_CreateMissingGates`, ajout de la garde `GetSpriteTileStartByTag(template.tileTag) == 0xFFFF` à la ligne 732)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère la logique, les collisions et le rendu affine des portails rotatifs (Arène de Cimetronelle et Maison des Pièges 6). Il stocke l'orientation de chaque portail dans les variables temporaires de carte (`VAR_TEMP_0`..), vérifie si un bras bloque le passage ou peut pivoter selon les collisions de la carte, et anime la rotation des sprites.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `RotatingGate_InitPuzzle()` (`src/rotating_gate.c:897`) est appelée par script (`special RotatingGate_InitPuzzle`) pour réinitialiser les orientations.
  - `RotatingGate_InitPuzzleAndGraphics()` (`src/rotating_gate.c:914`) est appelée par `src/overworld.c:2370` et par script (`special`) pour charger les `SpriteSheet` et créer les sprites.
  - `RotatingGatePuzzleCameraUpdate(deltaX, deltaY)` (`src/rotating_gate.c:906`) est appelée par `src/field_camera.c:805` lors du défilement de la caméra.
  - `CheckForRotatingGatePuzzleCollision()` et `CheckForRotatingGatePuzzleCollisionWithoutAnimation()` (`src/rotating_gate.c:924, 962`) sont appelées par `src/field_player_avatar.c:712, 725` lors des déplacements du joueur.
- **Structures & état global :**
  - `struct RotatingGatePuzzle` (`src/rotating_gate.c:182`) : position `(x, y)` et forme (`GATE_SHAPE_L1..T4`), configurée dans `sRotatingGate_FortreePuzzleConfig` et `sRotatingGate_TrickHousePuzzleConfig`.
  - `STATIC_ASSERT(MAX_GATES <= (2 * NUM_TEMP_VARS))` (`src/rotating_gate.c:226`) : garantit que toutes les orientations tiennent dans les `VAR_TEMP_*` (2 bits par portail).
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/overworld.c:2370`, `src/field_camera.c:805`, `src/field_player_avatar.c:712, 725`, et les scripts de `FortreeCity_Gym` / `Route110_TrickHousePuzzle6`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Duplication de logique :** `CheckForRotatingGatePuzzleCollision()` (`src/rotating_gate.c:924-960`) et `CheckForRotatingGatePuzzleCollisionWithoutAnimation()` (`src/rotating_gate.c:962-995`) dupliquent intégralement la boucle de détection de collision, ne différant que par le déclenchement de l'animation/rotation.
