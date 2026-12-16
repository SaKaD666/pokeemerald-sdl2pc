# `pokenav_menu_handler_gfx.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_menu_handler_gfx.c`, `include/pokenav.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — fichier adapté largement au port SDL2/PC: chargement des graphismes PokéNav depuis les assets ROM, buffers tilemap locaux, allocation DMA temporaire et pointeurs/structures graphique dynamiques initialisés via `platform/rom_graphics.c`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit l’écran principal du PokéNav et anime ses options: écran de bord, points en mouvement, icônes des menus, descriptions, barre d’information, lumière Match Call indiquant les rematches proches, sous-menus Condition/Search et leurs transitions.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `OpenPokenavMenuInitial()`/`OpenPokenavMenuNotInitial()` sont appelées depuis `pokenav.c`; elles allouent `Pokenav_MenuGfx` puis démarrent `LoopedTask_OpenMenu()`. `CreateMenuHandlerLoopedTask()` change la LoopedTask pour les actions curseur, sous-menus, sortie ou ouverture d’une fonctionnalité.
- **Structures & état global :** `Pokenav_MenuGfx` contient l’ID de LoopedTask, fenêtre description, task de scrolling, curseur actif, compteurs blend, sprite lumière, une matrice 6×4 de sprites d’options et un buffer BG1. Les templates graphiques sont statiques; les données/palettes ROM principales sont injectées dynamiquement au démarrage du fork.
- **Fonctions clés :** `LoopedTask_OpenMenu()` initialise les BG, tilemaps, fenêtre, sprites et animations d’entrée. `UpdateMenuCursorPos` amont détermine l’item courant; les callbacks graphiques déplacent/zooment les labels. `AddOptionDescriptionWindow()` affiche la description. `CreateMovingBgDotsTask()` et les tâches palette animent le décor.
- **Interactions avec le reste du dépôt :** Consomme les callbacks et IDs de `pokenav_menu_handler.c`, les rematches/headers de carte, les palettes/assets PokeNav, les helpers Sprite/BG/Window/DMA et `pokenav_main_menu.c` pour la palette/gear. Appelé/registré par `pokenav.c`. Fiches liées: [pokenav_menu_handler.c](pokenav_menu_handler.c.md), [pokenav_match_call_gfx.c](pokenav_match_call_gfx.c.md).

```mermaid
flowchart TD
  A[Pokenav callback] --> B[OpenPokenavMenu]
  B --> C[LoopedTask_OpenMenu]
  C --> D[BG / tilemaps / fenêtre]
  C --> E[Sprites options / palettes]
  C --> F[Animation entrée]
  G[Handler logical menu] --> H[Move / open / return]
  H --> I[LoopedTask gfx]
  I --> J[Description / help bar]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokenav_menu_handler_gfx.c:867-873`, symbole `CreateMenuOptionSprites`: les 24 `CreateSprite()` ne vérifient pas `MAX_SPRITES`; chaque résultat est déréférencé via `&gSprites[spriteId]`, avec risque d’index hors tableau sous saturation.
- Moyenne — `src/pokenav_menu_handler_gfx.c:1235-1244`, symbole `CreateMatchCallBlueLightSprite`: `CreateSprite()` peut retourner `MAX_SPRITES`, mais le pointeur est affecté directement sans contrôle.
- Moyenne — `src/pokenav_menu_handler_gfx.c:1263-1269`, symbole `AddOptionDescriptionWindow`: `AddWindow()` peut retourner `WINDOW_NONE`; la fonction continue avec `PutWindowTilemap()`, remplissage et copie malgré l’échec.
- Faible — `src/pokenav_menu_handler_gfx.c:849-858`, symbole `DestroyMenuOptionSprites`: suppose que tous les pointeurs sprite ont été créés; un échec partiel à `CreateMenuOptionSprites()` laisserait des pointeurs sur des entrées invalides puis `DestroySprite()`/`FreeSpriteOamMatrix()` les manipulent.

## 5. Oublis & parties incomplets
- `src/pokenav_menu_handler_gfx.c:398-405`, symbole `OpenPokenavMenu`: `numIconsBlending`, `loopedTaskId` et callback sont initialisés, mais les autres champs locaux comme `cursorPos`, `blueLightSprite` et fenêtres ne disposent pas d’une initialisation globale uniforme avant leur première utilisation.
- `src/pokenav_menu_handler_gfx.c:427-433`, symbole `FreeMenuHandlerSubstruct2`: retire directement la fenêtre description et détruit les tâches/sprites sans confirmer que l’état d’initialisation les a effectivement créés.

## 6. Code bizarre / à revoir
- `src/pokenav_menu_handler_gfx.c:499-502`, symbole `LoopedTask_OpenMenu`: décompression depuis le tank tilemap vers un buffer statique local aux fichiers de grandes dimensions; le buffer est conservé au-delà de la task sans structure dédiée/lifetime commenté.
- `src/pokenav_menu_handler_gfx.c:509-518`, symbole `LoopedTask_OpenMenu`: allocation temporaire tilemap dots remplie puis transférée et préservée dans DMA avant `Free(buf)`; elle dépend du mécanisme `PreserveDma3CopySources()` pour survivre jusqu’au transfert.
- `src/pokenav_menu_handler_gfx.c:151-176`, symboles `sPokenavOptionsSpriteSheets`, `sPokenavOptionsSpritePalettes`: pointeurs de données ROM initialisés à `NULL` puis remplis par `RomGraphics_Init()`; normal pour le fork, mais l’appel doit précéder tout chargement graphique.
