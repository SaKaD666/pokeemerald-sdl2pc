# `battle_anim_dark.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_dark.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adaptation directe du calcul Memento aux constantes `DISPLAY_HEIGHT` pour l’affichage 16:9/180 lignes, remplaçant des constantes verticales 159 du build GBA historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les effets sprite et machine de tâches associés aux moves sombre, morsure, claws et effets métalliques. Il expose Bite/Crunch/Clamp, Tear Drop, claw slash, fades alpha de l’attaquant, l’effet Memento en scanlines/fenêtres, Metallic Shine, le changement grayscale/original et la détection Doom Desire.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les sprites sont instanciés par les macros du fichier assembleur battle; les fonctions `AnimTask_*` sont lancées par `createvisualtask` depuis `data/battle_anim_scripts.s`. Memento est déclenché explicitement par `Move_MEMENTO`, Metallic Shine par les macros `metallic_shine` et les fades par `attacker_fade_*`.
- **Structures & état global :** Manipule `gBattleAnimArgs`, `gTasks`, `gSprites`, battler IDs/positions, priorité BG1/BG2, registres GPU fenêtre/blend, palettes, `gScanlineEffectRegBuffers`, `gBattle_WIN0H/V` et offsets BG1/BG2. Les fonctions Memento utilisent des champs `task->data[]` pour bornes verticale/horizontale, blend A/B, buffer scanline et offsets battler.
- **Fonctions clés :** `AnimBite`/`Step1/Step2` pousse puis retire la mâchoire; `AnimTearDrop` déplace une larme en arc; `AnimTask_AttackerFade*` anime la couche alpha du battler; `AnimTask_MoveAttacker/TargetMementoShadow` pilotent respectivement le masque scanline entrant/sortant; `DoMementoShadowEffect` écrit les valeurs de registre ligne par ligne; `AnimTask_MetallicShine` crée une copie invisible du battler, charge un BG métallique et restaure les palettes/réglages; `AnimTask_SetGrayscaleOrOriginalPal` applique/restaure grayscale; `GetIsDoomDesireHitTurn` écrit le résultat pour le script.
- **Interactions avec le reste du dépôt :** Dépend de [battle_anim_internal.h](battle_anim_internal.h.md), [battle_anim.c](battle_anim.c.md), `battle_anim_mons.c` pour les translations communes, `scanline_effect.c/h`, `gpu_regs.h`, `palette.h`, `graphics.h` et des macros/scripts battle.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Visual[createvisualtask]
  Script --> Sprite[createsprite]
  Sprite --> Bite[AnimBite/tear/claw]
  Visual --> Fade[Fade alpha]
  Visual --> Memento[Move Memento]
  Memento --> Scanline[DoMementoShadowEffect]
  Scanline --> DMA[gScanlineEffectRegBuffers]
  Visual --> Shine[MetallicShine]
  Shine --> Copy[Copie battler + BG1]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_dark.c:464,614,760` : les trois initialisations Memento restent bornées à `112` lignes alors que `DISPLAY_HEIGHT` vaut `180` dans `include/gba/defines.h:87`. Les modifications du fork ont remplacé 159 par `DISPLAY_HEIGHT - 1`, mais n’ont pas remplacé les trois boucles `i < 112`. Ainsi, les buffers scanline des lignes au-delà de l’ancien intervalle peuvent rester stale ou ne pas recevoir l’effet Memento sur 68 lignes supplémentaires de la vue PC.

## 5. Oublis & parties incomplètes
- `src/battle_anim_dark.c:35-43` : `sUnusedBagStealSpriteTemplate` et `AnimUnusedBagSteal*` sont explicitement inutilisés; aucune référence C/script active n’a été trouvée.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_dark.c:408-476,537-717` : Memento mélange un pipeline à états `task->data[]`, DMA scanline, fenêtre objet/BG, priorité des battlers et traductions BG1/BG2. Une erreur sur un état laisse facilement le blend/window/scanline actif jusqu’au cleanup.
- Faible — `src/battle_anim_dark.c:613-617,730-763` : le port 16:9 a converti 159 en `DISPLAY_HEIGHT - 1`, mais conserve plusieurs constantes verticales héritées; la synchronisation entre hauteur écran, vue GBA et plages scanline reste implicite.
