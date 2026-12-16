# `berry_tag_screen.c`

## 1. Carte d'identité
- **Fichiers :** `src/berry_tag_screen.c`, `include/berry_tag_screen.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — nettoyage des chemins GBA inutilisés et retrait des anciennes procédures HBlank/VBlank liées au rendu natif GBA; le fork conserve les chemins de compatibilité SDL2/large écran avec offsets `DISPLAY_WIDTH - GBA_DISPLAY_WIDTH`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module affiche la fiche détaillée d'une Baie choisie depuis le sac. Il affiche son numéro, son nom, sa taille, sa dureté, ses deux lignes de description, son image et les cinq cercles de saveur. Il permet aussi de faire défiler les Baies disponibles dans la poche avec Haut/Bas avant de revenir au menu du sac.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ItemMenu_CheckTag` dans `src/item_menu.c:2108` place `DoBerryTagScreen` dans `gBagMenu->newScreenCallback`, puis ferme/transitionne le menu Bag. `DoBerryTagScreen` initialise `sBerryTag`, convertit `gSpecialVar_ItemId` en identifiant de Baie et active `CB2_InitBerryTagScreen`. L'écran progresse sur plusieurs frames jusqu'à installer `CB2_BerryTagScreen` et `VblankCB`.
- **Structures & état global :** `sBerryTag` est alloué en EWRAM et contient trois tilemaps de 0x800 `u16`, l'identifiant de Baie, l'ID du sprite de Baie, les cinq IDs de cercles de saveur et `gfxState`. Les positions du sac (`gBagPosition`) pilotent la navigation. Le contexte utilise aussi `gSaveBlock2Ptr->playerGender` pour choisir la palette BG masculine/féminine.
- **Fonctions clés :**
  - `DoBerryTagScreen` / `CB2_InitBerryTagScreen` : allocation et initialisation séquencée.
  - `LoadBerryTagGfx` : charge/décompresse le tableau BG, les palettes, la feuille des cercles et les sprites.
  - `PrintAllBerryData`, `PrintBerryNumberAndName`, `PrintBerrySize`, `PrintBerryFirmness`, `PrintBerryDescription1/2` : rendu des données depuis `GetBerryInfo`.
  - `CreateBerrySprite` / `CreateFlavorCircleSprites` / `SetFlavorCirclesVisiblity` : sprites et activation des saveurs présentes.
  - `TryChangeDisplayedBerry` / `HandleBagCursorPositionChange` / `Task_DisplayAnotherBerry` : changement de Baie et animation verticale du contenu.
  - `Task_CloseBerryTagScreen` : fade, destruction des sprites/windows, libération de `sBerryTag` et retour vers `CB2_ReturnToBagMenuPocket`.
- **Interactions avec le reste du dépôt :** Entrée depuis `src/item_menu.c`, données depuis `src/berry.c`/`include/berry.h`, icônes depuis `src/item_menu_icons.c`, graphiques depuis `src/data/graphics/berries.h`, chaînes depuis `src/strings.c`, fonds/windows depuis les modules BG, window, menu et palette.

```mermaid
flowchart LR
    A[ItemMenu_CheckTag] --> B[DoBerryTagScreen]
    B --> C[CB2_InitBerryTagScreen]
    C --> D[InitBGGfxWindowsSprites]
    D --> E[Task_HandleInput]
    E -->|Haut/Bas| F[TryChangeDisplayedBerry]
    F --> G[Task_DisplayAnotherBerry]
    G --> E
    E -->|A/B| H[Task_CloseBerryTagScreen]
    H --> I[CB2_ReturnToBagMenuPocket]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — `src/berry_tag_screen.c:179` — `DoBerryTagScreen` / `sBerryTag` :** l'allocation de `sBerryTag` n'est pas vérifiée avant `sBerryTag->berryId`; une saturation mémoire ferait déréférencer un pointeur nul sur tous les chemins suivants.
- **Moyenne — `src/berry_tag_screen.c:473`, `488-492` — `CreateBerrySprite`, `CreateFlavorCircleSprites` :** les IDs retournés par `CreateSprite` ne sont pas contrôlés contre `SPRITE_NONE/MAX_SPRITES`; `DestroySprite(&gSprites[...])`, les offsets `y2` et les assignments suivants peuvent ensuite indexer hors du tableau sous saturation du pool.

## 5. Oublis & parties incomplètes
- **Faible — `src/berry_tag_screen.c:155-171` — prototypes statiques :** `HandleInitBackgrounds`, `HandleInitWindows` et plusieurs fonctions d'impression sont déclarées, mais aucun oubli fonctionnel ou stub actif n'a été identifié dans les chemins exécutés.
- **Faible — `src/berry_tag_screen.c:202-292` — initialisation callback :** il n'y a pas de garde dédiée après `AllocZeroed`; l'initialisation suppose que l'allocation, les fenêtres, les sprites et les buffers ont réussi.

## 6. Code bizarre / à revoir
- **Faible — `src/berry_tag_screen.c:557-709` — animation de changement de Baie :** la task utilise `tBerryY` et `tBgOp` dans les deux champs `data[]`, avec synchronisation temporelle par offsets littéraux `3..12 * DISPLAY_SPEED`; le défilement du contenu, la position des sprites et les changements de fenêtre sont fortement couplés.
- **Faible — `src/berry_tag_screen.c:581-614` — navigation par curseur Bag :** la conversion implicite des positions via `u32 newPocketPosition` et la mise à jour séparée de `scrollPosition/cursorPosition` rendent les limites du sac plus difficiles à auditer que l'utilisation d'une API de position suivante/précédente.
