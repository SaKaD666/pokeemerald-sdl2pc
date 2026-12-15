# `event_object_movement.c`

## 1. Carte d'identité
- **Fichiers :** `src/event_object_movement.c`, `include/event_object_movement.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — spawn/elimination étendus pour les écrans larges 16:9, objets connectés aux cartes voisines, résolution graphique des rivaux selon genre/carte, followers Pokémon et correctifs de palettes météo/reflets. Voir les ajouts autour de `src/event_object_movement.c:1505-1905` et les followers à `2238-2259,2277-2430`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier est le noyau des entités visibles de l'overworld. Il crée/supprime les Object Events, assigne leurs graphiques/palettes, traite les mouvements scripts et les types de déplacement autonomes, calcule collisions et élévations, joue les sauts et animations, gère les effets de terrain/reflets, le gel/dégel, la caméra liée, les objets virtuels, les followers et les objets décoratifs animés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les sprites des Object Events utilisent les callbacks `sMovementTypeCallbacks`/`gMovementActionFuncs_*`; `TrySpawnObjectEvents` et `UpdateObjectEventsForCameraUpdate` sont appelés lors des chargements et déplacements de carte. Les scripts sollicitent `TrySpawnObjectEvent`, `SetObjectEventDirection`, `ObjectEventSetHeldMovement` et les helpers de verrouillage. Les followers utilisent `UpdateFollowingPokemon`/`RemoveFollowingPokemon`.
- **Structures & état global :** `gObjectEvents[OBJECT_EVENTS_COUNT]` contient l'ID local/carte, coordonnées, élévation, mouvement, trainer range, flags d'effets et sprite lié. Chaque sprite conserve l'ID d'objet et les indices d'état dans ses champs `data[]`. Des tableaux statiques de callback décrivent les mouvements; `sLockedAnimObjectEvents` mémorise les animations verrouillées; les buffers dynamiques limitent temporairement les followers/palettes.
- **Fonctions clés :** `ResetObjectEvents`, `TrySpawnObjectEvents`, `TrySpawnObjectEventTemplate` et `RemoveObjectEventsOutsideView` gèrent le cycle de vie/spawn. `UpdateObjectEventCurrentMovement`/`UpdateObjectEventSpriteAnimPause` exécutent les machines à états. `GetCollisionAtCoords` combine bordures, métatuiles, élévation et collisions objets. `ObjectEventSetHeldMovement`/`ObjectEventExecSingleMovementAction` appliquent les ordres scripts. Les fonctions `MovementType_*` et `MovementAction_*` implémentent les comportements; `UpdateFollowingPokemon` relie un Pokémon suivi; les fonctions de gel/dégel et locked anim contrôlent les animations temporaires.
- **Interactions avec le reste du dépôt :** utilisé massivement par `field_player_avatar.c`, `field_control_avatar.c`, `event_object_lock.c`, `script_movement.c`, `scrcmd.c`, `field_camera.c`, `fieldmap.c`, `field_effect.c`, `field_weather.c`, `overworld.c`, `day_night.c`, `secret_base.c` et les systèmes follower/trainer. Les templates viennent de `gMapHeader.events` et les graphiques/palettes de `include/event_object_movement.h` et `data/object_events/*`.

```mermaid
flowchart TD
    A[Map load or camera update] --> B[TrySpawnObjectEvents]
    B --> C[Resolve graphics / connected objects]
    C --> D[TrySetupObjectEventSprite]
    D --> E[Active gObjectEvents + Sprite]
    E --> F[Sprite movement callback]
    F --> G[Collision / elevation / objects]
    F --> H[Ground and reflection effects]
    G --> I[Update coordinates / stop / jump]
    J[Script held movement] --> F
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — allocation `sLockedAnimObjectEvents` non vérifiée** (`src/event_object_movement.c:9585-9605`) : `MovementAction_LockAnim_Step0` appelle `AllocZeroed(sizeof(struct LockedAnimObjectEvents))` puis écrit directement `sLockedAnimObjectEvents->localIds[0]` et `count` sans vérifier `NULL`. Un échec d'allocation héape déclenche donc une déréférence nulle.
- **Faible — palette follower reflétée copiée avec stack locale** (`src/event_object_movement.c:2238-2259`) : `LoadFollowerPalette` remplace désormais le buffer global par `u16 pal[16]`, ce qui évite la dépendance au tampon générique. La palette est vérifiée `palData != NULL`, mais l'ID d'espèce n'est pas borné avant les tables `gMonPaletteTable`/`gMonShinyPaletteTable`; les appelants followers utilisent normalement des espèces valides.
- **Faible — callback mouvement potentiellement non borné** (`src/event_object_movement.c:1549-1561`) : `MakeSpriteTemplateFromObjectEventTemplate` indexe `sMovementTypeCallbacks[objectEventTemplate->movementType]`. Un template malformé ou une sauvegarde/carte corrompue peut fournir un type hors table et sélectionner un callback invalide.

## 5. Oublis & parties incomplètes
- Plusieurs fonctions sont marquées `UNUSED` ou servent uniquement à des chemins résiduels (filtres palettes, caméra, coordination virtual objects, etc.). Elles ne sont pas des stubs actifs, mais augmentent fortement la surface à maintenir.
- Aucun TODO/FIXME central n'a été trouvé dans le fichier, mais les nombreux branches `BUGFIX` conservées font varier certains effets caméra et sol selon `include/config.h`.

## 6. Code bizarre / à revoir
- **Faible — immense fichier de 9751 lignes** : mouvements, collisions, spawn, palettes, followers, réflexion et objets virtuels sont regroupés dans une seule unité; une erreur locale peut impacter toute la carte.
- **Faible — branches historiques `BUGFIX` autour des effets caméra/sol** (`src/event_object_movement.c:8848-8891`) : les chemins anciens peuvent déclencher des effets autour de l'objet caméra même quand les gardes modernes les excluent.
