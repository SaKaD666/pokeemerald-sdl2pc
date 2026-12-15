# `fldeff_flash.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_flash.c`, aucun header propre; API utilisée via `include/field_effect.h` et `include/overworld.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — migration importante du transition BG vers les APIs graphiques modernes (`Gfx_CreateTileSheet`, `Gfx_CreateTilemapBytes`, `Gfx_SetLayer`) et reset des ressources dynamiques/layers (`src/fldeff_flash.c:132-155,220-288`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce fichier gère l'utilisation de Flash en champ et les transitions lumineuses entre l'overworld normal et les grottes/souterrains. Il configure les callbacks d'une entrée/sortie de grotte, reconstruit le tilemap décoratif étendu et pilote les palettes/fades spécifiques pendant les transitions.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `SetUpFieldMove_Flash()` installe le callback du menu ou le puzzle Registeel. `FieldCallback_Flash()` crée une tâche `Task_DoFieldMove_Init`, dont `FldEff_UseFlash()` joue la sonorité, active `FLAG_SYS_USE_FLASH` et lance le script. `CB2_DoChangeMap()` est appelé avant/pendant les warps via `src/overworld.c:1719`; il choisit une transition via `TryDoMapTransition()`.
- **Structures & état global :** `sTransitionTypes[]` mappe les couples ancien/nouveau type de map vers entrée/sortie et callbacks. Les palettes/tiles/tilemap sont des données compressées statiques. Deux `GfxHandle` statiques gardent le tilesheet et le tilemap de transition dans EWRAM? Ils sont statiques C ordinaires mais réinitialisés à `GFX_HANDLE_INVALID` au chargement.
- **Fonctions clés :** `TryDoMapTransition()` sélectionne `DoEnterCaveTransition`/`DoExitCaveTransition`; `CB2_DoChangeMap()` reset les ressources graphiques, les tâches, sprites et VBlank puis lance les tâches. `LoadCaveTransitionBg()` décompresse/étend le tilemap en 64x32, crée les ressources modernes et configure BG0. Les tâches entrée/sortie animent les blend/palette et restaurent le callback précédent.
- **Interactions avec le reste du dépôt :** dépend de `src/overworld.c` pour `CB2_DoChangeMap`, `src/decompress.c`, `src/palette.c`, `src/task.c`, `src/sprite.c`, `src/bg.c`, `src/platform/gfx.c` et `src/braille_puzzles.c`. `Gfx_ResetLayers`, `Gfx_CreateTileSheet`, `Gfx_CreateTilemapBytes` et `Gfx_SetLayer` viennent de la couche plateforme moderne.

```mermaid
flowchart LR
    Overworld[overworld.c warp] --> CB[CB2_DoChangeMap]
    CB --> Reset[Reset resources/layers/tasks]
    CB --> Match[TryDoMapTransition]
    Match --> Enter[Enter cave transition]
    Match --> Exit[Exit cave transition]
    Enter --> BG[LoadCaveTransitionBg]
    Exit --> BG
    BG --> GFX[Gfx_Create* / Gfx_SetLayer]
    Enter --> Palette[Palette fade/blend]
    Exit --> Palette
```

## 4. Défauts, bugs & risques techniques

- Moyenne — `src/fldeff_flash.c:220-288` : `LoadCaveTransitionBg()` alloue un `GfxHandle` de tilesheet puis de tilemap. Si la deuxième allocation échoue, la première reste enregistrée dans `sCaveTransitionTilesHandle`, mais `Gfx_SetLayer()` reçoit tout de même des handles invalides. Aucun fallback/résultat d'erreur n'est testé, donc une carte peut reprendre avec une couche incomplète ou une mauvaise copie.
- Faible — `src/fldeff_flash.c:245-258` : `Alloc(tileSize)`/`Gfx_GetSheetPtr()` sont vérifiés séparément. Si l'allocation temporaire échoue, le tilesheet reste alloué mais rempli de zéros; `LZ77UnCompWram()` n'est pas appelé, sans fallback ni destruction explicite au retour.
- Faible — `src/fldeff_flash.c:330-357,406-426` : les compteurs de palettes/blends sont décrémentés/incrémentés sans garde complète sur la durée. Les conditions `count < 16` puis la valeur `count++` peuvent avoir des variations de frame mais restent bornées par les branches suivantes; à vérifier avec l'animation finale.

## 5. Oublis & parties incomplètes

- `src/fldeff_flash.c:222-223` : les handles sont statiques et restent valides au-delà du callback de transition. `CB2_DoChangeMap()` appelle `Gfx_ResetLayers()` puis `Bg_ResetDynamicResources()`, mais `LoadCaveTransitionBg()` les détruit avant réallocation, donc il n'y a pas de chemin explicite de nettoyage final après restauration du callback. À vérifier si `Gfx_ResetLayers/Bg_ResetDynamicResources` du prochain chargement suffit toujours.

## 6. Code bizarre / à revoir

- Faible — `src/fldeff_flash.c:220-288` : `LoadCaveTransitionBg()` reconstruit systématiquement les deux handles à chaque entrée/sortie après les avoir détruits, même si la taille/pattern n'a pas changé. Cela évite les données obsolètes mais alloue fréquemment sous la scène de transition.
