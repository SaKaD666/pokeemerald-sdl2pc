# `pokemon_storage_system.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokemon_storage_system.c`, `include/pokemon_storage_system.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — migration majeure des ressources OBJ/BG vers les API gfx natives, allocations tampon pour les copies, baseBlock dynamique, clipping/offsets 16:9 et corrections récent wallpaper/CPU guards.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente le PC Pokémon complet: stockage des boîtes, 14 boîtes, parties visibles, dépôt/retrait, déplacement/swaps simples et multiples, objets tenus, releases, marks, wallpapers, changement de nom, sélection de boîtes et retour vers summary/bag/naming screen.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ShowPokemonStorageSystemPC` démarre `Task_PCMainMenu`; `EnterPokeStorage` alloue `sStorage`, réinitialise les ressources et bascule vers `CB2_PokeStorage`, tandis que `Task_InitPokeStorage` initialise BG, fenêtres, sprites et wallpapaers. Les tâches gèrent les actions; `CB2_ExitPokeStorage` libère la structure et les ressources.
- **Structures & état global :** `gPokemonStoragePtr` pointe vers `PokemonStorage` dans la sauvegarde (14×30 Pokémon, noms 9 octets, wallpapers). `sStorage` contient tout l’état UI: curseur, scroll, boîtes/sprites, menus, mouvements, release, items, wallpaper, buffers tilemap et DMA. Plusieurs pointeurs EWRAM et buffers internes isolent les opérations.
- **Fonctions clés :** API box `Get/SetBoxMon*`, `GetBoxedMonPtr`, `CountMonsInBox`, `CheckBoxMonSanityAt`, `ResetPokemonStorageSystem`; UI `EnterPokeStorage`, `Task_PokeStorageMain`, handlers de curseur/multi-move, fonctions de création/création sprites, wallpapers et menus; cleanup `CB2_ExitPokeStorage`.
- **Interactions avec le reste du dépôt :** appelé par `player_pc.c`, `field_specials.c`, scripts; dépend de `pokemon.c`, `pokemon_icon.c`, `pokemon_summary_screen.c`, `naming_screen.c`, `item_menu.c`, `mail.c`, `mon_markings.c`, `bg.c`, `sprite.c`, `palette.c`, `gpu_regs.c`, `window.c`, `list_menu.c` et la sauvegarde.

```mermaid
stateDiagram-v2
    [*] --> PCMainMenu
    PCMainMenu --> EnterStorage
    EnterStorage --> InitGraphics
    InitGraphics --> BoxView
    BoxView --> DepositWithdraw
    BoxView --> MoveMon
    MoveMon --> MultiMove
    BoxView --> MoveItem
    BoxView --> Summary
    Summary --> BoxView
    BoxView --> NameBox
    NameBox --> BoxView
    BoxView --> Exit
    Exit --> Cleanup
    Cleanup --> [*]
```

## 4. Défauts, bugs & risques techniques
- **Allocation principale sans garde après allocation.** `EnterPokeStorage` et `CB2_ReturnToPokeStorage` vérifient `sStorage == NULL` avant usage à `src/pokemon_storage_system.c:2024-2056`, donc le principal est protégé. Certaines sous-allocations still are not; les chemins wallpaper utilisent guards récents.
- **Sous-allocations wallpaper/sprites dépendent de pointeurs temporaires.** `LoadWallpaperGfx` décompresse `wallpaperTiles`/`iconGfx` et vérifie les tailles avant copie à `src/pokemon_storage_system.c:5511-5525`; ce chemin a été durci récemment, mais la taille `iconSize <= tilesSize-0x800` reste protégée uniquement si `tilesSize>=0x800`.
- **API publique garde les box/positions sur la majorité des getters.** `GetBoxMonDataAt`, `SetBoxMonDataAt`, `GetBoxedMonPtr`, `GetBoxNamePtr` vérifient les bornes à `src/pokemon_storage_system.c:9549-9668`; c’est sain, mais certains chemins internes peuvent conserver des IDs `s8` et ne pas tous les valider avant index.
- **Risque résiduel sur les copies natives/gfx.** Plusieurs branches SDL2 récupèrent des pointeurs sprite/BG et continuent si certains pointeurs sont NULL; les patches récents ont ajouté des guards dans certains chemins, mais pas uniformément dans tous les getters `GetSpriteTilePtrByTile` à `src/pokemon_storage_system.c:1964-1974,3925-3955,5183-5225,8827-8880`.

## 5. Oublis & parties incomplètes
- De nombreuses structures/conteneurs sont explicitement marqués UNUSED ou duplicated: champs partyMenu/scroll, `ChooseBoxMenu` unused buffers, palettes/GFX tags, `ITEM_CB_UNUSED_*`, fonctions backup FRLG, TilemapUtil/UnkUtil latents à `src/pokemon_storage_system.c:381-391,445-487,978-979,1392,9525-9534,9887-9990,10106-10194`.
- `sStorage->wallpaperLoadState` est écrit mais jamais lu à `src/pokemon_storage_system.c:447-448`.
- `iconScrollToBoxId` est une copie unused de `scrollToBoxId` à `src/pokemon_storage_system.c:452-453`.

## 6. Code bizarre / à revoir
- `PokemonStorageSystemData` est une grosse structure de plusieurs dizaines de champs, dont des doublons historiques (`scrollDirectionUnused`, `iconScrollDirection`, `iconScrollToBoxId`) et buffers de compatibilité à `src/pokemon_storage_system.c:397-568`.
- Les adaptations SDL2 utilisent des temporaires heap pour copier BG/OBJ dans certains chemins, avec `PreserveDma3CopySources/ProcessDma3Requests/Free` à `src/pokemon_storage_system.c:2156-2170,3852-3879,5511-5525`.
