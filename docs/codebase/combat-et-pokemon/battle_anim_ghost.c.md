# `battle_anim_ghost.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_ghost.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migrations des palettes/tiles OAM vers les APIs étendues, remplacement de `OBJ_PLTT_ID2`/accès directs par `GetSpritePaletteHandle`, `SetSpritePaletteHandle` et `OffsetSpriteTile`, adaptation de fenêtres GPU avec `GPU_WINDOW_H_RANGE`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante les effets visuels Ghost de Confuse Ray, Night Shade, Shadow Ball, Lick, Nightmare, Spite, Destiny Bond, Curse, Grudge et quelques helpers circulaires. Les fonctions sont instanciées par les scripts d’animation des attaques ou servent de callbacks sur les sprites battler et les effets temporaires.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les scripts `data/battle_anim_scripts.s` chargent les templates/sprites ou appellent `createvisualtask`; les callbacks utilisent `gBattleAnimArgs`, `gSprites`, `gTasks`, les battlers animés et les registres GPU/palettes.
- **Structures & état global :** Templates `SpriteTemplate`, animations/affines, clones battler, tâches visuelles, matrices OAM, scanlines, fenêtres, blend/darken palettes et `gBattleAnimArgs`/`gBattleSpritesDataPtr`.
- **Fonctions clés :** `AnimConfuseRayBallBounce`/`Spiral` pilotent trajectoire et blend; `AnimTask_NightShadeClone` et `AnimTask_NightmareClone` produisent des clones affine/blended; `AnimShadowBall` interpole en trois phases; `AnimTask_SpiteTargetShadow` combine clone, palette, scanline et fenêtre BG; `AnimDestinyBondWhiteShadow` relie l’attaquant aux autres battlers; `AnimTask_CurseStretchingBlackBg` anime une fenêtre de darkening; `AnimGhostStatusSprite` anime les esprits Curse/Grudge/Nightmare; `AnimTask_GrudgeFlames` distribue six flammes autour du battler.
- **Interactions avec le reste du dépôt :** Scripts `data/battle_anim_scripts.s`, [battle_anim.c](battle_anim.c.md), `palette.h`, `gpu_regs.h`, `scanline_effect.h`, `trig.h`, `util.h`, les templates OAM globaux et les coordonnées battler.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Sprite[SpriteTemplate]
  Script --> Task[AnimTask_*]
  Sprite --> Args[gBattleAnimArgs]
  Task --> Args
  Args --> Motion[Translation/spirale/affine]
  Task --> GPU[Blend/window/palette/scanline]
  Motion --> Cleanup[DestroySprite/task/reset blend]
  GPU --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_ghost.c:413-414,440-441` : `AnimShadowBall_Step` divise par `gBattleAnimArgs[0] << 1` puis par `sprite->data[3]` sans vérifier zéro. Les divisions par `gBattleAnimArgs[0] == 0` ou un argument de durée égal à 0 peuvent provoquer une division entière par zéro; le script connu fournit 16/16/8, mais aucune validation locale n’existe.
- Moyenne — `src/battle_anim_ghost.c:770-771,831-832,853-854` : `AnimDestinyBondWhiteShadow` et `AnimTask_DestinyBondWhiteShadow_Step` divisent par `gBattleAnimArgs[1]`. Un argument 1 nul provoque une division entière par zéro; le script connu fournit 48.
- Faible — `src/battle_anim_ghost.c:599-733` : `AnimTask_SpiteTargetShadow` est une machine scanline/palette/window dont les étapes reposent sur plusieurs callbacks GPU; aucune garde centrale ne restaure ces registres si une étape est abandonnée ou si `CloneBattlerSpriteWithBlend` échoue après mutation. L’échec effectif est principalement une absence d’effet ou un registre résiduel dans des chemins interrompus atypiques.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_ghost.c:134-137,209-217` : `sAffineAnims_Unused` et `sMonMoveCircularSpriteTemplate` sont explicitement une affine inutile et un template/commenté UNUSED; `AnimMonMoveCircular` n’a pas d’appel actif identifié dans les scripts/source vérifiés.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_ghost.c:599-733` : `AnimTask_SpiteTargetShadow` mélange palette locale, clone battler, scanline, priorités BG, BLDALPHA et trois états de nettoyage dans une seule tâche à `data[0..15]`.
- Faible — `src/battle_anim_ghost.c:945-1013` : `AnimTask_CurseStretchingBlackBg` conserve des constantes GBA historiques (`40`, `72`, `112`) mêlées à `DISPLAY_WIDTH`; la progression emploie des multiplications à virgule flottante `0.0625` répétées plutôt qu’un fixed-point explicite.
