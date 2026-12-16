# `battle_anim_effects_3.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_effects_3.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — suppressions des chemins GBA conditionnés par `PLATFORM_SDL2`, notamment spotlight, Morning/Doom Desire light beams, Sweet Scent et offsets de plateformes; les adaptations restent centrées sur les dimensions/positions 16:9 natives.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Troisième ensemble majeur d’effets battle. Il couvre fumée, halos/yeux, piques, Leer, clap, Rapid Spin, Tri-Attack, Baton Pass, étoiles, confetti, Reversal, Memento-like silhouettes, Role Play, Acid Armor, souvenirs, façade, odor sleuth, Teeter Dance, météores, recycle et plusieurs effets météo/retour d’état.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SpriteTemplate` sont instanciés par les scripts battle; les fonctions `AnimTask_*` sont lancées par visual tasks. Les callbacks lisent `gBattleAnimArgs`, manipulent battlers/sprites puis rendent au moteur battle via compteurs/callback data.
- **Structures & état global :** Manipule `gBattleAnimArgs`, `gTasks`, `gSprites`, battlers/partenaires, scanline buffers, palettes, BG1/BG2, fenêtres GPU, registre mosaic/blend, copies de mon, weather, party/species/transforms.
- **Fonctions clés :** effets sprite (smoke, halo, mean look, spikes, fang, claps, confetti, stars); tasks Spotlight/Morning Sun/Doom Desire/Role Play/Acid Armor/Rapid Spin; clones de mon/silhouettes, mouvements sweat droplets, Facade blend, status/weather queries.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_effects_1.c](battle_anim_effects_1.c.md), [battle_anim_effects_2.c](battle_anim_effects_2.c.md), `battle_bg.c`, `bg.c`, `scanline_effect.c`, `palette.c`, `gpu_regs.h`, `graphics.h`, scripts/macros battle.

```mermaid
flowchart TD
  BattleScripts[data/battle_anim_scripts.s] --> SpriteTask[SpriteTemplate/AnimTask]
  SpriteTask --> Args[gBattleAnimArgs]
  SpriteTask --> Battlers[gBattlers/gSprites]
  SpriteTask --> GPU[BG/window/blend/mosaic]
  SpriteTask --> Scanline[gScanlineEffectRegBuffers]
  GPU --> Cleanup[Destroy sprite/task]
  Scanline --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_effects_3.c:1790-1880` : `AnimTask_RapinSpinMonElevation` calcule `task->data[0]=y+36` puis `task->data[2]=y-33` sans clamp supérieur à `DISPLAY_HEIGHT`. Un battler près du bas peut écrire ou parcourir des indices scanline supérieurs à 179 sur le buffer 16:9, contrairement aux données de la fenêtre native.
- Faible — `src/battle_anim_effects_3.c:5188-5196` : plusieurs sous-chemins d’U-turn utilisent `gBattleAnimArgs[7]=0xFFFF` comme signal implicté pour une tâche, comme dans les effects_1/2. Aucun producteur/consommateur local ne vérifie le contrat hors du script.

## 5. Oublis & parties incomplètes
- `src/battle_anim_effects_3.c:722,1075,1097,5241` : palette inconnue, star burst et item-bag steal restent inutilisés, avec une palette/assets résiduelle `sUnusedPalette` et un callback `AnimUnusedItemBagSteal` sans appel actif.
- `src/battle_anim_effects_3.c:2812,4002` : deux arguments sont explicitement documentés comme inutilisés dans les callbacks concernés.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_anim_effects_3.c:1686-1696,2382-2469,2569-2653,2815-2820` : le fork a uniformisé plusieurs branches Spotlight/Morning Sun/Doom Desire/Sweet Scent hors des garde-fous GBA; les effets 16:9 sont désormais inconditionnels, ce qui nécessite une validation contest/battle croisée.
- Faible — `src/battle_anim_effects_3.c:3310-3431` : Acid Armor initialise 180 lignes en deux champs 32-bit puis modifie les scanlines par offsets paire/impaire; la dépendance entre hauteur, indices `*2` et DMA doit rester synchronisée avec `DISPLAY_HEIGHT`.
