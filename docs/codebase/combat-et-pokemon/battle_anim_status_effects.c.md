# `battle_anim_status_effects.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_status_effects.c`, `include/battle_anim.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration graphique SDL2: remplacement de `0xFFFF` par `SPRITE_TILE_NONE` dans `AnimTask_FrozenIceCube`; le reste provient du moteur historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente les effets graphiques liés aux conditions, aux statuts persistants et aux changements de statistiques: orbes/étincelles météo, cube de glace, flashs cercle, animations de statistiques et orchestration des scripts de statut.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `LaunchStatusAnimation` est appelé par `battle_gfx_sfx_util.c` pour les statuts actifs; les autres fonctions sont créées comme tâches ou templates depuis les scripts d'animation. `Task_DoStatusAnimation` surveille la fin du script et remet `statusAnimActive` à faux.
- **Structures & état global :** `gBattleAnimTarget/Attacker`, `gSprites`, `gTasks`, `gBattleSpritesDataPtr`, `gPlttBufferFaded`, les registres BLDCNT/BLDALPHA, les tags de sprites/palettes et la table `gBattleAnims_StatusConditions`.
- **Fonctions clés :** les templates Weather Ball/Sparkle pilotent les callbacks de mouvement; `Task_FlashingCircleImpacts` crée dix impacts et un fondu de palette, mais est `UNUSED`; `AnimTask_FrozenIceCube` réalise une séquence blend/palette/cleanup avec sous-sprites; `AnimTask_StatsChange` convertit les IDs statutistiques et lance `InitStatsChangeAnimation`; `LaunchStatusAnimation` raccorde le script au task de fin.
- **Interactions avec le reste du dépôt :** appelée depuis [battle_gfx_sfx_util.c](battle_gfx_sfx_util.c.md); dépend de [battle_anim_mons.c](battle_anim_mons.c.md), `battle_anim.c`, `battle_gfx_sfx_util.c`, `decompress.c`, `gpu_regs.c`, `palette.c`, `sprite.c`, `trig.c`, `util.c` et `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Battle[battle_gfx_sfx_util.c] --> Launch[LaunchStatusAnimation]
  Launch --> Script[gBattleAnims_StatusConditions]
  Launch --> Task[Task_DoStatusAnimation]
  Script --> Visual[IceCube / stats / sprites]
  Visual --> State[gTasks / gSprites / palettes]
  Task --> Cleanup[statusAnimActive=false]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_status_effects.c:273-321` : `Task_FlashingCircleImpacts` est conservée comme fonction `UNUSED`, mais elle ne vérifie pas que `CreateSprite` retourne `SPRITE_NONE` ni que `battlerSpriteId` est valide avant d'indexer `gSprites`; elle termine aussi en lisant `spriteId` après la boucle comme dernier sprite potentiellement invalide.
- Moyenne — `src/battle_anim_status_effects.c:381-478` : `AnimTask_FrozenIceCube` indexe directement le sprite créé sans vérifier sa validité et récupère `IndexOfSpritePaletteTag`; une création impossible ou une palette absente peut produire `SPRITE_NONE`/un index invalide avant les accès `gSprites`/`gPlttBufferFaded`.
- Moyenne — `src/battle_anim_status_effects.c:543-550` : `LaunchStatusAnimation` ne valide ni `battler` ni `statusAnimId`; `battler` devient simultanément attacker/target et peut indexer la table santé dans `Task_DoStatusAnimation`; `statusAnimId == 9` est connu sans animation réelle (`B_ANIM_STATUS_WRAPPED`).

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_status_effects.c:38-72,103-117,148-157,273-321` : quatre templates/fonctions sont explicitement inutilisés ou marqués `UNUSED` (`sFlickeringOrb*`, `sFlickeringFoot`, `sFlickeringImpact`, `Task_FlashingCircleImpacts`) sans appel actif vérifié.
- Faible — `src/battle_anim_status_effects.c:452` : `B_ANIM_STATUS_WRAPPED` est déclaré avec la note « does not actually exist », mais `LaunchStatusAnimation` peut quand même l'envoyer à la table qui contient seulement neuf entrées, la 10e étant absente.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_status_effects.c:381-478` : la séquence du cube utilise quatre callbacks et plusieurs compteurs `data[1..4]/data[15]` pour piloter des registres, une palette et un sprite; il n'y a pas de machine d'état nommée ni de phase explicite.
- Faible — `src/battle_anim_status_effects.c:482-539` : `AnimTask_StatsChange` couvre les statuts par un long switch et ajoute des constantes `STAT_ANIM_PAL_*` sans garde compile-time reliant le nombre de statuts aux cases.
