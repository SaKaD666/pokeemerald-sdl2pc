# `title_screen.c`

## 1. Carte d'identité
- **Fichiers :** `src/title_screen.c`, `include/title_screen.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — ajout de couches SDL2 modernes pour logo/clouds/Rayquaza, helpers de création/détruction GFX, gestion du viewport wide via `GBA_VIEW_X` et reset dynamique des ressources.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier affiche l’introduction interactive du titre Pokémon Emerald: logo, bannière de version, Rayquaza, nuages, « Press Start », copyright et marqueurs légendaires animés. Il accepte les touches principales pour entrer dans le menu principal ou les combos cachés vers effacement de sauvegarde, Reset RTC et Berry Fix.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_InitTitleScreen()` est appelée depuis l’introduction, le menu principal et l’écran Mystery Gift. Elle initialise progressivement les registres, palettes, couches/tilemaps, sprites et active `MainCB2` puis les trois phases `Task_TitleScreenPhase1/2/3`.
- **Structures & état global :** aucun gros struct local; l’état est porté par `gMain.state`, les champs génériques de la task principale et les tableaux SDL2 `sTitleScreenTiles[3]`/`sTitleScreenMaps[3]`. Les sprites ont des champs data pour la task parente, le blending, l’animation et le mode de brillance.
- **Fonctions clés :** `CreateCompressedTileSheet()`/`CreateCompressedTilemap()` décompressent et enregistrent les couches SDL2; `DestroyTitleScreenLayers()` libère les handles; `StartPokemonLogoShine()` crée les effets de reflet; `Task_TitleScreenPhase1/2/3` pilotent le splash puis les entrées; `UpdateLegendaryMarkingColor()` anime la couleur du marqueur Rayquaza.
- **Interactions avec le reste du dépôt :** appelants [main_menu.c](./main_menu.c.md), [intro.c](./intro.c.md) et [mystery_gift_menu.c](./mystery_gift_menu.c.md); sorties vers le menu principal, copyright, effacement sauvegarde, Reset RTC et Berry Fix; dépendances palette, scanline HBlank, OAM, tâches, musique et format de graphiques.

```mermaid
flowchart TD
  A[Intro / Main Menu / Mystery Gift] --> B[CB2_InitTitleScreen]
  B --> C[Reset BG/VBlank/palette]
  C --> D[Load SDL2/GBA layers]
  D --> E[Load palettes + sprites]
  E --> F[Phase1 Logo/Version]
  F --> G[Phase2 Press Start/Copyright]
  G --> H[Phase3 input]
  H -->|A/Start| I[Main Menu]
  H -->|Combo| J[Clear/RTC/Berry]
```

## 4. Défauts, bugs & risques techniques
- **Critique — `src/title_screen.c:351-365,374-399,455-481,820-825,882-887` — créateurs de sprites :** les quatre familles de sprites titre utilisent directement les IDs de `CreateSprite()` dans `gSprites`/animations sans vérifier `MAX_SPRITES`; une panne sprite peut déréférencer hors tableau.
- **Moyenne — `src/title_screen.c:574-624,628-714` — couches SDL2 :** `CreateCompressedTileSheet()`/`CreateCompressedTilemap()` supposent que `Alloc()` réussit et que les handles restent valides; elles décompressent ensuite dans `buf` et créent/mettent à jour les couches sans garde uniforme ni rollback.
- **Faible — `src/title_screen.c:657-681` — tilemap Rayquaza SDL2 :** la fonction construit un tableau local `u16 rayquazaTilemap[0x800]` puis élargit le map à 64×32; toute modification des tailles source peut casser l’hypothèse de 0x800 mots sans contrôle de taille compressée.

## 5. Oublis & parties incomplètes
- `src/title_screen.c:64` conserve `sUnusedUnknownPal[]` chargé depuis `graphics/title_screen/unused.pal` sans appel actif; son rôle reste non identifié.
- `src/title_screen.c:910-911` écrit explicitement `data[5] = 15` et `data[6] = 6` avec commentaire « Unused » sans retirer les champs ni consommer leur état ailleurs.
- Aucun nettoyage SDL2 dédié n’est visible avant chaque sortie de l’écran; les couches sont détruites au prochain `CB2_InitTitleScreen()` par `DestroyTitleScreenLayers()`, pas immédiatement dans les callbacks de sortie.

## 6. Code bizarre / à revoir
- **Faible — `src/title_screen.c:646-647` — reset SDL2 :** `Bg_ResetDynamicResources(); Gfx_ResetLayers();` sont concaténés sur une seule ligne.
- **Faible — `src/title_screen.c:350-365,374-399` — champs data magiques :** mode de blend, task parente et timers sont stockés via champs génériques sans structures plus explicites.
- **Faible — `src/title_screen.c:799-806` — progression par scanlines :** `tPointless` est explicitement incrémenté mais jamais utilisé pour modifier le gameplay ou l’affichage.
