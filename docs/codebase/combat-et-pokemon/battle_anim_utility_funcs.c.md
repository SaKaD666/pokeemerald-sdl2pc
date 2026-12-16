# `battle_anim_utility_funcs.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_utility_funcs.c`, `include/battle_anim.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migrations graphiques SDL2 étendues: masque BG à écran 16:9, table de tuiles miroirée sur les 1024 cellules basses/hautes, overflow du BG désactivé au cleanup, nettoyage explicite sans bascule XOR historique et palette/masque étendu via `PaletteMask`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Regroupe les helpers génériques du moteur d'animation de combat: blends de palettes, traces fantômes, écran Curse, animations de statistiques, flash, déplacement de BG, copies palettes, masques de scrolling Pokémon, helpers de battler/cible et visibilité temporaire.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** La majorité des fonctions sont des visual tasks appelées depuis `data/battle_anim_scripts.s`; les fonctions d'état avancent via `gTasks[].func`. `StartMonScrollingBgMask` est appelée directement par les animations visuelles avec ressources gfx/tilemap/palette.
- **Structures & état global :** `gBattleAnimArgs`, `gTasks`, `gSprites`, `gBattleSpritesDataPtr`, `gMonSpritesGfxPtr->buffer`, registres GPU, palettes fade/unfaded et structures `AnimStatsChangeData` allouées en EWRAM.
- **Fonctions clés :** `StartBlendAnimSpriteColor/AnimTask_BlendSpriteColor_Step2` applique les blends selon masque; `AnimTask_TraceMonBlended` clone les battler sprites; `InitStatsChangeAnimation/StatsChangeAnimation_Step*` instancie les copies Pokémon et le masque d'arrière-plan; `AnimTask_Flash` fait un flash palette; `StartMonScrollingBgMask/UpdateMonScrollingBgMask` anime un masque BG large et les fades; les fonctions `CopyPal*` lisent/écrivent la palette sauvegardée.
- **Interactions avec le reste du dépôt :** utilisée par tous les scripts battle anim, dépend de [battle_anim_mons.c](battle_anim_mons.c.md), [battle_anim_status_effects.c](battle_anim_status_effects.c.md), `battle_anim.c`, `battle_bg.c`, `palette.c`, `sprite.c`, `gpu_regs.c`, `malloc.c` et les tables graphiques de `battle_anim`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Utility[Task/helper]
  Utility --> Blend[Palette/BG/sprite]
  Utility --> Stats[Stat change copy/mask]
  Utility --> Palette[Backup/unfaded/faded]
  Blend --> Cleanup[Reset BG / free sprite / task]
  Stats --> Cleanup
  Palette --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_utility_funcs.c:984-1007` : `AnimTask_CopyPalUnfadedToBackup` et `CopyPalUnfadedFromBackup` n'encadrent pas `gBattleAnimArgs[1]` avant l'indice `gMonSpritesGfxPtr->buffer[arg * 16]`; un script peut dépasser la taille `MON_PIC_SIZE * MAX_MON_PIC_FRAMES` et lire/écrire hors du buffer sauvegardé.
- Moyenne — `src/battle_anim_utility_funcs.c:405-417,557-604` : `InitStatsChangeAnimation` alloue un pointeur global singleton `sAnimStatsChangeData` sans vérifier qu'une animation précédente ne l'a pas déjà alloué; une seconde instance peut écraser le pointeur, puis le cleanup du premier libère l'état utilisé par les autres.
- Moyenne — `src/battle_anim_utility_funcs.c:795-930` : `StartMonScrollingBgMask` crée des copies invisibles puis le cleanup les détruit sans vérifier `SPRITE_NONE`; `CleanupMonScrollingBgMask` peut donc indexer une sentinelle si la création échoue.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_utility_funcs.c:795` : le paramètre `unused` est explicitement `UNUSED`, conservé uniquement pour la signature historique et sans rôle documenté dans le script.
- Faible — `src/battle_anim_utility_funcs.c:946-952` : `AnimTask_AllocBackupPalBuffer` ne vérifie pas le retour d'`AllocZeroed` avant d'exposer le pointeur `gMonSpritesGfxPtr->buffer`; les fonctions suivantes retombent sur `NULL`, mais l'échec n'est pas enregistré.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_utility_funcs.c:795-927` : le masque scrolling écrit manuellement `1024 + y*32+x` avec XOR `0x400`, une adaptation 16:9 SDL2 dépendante du layout d'une tilemap 32x64 en mémoire.
- Faible — `src/battle_anim_utility_funcs.c:1055-1075` : `AnimTask_SetAttackerInvisibleWaitForSignal` décrémente directement `gAnimVisualTaskCount` puis détruit avec `DestroyTask` sans appeler `DestroyAnimVisualTask`; cette convention historique distingue un task de signal mais rend les compteurs fragiles lors d'interruptions.
