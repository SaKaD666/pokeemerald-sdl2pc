# `battle_anim_ice.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_ice.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — bornes adaptés à `DISPLAY_WIDTH/HEIGHT`, suppression des chemins GBA sous `PLATFORM_SDL2`, mirror/tilemap Mist/Haze adapté au 16:9, migration OAM via les APIs étendues dans les particles Ice Cristal/Ice Ball.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante les effets visuels Ice: cristaux Ice Punch/Ice Beam/Tri Attack/Weather Ball/Blizzard/Powder Snow, boules d’Ice Ball, brume Mist/Smog/Haze/Mist Ball, nuages Poison Gas, grappes Icy Wind, grêle et sprites de gel.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les scripts `data/battle_anim_scripts.s` chargent les templates et lancent les tâches visual; les callbacks lisent `gBattleAnimArgs`, les battlers, les coordonnées, les compteurs de désactivation et les ressources graphiques.
- **Structures & état global :** `HailStruct`/tables hail, `gSprites`, `gTasks`, `gBattleAnimArgs`, matrices OAM, palettes BG/OBJ, registre blend, offsets BG1, compteurs `gAnimVisualTaskCount` et ressources fog du dossier graphics.
- **Fonctions clés :** particles Ice Punch/Ice Beam/Ice Ball, callbacks cristal et flicker, Blizzard/Powder Snow, nuages Mist/Smog/Poison Gas, overlays Haze/Mist Ball, génération hail avec impacts et mise à jour du compteur hail, et récupération du compteur Ice Ball.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_mons.c](../../../src/battle_anim_mons.c), [battle_anim_ground.c](battle_anim_ground.c.md), [battle_anim_normal.c](battle_anim_normal.c.md), `bg.h`, `scanline_effect.h` indirectement via les overlays, `graphics.h`, `palette.h`, `trig.h`, `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> SpriteTemplate[Templates Ice]
  Script --> VisualTask[AnimTask Ice]
  SpriteTemplate --> Args[gBattleAnimArgs]
  VisualTask --> Args
  Args --> Particles[Trajectoires/cristaux/fog]
  VisualTask --> Weather[Hail/BG Haze/Mist]
  Weather --> Cleanup[DestroySprite/task/reset GPU]
  Particles --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_ice.c:1422-1466` : `AnimHailBegin` décrémente le compteur hail du task uniquement dans les branches sans impact ou dans `AnimHailContinue`; si `CreateSprite(&gIceCrystalHitLargeSpriteTemplate, ...)` échoue, il ne décrémente pas le champ et ne remplace pas l’impact. Le task `AnimTask_Hail2` peut donc attendre indéfiniment avec `tSpriteCount != 0`.
- Moyenne — `src/battle_anim_ice.c:1624-1629` : `AnimTask_GetIceBallCounter` utilise `arg = gBattleAnimArgs[0]` comme index dans `gBattleAnimArgs[arg]` sans borne ni correspondance avec `ANIM_ARGS_COUNT=8`. Un argument script malformé peut écrire hors du tableau.
- Faible — `src/battle_anim_ice.c:768-770,838-840,863-865` : plusieurs bornes restent encore codées verticalement à `256` ou `DISPLAY_HEIGHT` selon la terminaison; la borne hybride `y > 256` dans `AnimSwirlingSnowball_End` diffère du port 180 et peut laisser une particule hors-écran plus longtemps que dans les autres chemins.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_ice.c:65-68,501-550` : `sUnusedIceCrystalThrowSpriteTemplate` et `AnimUnusedIceCrystalThrow*` sont explicitement unused et sans appel actif identifié dans les scripts/source vérifiés.
- Faible — `src/battle_anim_ice.c:332-340` : `sAnims_IceCrystalLargeChunk` est explicitement commentée comme inutilisée, mais reste conservée comme tableau statique.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_ice.c:370-387` : `HailStruct` utilise quatre bitfields signés imbriqués dans un `s32` pour ne représenter que coordonnées/type/position; toute modification du layout ABI ou du stockage binaire nécessite une vérification native/GBA/SDL2.
- Moyenne — `src/battle_anim_ice.c:693-768,826-882` : les callbacks Blizzard/Powder Snow prévoient puis restaurent huit champs `sprite->data[]` autour d’une boucle infinie interne, puis recomposent translation, spirale et ondulation; état complexe sans libération centralisée.
