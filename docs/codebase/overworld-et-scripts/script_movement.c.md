# `script_movement.c`

## 1. Carte d'identité
- **Fichiers :** `src/script_movement.c`, `include/script_movement.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout de `ScriptMovement_ForgetObjectEvent` pour retirer un objet supprimé du suivi de mouvement, garde contre un task de mouvement absent dans `ScriptMovement_IsObjectMovementFinished`, et remplacement de `OBJECT_EVENTS_COUNT` par une capacité explicite de 16 scripts.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier relie les commandes de script au mouvement des objets de l'overworld. Il conserve jusqu'à 16 scripts de déplacement actifs, attribue un objet à chaque slot, déclenche périodiquement une action tenue par l'objet, et expose l'état terminé ou gelé aux `scrcmd` et aux scènes du terrain.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ScriptMovement_StartObjectMovementScript` est appelé par les commandes script `applymovement`/mouvements joueur, ainsi que par des scènes et puzzles. Il crée une Task prioritaire 50 pilotée par `ScriptMovement_MoveObjects`. `ScriptMovement_IsObjectMovementFinished` est interrogé par les scripts et scènes jusqu'à l'arrivée à `MOVEMENT_ACTION_STEP_END`.
- **Structures & état global :** `sMovementScripts[16]` contient les pointeurs courants dans les scripts de mouvement stockés en EWRAM. Les entrées 1 à 16 de `gTasks[taskId].data[]` portent, octet par octet, l'ID d'Object Event correspondant; `data[0]` sert de masque de 16 bits de scripts terminés.
- **Fonctions clés :** `ScriptMovement_StartObjectMovementScript` résout l'objet local/carte et l'enregistre; `ScriptMovement_IsObjectMovementFinished` teste la complétion; `ScriptMovement_UnfreezeObjectEvents` dégèle tous les objets actifs puis détruit la Task; `ScriptMovement_ForgetObjectEvent` neutralise un objet supprimé en remplaçant son ID par `0xFF`; `ScriptMovement_MoveObjects` et `ScriptMovement_TakeStep` avancent les mouvements via `ObjectEventSetHeldMovement`.
- **Interactions avec le reste du dépôt :** appelé depuis [`scrcmd.c`](scrcmd.c.md), [`event_object_lock.c`](event_object_lock.c.md), [`field_special_scene.c`](field_special_scene.c.md), [`rotating_tile_puzzle.c`](rotating_tile_puzzle.c.md), `trainer_see.c` et `match_call.c`. Il dépend directement de [`event_object_movement.c`](event_object_movement.c.md), de `task.h` et des constantes de mouvement.

```mermaid
flowchart TD
    A[Commande/script demande un mouvement] --> B[ScriptMovement_StartObjectMovementScript]
    B --> C[Résoudre localId/map vers objEventId]
    C --> D[Créer/récupérer ScriptMovement_MoveObjects]
    D --> E[Attribuer un slot sur 16]
    E --> F[ScriptMovement_MoveObjects à chaque Tick]
    F --> G[ObjectEventSetHeldMovement]
    G --> H[Attendre l'action tenue]
    H --> I[Mouvement suivant ou STEP_END]
    I --> J[Marquer le slot terminé]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte. La logique de slots est cohérente avec les 16 entrées disponibles dans `gTasks[].data` et `MOVEMENT_ACTION_STEP_END` termine explicitement les scripts sans suppression globale de la Task.

## 5. Oublis & parties incomplètes
- Aucun TODO/FIXME trouvé. Rien à signaler.

## 6. Code bizarre / à revoir
- `MOVEMENT_SCRIPT_COUNT 16` est une borne indépendante du nombre global d'Object Events (`OBJECT_EVENTS_COUNT == 64`) à `include/constants/global.h:46`; elle correspond vraisemblablement à la capacité réelle imposée par le stockage dans un champ Task, mais le lien n'est pas documenté par ailleurs. Relecture recommandée uniquement si la concurrence de mouvements scripts doit dépasser 16 objets.
