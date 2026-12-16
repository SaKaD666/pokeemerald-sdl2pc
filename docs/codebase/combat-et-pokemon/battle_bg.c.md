# `battle_bg.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_bg.c`, `include/battle_bg.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — grands adaptations SDL2: BG1 64x32, déport des UI battle sur les 320px, duplication/extension des tilemaps, offsets plateforme 16:9, reallocations framebuffer, et suppression du mode BG legacy récent.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Centralise les BG, palettes, tilemaps, fenêtres et écrans d’entrée du battle: terrain principal, plateforme, textbox/action/move, modes Arena, écran VS link, environnements et animations d’entrée.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** appelé depuis `battle_main.c`, `reshow_battle_screen.c`, les contrôleurs battle et `evolution_scene.c`; initialise les BG au démarrage battle puis charge les ressources pour chaque étape/scène.
- **Structures & état global :** `BgTemplate gBattleBgTemplates`, templates fenêtre standard/Arena, table `sBattleEnvironmentTable`, buffers tilemap BG0/BG1/BG2/BG3, offsets `gBattle_BG*`, palettes et `gBattleStruct` pour l’écran VS.
- **Fonctions clés :** `BattleInitBgsAndWindows`, `InitBattleBgsVideo`, `LoadBattleMenuWindowGfx`, `LoadBattleTerrainTilemap`, `DrawMainBattleBackground`, `LoadBattleTextboxTilemap`, viewport action/move/message, `DrawBattleEntryBackground`, `LoadChosenBattleElement`, `InitLinkBattleVsScreen`.
- **Interactions avec le reste du dépôt :** [battle_main.c](battle_main.c.md), [battle_anim.c](battle_anim.c.md), [battle_anim_mons.c](battle_anim_mons.c.md), [reshow_battle_screen.c](../?reshow_battle_screen.c), `battle_message.c`, `bg.c`, `menu.c`, `window.c`, `palette.c`, `day_night.c`, `graphics.h`.

```mermaid
flowchart TD
  Setup[battle_main/reshow] --> Init[BattleInitBgsAndWindows]
  Init --> Bgs[BG0-3/window templates]
  Setup --> Load[LoadBattleTextboxAndBackground]
  Load --> Textbox[tiles/tilemap/palette]
  Load --> Terrain[DrawMainBattleBackground]
  Terrain --> Env[table environments/map scene]
  Entry[DrawBattleEntryBackground] --> Intro[anim terrain / VS link]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_bg.c:1077-1104` : `InitLinkBattleVsScreen` utilise `AllocSpritePalette(TAG_VS_LETTERS)` puis crée directement les deux sprites VS sans vérifier l’échec de palette ni `MAX_SPRITES`. Une allocation saturée peut indexer une entrée sentinelle dans `gSprites` immédiatement après.
- Faible — `src/battle_bg.c:797-850` : `LoadBattleTerrainTilemap` décompresse un tilemap 64x32 et écrit plusieurs formats/blocs manuellement sans validation explicite du pointeur retourné ni bornes locales autour de `column`, `destY` et les copies 16/32 tiles.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_bg.c:704-720` : `UnusedBattleInit`/`CB2_UnusedBattleInit` sont explicitement `UNUSED` et sans appel actif identifié; `sUnrefArray` à `src/battle_bg.c:41` est également sans référence.

## 6. Code bizarre / à revoir
- Haute — `src/battle_bg.c:986-1080,1128-1190` : le fork a étendu manuellement le tilemap BG0 64x64 en blocs de 32, dupliquant/collant lignes message/action/move; les fonctions viewport sauvegardent/restaurent des lignes sans masque central des dimensions ou registres natifs.
- Faible — `src/battle_bg.c:612-702` : la table d’environnements duplique Building/Plain/plusieurs stades sans données communes, mais ce schéma reflète les palettes/assets spécialisés.
