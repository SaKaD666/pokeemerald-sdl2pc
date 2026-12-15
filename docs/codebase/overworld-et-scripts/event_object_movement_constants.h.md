# `include/constants/event_object_movement.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/event_object_movement.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout de `MOVEMENT_TYPE_FOLLOW_PLAYER` à `0x51`, puis `MOVEMENT_ACTION_EXIT_POKEBALL` à `0x9E` et `MOVEMENT_ACTION_ENTER_POKEBALL` à `0x9F`, avec les animations rapides de sortie de Poké Ball.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les identifiants numériques des types de mouvement autonome, des actions scriptées, des animations, des modes de copie de mouvement et des constantes de pêche pour les événements d'objet de l'overworld. Il sert de contrat partagé entre les données de carte, les scripts, `scrcmd.c`, `script_movement.c` et les tables de callback C.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les templates de carte utilisent les `MOVEMENT_TYPE_*`; les scripts utilisent les `MOVEMENT_ACTION_*` via les bytecodes de mouvement; les sprites consultent les valeurs dans les tables `sMovementTypeCallbacks`, `gInitialMovementTypeFacingDirections` et `gMovementActionFuncs_*`.
- **Structures & état global :** aucune structure mémoire n'est déclarée ici. Les constantes pilotent les champs `movementType` des templates et `ObjectEvent`, ainsi que les callbacks de `Sprite`/ObjectEvent.
- **Fonctions clés :** aucune fonction. Les familles principales sont les types 0x00–0x51, les actions 0x00–0x9F plus les sentinelles `0xFE`/`0xFF`, les animations dérivées de `ANIM_STD_COUNT`, les constantes `COPY_MOVE_*` et les animations de canne.
- **Interactions avec le reste du dépôt :** [`event_object_movement.c`](./event_object_movement.c.md) installe les callbacks et consomme les constantes; `script_movement.c` planifie les mouvements scriptés; [`field_player_avatar.c`](./field_player_avatar.c.md) partage les orientations et mouvements du joueur; `src/data/object_events/movement_action_func_tables.h` associe les actions aux fonctions C.

```mermaid
flowchart LR
    A[Template carte / script] --> B[MOVEMENT_TYPE_* ou MOVEMENT_ACTION_*]
    B --> C[event_object_movement.c]
    C --> D[sMovementTypeCallbacks]
    C --> E[gMovementActionFuncs_*]
    D --> F[Machines mouvement ObjectEvent]
    E --> F
```

## 4. Défauts, bugs & risques techniques
- **Faible — ajout du type follower hors ordre du compteur historique** (`include/constants/event_object_movement.h:82-85,281`, `src/event_object_movement.c:292,316,355,422`) : `MOVEMENT_TYPE_FOLLOW_PLAYER` vaut `0x51` mais a été ajouté après `NUM_MOVEMENT_TYPES` dans l'ordre original; les trois tables modernes le référencent explicitement. La séparation est cohérente après mise à jour de `NUM_MOVEMENT_TYPES` à `0x52`, mais toute nouvelle insertion dans l'intervalle 0x00–0x51 devra préserver les ordinals binaires des cartes.

## 5. Oublis & parties incomplètes
- Aucun défaut incomplet confirmé dans les noms; les animations `ANIM_EXIT_POKEBALL_FAST_*` sont reliées à `MOVEMENT_ACTION_EXIT_POKEBALL` dans les tables du fork.

## 6. Code bizarre / à revoir
- **Faible — `ANIM_RUN_*` et `ANIM_EXIT_POKEBALL_FAST_*` utilisent les mêmes offsets** (`include/constants/event_object_movement.h:271-279`) : les deux familles commencent toutes deux à `ANIM_STD_COUNT + 0`; elles représentent donc des jeux d'animation différents suivant le contexte, pas des valeurs globalement uniques.
- Le catalogue mélange types, actions, sentinelles et plusieurs familles d'animations dans un seul fichier. Les actions `0x9E/0x9F` sont placées après les limites principales `0xFE/0xFF` commentées plus haut dans le fichier, mais restent des ordinals actifs placés avant les groupes d'animations.
