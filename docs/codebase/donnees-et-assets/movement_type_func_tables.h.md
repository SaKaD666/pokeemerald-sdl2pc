# `src/data/object_events/movement_type_func_tables.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/movement_type_func_tables.h`, `include/constants/event_object_movement.h`, `src/event_object_movement.c`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — marquée modifiée dans le suivi, mais l’historique vérifié ne montre principalement que des merges/renommages historiques du dépôt `pret`; aucune modification SDL2 spécifique n’est confirmée dans ce fichier.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les machines à états par étapes des types de mouvement persistants des object events: errance, regard, croissance des baies, rotations, séquences walk, copie du joueur, déguisements, mouvements sur place et invisibilité. Il est inclus dans `src/event_object_movement.c`, qui associe aussi chaque `MOVEMENT_TYPE_*` à son callback principal.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les callbacks sont choisis dans `sMovementTypeCallbacks[]` (`src/event_object_movement.c:230-310`) puis les fonctions `movement_type_def` utilisent les tableaux locaux pour parcourir les étapes; l’ID courant est conservé via `sTypeFuncId` (`src/event_object_movement.c:70`).
- **Structures & état global :** principalement des tableaux de pointeurs de fonctions `u8 (*const [])(struct ObjectEvent *, struct Sprite *)`, avec des tableaux de directions u8 partagés par les machines de mouvement.
- **Fonctions clés :** gérant la majorité des mouvements: Wander, LookAround, BerryTree, Face*, Rotate*, WalkSequence*, CopyPlayer, in-place, buried/invisible et FollowPlayer via callbacks plus haut niveau.
- **Interactions avec le reste du dépôt :** dépend des constantes `MOVEMENT_TYPE_*`, des fonctions C dans `src/event_object_movement.c`, des actions dans `movement_action_func_tables.h`, des scripts object events et des types de copier/movement player.
- Une vérification croisée montre que les 82 constantes `MOVEMENT_TYPE_*` sont toutes présentes dans `sMovementTypeCallbacks[]` dans `src/event_object_movement.c:232-310`.

```mermaid
flowchart LR
    Object[ObjectEvent.movementType] --> Dispatch[sMovementTypeCallbacks[movementType]]
    Dispatch --> State[gMovementTypeFuncs_*]
    State --> Step[Step0..StepN]
    Step --> Action[gMovementActionFuncs / directions]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/object_events/movement_type_func_tables.h:137,147,157,167`, symboles `gDownUpAndLeftDirections`, `gDownUpAndRightDirections`, `gUpLeftAndRightDirections`, `gDownLeftAndRightDirections`: les tableaux ont 4 entrées mais répètent une direction pour produire du biais aléatoire; par exemple Sud apparaît deux fois dans les variantes Down-Up-Left/Down-Up-Right/Down-Left-Right. Ce poids semble possiblement intentionnel pour modifier les rencontres d’entraîneurs, mais aucune constante explicite ni commentaire ne confirme cette pondération.

## 5. Oublis & parties incomplètes
- Rien à signaler: toutes les constantes de mouvement sont couvertes par `sMovementTypeCallbacks[]` et les états principaux possèdent leurs tableaux de callbacks correspondants.

## 6. Code bizarre / à revoir
- Faible — `src/data/object_events/movement_type_func_tables.h:137-167`, symboles tableaux directions multi-directionnelles: les duplications produisent des probabilités non uniformes sans nom de pondération ni commentaire local. À vérifier avec la logique `TryGetTrainerEncounterDirection` dans `src/event_object_movement.c:3955-4110` avant tout refactoring.
