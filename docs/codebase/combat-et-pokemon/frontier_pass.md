# `src/frontier_pass.c`

## 1. Carte d'identité
- **Fichiers :** `src/frontier_pass.c`, `include/frontier_pass.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migrations graphiques SDL2/native pour la vue GBA, palettes étendues, effacement DMA/VRAM dynamique et basculement 16:9 vers Trainer Card. Les fonctionnalités historiques du pass restent intactes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module affiche le Frontier Pass depuis le menu START, présente les points Battle, les symboles gagnés et le record enregistré, permet d'ouvrir la carte Frontier ou la Trainer Card, puis restaure l'Overworld. Il inclut aussi une vue détaillée de la carte des installations.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ShowFrontierPass()` est appelé par `start_menu.c`; `CB2_ReshowFrontierPass()` permet de revenir après Trainer Card ou battle enregistrée. Le pass utilise des states différés puis une task d'entrée et une vue/map séparée.
- **Structures & état global :** `FrontierPassData` conserve callback, état, points, curseur, zone, étoiles et symboles; `FrontierPassGfx` contient curseurs/symboles et buffers tilemap/affine; `FrontierMapData` conserve l'état de carte; `sSavedPassData` mémorise curseur au retour d'une feature.
- **Fonctions clés :** `Allocate/FreeFrontierPassData/Gfx()` gèrent les allocations principales; `Init/HideFrontierPass()` pilotent leur cycle de chargement; `Task_HandleFrontierPassInput()` contrôle les mouvements/choix; `Task_PassAreaZoom()` anime les vues carte/Card; `ShowFrontierMap()` ouvre la carte des facilities; `ExitFrontierMap()` retourne au pass.
- **Interactions avec le reste du dépôt :** appelé depuis `start_menu.c`, `trainer_card.c` et `recorded_battle.c`; dépend de `task.c`, `sprite.c`, `bg.c`, `palette.c`, `window.c`, `graphics.c`, `dma3.c`, `menu.c`, `battle_pyramid.c`, les constantes Battle Frontier et les macros assets `INCGFX_*`.

```mermaid
flowchart LR
  Start[start_menu.c] --> Show[ShowFrontierPass]
  Show --> Init[InitFrontierPass]
  Init --> Input[Task_HandleFrontierPassInput]
  Input --> Map[ShowFrontierMap]
  Input --> Card[ShowPlayerTrainerCard]
  Input --> Record[PlayRecordedBattle]
  Map --> Return[CB2_ReshowFrontierPass]
  Card --> Return
  Record --> Return
  Return --> Init
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/frontier_pass.c:1388-1392`: `ShowFrontierMap()` vérifie `sMapData != NULL`, puis affecte directement `AllocZeroed()` à `sMapData` et accède à `sMapData->callback` sans vérifier l'échec d'allocation.
- Moyenne — `src/frontier_pass.c:1332-1347,1660-1726`: les créations de curseurs/symboles/têtes ne vérifient pas `CreateSprite()` ni `spriteId != MAX_SPRITES`; une manque de slots peut déréférencer un sprite invalide dans les pointeurs stockés.
- Faible — `src/frontier_pass.c:778-780`: les trois tilemaps décompressés sont affectés sans vérifier les pointeurs résultants avant les copies/décalages graphiques.

## 5. Oublis & parties incomplètes
- Faible — `src/frontier_pass.c:61-62,303-319`: `MAP_WINDOW_UNUSED` recouvre l'aire du titre; il est conservé comme fenêtre d'espacement et ne reçoit pas de contenu actif.
- Faible — `src/frontier_pass.c:103-107,134-138`: les codes `SUCCESS/ERR_*` sont déclarés mais plusieurs retours ne sont jamais lus par les appelants; le diagnostic d'erreur reste donc externe à l'état du pass.
- Faible — `src/frontier_pass.c:155,196,121-122`: les champs `unused` et les ressources `sCardBall_Filled_Tilemap` sont explicitement inutilisés ou réservés.

## 6. Code bizarre / à revoir
- Moyenne — `src/frontier_pass.c:1049-1056`: sur le CANCEL de la pass, le callback peut être réglé sur hide puis le task être détruit une seconde fois sans `return` lorsque `BUGFIX` est désactivé; le cas historique est explicitement commenté.
- Faible — `src/frontier_pass.c:694-706`: sous `UBFIX`, le VBlank teste `sPassGfx` avant `zooming`; sinon suppose que l'allocation reste valide, dépendant d'une coordination externe pour éviter l'accès après libération.
- Faible — `src/frontier_pass.c:637-646,663-686`: les buffers sont effacés via `memset` juste avant `FREE_AND_SET_NULL`, sans aucun effet avant la libération mais conservés comme discipline historique.
