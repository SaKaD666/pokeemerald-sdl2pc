# `fieldmap.c` / `fieldmap.h`

## 1. Carte d'identité
- **Fichiers :** `src/fieldmap.c`, `include/fieldmap.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (support des tilemaps larges SDL2 avec suivi des sources de connexions `sMapGridConnectionSources` et `ENABLE_WIDE_OBJECT_SPAWN`, projection de coordonnées entre cartes connectées `ProjectMapCoordsToCurrentMap`, palettes saisonnières via `GetLoadedSeason` / `GetTilesetPalettesForSeason`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère la grille logique de la carte active (`gBackupMapLayout` / `sBackupMapData`) et ses bordures/connexions avec les cartes voisines :
- Chargement des layouts de cartes et de leurs connexions N/S/E/O dans le buffer `sBackupMapData`.
- Requêtes de métatiles (ID, comportement, type de couche, élévation, collision) et modification dynamique de métatiles.
- Gestion de la caméra (`gCamera`), des transitions de carte sans coupure (`CameraMove`) et de la sauvegarde/restauration de la vue (`SaveMapView` / `LoadSavedMapView`).
- Chargement des tilesets et palettes en VRAM, incluant les palettes saisonnières du fork.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `InitMap` (`src/fieldmap.c:138`) et `InitMapFromSavedGame` (`src/fieldmap.c:145`) sont appelés au chargement d'une carte overworld.
  - `CameraMove` (`src/fieldmap.c:612`) est appelé à chaque déplacement du joueur/caméra pour mettre à jour `gSaveBlock1Ptr->pos` et déclencher les transitions entre cartes connectées.
- **Structures & état global :**
  - `sBackupMapData[MAX_MAP_DATA_SIZE]` (`src/fieldmap.c:31`, `10240` `u16`) : grille active des métatiles en `EWRAM_DATA`.
  - `sMapGridConnectionSources[MAX_MAP_DATA_SIZE]` (`src/fieldmap.c:33`) et `sMapGridConnections` (`src/fieldmap.c:34`) : ajoutés par le fork pour retrouver la carte source de chaque cellule en mode tilemap large.
  - `gMapHeader` (`src/fieldmap.c:36`), `gCamera` (`src/fieldmap.c:37`), `gBackupMapLayout` (`src/fieldmap.c:41`).
  - `sLoadedSeason` (`src/fieldmap.c:858`) : saison courante (`SEASON_SPRING` par défaut), rafraîchie lors du chargement de la palette primaire (`LoadPrimaryTilesetPalette`, `src/fieldmap.c:927-931`).
- **Fonctions clés :**
  - `InitMapGrid` (`src/fieldmap.c:165-198`) : calcule les marges (`MAP_OFFSET_W/H` ou `WIDE_MAP_MARGIN_*` si `IsOverworldTilemapWide()`).
  - `MapGridGetMetatileDrawInfoAt` (`src/fieldmap.c:386-398`) : fournit le `MapLayout` source, le `metatileId` et le `layerType` pour le rendu.
  - `LoadTilesetPalette` (`src/fieldmap.c:885-910`) : applique les palettes saisonnières via `GetTilesetPalettesForSeason` (`src/fieldmap.c:865-883`).
- **Interactions avec le reste du dépôt :** Appelé par `overworld.c`, `field_camera.c`, `event_object_movement.c`, `metatile_behavior.c` et le rendu BG SDL2.

## 4. Défauts, bugs & risques techniques
- Dans `GetIncomingConnection` (`src/fieldmap.c:654-657`), la vérification `connections == NULL || connections->connections == NULL` est protégée par `#ifdef UBFIX` ; sans `UBFIX`, un appel avec `gMapHeader.connections == NULL` provoquerait un déréférencement nul.

## 5. Oublis & parties incomplètes
- `ApplyGlobalTintToPaletteEntries` (`src/fieldmap.c:845-848`) et `ApplyGlobalTintToPaletteSlot` (`src/fieldmap.c:850-853`) sont des fonctions vides héritées de FRLG (Quest Log).

## 6. Code bizarre / à revoir
- `EWRAM_DATA static u32 UNUSED sFiller = 0;` (`src/fieldmap.c:39`) : vestige d'alignement mémoire GBA (`pret`).
