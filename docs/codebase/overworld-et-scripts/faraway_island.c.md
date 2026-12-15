# `faraway_island.c`

## 1. Carte d'identité
- **Fichiers :** `include/faraway_island.h`, `src/faraway_island.c`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui — mis au format `MAP_FARAWAY_ISLAND_INTERIOR` lors de la fusion Porymap 6; le comportement central reste issu de pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module implémente le mini-jeu de cache-cache de Mew dans l'intérieur de Faraway Island : visibilité périodique, déplacement furtif dans les hautes herbes, évitement du joueur et des rochers, compteur de pas, apparition au-dessus de l'herbe, et destruction de l'effet visuel après la découverte.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `UpdateFarawayIslandStepCounter` est appelé après chaque déplacement utile du joueur depuis `src/field_control_avatar.c:597-600`. `GetMewMoveDirection` est demandé par `MovementAction_WalkNormal` via `src/event_object_movement.c:4771-4777` pour remplacer la direction normale de l'objet Mew. Les scripts exécutent `SetMewAboveGrass` et `DestroyMewEmergingGrassSprite` comme specials.
- **Structures & état global :** `sFarawayIslandRockCoords` fixe quatre rochers; `sMewDirectionCandidates[4]` contient les directions candidates; `sPlayerToMewDeltaX/Y` stockent le déplacement relatif joueur/Mew; `sGrassSpriteId` est stocké en `EWRAM_DATA`.
- **Fonctions clés :** `GetMewMoveDirection` calcule la prochaine fuite selon visibilité, trap, distance et herbe accessible; `CanMewMoveToCoords` vérifie l'herbe et interdit la case du joueur; `GetValidMewMoveDirection` choisit une direction aléatoire parmi les cases valides; `UpdateFarawayIslandStepCounter` incrémente la variable de pas limitée à 9999; `ObjectEventIsFarawayIslandMew` et `IsMewPlayingHideAndSeek` servent respectivement au dispatch mouvement/effets et aux scripts; `SetMewAboveGrass`/`DestroyMewEmergingGrassSprite` gèrent l'émergence visuelle.
- **Interactions avec le reste du dépôt :** Map scripts `data/maps/FarawayIsland_Interior/scripts.inc`, déplacement objets `src/event_object_movement.c`, terrain `src/field_control_avatar.c`, coupe de hautes herbes `src/fldeff_cut.c`, palettes/sprites/effects dans `src/sprite.c`, `src/field_weather.c`, et template d'effet `gFieldEffectObjectTemplatePointers`.

```mermaid
graph TD
    A[Pas du joueur] --> B[UpdateFarawayIslandStepCounter]
    A --> C[MovementAction Mew]
    C --> D[GetMewMoveDirection]
    D --> E{Herbe valide?}
    E -->|oui| F[Direction candidate]
    E -->|non| G[Escalade de fallback]
    F --> H[Mouvement ObjectEvent]
    H --> I[ShouldMewShakeGrass]
    J[Script interaction Mew] --> K[SetMewAboveGrass]
    K --> L[Sprite herbe émergente]
    J --> M[DestroyMewEmergingGrassSprite]
```

## 4. Défauts, bugs & risques techniques
- Risque confirmé lors d'un échec d'allocation sprite : `sGrassSpriteId` commence à `0` dans `src/faraway_island.c:25`, puis `CreateSpriteAtEnd` peut retourner `MAX_SPRITES` dans `src/faraway_island.c:392-404`. `DestroyMewEmergingGrassSprite` compare ensuite seulement `sGrassSpriteId != MAX_SPRITES` dans `src/faraway_island.c:411-414`; dans ce cas il tente `DestroySprite(&gSprites[0])` sans avoir créé de sprite. Ce chemin peut détruire ou modifier un sprite valide non associé à Mew.
- `GetMewObjectEventId` dans `src/faraway_island.c:37-42` ignore son booléen de succès. Si l'objet Mew est absent, la valeur écrite est normalement `OBJECT_EVENTS_COUNT`; les appels suivants peuvent indexer `gObjectEvents[OBJECT_EVENTS_COUNT]` dans `GetMewMoveDirection`, `GetValidMewMoveDirection` et `SetMewAboveGrass`. Le prédicat appelant n'est pas une garde suffisante pour tous les chemins, notamment specials ou scripts hors map.
- `TryGetObjectEventIdByLocalIdAndMap` retourne le booléen inverse de son nom dans `src/event_object_movement.c:1270-1277`, mais `GetMewObjectEventId` ne l'utilise pas directement; cela augmente le risque si ce retour est utilisé pour corriger la récupération ultérieure.

## 5. Oublis & parties incomplètes
- `ShouldMewShakeGrass` reçoit `objectEvent` mais ne l'utilise pas (`src/faraway_island.c:361-368`). Cela n'est pas une incompletude fonctionnelle puisque l'effet dépend uniquement du compteur, mais l'API est redondante.
- Le header ne déclare pas `SetMewAboveGrass` ni `DestroyMewEmergingGrassSprite`, pourtant ces fonctions sont enregistrées comme specials via `data/specials.inc:520-527` et utilisées par les scripts; le lien fonctionne par le tableau de fonctions du moteur, mais les déclarations directes sont absentes.

## 6. Code bizarre / à revoir
- `GetMewMoveDirection` calcule explicitement plusieurs branches très proches dans `src/faraway_island.c:46-213`, avec des contrôles dupliqués pour rochers, axes et directions. Elle repose beaucoup sur la variable globale de candidates plutôt que sur une structure locale de choix.
- `UpdateFarawayIslandStepCounter` utilise `9999` comme limite magique dans `src/faraway_island.c:321-331` alors que les autres chemins de visibilité utilisent modulo 8/9/4.
- `ShouldMewShakeGrass` traite `0xFFFF` comme sentinelle de découverte dans `src/faraway_island.c:363-365`, définie plus haut par `SetMewAboveGrass` avec `VarSet(..., 0xFFFF)` dans `src/faraway_island.c:386-390`; il n'y a pas de constante nommée pour cet état.
