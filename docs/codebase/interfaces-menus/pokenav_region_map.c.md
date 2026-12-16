# `pokenav_region_map.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_region_map.c`, `include/region_map.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — le port SDL2 utilise explicitement un tilemap 32×20 wide et les constantes/positions PokeNav ont été adaptées; historique récent de suppression des branches GBA sans remplacement actif.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier pilote la carte région du PokéNav: ouverture/fermeture, zoom/dezoom, déplacement du curseur, affichage de la zone courante, noms de landmarks, cartes détaillées des villes et légende des symboles zoomés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `PokenavCallback_Init_RegionMap()` alloue les sous-structures logique/carte, puis `OpenPokenavRegionMap()` alloue les ressources graphiques et démarre `LoopedTask_OpenRegionMap()`. Les actions de curseur/zoom/sortie viennent de `HandleRegionMapInput()` et sont exécutées via les LoopedTasks enregistrées.
- **Structures & état global :** `Pokenav_RegionMapMenu` contient état zoom interdit, callback logique et 12 octets legacy. `Pokenav_RegionMapGfx` contient callback/task, fenêtre info, trois sprites légende, buffer tilemap et 22 cartes ville décompressées de 200 octets chacune. `RegionMap` du moteur conserve données carte/cursor/name.
- **Fonctions clés :** `LoopedTask_OpenRegionMap()` initialise BG, région, sprites, fenêtre et fade; `UpdateMapSecInfoWindow()` affiche ville, route, frontier ou zone vide; `ChangeBgYForZoom()` anime le zoom; `DecompressCityMaps()` décompresse les 22 cartes; `DrawCityMap()` affiche la carte détaillée courante.
- **Interactions avec le reste du dépôt :** Utilise `region_map.c` pour les données et l’input, `pokenav_menu_handler.c` pour l’item d’ouverture/reprise, `pokenav_main_menu.c` pour fade/header, Sprite/BG/Window/DMA et les tables `data/region_map/city_map_entries.h`. Fiches liées: [pokenav_menu_handler.c](pokenav_menu_handler.c.md), [pokenav_menu_handler_gfx.c](pokenav_menu_handler_gfx.c.md).

```mermaid
flowchart TD
  A[Menu PokeNav] --> B[PokenavCallback_Init_RegionMap]
  B --> C[RegionMap state + data]
  C --> D[OpenPokenavRegionMap]
  D --> E[Init BG / cursor / zoom]
  E --> F[Decompress city maps]
  F --> G[Info window / legend]
  G --> H[Cursor / zoom / exit]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokenav_region_map.c:178-185`, symbole `PokenavCallback_Init_RegionMap`: si l’allocation de `POKENAV_SUBSTRUCT_REGION_MAP` échoue après celle de `POKENAV_SUBSTRUCT_REGION_MAP_STATE`, elle retourne FALSE sans libérer l’état déjà alloué.
- Moyenne — `src/pokenav_region_map.c:690-692`, symbole `CreateCityZoomTextSprites`: `CreateSprite()` peut retourner `MAX_SPRITES`, mais le pointeur est immédiatement indexé dans `&gSprites[spriteId]` sans contrôle.
- Moyenne — `src/pokenav_region_map.c:521-528`, symbole `LoadPokenavRegionMapGfx`: `AddWindow()` peut retourner `WINDOW_NONE`; les bords, remplissage, tilemap et copie utilisent l’ID invalide sans vérification.
- Faible — `src/pokenav_region_map.c:505-512`, symbole `FreeCityZoomViewGfx`: les trois pointeurs du tableau peuvent être non initialisés si le nettoyage survient avant `CreateCityZoomTextSprites()`; chaque entrée est envoyée à `DestroySprite()`.

## 5. Oublis & parties incomplètes
- `src/pokenav_region_map.c:29-33`, symbole `Pokenav_RegionMapMenu.unused`: tableau de 12 octets conservé sans lecture active.
- `src/pokenav_region_map.c:273-284`, symbole `FreeRegionMapSubstruct2`: nettoyage graphique suppose que toutes les ressources ont été créées; aucun drapeau d’état n’empêche les suppressions précoces.

## 6. Code bizarre / à revoir
- `src/pokenav_region_map.c:22-24`, symboles `POKENAV_MAP_INFO_LEFT`, `POKENAV_MAP_TILEMAP_SIZE`: l’implémentation utilise désormais directement les positions wide 27/32×20 sans branche GBA locale; tout décalage dépend des dimensions SDL2.
- `src/pokenav_region_map.c:688-700`, symbole `CreateCityZoomTextSprites`: les trois sprites légende utilisent des valeurs de position hardcodées (`152`, `POKENAV_MAP_INFO_LEFT`, incrément 32) plutôt que des constantes nommées.
