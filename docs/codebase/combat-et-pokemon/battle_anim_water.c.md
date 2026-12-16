# `battle_anim_water.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_water.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — bornes adaptées à `DISPLAY_WIDTH/HEIGHT`, valeurs Surf 16:9, suppressions des chemins GBA sous `PLATFORM_SDL2`, migrations OAM/tile/tilesheet via helpers étendus.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante les animations Water: rain drops, Bubble/Bubble Beam, Aurora Beam, Hydro Pump/Signal Beam/Flamethrower/Mud Shot, Hydro Cannon, Water Gun, Surf/Muddy Water, Water Spout, Water Sport, Weather Ball, Water Pulse et effets de gouttes/bulles dérivés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les templates sont instanciés depuis `data/battle_anim_scripts.s`; les visual tasks chargent/gèrent les fonds Surf, arcs, scanlines, particules et battlers. Les callbacks lisent `gBattleAnimArgs`, `gSprites`, `gTasks`, trigonométrie et RNG.
- **Structures & état global :** templates et affines, `gBattleAnimArgs`, `gSprites`, `gTasks`, BG1, palettes fade, `gScanlineEffectRegBuffers`, battler coords/priorités, compteurs de particules Water Spout/Sport et les macros fixed-point.
- **Fonctions clés :** rain drops, bubble projectile+invisible anchor, beam sinusoïdal, Hydro Cannon, Surf/BG/scanline, Water Spout droplets/hit splats, Water Sport droplet state machine, Water Pulse rings/bubbles.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_mons.c](battle_anim_mons.c.md), [battle_anim_rock.c](battle_anim_rock.c.md), [battle_anim_ground.c](battle_anim_ground.c.md), [scanline_effect.c](../moteur-coeur/scanline_effect.c.md), `trig.h`, `random.h`, `palette.h`, `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> SpriteTemplate[Templates Water]
  Script --> Task[AnimTask Water]
  SpriteTemplate --> Args[gBattleAnimArgs]
  Task --> Args
  Args --> Motion[Projectile/sinus/arc/pulse]
  Task --> Surf[BG/scanline/palettes]
  Motion --> Cleanup[DestroySprite/matrix/task]
  Surf --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_water.c:1587-1601` : `CreateWaterPulseRingBubbles` crée deux sprites puis accède immédiatement à `gSprites[spriteId]` sans vérifier `MAX_SPRITES`. En cas de saturation sprite, les deux écritures peuvent toucher l’entrée sentinelle.
- Moyenne — `src/battle_anim_water.c:1513-1545` : `AnimWaterPulseRing_Step` divise par `sprite->data[3]` (`gBattleAnimArgs[2]`) sans validation; une durée nulle provoque une division entière par zéro.
- Faible — `src/battle_anim_water.c:1317-1327,1461-1469` : les gouttes Water Spout/Sport vérifient `MAX_SPRITES` avant l’initialisation, mais plusieurs callbacks comptent les tâches globalement; une allocation échouée peut laisser un compteur/task dans un état d’attente plus long.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_water.c:58-59,478-489` : `sUnusedWater_Gfx`/`sUnusedWater` sont des ressources explicitement inutilisées; `tRaindropUnused` reçoit `gBattleAnimArgs[0]` mais n’est jamais lu.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_anim_water.c:880-1017` : Surf mélange offsets BG1, palette fade, `data[]`, scanline DMA et deux priorités; l’animation adapte manuellement les hauteurs 132/131 au port mais conserve plusieurs constantes historiques.
- Faible — `src/battle_anim_water.c:1190-1233,1317-1330,1400-1480` : Water Spout/Sport utilisent des compteurs croisés sprite/task pour décrémenter les gouttes actives; nettoyage dépend d’une recherche globale de tâches/callbacks.
