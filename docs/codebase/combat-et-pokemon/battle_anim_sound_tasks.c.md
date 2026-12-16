# `battle_anim_sound_tasks.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_sound_tasks.c`, `include/battle_anim.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Inconnu — aucun changement SDL2/audio spécifique visible dans les cinq derniers commits; les modifications historiques sont surtout des renommages et des branches `BUGFIX`/`UBFIX`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les visual/sound tasks spécialisées des animations de combat: boucles d'effets sonores avec panoramique, Fire Blast, cris simples/doubles/avec écho, attente de fin de cri et ajustement progressif du panoramique ou de `gAnimCustomPanning`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les fonctions sont lancées depuis `data/battle_anim_scripts.s` via `createvisualtask` ou `createsoundtask`, puis traitées par les boucles de tasks de `battle_anim.c`. Fire Blast, les boucles SE et l'ajustement de panoramique sont des `gAnimSoundTaskCount`; les cris et `AdjustPanningVar` utilisent principalement des visual tasks.
- **Structures & état global :** `gBattleAnimArgs`, `gTasks`, `gAnimCustomPanning`, `gBattleAnimAttacker`, `gBattleAnimTarget`, `gAnimBattlerSpecies`, les parties Pokémon et les ressources contest; les helpers de pan utilisent `BattleAnimAdjustPanning`, `CalculatePanIncrement` et `KeepPanInRange` définis dans `battle_anim.c`.
- **Fonctions clés :** `SoundTask_FireBlast*` répète un SE puis joue une finale; `SoundTask_LoopSEAdjustPanning*` combine boucle, durée et panning; `SoundTask_PlayCryHighPitch`, `SoundTask_PlayDoubleCry`, `SoundTask_WaitForCry` et `SoundTask_PlayCryWithEcho` résolvent puis jouent les cris; `SoundTask_PlaySE1/2WithPanning` jouent immédiatement; `SoundTask_AdjustPanningVar*` met à jour progressivement `gAnimCustomPanning`.
- **Interactions avec le reste du dépôt :** Dépend de [battle_anim.c](battle_anim.c.md), de `battle_anim.h`, `battle.h`, `contest.h`, `sound.h`, `task.h`, des fonctions cry/SE du moteur audio et des scripts `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Task[Sound/visual task]
  Task --> Resolve[Résolution battler/species/pan]
  Resolve --> Audio[PlayCry / PlaySE / StopCry]
  Resolve --> Pan[Calcul/ajustement pan]
  Pan --> State[task data / gAnimCustomPanning]
  State --> Cleanup[DestroyAnimVisualTask / DestroyAnimSoundTask]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_anim_sound_tasks.c:140-143,188-191` : dans `SoundTask_PlayCryHighPitch` et `SoundTask_PlayDoubleCry`, le chemin Contest sans `ANIM_ATTACKER` appelle `DestroyAnimVisualTask(taskId)` sous `#ifndef BUGFIX`, puis poursuit la fonction et peut appeler `DestroyAnimVisualTask(taskId)` une seconde fois. `DestroyAnimVisualTask` décrémente `gAnimVisualTaskCount` à chaque appel (`src/battle_anim.c:275-279`), ce qui peut rendre le compteur négatif/sous-estimé et laisser les contrôles de fin d'animation croire qu'une autre task est active.
- Moyenne — `src/battle_anim_sound_tasks.c:106-126,391-405` : les increments/stocks de panning mélangent types `s16/s8` et temporaires `u16` dans `oldPan/dPan/panIncrement`; les complements négatifs sont promus avant l'affectation, avec un comportement dépendant des conversions entières. Cela fragilise les pans négatifs extrêmes.
- Moyenne — `src/battle_anim_sound_tasks.c:130-176,178-237` : les fonctions de cri ignorent les autres valeurs de `gBattleAnimArgs[0]` et tombent dans le partenaire défensif via `else`, sans garde sur la plage ni résolution explicite; un argument script invalide peut désigner un battler ou une partie non prévue.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_sound_tasks.c:130-176,178-237` : les fonctions ne disposent pas toutes d'un garde `battler`/`partyIndex` comme pour les battlers invisibles; un index non valide peut atteindre `gBattlerPartyIndexes[battler]` sans vérification locale.
- Rien à signaler pour les stubs: aucune fonction vide ou TODO identifié.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_sound_tasks.c:136-143,184-191` : la correction de double destruction est isolée dans `#ifndef BUGFIX`, sans un `return` commun après l'erreur; le flux valide dépend donc d'un choix de compilation historique.
- Faible — `src/battle_anim_sound_tasks.c:288-341` : `SoundTask_PlayCryWithEcho_Step` utilise un switch volontairement hors ordre (`case 2,1/3/4,5,0,default`) pour piloter une séquence temporelle par état implicite; le contrat est lisible uniquement via la séquence commentée.
