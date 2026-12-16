# `menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/menu.c`, `include/menu.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation SDL2 de la géométrie large champ, allocation dynamique des fenêtres via `WINDOW_BASE_BLOCK_AUTO`, réservation Ppu, et intégration aux handles Gfx/publications BG modernes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
`menu.c` est une bibliothèque centrale d’interface. Elle construit les cadres de texte et les fenêtres standard/Yes-No, affiche et déplace les curseurs de menus linéaires ou en grille, sert à charger/décompresser des tilesheets BG, maintient les copies différées de tilemaps vers la VRAM et fournit les barres et icônes utilisées par les écrans d’information.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les fonctions sont appelées directement par les écrans au démarrage d’une boîte de dialogue ou d’un menu, puis `Menu_ProcessInput*`/`Menu_ProcessGridInput*` sont appelées depuis des Tasks ou callbacks UI. `DoScheduledBgTilemapCopiesToVram` doit être appelée périodiquement pour publier les copies BG demandées.
- **Structures & état global :** `struct Menu` contient géométrie, police, curseur, fenêtre et dimensions de grille; il est stocké dans `sMenu` en EWRAM. `sStartMenuWindowId`, `sMapNamePopupWindowId`, `sYesNoWindowId` et `sHofPCTopBarWindowId` suivent des fenêtres persistantes; `sScheduledBgCopiesToVram[4]` garde les BG en attente; `sTempTileDataBuffer[32]` garde les allocations decompressées jusqu’à la fin DMA.
- **Fonctions clés :** `InitStandardTextBoxWindows`, `LoadMessageBoxAndBorderGfx`, `DrawDialogueFrame` et les fonctions `Clear*Frame` construisent les cadres. `InitMenu*`, `Menu_MoveCursor*`, `Menu_ProcessInput*` pilotent les listes; `InitMenuActionGrid`/`ChangeMenuGridCursorPosition` pilotent les grilles. `CreateYesNoMenu` compose une fenêtre Yes-No complète. `DecompressAndLoadBgGfxUsingHeap` décompresse puis crée une Task de libération après DMA. `SetBgTilemapPalette`, `CopyToBufferFromBgTilemap` et `AddValToTilemapBuffer` manipulent les tilemaps BG.
- **Interactions avec le reste du dépôt :** Dépend de `window.c`, `text.c`, `bg.c`, `dma3.c`, `task.c`, `malloc.c`, `palette.c`, `platform/gfx.h` et des données graphiques d’interface. Elle est largement appelée par `start_menu.c`, `item_menu.c`, `party_menu.c`, `script_menu.c`, `main_menu.c`, les écrans PokéNav et les scènes Pokémon.

```mermaid
flowchart TD
    A[Écran/menu appelle CreateYesNoMenu ou InitMenu] --> B[Ajoute une Window]
    B --> C[Charge palette + dessine frame]
    C --> D[Initialise sMenu]
    D --> E[Task lit Menu_ProcessInput]
    E -->|A/B| F[Retour choix ou annulation]
    E -->|haut/bas/gauche/droite| G[RedrawMenuCursor / grille]
    H[Décompresse tilesheet] --> I[DMA BG]
    I --> J[Task de libération différée]
```

## 4. Défauts, bugs & risques techniques
- **Indice d’icône non borné.** `BlitMenuInfoIcon` indexe directement `sMenuInfoIcons[iconId]` avant toute validation. Une donnée script, une sauvegarde ou un tableau de move corrompu peut fournir un identifiant hors `[0, MENU_INFO_ICON_BALL_BLUE]` et lire hors du tableau. `src/menu.c:2223-2226`, symbole `BlitMenuInfoIcon`; la table est définie à `src/menu.c:130-148`.
- **Sous-capacité de curseur pour les menus vides.** `InitMenuInUpperLeftCorner` convertit `itemCount - 1` en `u8`, `InitMenu` fait `numChoices - 1` dans un champ `s8`, et `InitMenuActionGrid` fait `(columns * rows) - 1`; une entrée extérieure à 0 choix peut produire `-1` tronqué puis laisser des bornes incohérentes. `src/menu.c:963-978,1593-1614,1749-1768`, symboles `InitMenu`, `InitMenuInUpperLeftCorner`, `InitMenuActionGrid`.
- **Décompresseur suppose un format et une taille valides.** `malloc_and_decompress` lit directement les octets 1–3 de `src` comme taille LZ77 sans vérification d’en-tête ni de pointeur; `DecompressAndLoadBgGfxUsingHeap` puis alloue et décompresse même si les métadonnées sont invalides. `src/menu.c:1896-1911`, symbole `malloc_and_decompress`.
- **Index BG différé sans garde locale.** `ScheduleBgCopyTilemapToVram` écrit directement `sScheduledBgCopiesToVram[bgId]` alors que `bgId` est un argument public non borné. `src/menu.c:1771-1774,1784-1809`, symboles `ScheduleBgCopyTilemapToVram`/`DoScheduledBgTilemapCopiesToVram`.

## 5. Oublis & parties incomplètes
- De nombreuses variantes intermédiaires sont conservées avec `UNUSED`, notamment curseurs avec répétition, impressions avec espacement, variants Yes-No et routines blit/mon-icon. `src/menu.c:478-483,570-575,625-640,934-940,990-993,1167-1207,1264-1265,1295-1331,1363-1364,1455-1574,1718-1719,2117-2197`.
- Aucun appel externe n’a été identifié pour `HofPCTopBar_CopyToVram` et `HofPCTopBar_Clear`; elles restent des aides explicitement inutilisées. `src/menu.c:934-948`.
- Les fonctions `DrawStdFrameWithCustomTile`, `DrawDialogFrameWithCustomTile` et les getters de tile de cadre sont conservés hors des chemins actifs. `src/menu.c:570-575,625-640,715-739`.

## 6. Code bizarre / à revoir
- `InitMenuActionGrid` contient un commentaire « Why call this when it's not gonna move? » avant un appel de redraw sans déplacement, indiquant une initialisation historique ambiguë. `src/menu.c:1764-1766`, symbole `InitMenuActionGrid`.
- Plusieurs couches coexistent pour la même tâche: liste normale, `*_other`, grille et versions sans répétition dupliquent la lecture des entrées au lieu de partager un seul moteur de navigation. `src/menu.c:1040-1150,1455-1574`.
- Les publications différées de BG sont dupliquées en quatre branches explicites 0–3 au lieu d’une boucle bornée. `src/menu.c:1784-1809`, symbole `DoScheduledBgTilemapCopiesToVram`.
- Le fork utilise des branches SDL2 pour réserver des bases Ppu et du fallback GBA pour les bases fixes, sans abstraction unique des deux modèles. `src/menu.c:22-33,167-180,495-513,530-564`.
