# `battle_anim_effects_1.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_effects_1.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adaptation liée à l’écran large 16:9 via `DISPLAY_WIDTH` pour le Trick Bag; les autres changements visibles sont surtout l’intégration moderne avec `battle_anim_internal.h`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fichier central très large regroupant une vaste collection d’effets génériques battle: particules, orbes, graines, fleurs, objets, coups/entailles, notes, bulles, Lock-On, transformations, Leaf Blade, Shrink, Skull Bash, Double Team, Conversion, Moonlight et autres transitions visuelles.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Exportent des `SpriteTemplate`, fonctions callbacks publiques `AnimTask_*` et `AnimMove*`, appelées depuis `data/battle_anim_scripts.s` et `asm/macros/battle_anim_script.inc`. Les callbacks lisent leurs paramètres dans `gBattleAnimArgs` via `CMD_ARGS`, initialisent des sprites/tasks et rendent la main aux compteurs battle quand les animations se terminent.
- **Structures & état global :** Manipule massivement `gBattleAnimArgs`, `gTasks`, `gSprites`, battlers/partenaires, fenêtres/blends GPU, palettes objets, RNG, sons, rotations affines et buffers GBA. Les données locales incluent `sFrenzyPlantRootData`, tables de templates/animation, coordonnées Trick Bag, couleurs musicales et compteurs dans `sprite->data[]/task->data[]`.
- **Fonctions clés :** Les callbacks Orbs/Powder/Leaf/Seed/Flower gèrent translations linéaires, sinusoidales ou arques; les fonctions Item/Bag/Present gèrent les trajectoires; les callbacks Slices/Whip/Cut positionnent des effets sur attacker/target; les tasks Leaf Blade, Lock-On, Skull Bash, Double Team, Conversion et Moonlight modifient sprites, affine, palettes, BG et blend; les notes utilisent plusieurs palettes cycliques.
- **Interactions avec le reste du dépôt :** Dépend de [battle_anim_internal.h](battle_anim_internal.h.md), [battle_anim.c](battle_anim.c.md), `battle_anim_mons.c`, `battle_interface.h`, `palette.c`, `scanline_effect.c`, `gpu_regs.h`, `random.h`, `trig.h`, `sound.h`, `task.c` et `sprite.c`, ainsi que des macros/scripts battle.

```mermaid
flowchart TD
  BattleScript[data/battle_anim_scripts.s] --> Calls[createsprite/createvisualtask]
  Calls --> Args[gBattleAnimArgs]
  Args --> SpriteCallbacks[Callbacks sprite]
  Args --> VisualTasks[Visual tasks]
  SpriteCallbacks --> SpriteState[sprite.data + affine]
  VisualTasks --> SpriteState
  VisualTasks --> GPU[Palette/blend/BG/window]
  SpriteState --> Cleanup[DestroyAnimSprite/Task]
  GPU --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Faible — `src/battle_anim_effects_1.c:2812-2831,3614-3615,4340-4341,4847-4857` : plusieurs tâches/callbacks utilisent `gBattleAnimArgs[7]` comme flag interne `0xFFFF` avec des commentaires `TODO`, sans nommage ni registre défini dans ce fichier. Un script/tâche peut écraser cet emplacement ou ne pas produire la valeur attendue, laissant la synchronisation anim bloquée sans validation explicite.
- Faible — `src/battle_anim_effects_1.c:5171-5210` : `AnimTask_DoubleTeam` utilise l’indice retourné par `AllocSpritePalette` directement comme handle sans vérifier `0xFF`; une allocation échouée pourrait produire une palette hors plage avant copie/blending.

## 5. Oublis & parties incomplètes
- `src/battle_anim_effects_1.c:25` : `sFrenzyPlantRootData` est écrite par `AnimFrenzyPlantRoot` mais aucune lecture n’est trouvée dans le fichier.
- `src/battle_anim_effects_1.c:1130-1143,1205-1206,1327-1328,1455-1456,1564-1566` : plusieurs templates sont explicitement marqués `Unused`, dont Sliding Hit, Flickering Punch, Circling Music Note, Bubble Burst et Tip Mon.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_anim_effects_1.c:2296-2307,2735,2812-2813,4847-4857` : le fichier réemploie `gBattleAnimArgs[7]` comme canal de résultat de tâches, mais les commentaires indiquent eux-mêmes le caractère provisoire du contrat. Cela rend les terminaisons difficiles à auditer sans nommage central.
- Faible — `src/battle_anim_effects_1.c:2957-2977` : `moveAlongLinearPath` réutilise des champs `sprite->data[5..7]` avec des paquets start/end/time encodés sur 8/8/16 bits, une représentation compacte mais fragile aux coordonnées hors 255 ou aux temps trop grands.
