# `battle_anim_ground.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_ground.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration de deux offsets OAM directs vers `OffsetSpriteTile(sprite, ...)` dans Mud Sport et les monticules Dig.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante les effets visuels Ground: projectiles osseux, projections de sable/boue, particules Mud Sport, monticules/creusement de Dig, tremblements horizontaux des plateformes ou battlers, placement du fond Fissure et le marqueur de puissance maximale.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates sont créés depuis `data/battle_anim_scripts.s`; les fonctions `AnimTask_*` sont lancées comme visual tasks par les scripts. Elles lisent `gBattleAnimArgs`, les coordonnées battler, les offsets BG et les tables sinus.
- **Structures & état global :** `gSprites`, `gTasks`, `gBattle_BG1_Y/Battle_BG2_Y`, `gBattle_BG3_X/Y`, `gScanlineEffectRegBuffers`, `gSineTable`, palettes/scanlines non du fichier et `gBattleAnimArgs`.
- **Fonctions clés :** `AnimBonemerangProjectile` fait aller/retour du boomerang; `AnimBoneHitProjectile`, `AnimDirtScatter` et `AnimDirtPlumeParticle` pilotent les trajectoires; `AnimMudSportDirt` sépare particules montantes/descendantes; les tâches Dig cachent/remontent le battler et mettent à jour une scanline/BG; `AnimTask_HorizontalShake` secoue battler ou plateforme; `AnimTask_PositionFissureBgOnBattler` maintient BG3 jusqu’à un terminateur; `AnimTask_IsPowerOver99` expose au script si `gAnimMovePower > 99`.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_mons.c](../../../src/battle_anim_mons.c), [battle_anim_flying.c](battle_anim_flying.c.md), [trig.c](../../../src/trig.c), [scanline_effect.c](../moteur-coeur/scanline_effect.c.md), `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Scripts[data/battle_anim_scripts.s] --> Templates[SpriteTemplate Ground]
  Scripts --> Tasks[AnimTask_*]
  Templates --> Args[gBattleAnimArgs]
  Tasks --> Args
  Args --> Moves[Translation/arc/tremblement]
  Tasks --> Dig[BG/scanline Dig/Fissure]
  Moves --> Cleanup[DestroySprite/task]
  Dig --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_ground.c:575-614` : `AnimTask_HorizontalShake` traite toute valeur de `gBattleAnimArgs[0]` autre que les plateformes/tous-battlers comme un index battler sans borne avant `GetAnimBattlerSpriteId`; une valeur hors du domaine 0..MAX_BATTLERS_COUNT peut produire une sélection ou destruction implicite selon les scripts malformés.
- Faible — `src/battle_anim_ground.c:300-366,416-449` : les machines Dig utilisent `task->data` pour plusieurs compteurs et aliases sémantiques (`data[13..15]`) ainsi que des offsets BG historiques; elles ne disposent pas d’un reset/rollback global si une transition est interrompue.
- Faible — `src/battle_anim_ground.c:508-513` : `AnimDirtPlumeParticle` inverse en place `gBattleAnimArgs[2]` quand `gBattleAnimArgs[1] == 1`, donc plusieurs particules créées successivement peuvent réutiliser un argument partagé déjà négatif selon l’ordre des créations/scripts.

## 5. Oublis & parties incomplètes
- Rien à signaler. Aucun stub ou TODO n’a été identifié; le correctif historique pour `gBattleAnimArgs[15] -> [7]` est présent sous `UBFIX` à `src/battle_anim_ground.c:734-741` et supprime l’accès hors-borne du tableau de taille 8.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_ground.c:562-568,619-714` : macros `tInitialX/tNumBattlers/tHorizOffset` réutilisent `data[13..15]` selon la tâche; la même mémoire représente deux concepts selon `ShakePlatforms` ou `ShakeBattlers`.
- Faible — `src/battle_anim_ground.c:734-741` : `AnimTask_IsPowerOver99` conserve deux chemins legacy/`UBFIX` pour l’indice de même argument; le chemin sans `UBFIX` reste historiquement hors-borne puisque `ANIM_ARGS_COUNT=8`.
