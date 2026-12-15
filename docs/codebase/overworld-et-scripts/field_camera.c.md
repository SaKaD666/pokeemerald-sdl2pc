# `field_camera.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_camera.c`, `include/field_camera.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — remplacement des accès VRAM legacy par `platform/gfx.h`/`Bg_GetCharSheetPtr`, ajout d'un cache de tilesets secondaires voisins, publication atomique des tilemaps larges et invalidation DMA/VBlank via les API SDL2 modernes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier pilote la caméra de l'overworld : position/offset de vue, recadrage autour du joueur, redessin des métatuiles, suivi du sprite de caméra, panoramiques, et transfert des trois couches de tilemap BG1-BG3. Il fournit aussi le cache temporaire des tilesets secondaires nécessaire aux transitions entre cartes adjacentes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `overworld.c` appelle `ResetFieldCamera`, `DrawWholeMapView` et `InitCameraUpdateCallback` lors des chargements/transitions de carte; la boucle principale appelle `CameraUpdate` puis `TransferFieldTilemaps` suit les copies DMA planifiées. `main.c` appelle `TransferFieldTilemaps` depuis la boucle globale, et `bg.c` peut mettre ce module en attente via `QueueFieldTilemapCopy`.
- **Structures & état global :** `sFieldCameraOffset` conserve les offsets pixels/tuiles et le pan de vue; `gFieldCamera` est partagé avec les objets décoratifs et `event_object_movement.c`; `gTotalCameraPixelOffsetX/Y` compensent les positions des sprites. `sFieldTileSourceCache` est une liste de tilesets secondaires alloués dynamiquement, avec jusqu'à huit entrées conservées, tandis que `sPendingFieldSources`/`sDisplayedFieldSources` décrivent les sources du tilemap large.
- **Fonctions clés :** `ResetFieldCamera` initialise l'état de caméra; `DrawWholeMapView`, `RedrawWideMapSlices` et `RedrawMapSlicesForCameraUpdate` reconstruisent les métatuiles visibles; `DrawMetatileAt`/`DrawMetatile` placent les couches; `CameraUpdate` suit le sprite joueur et redessine les tranches; `SetCameraPanning` et `UpdateCameraPanning` appliquent les panoramiques; `CacheActiveFieldTileset`/`RestoreCachedFieldTileset` conservent les tilesets voisins; `QueueFieldTilemapCopy`/`TransferFieldTilemaps` rendent la publication des trois tilemaps atomique côté SDL2.
- **Interactions avec le reste du dépôt :** `overworld.c` initialise la caméra et les callbacks; `event_object_movement.c` recale les objets lors des déplacements; `field_player_avatar.c` fournit l'état du joueur suivi; `bg.c` transmet les tailles/changements de buffers; `battle_transition.c` utilise `FillFieldTilemapForBattleTransition`; `main.c` appelle le transfert final de tilemap; `platform/gfx.c`, `bg.c`, `dma.c` et `gpu_regs.c` fournissent les primitives SDL2/DMA utilisées.

```mermaid
flowchart TD
    A[Overworld: chargement de carte] --> B[ResetFieldCamera]
    B --> C[DrawWholeMapView]
    C --> D[DrawMetatileAt / DrawMetatile]
    D --> E[BG1/BG2/BG3 + palette tilemap]
    F[CameraUpdate] --> G{Déplacement / connexion}
    G --> H[Redessiner tranches ou map entière]
    H --> I[UpdateObjectEventsForCameraUpdate]
    E --> J[QueueFieldTilemapCopy]
    J --> K[TransferFieldTilemaps]
    K --> L[DMA validé puis cache publié]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et vérification des appels dans l'overworld, les objets, les transitions de combat et le backend SDL2.

## 5. Oublis & parties incomplètes
- `MoveCameraAndRedrawMap` (`src/field_camera.c:828-835`) est explicitement marquée `//unused` et n'a aucun appel externe trouvé.
- Le pan vélo passe par `CameraPanningCB_PanAhead` (`src/field_camera.c:875-905`). `gUnusedBikeCameraAheadPanback` est positionné à `FALSE` dans `bike.c:993` et aucune affectation à `TRUE` n'existe ailleurs; la branche « this code is never reached » est donc effectivement inatteignable dans l'état actuel du dépôt.

## 6. Code bizarre / à revoir
- **Faible — `gUnusedBikeCameraAheadPanback`** (`src/field_camera.c:875-881`, `src/bike.c:993`) : ce drapeau global nommé « unused » et sa branche commentée comme inaccessible gardent un ancien système de pan avant vélo. Il ne semble plus avoir de producteur capable de le passer à `TRUE`.
- **Faible — constantes magiques du recul/recentrage** (`src/field_camera.c:456-457`, `src/field_camera.c:482-487`) : `FIELD_VIEW_CENTER_SHIFT_X/Y`, les marges `MAP_OFFSET` et les ajustements `+16/+8/-8` sont nécessaires au mapping large écran, mais rendent difficiles la justification des nouvelles tailles de viewport sans comparer les constantes de `global.h` et `fieldmap.h`.
