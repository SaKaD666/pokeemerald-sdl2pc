# `reshow_battle_screen.c`

## 1. Carte d'identité
- **Fichiers :** `src/reshow_battle_screen.c`, `include/reshow_battle_screen.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`Bg_ResetDynamicResources(); Gfx_ResetLayers();` à la ligne 67 lors de la migration `gfxAtlas`, et `BATTLE_PLAYER_MON_Y_SHIFT` à la ligne 250)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Reconstruit entièrement la scène graphique de combat (BGs, fenêtres, boîtes de texte, sprites des Pokémon/dresseurs, barres de PV, ombres et curseur d'action) lorsqu'on revient d'un sous-menu ouvert pendant un combat (Équipe, Sac, Pokébloc, Résumé Pokémon).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `ReshowBattleScreenAfterMenu()` (`src/reshow_battle_screen.c:32`) désactive le transfert de palette, réinitialise les callbacks HBlank/VBlank et la mosaïque, remet à zéro `gBattleScripting.reshowMainState` / `reshowHelperState`, puis installe `CB2_ReshowBattleScreenAfterMenu` comme `MainCallback2`.
  - `CB2_ReshowBattleScreenAfterMenu()` (`src/reshow_battle_screen.c:43-171`) exécute une machine à états séquentielle (états `0` à `19` + `default`) : réinitialisation des BGs/fenêtres, `Bg_ResetDynamicResources(); Gfx_ResetLayers();`, chargement du décor et de la boîte de dialogue, reset des sprites/palettes, chargement des barres de PV (`BattleLoadAllHealthBoxesGfx`), chargement et création des sprites des 4 combattants (`LoadBattlerSpriteGfx`, `CreateBattlerSprite`), création des barres de PV (`CreateHealthboxSprite`), ombres ennemies, curseur d'action et indicateur sans-fil, puis restauration de `VBlankCB_Battle` et passage à `BattleMainCB2`.
- **Structures & état global :**
  - Lit/écrit `gBattleScripting.reshowMainState`, `gBattleScripting.reshowHelperState`, `gBattlersCount`, `gBattlerPartyIndexes`, `gBattlerSpriteIds`, `gHealthboxSpriteIds`, `gBattleSpritesDataPtr`, `gBattle_BG0_X..gBattle_BG3_Y`, `REG_BG1CNT`/`REG_BG2CNT`.
- **Interactions avec le reste du dépôt :**
  - Appelé par `CB2_SetUpReshowBattleScreenAfterMenu` / `CB2_SetUpReshowBattleScreenAfterMenu2` (`src/battle_controller_player.c:1639-1647`), `src/battle_script_commands.c:5459`, `src/party_menu.c:6179`, `src/item_menu.c:580-582,2461`, `src/battle_pyramid_bag.c:361`, `src/pokeblock.c:481`.
  - Utilise `Bg_ResetDynamicResources()` ([`bg.c`](bg.c.md)) et `Gfx_ResetLayers()` ([`gfx.c`](../couche-sdl2/gfx.c.md)).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Stub vide :** `ReshowBattleScreenDummy()` (`src/reshow_battle_screen.c:27-30`) est une fonction vide conservée pour compatibilité avec `battle_controller_player.c:1395`, `battle_controller_wally.c:272` et `party_menu.c:5835,5842`.

## 6. Code bizarre / à revoir
- **Vérification `battler` vs `position` :** `LoadBattlerSpriteGfx()` (`src/reshow_battle_screen.c:195, 197`) compare `battler == B_POSITION_PLAYER_LEFT` (avec commentaire `// Should be checking position, not battler.` hérité de `pret`).
- **Duplication :** `CreateBattlerSprite()` (`src/reshow_battle_screen.c:220-271`) duplique le bloc de création de sprite Pokémon entre le côté ennemi et le côté joueur.
