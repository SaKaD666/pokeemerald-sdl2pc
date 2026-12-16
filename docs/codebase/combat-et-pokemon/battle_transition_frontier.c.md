# `battle_transition_frontier.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_transition_frontier.c`, `include/battle_transition_frontier.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui. Le fork ajoute explicitement le centrage 16:9 avec `GBA_VIEW_X/GBA_VIEW_Y` sur les positions initiales, cibles, offsets BG X/Y et les spirales. `INCBIN` a aussi été migré vers `INCGFX` par une synchronisation récente.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente les huit variantes Battle Frontier de la famille « cercles du logo », où trois sprites circulaires arrivent en traversée, spirale ou séquence, puis le centre du logo apparaît avant un fondu noir. Ce fichier est l’implémentation category 3 des transitions Frontier, séparée des logos pleins et carrés dans `battle_transition.c`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `battle_transition.c` range les huit task functions dans `sTasks_Main` pour les IDs `B_TRANSITION_FRONTIER_CIRCLES_*`. Chaque task exécute une table locale d’états : `Circles_Init`, création des sprites, attente d’animation, fondu du logo central, puis destruction.
- **Structures & état global :** les IDs des trois sprites sont stockés dans `task->data[4..6]`; les données sprite utilisent `targetX/Y`, vitesse/délai, angle/rayon; `sFiller` est une zone static vide; les assets sont decompressés BG0 et dans les spritesheet/palette centralisées.
- **Fonctions clés :** `Circles_Init` charge les graphiques/palette et repositionne le BG0 pour le wide; `CreateSlidingLogoCircleSprite` produit les mouvements linéaires; `CreateSpiralingLogoCircleSprite` calcule les positions via Sin/Cos; `WaitForLogoCirclesAnim`, `FadeInCenterLogoCircle`, puis les huit fonctions `Circles*End` nettoient les ressources.
- **Interactions avec le reste du dépôt :** appelé uniquement depuis les entrées `B_TRANSITION_FRONTIER_CIRCLES_*` de `battle_transition.c`; dépend de `sprite.c`, `palette.c`, `task.c`, `decompress.c`, `bg.c`, `gpu_regs.c`, `trig.c` et des constantes/macros wide `GBA_VIEW_X/Y`.

```mermaid
flowchart TD
  Main[sTasks_Main Frontier circle ID] --> Task[Task_FrontierCircles*]
  Task --> Init[Circles_Init]
  Init --> Gfx[LoadLogoGfx]
  Init --> BG[BG0 wide offset]
  Task --> Create[CreateSliding/Spiraling sprites]
  Create --> Sprite[Sprite callbacks]
  Sprite --> Wait[WaitForLogoCirclesAnim]
  Wait --> Fade[FadeInCenterLogoCircle]
  Fade --> End[Destroy sprites/Gfx/task]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_transition_frontier.c:233-242,298-309` : `CreateSlidingLogoCircleSprite` et `CreateSpiralingLogoCircleSprite` appellent `CreateSprite` puis derefèrent `gSprites[spriteId]` sans vérifier `MAX_SPRITES`. Si aucun slot OAM n’est disponible, `CreateSprite` retourne `MAX_SPRITES` et le fichier indexe hors tableau.
- Moyenne — `src/battle_transition_frontier.c:318-327` : `SpriteCB_LogoCircleSpiral` calcule `sprite->sAngle = (... ) % 360` sur des angles s16, mais les deux callbacks modifient `x2/y2` jusqu’à atteindre un rayon cible sans borne explicite sur l’overshoot de `radiusDelta`; selon les paramètres, le rayon peut dépasser puis revenir au lieu d’atteindre exactement la cible.
- Faible — `src/battle_transition_frontier.c:382-386` : les offsets wide sont appliqués avec `-(GBA_VIEW_X << 8)` et `-(GBA_VIEW_Y << 8)`, une transformation dépendante des macros DISPLAY/GBA; une modification future des dimensions peut invalider l’alignement sans garde centralisée.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_transition_frontier.c:52` : `sFiller[0x1C0]` est explicitement commenté `Unused Empty data` et aucune référence active n’a été trouvée.
- Aucun autre TODO, stub ou fonction active manifestement vide identifié.

## 6. Code bizarre / à revoir
- Faible — `src/battle_transition_frontier.c:122-185` : huit tables d’états dupliquent presque exactement la même séquence, seule la fonction de création des sprites varie. Une table composite ou une variante paramétrée réduirait la dette technique.
- Faible — `src/battle_transition_frontier.c:203-219` : quatre macros locales réutilisées pour vitesses/délai/angle/rayon rendent les champs `sprite->data[]` non typés et dépendants d’interprétations selon le callback actif.
