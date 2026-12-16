# `battle_anim_throw.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_throw.c` (aucun header dédié associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adaptations position/type standing throw 16:9, palette/OBJ/macros, migration sheets/tiles, allocation/heaps et nettoyage OAM; chemin GBA supprimé pour certains overlays.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Implante les grosses séquences d’objets: lancé de Poké Ball/safari/standing trainer, arc/bounce/wobble/capture/release, rétrécissement du mon, particules d’ouverture pour toutes les balls, fade mon/palette, étoiles shiny, Pokéblocks, substitute swap/fade, substitutions et écrans healthbox level-up.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Visual tasks et scripts battle appellent les fonctions de lancer; les sprites de ball pilotent les callbacks et l’état global `gBattleSpritesDataPtr->animationData`. Les fonctions ball particles créent des tâches puis des sprites temporaires.
- **Structures & état global :** `gBallSpriteTemplates`, arrays sheets/palettes particles par ball, `gBattleAnimArgs`, `gTasks`, `gSprites`, `gMonShrink*`, parties/ball choice, healthbox sprites, palettes OBJ/BG, m4a/SE et compteurs `numBallParticles`.
- **Fonctions clés :** healthbox level-up, throw standing/normal, shrink, bounce/wobble/capture/release/block, particles by ball type, ball fade, shiny stars, Pokéblock throw, substitute swap/fade and load/free Ball graphics.
- **Interactions avec le reste du dépôt :** [battle_anim.c](battle_anim.c.md), [battle_anim_mons.c](battle_anim_mons.c.md), [battle_anim_smokescreen.c](battle_anim_smokescreen.c.md), `battle_controllers.h`, `battle_interface.h`, `pokeball.h`, `sprite.c`, `palette.c`, `m4a.h`, `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> ThrowTask[AnimTask_ThrowBall*]
  ThrowTask --> BallTemplate[Ball template]
  BallTemplate --> Arc[Throw arc]
  Arc --> Result{Trainer block/catch/release}
  Result --> Block[leave screen]
  Result --> Shrink[Shrink mon + ball bounce]
  Shrink --> Wobble[shake/capture/release]
  Wobble --> Particles[Open particles/fade]
  Particles --> Cleanup[free task/sprites/matrices/gfx]
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/battle_anim_throw.c:772-773,810-811,1435-1437,2306-2316,1615-1965` : plusieurs chemins créent un sprite puis indexent immédiatement `gSprites[spriteId]` sans vérifier `MAX_SPRITES`; Shiny Stars est explicitement dangereux: `OffsetSpriteTile(&gSprites[spriteId],...)` est exécuté avant le test `spriteId != MAX_SPRITES`. Plusieurs boucles particles accèdent aussi `gSprites[spriteId].data[7]` après une boucle sans garantie qu’au moins une création a réussi.
- Haute — `src/battle_anim_throw.c:459-460,553-567,772-773,810-811` : allocations invisibles, palettes healthbox et sprite balle ne sont pas validées. `AllocSpritePalette` peut échouer à `0xFF`, et les clones healthbox/balle peuvent être des entrées sentinelles utilisées immédiatement.
- Moyenne — `src/battle_anim_throw.c:1435-1437,2306-2316` : Star/particle/capture sprites sont créés puis manipulés avant tout contrôle de succès; l’offset shiny accède à `gSprites[spriteId]` même si `CreateSprite` retourne `MAX_SPRITES`.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_throw.c:418-436,484-530` : template Safari Rock FRLG et effet healthbox level-up sont explicitement `Unused/leftover`; aucune fonction appelante active identifiée.

## 6. Code bizarre / à revoir
- Haute — `src/battle_anim_throw.c:872-1160,1320-1550` : machine de balle utilise `sprite->data[]`/macros alias pour état, amplitude, phase, timer et shake count, avec un encoding haut-poids/LOW-state (`SHAKES(state)=state>>8`) et plusieurs états de capture/release/fade.
- Moyenne — `src/battle_anim_throw.c:1568-1965,2470-2509` : douze variantes de particules balls dupliquent boucles, chargement feuille/palette et cleanup; le compteur global `numBallParticles` pilote libération partagée de toutes les palettes.
