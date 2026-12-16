# `save_failed_screen.c`

## 1. Carte d'identité
- **Fichiers :** `src/save_failed_screen.c`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — ajout du chargement SDL2 moderne de la feuille graphique de l'horloge (`Gfx_CreateTileSheet`, `Gfx_GetSheetPtr`, `Gfx_DestroyTileSheet`) sous `PLATFORM_SDL2` aux lignes 225-252, avec remplacement de chargements VRAM fixes par les helpers GFX modernes aux lignes 254-286.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier affiche l'écran d'échec de sauvegarde lorsqu'au moins un secteur Flash est marqué endommagé. Il efface par écritures les secteurs concernés, vérifie que chaque secteur a bien été remis à zéro, propose ensuite de continuer vers le rappel enregistré ou effectue un redémarrage doux après validation par A.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** [DoSaveFailedScreen](/home/sakad/Botis/pokeemerald-sdl2pc/src/save_failed_screen.c:188) est appelé depuis les chemins d'écriture défectueux de [`save.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/save.c:762), notamment après `HandleSavingData()`, `LinkFullSave_*` et l'écriture liée. Cette fonction installe `CB2_SaveFailedScreen` comme callback principal.
- **Structures & état global :** `sSaveFailedType` retient `SAVE_NORMAL` ou `SAVE_LINK`; `sClockInfo` pilote l'animation; `sWindowIds` contient les fenêtres texte et horloge; `sSaveFailedBg0Tilemap` est la tilemap du BG0. `gDamagedSaveSectors` vient de `save.c`, `gGameContinueCallback` décide si le jeu peut reprendre, et `gSaveDataBuffer` sert de tampon de lecture Flash pendant la vérification.
- **Fonctions clés :** [CB2_SaveFailedScreen](/home/sakad/Botis/pokeemerald-sdl2pc/src/save_failed_screen.c:205) initialise les arrière-plans, fenêtres, palettes, sprites et démarre la phase d'effacement. [CB2_WipeSave](/home/sakad/Botis/pokeemerald-sdl2pc/src/save_failed_screen.c:331) essaie jusqu'à trois cycles de sauvegarde après effacement. [WipeSector](/home/sakad/Botis/pokeemerald-sdl2pc/src/save_failed_screen.c:467) écrit jusqu'à 130 fois chaque octet à zéro puis vérifie. [VerifySectorWipe](/home/sakad/Botis/pokeemerald-sdl2pc/src/save_failed_screen.c:454) lit le secteur et considère tout mot non nul comme un échec. Les callbacks de sortie libèrent les fenêtres, slots OAM et tilemap avant reprise ou soft reset.
- **Interactions avec le reste du dépôt :** Dépend de [`save.c`](../moteur-coeur/save.c.md) pour les secteurs endommagés et `HandleSavingData()`, de [`agb_flash.c`](../moteur-coeur/agb_flash.c.md) pour `ReadFlash()`/`ProgramFlashByte()`, de `window.c`, `bg.c`, `menu.c`, `text.c`, `palette.c` et des données graphiques Birch/horloge.

```mermaid
flowchart LR
  Save[save.c: sauvegarde échoue] --> Do[DoSaveFailedScreen]
  Do --> Init[CB2: initialiser écrans]
  Init --> Wipe[CB2_WipeSave]
  Wipe --> Verify[WipeSectors / WipeSector / VerifySectorWipe]
  Verify -->|succès| Retry[HandleSavingData]
  Verify -->|échec persistant| Damage[Afficher sauvegarde endommagée]
  Retry --> Exit[Attendre A puis fade]
  Damage --> Exit
  Exit --> Continue[gGameContinueCallback ou DoSoftReset]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — `[AddWindowWithoutTileMap]` peut échouer sans contrôle** : `src/save_failed_screen.c:294-296` stocke directement les résultats des deux allocations de fenêtres puis appelle `SetWindowTileData()` avec ces identifiants. `AddWindowWithoutTileMap()` retourne `WINDOW_NONE` lorsque les fenêtres sont saturées ou que l'allocation SDL échoue (`src/window.c:251-272`), mais ce code ne vérifie pas `WINDOW_NONE`; les fonctions suivantes peuvent alors indexer `gWindows[WINDOW_NONE]` hors tableau. Le même risque concerne les créations de sprites/windows du reste de l'écran si la capacité est saturée, mais aucun buffer n'est ajouté ici.
- **Faible — effacement potentiellement bloquant** : `WipeSector()` à `src/save_failed_screen.c:467-483` peut exécuter jusqu'à 130 passages de 4096 octets en boucle synchrones, soit jusqu'à 532 480 appels à `ProgramFlashByte()` pour un seul secteur, sans découpage en tâche ni mise à jour visuelle. Sur une Flash lente, cela peut provoquer une longue pause bloquante.

## 5. Oublis & parties incomplètes
- Rien à signaler. Le chemin dispose bien d'un état pour sauvegarde endommagée, tentative de correction, sortie avec callback et soft reset. Aucun `TODO`/`FIXME` ni stub n'a été trouvé dans le fichier.

## 6. Code bizarre / à revoir
- **Valeurs magiques de la boucle d'effacement** : `src/save_failed_screen.c:467-483` utilise la limite arbitraire `130` et `SECTOR_SIZE` sans constante nommée décrivant cette politique. Cela rend difficile de justifier que 130 est suffisant ou doit être synchronisé avec une autre implémentation Flash.
- **State global d'horloge sous-initialisé seulement par `DoSaveFailedScreen()`** : `src/save_failed_screen.c:188-202` initialise `sClockInfo` et les fenêtres, mais les callbacks supposent que ce point d'entrée a toujours précédé leur exécution. C'est cohérent avec son usage actuel, mais rend ces callbacks fragiles hors ce chemin.
