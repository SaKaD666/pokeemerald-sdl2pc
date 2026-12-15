# `field_player_avatar.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_player_avatar.c`, `include/field_player_avatar.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — intégration des mouvements de terrain QoL pour Force, prise en charge de l'option Autorun, adaptation à la structure `ObjectEvent.extra` pour le mouvement copiable du joueur et gardes contre les identifiants de sprite invalides lors des effets Surf/warp arrow.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce module est le contrôleur du joueur dans l'overworld. Il maintient son avatar et ses états de déplacement, transforme les directions en animations de marche/vélo/surf, gère les mouvements forcés par les métatuiles, vérifie les collisions et coordonne les transitions d'apparence. Il héberge également les séquences temporisées de Force, des tapis de base secrète, de l'arrêt du Surf et de la pêche.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `DoCB1_Overworld` appelle `PlayerStep` quand les contrôles ne sont pas verrouillés (`src/overworld.c:1591-1600`). `PlayerStep` met à jour la flèche de warp, permet les animations prioritaires, applique les transitions de l'avatar, tente le mouvement forcé, puis traite les touches par le chemin à pied ou à vélo. `MovementType_Player` est le callback de mouvement de l'objet joueur. `InitPlayerAvatar` est appelé lors du retour/chargement de carte (`src/overworld.c:2359`); des modules de terrain appellent les helpers d'animation, de coordonnées, de collision et de changement d'état.
- **Structures & état global :** `gObjectEvents[OBJECT_EVENTS_COUNT]` et `gPlayerAvatar` sont définis en `EWRAM_DATA` dans ce fichier et déclarés dans `include/global.fieldmap.h`. `PlayerAvatar` regroupe drapeaux, transitions, état de course, sprite/objet associés, genre, état vélo et historiques de touches vélo (`include/global.fieldmap.h:363-382`). `sSpinStartFacingDir` est un état statique `EWRAM_DATA`; la plupart des tâches temporaires utilisent `gTasks[].data[]`.
- **Fonctions clés :**
  - `PlayerStep`, `MovePlayerNotOnBike`, `PlayerNotOnBikeMoving` et les fonctions `MovePlayerOnBike` gèrent l'entrée, les modes de locomotion et les animations.
  - `TryDoMetatileBehaviorForcedMovement`, `GetForcedMovementByMetatileBehavior` et la table `sForcedMovementFuncs` transforment glace, courants, pentes, tapis et autres comportements en déplacements forcés.
  - `CheckForObjectEventCollision`, `CheckForObjectEventStaticCollision`, `CanStopSurfing`, `ShouldJumpLedge` et `TryPushBoulder` relient collisions de carte, rebords, rochers, portails rotatifs et vélo acrobatique.
  - `SetPlayerAvatarTransitionFlags`, `DoPlayerAvatarTransition`, `SetPlayerAvatarStateMask` et les fonctions `PlayerAvatarTransition_*` synchronisent les apparences/drapeaux pour marche, vélos et Surf/plongée.
  - `InitPlayerAvatar`, `PlayerGetDestCoords`, `GetPlayerFacingDirection`, `GetPlayerMovementDirection` et `PlayerGetElevation` sont les accès partagés à l'avatar et ses coordonnées.
  - `Task_PushBoulder`, les tâches `PlayerAvatar_SecretBaseMat*`, `Task_StopSurfing*` et `Task_Fishing` pilotent des animations multi-frames en verrouillant les commandes du joueur.
- **Interactions avec le reste du dépôt :** [`overworld.c`](./overworld.c.md) initialise l'avatar et transmet son entrée; [`field_control_avatar.c`](./field_control_avatar.c.md) traite les interactions et les pas; [`rotating_gate.c`](../moteur-coeur/rotating_gate.c.md) fournit les collisions des portails rotatifs; [`qol_field_moves.c`](../moteur-coeur/qol_field_moves.c.md) fournit les vérifications de Force; `src/event_object_movement.c`, `src/bike.c`, `src/field_camera.c`, `src/field_effect.c`, `src/field_tasks.c` et `src/item_use.c` assurent respectivement les primitives de mouvement, comportements vélo, caméra, effets, tâches de terrain et démarrage de la pêche.

```mermaid
flowchart TD
    A[DoCB1_Overworld] -->|contrôles libres| B[PlayerStep]
    B --> C[Transitions de l'avatar]
    C --> D{Mouvement forcé ?}
    D -- oui --> E[Collision et déplacement forcé]
    D -- non --> F[Entrée à pied ou vélo]
    F --> G[Collision]
    G -->|libre| H[Animation de déplacement]
    G -->|spéciale| I[Surf / rebord / rocher / portail]
    H --> J[État de mouvement de l'objet joueur]
    E --> J
```

## 4. Défauts, bugs & risques techniques

- **Faible — `PlayerNotOnBikeMoving`** (`src/field_player_avatar.c:635-650`) : dans la branche compilée lorsque `BUGFIX` n'est pas défini, `COLLISION_ROTATING_GATE` est exclue de l'appel à `PlayerNotOnBikeCollide`. Quand un portail rotatif bloque le passage, le joueur n'obtient donc ni animation de choc/arrêt normal ni mise à jour de direction; le commentaire du code décrit ces deux symptômes. `BUGFIX` est commenté dans `include/config.h:48`, et ce chemin non corrigé est donc celui de la configuration par défaut.

## 5. Oublis & parties incomplètes

- `PlayerAvatarTransition_Dummy` (`src/field_player_avatar.c:850-852`) est vide et assigné aux états pêche/arrosage (`src/field_player_avatar.c:223-224`). Ces états ont leurs setters directs (`SetPlayerAvatarFishing`, `SetPlayerAvatarWatering`); le callback vide ne laisse pas de fonctionnalité manquante identifiée.

## 6. Code bizarre / à revoir

- **Faible — `sArrowWarpMetatileBehaviorChecks2`** (`src/field_player_avatar.c:295-301`) : duplique intégralement `sArrowWarpMetatileBehaviorChecks` (`src/field_player_avatar.c:227-233`); les deux tables associent les quatre directions aux mêmes prédicats de métatuile.
