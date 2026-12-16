# `battle_anim_psychic.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_psychic.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration de libération/OAM vers `FreeSpriteOamMatrix`/`SetSpriteMatrixHandle`, adaptation des changements graphiques et palette/matrix helpers.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante les effets Psychic: murs Light Screen/Reflect/Mirror Coat/Barrier/Magic Coat, Psych Up, Bent Spoon, Amnesia, Meditate, Teleport, Imprison, Skill Swap, Red X, Extrasensory et Psycho Boost.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates et visual tasks sont appelés par `data/battle_anim_scripts.s`; les callbacks utilisent les battlers, `gBattleAnimArgs`, matrices, palettes, BG battle et scanlines.
- **Structures & état global :** Templates/affines, `gSprites`, `gTasks`, `gScanlineEffectRegBuffers`, palettes OBJ fade, offsets BG1/BG2, blend GPU et clones battler.
- **Fonctions clés :** murs défensifs avec transfert de battlers vers BG, sparkles, Bent Spoon/Question Mark/Red X, Meditate/Teleport, orbes Imprison/Skill Swap, distorsion scanline Extrasensory, clone affine transparent et Psycho Boost.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_mons.c](battle_anim_mons.c.md), [scanline_effect.c](../moteur-coeur/scanline_effect.c.md), `gpu_regs.h`, `palette.h`, `trig.h`, `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> SpriteTemplate[Templates Psychic]
  Script --> VisualTask[AnimTask_*]
  SpriteTemplate --> Args[gBattleAnimArgs]
  VisualTask --> Args
  Args --> Effects[Wall/spiral/arc/affine]
  VisualTask --> Scanline[Extrasensory scanline]
  Effects --> Cleanup[Destroy/free matrix/palette/BG]
  Scanline --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_psychic.c:990-1028` : `AnimTask_ExtrasensoryDistortion` écrit/itère les scanlines sans borne supérieure avec `task->data[14] + 64` puis `i <= task->data[15]`, calculé comme `yOffset + 32`. Pour des battlers proches du bas, `i >= 180/256` dépasse le buffer visible/alloué et peut écrire hors du modèle attendu.
- Moyenne — `src/battle_anim_psychic.c:1019-1028` : le switch de `gBattleAnimArgs[0]` ne couvre que 0,1,2. Une valeur hors plage laisse `data[11..15]` non initialisés et peut produire scanline invalide ou boucle atypique.
- Faible — `src/battle_anim_psychic.c:812-823` : `AnimTask_ImprisonOrbs_Step` écrit toujours `task->data[task->data[2] + 8]` avant de vérifier `MAX_SPRITES`, puis ne boucle que 5 entrées alors que `data[12]` crée jusqu’à 4+? `task->data[2]` atteint 5; les sentinelles sont stockées et nettoyées séparément.

## 5. Oublis & parties incomplètes
- Rien à signaler. Aucun TODO/FIXME ou stub explicite n’a été trouvé; les fonctions/ templates principaux sont reliés aux scripts.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_psychic.c:468-570` : le mur défensif mélange déplacement des battlers vers des BG, invisibilité, palette fade, rotation des couleurs dans `gPlttBufferFaded`, puis restauration BG dans plusieurs callbacks.
- Faible — `src/battle_anim_psychic.c:1050-1118` : la clone Extrasensory alloue une matrice OAM, clone le battler, puis doit synchroniser destruction, `FreeOamMatrix` et reset affine en quatre étapes de tâche.
