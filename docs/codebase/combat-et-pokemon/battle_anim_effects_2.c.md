# `battle_anim_effects_2.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_effects_2.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration récente supprimant les garde-fous `#ifdef PLATFORM_SDL2` dans `AnimTask_ScaryFace`, et adaptations liées aux APIs de palettes/matrices/allocation battle modernes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Deuxième grand ensemble d’effets battle génériques. Il implante les anneaux, explosions, pincer/Griffe, pièces, graines, tornades, œuf, coeurs, notes musicales, transformations de battler, Sketch, Splash, Thrash, Speed Dust, ExtremeSpeed, Scary Face et Uproar.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates sont instanciés par les scripts/ macros battle; les tâches publiques sont lancées par `createvisualtask`. Les callbacks lisent `gBattleAnimArgs` ou reprennent les battlers courants.
- **Structures & état global :** Manipule `gTasks`, `gSprites`, `gBattleAnimArgs`, battlers, palettes/graphic buffers, matrices OAM, priorités, registres BG/blend/window, scanline buffers et RNG.
- **Fonctions clés :** mouvements circulaires/elliptiques, anneaux, projectiles et pinces; clones Minimize avec allocation OAM; scanline effects pour Sketch; tâches Stretch/Withdraw/Splash/Thrash/FakeOut/ExtremeSpeed; chargement/libération palettes notes; fond Attract/Scary Face.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_effects_1.c](battle_anim_effects_1.c.md), `battle_anim_mons.c`, `scanline_effect.c`, `palette.c`, `sprite.c`, `task.c`, `math_util.c`, GPU regs et scripts battle.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Sprites[SpriteTemplate]
  Script --> Tasks[AnimTask_*]
  Sprites --> Args[gBattleAnimArgs]
  Tasks --> Args
  Args --> Motion[Projectiles/anneaux/transforms]
  Tasks --> GPU[Blend/BG/window/scanline]
  Tasks --> Alloc[Palettes/matrices/clones]
  Motion --> Cleanup[Destroy]
  GPU --> Cleanup
  Alloc --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_effects_2.c:3026-3033` : `AnimTask_LoadMusicNotesPals` appelle `AllocSpritePalette` trois fois puis utilise les valeurs éventuellement `0xFF` comme indices OBJ sans contrôle. L’échec d’allocation peut conduire à `OBJ_PLTT_ID(0xFF)` et à une écriture hors zone palette.
- Moyenne — `src/battle_anim_effects_2.c:2380-2430` : `AnimTask_SketchDrawMon` n’applique qu’une borne basse `i >= 0` avant l’écriture du scanline buffer, mais ne borne pas `task->data[0]-0x40` ni la ligne supérieure à `task->data[0]`. Sur écran 16:9, une coordonnée de battler élevée peut produire des indices hors `[0,239]` ou dépasser la taille du buffer.

## 5. Oublis & parties incomplètes
- `src/battle_anim_effects_2.c:111-197,368` : plusieurs templates et fonctions circulaires/notes/clamps sont explicitement marqués `Unused`; aucune référence active n’a été trouvée.
- `src/battle_anim_effects_2.c:1879` : `arg 3: unused` est conservé dans `AnimRazorWindTornado`, sans lecture active de cet argument.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_anim_effects_2.c:2109-2153,2575-2588` : Minimize/Soft Boiled utilisent des allocations OAM/palettes puis des destructions croisées; l’erreur d’allocation est nettoyée par matrice/pal, mais le suivi des compteurs de clones dépend fortement des callbacks.
- Faible — `src/battle_anim_effects_2.c:3328-3400` : `AnimTask_ScaryFace` a vu ses branches SDL2 conditionnelles supprimées récemment. Le comportement écran-screen-size est désormais uniforme; cette modification doit être testée visuellement en contest et battle.
