# `battle_anim_fire.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_fire.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adaptation de Sunny Day à `DISPLAY_WIDTH/HEIGHT`, remplacement des offsets tile natifs par `OffsetSpriteTile`, et suppression des garde-fous GBA récents.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les effets Fire spécialisés: flammes spirales, plume/flamme large, Ember/Burn, Fire Blast, Eruption, Will-O-Wisp, Heat Wave, fond coloré, et secousses ciblées.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les `SpriteTemplate` sont instanciés depuis `data/battle_anim_scripts.s`; les tasks Eruption/Heat Wave/blends/shakes viennent de `createvisualtask`.
- **Structures & état global :** Manipule `gBattleAnimArgs`, `gTasks`, `gSprites`, battlers/partenaires, palettes, offsets fixed-point, tile/affine, sons et registres battle.
- **Fonctions clés :** spirales/rings/cross, large flames, Sunlight, Fire Blast, launch/falling eruption rocks, Will-O-Wisp, Heat Wave target motion, blend BG et shake pattern.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_effects_1.c](battle_anim_effects_1.c.md) pour Weather Ball/common translations, [battle_anim_normal.c](battle_anim_normal.c.md), `palette.h`, `trig.h`, `gpu`/task/sprite modules, scripts battle.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> SpriteTemplates[Fire SpriteTemplates]
  Script --> Tasks[Fire visual tasks]
  SpriteTemplates --> Args[gBattleAnimArgs]
  Tasks --> Args
  Args --> Motion[Spirales/arcs/projectiles]
  Args --> Palette[Blend/palette]
  Tasks --> Eruption[Rocks affine/motion]
  Motion --> Cleanup[Destroy/free sprite]
  Eruption --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_fire.c:994-1017` : `UpdateEruptionLaunchRockPos` considère `sprite->y > 120` comme hors écran pour rendre les rochers invisibles. Le port utilise désormais `DISPLAY_HEIGHT=180`; les roches tombant entre les lignes 121 et 179 peuvent ne jamais devenir invisibles à la bonne hauteur et rester actives plus longtemps que prévu.

## 5. Oublis & parties incomplètes
- `src/battle_anim_fire.c:165-199,296-312` : l’ember plume, le small ember, leurs animations/callbacks et les tables affines une fois associées sont explicitement unused.
- `src/battle_anim_fire.c:1336` : `tShakeOffset` est stocké mais jamais lu; la tâche lit directement `gBattleAnimArgs[1]` pour chaque oscillation.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_fire.c:922-1017` : Eruption mélange fixed-point 8-bit, états launch stage, gravité quadratique, task counters et destruction par visibilité; le comportement dépend fortement de plusieurs compteurs non nommés.
- Faible — `src/battle_anim_fire.c:1344-1370` : Shake pattern encode `dir` via deux tables de 16 valeurs mais n’en utilise que les 10 premières; les autres 6 entrées sont mortes pour l’implémentation actuelle.
