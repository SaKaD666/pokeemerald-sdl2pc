# `battle_pyramid.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_pyramid.c`, `include/battle_pyramid.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout du chargement des layouts depuis les ROM GBA en RAM via `RomGraphics_GetMapLayout`, fallback sur `gMapLayouts`, modifications SDL2 de cartes/positions; le reste conserve l’architecture Battle Frontier.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente le Battle Pyramid: état challenge, étages aléatoires, assemblage de seize carrés, objets/entraîneurs, hints post-combat, bag Pyramid, récompenses, monstres sauvages, lumière, sauvegarde/restauration de party et tenue objets.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts/maps appellent `CallBattlePyramidFunction` via `special`; `fieldmap.c` appelle `GenerateBattlePyramidFloorLayout`; `wild_encounter.c` appelle `GenerateBattlePyramidWildMon`; les combats mettent à jour les flags trainers/streak.
- **Structures & état global :** `PyramidFloorTemplate`, `PyramidWildMon`, données Frontier/save, `pyramidRandoms`, `curChallengeBattleNum`, `trainerIds`, `objectEventTemplates`, grille 32x32, bag Pyramid et palettes scanline.
- **Fonctions clés :** `CallBattlePyramidFunction` dispatch les specials; `GenerateBattlePyramidFloorLayout` assemble les carrés; `LoadBattlePyramidObjectEventTemplates` place trains/items; `GenerateBattlePyramidWildMon` choisit le mon sauvage par round/floor; `ShowPostBattleHintText` calcule direction/items/trainers restants; `RestorePyramidPlayerParty` fusionne/restaure la party; `GetBattlePyramidPickupItemId` choisit les récompenses pickup.
- **Interactions avec le reste du dépôt :** appelée depuis `data/scripts/battle_pyramid.inc`, `fieldmap.c`, `wild_encounter.c`, `battle_setup.c`, `battle_util.c`, `party_menu.c`, `item_menu.c`, `event_object_movement.c`, `map_name_popup.c`, `start_menu.c`. Dépend de `frontier_util.c`, `battle_pyramid_bag.c`, `battle_tower.c`, `overworld.c`, `fieldmap.c`, `rom_graphics.c`, `palette.c` et des assets Pyramid.

```mermaid
flowchart TD
  Script[special Battle Pyramid] --> Dispatch[CallBattlePyramidFunction]
  Field[fieldmap/load map] --> Layout[GenerateBattlePyramidFloorLayout]
  Layout --> Squares[16 MapLayout assemblés]
  Squares --> Grid[Map grid 32x32]
  Layout --> Objects[LoadBattlePyramidObjectEventTemplates]
  Objects --> Trainers[place trainers]
  Objects --> Items[place items]
  Wild[wild_encounter] --> Mon[GenerateBattlePyramidWildMon]
  Battle[Battle setup] --> Flags[trainer flags / streak]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_pyramid.c:835-837` : `CallBattlePyramidFunction` indexe `sBattlePyramidFunctions[gSpecialVar_0x8004]` sans borne sur la taille de la table; un spécial/script malformé peut provoquer une entrée hors-table/appel invalide.
- Haute — `src/battle_pyramid.c:1341-1370` : `GenerateBattlePyramidWildMon` calcule `id = species - 1` sans validation. Une espèce hors des listes wild pyramid ou 0 peut indexer hors des tableaux `sLevel50WildMonPointers`/`sOpenLevelWildMonPointers`.
- Moyenne — `src/battle_pyramid.c:1520-1550` : chaque square appelle `RomGraphics_GetMapLayout` puis fallback `gMapLayouts`, sans vérifier `gMapLayouts[id]` ni `mapLayout == NULL` après fallback. Un ID/layout manquant dereference `mapLayout->width/map`.
- Moyenne — `src/battle_pyramid.c:1770-1830` : les allocations `floorLayoutOffsets` dans `SetPyramidObjectPositionsInAndNearSquare` et `SetPyramidObjectPositionsNearSquare` ne sont libérées que sous `#ifdef BUGFIX`; avec `BUGFIX` désactivé, chaque placement peut fuiter `NUM_PYRAMID_FLOOR_SQUARES` octets.
- Moyenne — `src/battle_pyramid.c:1248-1250,1926-1940` : `GetPyramidFloorTemplateId` indexe `sFloorTemplateOffsets[floor]` avec `curChallengeBattleNum` sans validation explicite; hors étage 0-6, l’indice peut dépasser la table.
- Faible — `src/battle_pyramid.c:1192,1480` : `BattlePyramidStartMenu` est documentée/demandée comme unused; `BattlePyramidRetireChallenge` est explicitement `UNUSED` malgré une entrée/table historique.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_pyramid.c:1480-1482` : `BattlePyramidRetireChallenge` est explicitement marquée `UNUSED` et sans appel actif vérifié.
- Faible — `src/battle_pyramid.c:1192` : le commentaire précise que le start menu est déjà géré par `BuildStartMenuActions`, confirmant une routine résiduelle sans chemin actif.
- Aucun autre stub critique identifié dans les chemins main layout/wild/object.

## 6. Code bizarre / à revoir
- Haute — `src/battle_pyramid.c:1770-1830` : fonction placement objets imbriquée dans des boucles `bits/r7/r8/borderOffset` avec allocations/frees conditionnelles, difficile à borner et à prouver terminée sans boucle sans solution.
- Moyenne — `src/battle_pyramid.c:1527-1531` : la déclaration inline tardive de `RomGraphics_GetMapLayout` mélange le nouveau loader fork avec le code historique `gMapLayouts` sans garde centralisée du loader.
- Faible — `src/battle_pyramid.c:1358-1380` : les points IV sont modifiés avec `UBFIX` pour choisir l’état streak, mais une branche historique lit encore `pyramidWinStreaks[lvl]` après `lvl` a été réaffecté au niveau mon; la variante no-UBFIX dépend d’une lecture hors sujet connue.
