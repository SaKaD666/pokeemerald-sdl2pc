# `credits.c`

## 1. Carte d'identité
- **Fichiers :** `src/credits.c`, `include/credits.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — plusieurs chemins graphiques GBA ont été remplacés par des handles SDL2 (`Gfx_CreateTileSheet`, `Gfx_CreateTilemapBytes`, `Gfx_UpdateTileSheet`, `Gfx_SetLayer`) pour les scènes herbeuses et l’écran THE END. Les graphismes The End sont chargés depuis les assets ROM/asset pipeline récents.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module orchestre toute la séquence finale après le Hall of Fame: pages de crédits, scènes de vélo, interludes de Pokémon capturés, écran THE END et soft reset. Il pilote les callbacks task/sprite, le VBlank, les fonds, les fenêtres et la musique.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `StartCredits` dans `src/hall_of_fame.c:798` active `CB2_StartCreditsSequence`. Celui-ci réinitialise heap/tasks/GPU, charge les fonds, crée les tasks de vélo/pages et démarre la musique. `CB2_Credits` exécute les tasks/sprites chaque frame. La task page imprime les crédits; `Task_CreditsTheEnd*` prépare puis affiche THE END avant soft reset.
- **Structures & état global :** `sCreditsData` contient les IDs nationaux, compteurs, positions des 71 slides et une liste temporaire de Pokémon capturés. `gHasHallOfFameRecords` vient du post-battle/Hall of Fame. Les ressources de tuiles SDL2 sont `sCreditsGrassTiles/Map` et `sCreditsEndTiles/Map`; les champs de task utilisent des macros `tTaskId_*`, `tSceneNum`, `tCurrentMode`, `tTheEndDelay`.
- **Fonctions clés :**
  - `CB2_StartCreditsSequence` / `CB2_Credits` : entrée, boucle principale et accélération B.
  - `InitCreditsBgsAndWindows` / `FreeCreditsBgsAndWindows` : allocation et libération du tilemap/window.
  - `DeterminePokemonToShow` : construit une permutation aléatoire des Pokémon capturés, termine avec le starter.
  - `Task_UpdatePage` : déroule les pages de texte et leurs transitions palette.
  - `ResetCreditsTasks` : détruit les tasks de scène ouvertes avant THE END.
  - `LoadTheEndScreen` / `DrawTheEnd` : chargement bitmap/tiles SDL2 ou GBA et dessin du mot THE END.
  - `CreateCreditsMonSprite` : crée le sprite Pokémon et son fond animé avec matrice OAM.
- **Interactions avec le reste du dépôt :** déclenché depuis `src/hall_of_fame.c`/post-battle; dépend de `src/intro_credits_graphics.c`, `src/trainer_pokemon_sprites.c`, `src/pokedex.c`, `src/palette.c`, `src/task.c`, `src/bg.c`, `src/platform/gfx.c`, de `gBirchBagGrass_*` et des données `src/data/credits.h`.

```mermaid
flowchart LR
    A[Hall of Fame] --> B[CB2_StartCreditsSequence]
    B --> C[Init BG Windows]
    C --> D[CB2_Credits]
    D --> E[Task_UpdatePage]
    D --> F[Bike/ShowMons tasks]
    F --> G[DeterminePokemonToShow]
    D --> H[TheEnd tasks]
    H --> I[SoftReset]
```

## 4. Défauts, bugs & risques techniques
- **Élevée — `src/credits.c:1732-1752` — `DeterminePokemonToShow` :** si aucun Pokémon n'est capturé, `numCaughtMon == 0` mais la boucle `do...while` exécute au moins une fois `Random() % sCreditsData->numCaughtMon`, donc modulo zéro/non défini en C et potentielle division par zéro à l'exécution.
- **Moyenne — `src/credits.c:470-472,1720` — `CB2_StartCreditsSequence`, `DeterminePokemonToShow` :** `sCreditsData = AllocZeroed(...)` n'est pas vérifié avant `DeterminePokemonToShow` et les accès `sCreditsData->...`; une saturation mémoire produit un déréférencement nul.
- **Moyenne — `src/credits.c:1660-1678`, `983-995` — `CreateCreditsMonSprite`, `Task_ShowMons` :** `CreateCreditsMonSprite` retourne `MAX_SPRITES` si la matrice OAM échoue, ou peut produire des IDs invalides depuis `CreateMonSprite...`/`CreateSprite`, puis `Task_ShowMons` indexe directement `gSprites[spriteId].data[3]`.

## 5. Oublis & parties incomplètes
- **Faible — `src/credits.c:68,86,96,99,644,1236` — champs inutilisés :** `data[8]-[10]`, `unused[7]`, `sUnkVar`, `sUsedSpeedUp` et certains champs task sont explicitement jamais lus ou conservés pour compatibilité.
- **Faible — `src/credits.c:728-733` — timing THE END :** un commentaire indique que `235` est augmenté à `215` pour arriver sur le beat final; la constante reste manuellement calibrée et commentée comme un ajustement possible, sans calibration centralisée.

## 6. Code bizarre / à revoir
- **Faible — `src/credits.c:79-91` — `CreditsData`/`CreditsEntry` :** la structure mélange données défilantes, liste temporaire, compteurs et un tableau `unused[7]`; `CreditsEntry.unk` n'est jamais lu.
- **Faible — `src/credits.c:1357-1448` — chemins GBA/SDL2 dupliqués :** l’écran THE END conserve deux implémentations très différentes en parallèle, avec des offsets tile/palette reproduits dans chaque branche.
