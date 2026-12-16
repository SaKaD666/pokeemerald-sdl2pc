# `battle_anim_flying.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_flying.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration des matrices OAM vers `GetSpriteMatrixHandle`/`SetOamMatrix`, libération par `FreeSpriteOamMatrix`, adaptations de bornes à `DISPLAY_WIDTH` et usages de macros palette.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante les effets Flying/génériques associés aux vents, attaques aériennes, plumes, Dive, Astro, Drill Peck, Sky Attack et plusieurs balles flottantes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates sont instanciés depuis `data/battle_anim_scripts.s`; les tasks palette Gust et Drill Peck utilisent `createvisualtask`. Les callbacks lisent `gBattleAnimArgs` et manipulent les battlers/sprites.
- **Structures & état global :** Manipule `gBattleAnimArgs`, `gTasks`, `gSprites`, les matrices OAM, palettes OBJ, battler coords/priorités, le hit-splat externe et les compteurs `gAnimVisualTaskCount`.
- **Fonctions clés :** Gust elliptique/ciblé, anneau Air Wave, Fly/Dive/Bounce balls, Falling Feather, Whirlwind, Drill Peck hit splats, Sky Attack Bird, spray/dive splash et palette Gust.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_normal.c](battle_anim_normal.c.md) pour hit splats, `palette.h`, `trig.h`, `random.h`, scripts battle et OAM matrix helpers.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> SpriteTemplate[Templates Flying]
  Script --> Task[Tasks Gust/Drill Peck]
  SpriteTemplate --> Args[gBattleAnimArgs]
  Task --> Args
  Args --> Motion[Ellipse/translation/affine]
  Args --> Matrix[RotScale/OAM]
  Motion --> Cleanup[Destroy/free matrix]
  Matrix --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_flying.c:1202-1204` : `AnimSkyAttackBird_Step` utilise encore `sprite->y > 157` comme borne basse/haute de sortie; le port définit `DISPLAY_HEIGHT=180` dans `include/gba/defines.h:87`. La destruction peut intervenir 23 lignes trop tôt dans l’axe vertical 16:9.
- Faible — `src/battle_anim_flying.c:1080-1088` : `AnimDiveWaterSplash` calcule `t2 = t1 / gOamMatrices[matrixNum].d + 1` sans vérifier que `d` est nul. Une matrice affine non initialisée ou reset peut provoquer une division entière par zéro.

## 5. Oublis & parties incomplètes
- `src/battle_anim_flying.c:150-160,330-333,1153-1160,1223-1230` : Bubble Throw, affine unused, Flashing Light et `AnimTask_SetAttackerVisibility` sont marqués/implémentés comme unused sans appel actif identifié.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_flying.c:568-892` : `FeatherDanceData` superpose des bitfields et champs stockés dans `sprite->data[]`, avec conversions pointer/union implicites pour piloter huit états d’animation/flip/priorité.
- Faible — `src/battle_anim_flying.c:1123-1128` : `sprite->data[0] = sprite->data[0]` est une affectation no-op dans `AnimSprayWaterDroplet_Step`.
