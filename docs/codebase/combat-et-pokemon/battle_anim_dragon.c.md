# `battle_anim_dragon.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_dragon.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — intégration moderne via `battle_anim_internal.h`; peu de migrations spécifiques au SDL2 apparaissent dans l’historique récent, le cœur de ce fichier reste principalement pret historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les effets sprites des animations Dragon/Outrage/Dragon Dance/Overheat. Il couvre les flammes d’Outrage, Dragon Breath et Dragon Rage, les orbes orbitaux de Dragon Dance, l’onde de scanlines du même move, et les flammes radiales d’Overheat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les templates sont instanciés par les macros `create_*` de `asm/macros/battle_anim_script.inc` depuis `data/battle_anim_scripts.s`. `Move_DRAGON_DANCE` lance `AnimTask_DragonDanceWaver` via `createvisualtask`; les autres moves créent les templates sprite.
- **Structures & état global :** Le fichier lit `gBattleAnimArgs`, `gBattleAnimAttacker/Target`, `gBattlerAttacker`, les coordonnées battler, les positions BG1/BG2, `gScanlineEffectRegBuffers` et `gSineTable`. Il possède un tableau EWRAM statique `sUnusedOverheatData[7]` écrit mais non lu.
- **Fonctions clés :** `AnimOutrageFlame` initialise une translation linéaire/flicker autour du target; `StartDragonFireTranslation` calcule les positions source/destination selon le côté attacker; `AnimDragonRageFirePlume` place une flamme autour du battler; `AnimDragonDanceOrb`/`_Step` anime des orbites elliptiques avec vitesse croissante; `AnimTask_DragonDanceWaver` configure une DMA scanline autour du battler; `UpdateDragonDanceScanlineEffect` écrit les offsets sinusoidaux; `AnimOverheatFlame` lance une trajectoire radialement accélérée.
- **Interactions avec le reste du dépôt :** Dépend de [battle_anim_internal.h](battle_anim_internal.h.md), [battle_anim.c](battle_anim.c.md), `battle_anim_mons.c` pour les translations communes, `scanline_effect.c/h`, `trig.h`, `task.h` et les scripts/macros battle.

```mermaid
flowchart TD
  Scripts[data/battle_anim_scripts.s] --> SpriteTemplates[Templates Dragon/Outrage/Overheat]
  Scripts --> Waver[AnimTask_DragonDanceWaver]
  SpriteTemplates --> Args[gBattleAnimArgs]
  Args --> Translations[Translation/rotation/orbite]
  Waver --> Scanline[Buffers scanline]
  Scanline --> DMA[REG_BG1/2HOFS]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_dragon.c:350-368` : `AnimTask_DragonDanceWaver` calcule `task->data[4] = y + 32` sans borne supérieure; dans le port PC `DISPLAY_HEIGHT=180`, un battler peut produire une borne jusqu’à 192, alors que la DMA scanline est limitée à l’écran. Les lignes hors écran doivent être exclues ou clampées avant les boucles `i <= task->data[4]`.
- Faible — `src/battle_anim_dragon.c:407-441` : `AnimOverheatFlame` copie chaque champ sprite dans `sUnusedOverheatData`, mais ce tableau n’est lu nulle part; cette copie ne protège pas l’état sprite et augmente inutilement l’écriture EWRAM.

## 5. Oublis & parties incomplètes
- `src/battle_anim_dragon.c:20` : `sUnusedOverheatData` est explicitement EWRAM et son contenu n’est jamais consommé.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_dragon.c:338-420` : Dragon Dance combine task data, coordonnées battler, buffers doubles, fonction sinus et état de 4 phases; un changement de hauteur écran ou de priorité BG nécessite une mise à jour coordonnée des bornes et du buffer.
