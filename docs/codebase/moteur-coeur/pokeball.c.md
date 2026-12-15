# `pokeball.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokeball.c`, `include/pokeball.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — Adaptation de `LoadBallGfx()` à `PLATFORM_SDL2` via `GetSpriteTilePtrByTile` + `LZ77UnCompWram` (`ebc14a21d`), ajout de `BATTLE_PLAYER_MON_Y_SHIFT` dans `Task_DoPokeballSendOutAnim()` (`a735b6e58`), et utilisation de `PaletteMask` dans `include/pokeball.h`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère les graphismes, palettes, templates de sprites et animations des 12 types de Poké Balls (`BALL_POKE` à `BALL_PREMIER`) : lancer et capture en combat, envoi des Pokémon du joueur et de l'adversaire, libération de Pokémon (écran titre, échange), et animations de la barre de PV (`StartHealthboxSlideIn`, `DoHitAnimHealthboxEffect`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `DoPokeballSendOutAnimation()` est appelé par les contrôleurs de combat (`battle_controller_player.c`, `battle_controller_opponent.c`, etc.) pour lancer l'envoi d'un Pokémon.
  - `LoadBallGfx()` / `FreeBallGfx()` sont appelés par `src/battle_anim_throw.c:707,714` (via `data/battle_anim_scripts.s`), `src/pokemon_summary_screen.c:4587`, et en interne.
  - `CreatePokeballSpriteToReleaseMon()` est appelé par `src/main_menu.c:1503` et `src/trade.c:3889,4399`.
- **Structures & état global :**
  - Tables constantes `gBallSpriteSheets[POKEBALL_COUNT]`, `gBallSpritePalettes[POKEBALL_COUNT]`, `gBallSpriteTemplates[POKEBALL_COUNT]`.
  - Manipule `gSprites`, `gTasks`, `gBattleSpritesDataPtr`, `gDoingBattleAnim`.
- **Fonctions clés :**
  - `LoadBallGfx(u8 ballId)` : charge la feuille de tuiles et la palette si absentes (`SPRITE_TILE_NONE`), puis décompresse `gOpenPokeballGfx` à l'offset `var + 8` tuiles via `GetSpriteTilePtrByTile()` + `Alloc()`/`LZ77UnCompWram()`/`memcpy()`/`Free()` sous `PLATFORM_SDL2`.
  - `FreeBallGfx(u8 ballId)` : libère tuiles et palette par tag.
  - `DoPokeballSendOutAnimation(s16 pan, u8 kindOfThrow)` : crée `Task_DoPokeballSendOutAnim` (utilise `BATTLE_PLAYER_MON_Y_SHIFT` pour `POKEBALL_PLAYER_SENDOUT`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- `src/pokeball.c:411-420` : bloc de lancer inutilisé dans `Task_DoPokeballSendOutAnim` (commenté `// this will perform an unused ball throw animation`, hérité de `pret`).
