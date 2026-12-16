# `battle_anim_normal.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_normal.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — plusieurs types de masques palettes ont été migrés vers `PaletteMask`/`StorePaletteMask`/`LoadPaletteMask` dans la migration SDL2 des sous-systèmes battle; les templates sprites, les callbacks, les tremblements et les routines de hit splat sont surtout préservés du dépôt pret historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les effets d’animation ordinaires utilisés par les moves normaux et génériques. Il expose des `SpriteTemplate` pour confusion, blend simple ou complexe, tremblements, impacts, hit splats, scintillements et impacts croisés. Il fournit aussi des visual tasks pour cycler les couleurs, exclure certains battlers, sélectionner une palette par tag, inverser/tinter les palettes et secouer les plateformes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates sont créés par les scripts battle via `createsprite`, et les fonctions publiques `AnimTask_*` sont lancées via `createvisualtask` depuis `data/battle_anim_scripts.s`. Chaque sprite/task lit ses paramètres dans `gBattleAnimArgs` au démarrage grâce à `CMD_ARGS`.
- **Structures & état global :** Le fichier manipule `gBattleAnimArgs`, `gTasks`, `gSprites`, `gPaletteFade`, les offsets `gBattle_BG3_X/Y`, `gSpriteCoordOffsetX/Y`, les palettes objet/BG, les IDs de battler et les templates d’animation. Les données de sprite utilisent les champs `data[]` avec des macros locales pour représenter timers, délais, masques, couleurs et pointeurs stockés.
- **Fonctions clés :** `AnimConfusionDuck`/`_Step` anime une palette orbitale; `AnimSimplePaletteBlend` et `AnimComplexPaletteBlend` pilotent les fades palette; `AnimTask_Blend*` cyclient des palettes avec restauration; `AnimTask_FlashAnimTagWithColor` flash une palette d’animation; `AnimShakeMonOrBattlePlatforms` applique une oscillation à un mon ou au BG; `AnimTask_ShakeBattlePlatforms` secoue le plateau; les fonctions `AnimHitSplat*`, `AnimCrossImpact` et `AnimFlashingHitSplat` positionnent, dimensionnent ou détruisent les effets visuels.
- **Interactions avec le reste du dépôt :** Dépend de [battle_anim_internal.h](battle_anim_internal.h.md) pour `CMD_ARGS`, de [battle_anim.c](battle_anim.c.md) pour `gBattleAnimArgs` et l’ordonnancement des visual tasks, de `palette.c`/`palette.h` pour les fades et masques, de `task.c`/`sprite.c` pour les callbacks, et de `asm/macros/battle_anim_script.inc` plus `data/battle_anim_scripts.s` pour les appels publics.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Spawn[createsprite/createvisualtask]
  Spawn --> Args[gBattleAnimArgs]
  Args --> Template[SpriteTemplate ou AnimTask]
  Template --> Sprite[Animations/callbacks sprite]
  Template --> Task[Tasks palette/tremblement]
  Sprite --> Counts[Compteurs battle_anim]
  Task --> Counts
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_normal.c:850-858` : dans `AnimShakeMonOrBattlePlatforms`, `sprite->sShakeDuration` reçoit `cmd->shakeTimer` au lieu de `cmd->shakeDuration`. Les scripts distinguent explicitement `shake_timer` (délai initial/récurrent) et `shake_duration` (durée totale) dans `asm/macros/battle_anim_script.inc:294-311`; l’inversion enregistre donc un mauvais intervalle après chaque inversion dans `src/battle_anim_normal.c:895-896`. Exemples actifs dans `data/battle_anim_scripts.s:2100,2122,2912`.
- Faible — `src/battle_anim_normal.c:917-942` : `AnimShakeMonOrBattlePlatforms_UpdateCoordOffsetEnabled` réutilise `CMD_ARGS` avec quatre arguments nommés, mais les scripts peuvent fournir cinq champs pour les modes mon, dont `battlerSelector` est seulement lu à l’index 4. Les noms `velocity`, `shakeDuration`, `duration` ne correspondent pas aux conventions du constructeur exact et rendent la validation documentaire fragile, sans créer d’écriture mémoire hors bornes.

## 5. Oublis & parties incomplètes
- `src/battle_anim_normal.c:99-121` : `sCirclingSparkleSpriteTemplate` est déclaré `static const` et commenté Unused; aucune référence externe n’a été trouvée dans les sources C/headers/scripts vérifiés.
- `src/battle_anim_normal.c:754-784` : `AnimTask_TintPalettes` est explicitement précédé de `// Unused`; aucun appelant actif n’a été identifié dans les scripts battle.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_normal.c:433-660` : les trois variantes Blend utilisent des macros de task data et des masques différents, avec des chemins presque identiques. `BlendColorCycle`, `BlendColorCycleExclude` et `BlendColorCycleByTag` peuvent être facilement désynchronisés lors de modifications des demi-cycles ou restaurations.
- Faible — `src/battle_anim_normal.c:850-940` : les tremblements utilisent à la fois `gBattleAnimArgs`, `sprite->data[]`, pointeurs vers globals stockés dans `ptr.intPtr`, et `coordOffsetEnabled`. Cette combinaison cache le lien entre type BG/mon et champ global réellement manipulé.
