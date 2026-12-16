# `battle_anim_rock.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_rock.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — offsets OAM de Rollout migrés vers `OffsetSpriteTile`; les helpers de position/translation/affine utilisés restent ceux du fork.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante les effets Rock/Sand: rochers tombants, fragments, particules en vortex, sabrage Flying Dirt, Ancient Power, Rollout, Rock Tomb/Blast/Scatter, Twister/Weather Ball Rock, Sandstorm et le fond Seismic Toss.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les scripts `data/battle_anim_scripts.s` chargent les templates et lancent les visual tasks. Les callbacks lisent `gBattleAnimArgs`, battlers, coordonnées, compteurs Rollout et ressources de fond.
- **Structures & état global :** `gSprites`, `gTasks`, `gBattleAnimArgs`, `gAnimDisableStructPtr`, BG1/BG3, palettes, affine/OAM, templates/sous-sprites, tables de sinus et ressources Sandstorm.
- **Fonctions clés :** Falling Rock/fragments ellipses, vortex, Sandstorm/Flying Dirt, Ancient Power rise, Rollout déplacement+salissures, Rock Tomb vertical, Rock Blast/Scatter, Seismic Toss backgrounds.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_mons.c](battle_anim_mons.c.md), `src/battle_anim_water.c`, `src/battle_anim_fire.c`, `trig.h`, `gpu_regs.h`, `palette.h`, `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Sprite[Templates Rock/Sand]
  Script --> Task[AnimTask Rock]
  Sprite --> Args[gBattleAnimArgs]
  Task --> Args
  Args --> Motion[Ellipse/arc/vortex/linear]
  Task --> Rollout[BG/position/pan]
  Motion --> Cleanup[Destroy matrix/sprite]
  Rollout --> Cleanup
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_rock.c:396-424` : `AnimTask_LoadSandstormBackground` fixe `BG_ANIM_SCREEN_SIZE` à `0` sans branche SDL2/wide, contrairement aux overlays Haze/Mist qui utilisent `IsContest() ? 0 : 1`. Sur le port 16:9, le fond Sandstorm peut conserver une taille de carte GBA alors que les autres fichiers d’animation sont adaptés.
- Faible — `src/battle_anim_rock.c:584-623` : `AnimTask_Rollout` divise les increments et le panning par `task->data[8]`; `GetRolloutCounter` limite le compteur à 1..5, ce qui donne 32 ou 40/32/24/16 et évite zéro pour les scripts connus, mais aucune garde locale ne couvre un état disable malformé.

## 5. Oublis & parties incomplètes
- Rien à signaler. Aucun TODO/FIXME/stub explicite n’a été identifié; les templates sont liés aux scripts vérifiés.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_rock.c:497-535` : `AnimFlyingSandCrescent` adapte les champs en fixed-point commentés comme vitesse/accélération inversés, avec additions en 256ths puis masquage `& 0xFF`.
- Faible — `src/battle_anim_rock.c:630-751` : Rollout mêle progression d’un battler, compteurs de dirt, panning, offsets fixed-point et recherche globale `FindTaskIdByFunc(AnimTask_Rollout_Step)` au nettoyage des particules.
