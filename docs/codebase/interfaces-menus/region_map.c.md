# `region_map.c`

## 1. Carte d'identité
- **Fichiers :** `include/region_map.h`, `src/region_map.c`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — migration native 16:9, offsets PokéNav, chargement via API graphiques étendues et écran Fly adapté
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair fournit la carte région Hoenn utilisée par l’écran Fly, par certaines vues Pokédex/PokéNav et par les indications de position joueur/curseur. Il charge les graphismes, calcule les sections de carte, gère curseur/zoom, affiche les icônes Fly et traduit une destination en localisation de soin ou warp.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_OpenFlyMap()` initialise l’écran Fly sur plusieurs états, puis `InitRegionMap()` charge le gfx/carte. `ShowRegionMapForPokedexAreaScreen()` donne une vue simplifiée au sous-écran Pokédex. PokéNav utilise `InitRegionMapData()` avec une template BG managée.
- **Structures & état global :** `struct RegionMap` contient position, sprites, offsets BG affine, zoom, position joueur et buffers de curseurs. `sFlyMap` EWRAM contient callback, état, identifiant de section, copie locale RegionMap, tampon d’icônes et choix Fly. `sRegionMap` pointe vers la structure active.
- **Fonctions clés :** `LoadRegionMapGfx()` décompresse carte/palette/assets curseur; `CreateRegionMapCursor()`/`CreateRegionMapPlayerIcon()` créent les sprites; `DoRegionMapInputCallback()` traite curseur/zoom; `CB_ExitFlyMap()` effectue warp ou retour; `GetRegionMapSecIdAt()` répond aux zones pour le Pokédex.
- **Interactions avec le reste du dépôt :** utilisé par `pokedex_area_screen.c`, `pokenav_region_map.c`, Field Region Map, Fly menu et maps. Lit les heal locations, flags, headers/maps, curseurs et types de sections.

```mermaid
flowchart TD
  A[CB2_OpenFlyMap] --> B[sFlyMap allocation]
  B --> C[InitRegionMap]
  C --> D[LoadRegionMapGfx]
  D --> E[Create cursor/player icons]
  E --> F[LoadFlyDestIcons]
  F --> G[CB_HandleFlyMapInput]
  G -->|A| H[CB_ExitFlyMap set warp]
  G -->|B| I[CB_ExitFlyMap return party]
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `CreateRegionMapPlayerIcon()` place `&gSprites[spriteId]` sans vérifier `spriteId != MAX_SPRITES`: `src/region_map.c:1490-1511`. Une création échouée peut indexer hors tableau avant les mises à jour de position/callback.
- **Moyenne — confirmé:** Le chemin Fly vérifie les allocations temporaires dans certains cas, mais l’allocation principale `sFlyMap` est validée, tandis que `CB2_OpenFlyMap` reste dans l’état initial après retour si l’allocation échoue: `src/region_map.c:1700-1720`. L’appelant est redirigé seulement depuis la case courante, sans cleanup local supplémentaire.
- **Faible — confirmé:** `FreeRegionMapCursorSprite()` et `FreeRegionMapIconResources()` libèrent les pointeurs sans normaliser `cursorSprite/playerIconSprite` à NULL après destruction: `src/region_map.c:1470-1476,667-680`. Des appels de libération répétés peuvent conserver des pointeurs vers des sprites détruits.

## 5. Oublis & parties incomplètes
- Plusieurs champs `unk_*` dans `struct RegionMap` sont conservés sans lecture locale identifiable; `nameBuffer` Fly est commenté non lu.
- `CreateRegionMapPlayerIcon()` ne vérifie pas explicitement `CreateSprite()` contrairement à `CreateRegionMapCursor()` et aux icônes Fly, produisant une incohérence de robustesse.

## 6. Code bizarre / à revoir
- Plusieurs branches `BUGFIX` conservent des comportements originaux connus comme la mauvaise correspondance underwater 125/129: `src/region_map.c:143-158`. Elles restent actives tant que `BUGFIX` est désactivé.
- Les conversions de coordonnées sont distribuées entre offsets littéraux `-0x30`, `-0x42`, `*8`, `*16` et offsets native/PokéNav, rendant les invariants d’écran peu lisibles: `src/region_map.c:1511-1521,1546-1558`.
