# `battle_anim.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim.c`, `include/battle_anim.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration des écrans/backsplates vers les assets modernes GFX, lecture native des scripts d’animation et adaptations de viewport/positionnement SDL2; historique récent visible avec `18d22b6b`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Interprète le bytecode des animations de combat et des concours. `battle_anim.c` charge les feuilles graphiques, crée sprites/tasks, joue sons, manipule les BG1/BG2/BG3, anime les déplacements, les fonds et les blendings, puis termine proprement une animation. Il sert les animations de moves, les effets spéciaux et les animations de statut lancées par les contrôleurs.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `DoMoveAnim` copie attaquant/cible puis appelle `LaunchBattleAnimation(gBattleAnims_Moves, move, TRUE)`. Les contrôleurs (`battle_controller_player.c`, opposant, link, recorded) appellent `DoMoveAnim` ou `TryHandleLaunchBattleTableAnimation`. `LaunchBattleAnimation` initialise les espèces, args, pointeur script `sBattleAnimScriptPtr`, tâches et `gAnimScriptCallback`.
- **Structures & état global :** État EWRAM/`EWRAM_DATA` pour le pointeur script, la pile de sous-routine, compteurs visuels/sons, args `gBattleAnimArgs[8]`, dégâts, puissance, friendship, météo, attaquant/cible, espèces battler et pan custom. Tables `sScriptCmdTable`, `gBattleAnims_Moves`, `gBattleAnimPicTable`, `gBattleAnimPaletteTable` et fonds `gBattleAnimBackgroundTable`.
- **Fonctions clés :** `LaunchBattleAnimation` installe un script; `RunAnimScriptCommand` dépêche les opcodes; `Cmd_*` implémentent les 48 commandes; `MoveBattlerSpriteToBG` rend un battler dans le background; `Task_FadeToBg`/`LoadMoveBg` changent les fonds; les fonctions de pan pilotent les SFX; `Cmd_end` attend tous les compteurs et libère les ressources.
- **Interactions avec le reste du dépôt :** appelé depuis les contrôleurs joueur/opposant, les scripts battle, `battle_bg.c`, `battle_interface.c`, `battle_anim_mons.c`, `battle_anim_effects.c`, les tables en `src/data/battle_anim.h` et les scripts assembleur `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Core[Contrôleur/DoMoveAnim] --> Launch[LaunchBattleAnimation]
  Launch --> Ptr[sBattleAnimScriptPtr]
  Ptr --> Dispatch[RunAnimScriptCommand]
  Dispatch --> Table[sScriptCmdTable]
  Table --> Visual[Sprites/tasks/fonds]
  Table --> Sound[SFX/panning/tasks]
  Visual --> Counts[gAnimVisualTaskCount]
  Sound --> Counts[gAnimSoundTaskCount]
  Counts --> End[Cmd_end]
  End --> Cleanup[Libération gfx, BG, priorité]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim.c:328-330` : `RunAnimScriptCommand` utilise `sBattleAnimScriptPtr[0]` comme index de `sScriptCmdTable` sans borne. Un script d’animation corrompu ou étendu hors des 48 entrées peut lire hors table puis appeler un pointeur invalide.
- Moyenne — `src/battle_anim.c:210-258` : `LaunchBattleAnimation` accède directement à `animsTable[tableId]` sans vérifier `tableId`. Un identifiant `move`/table hors limite peut indexer hors de `gBattleAnims_Moves` ou hors du tableau fourni.
- Faible — `src/battle_anim.c:362-414` : `Cmd_createsprite` traite `argVar` par une transformation codée sur 64 et la sous-priorité peut devenir négative avant un `CreateSpriteAndAnimate`; aucune validation explicite du nombre d’arguments/longeur script n’est effectuée.

## 5. Oublis & parties incomplets
- `src/battle_anim.c:89` déclare `sAnimMoveIndex` puis le commente « Set but unused »; il est écrit en `ClearBattleAnimationVars` et `LaunchBattleAnimation` mais aucune lecture active n’a été trouvée dans ce fichier.
- Les constantes `continuousAnim` et le branchement dans `Cmd_end` restent fixés à `FALSE` et commentés comme debug en `src/battle_anim.c:478-535`; aucun chemin actif ne modifie réellement ce booléen.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_anim.c:328-330, 112-147` : l’interpréteur mélange pointeurs bytecode natifs, macros `T1_READ_*`/`T2_READ_*`, sous-routines `call/return` et table de commandes. L’absence de garde opcode rend les scripts difficiles à diagnostiquer sans infrastructure de debug native.
- Faible — `src/battle_anim.c:478-535` : `Cmd_end` attend visual/sound/tasks, puis 90 frames SE avant arrêt forcé. Les compteurs servent aussi à prévenir la fin prématurée, mais leurs mise à jour se fait dans plusieurs callbacks/tasks et demeure fragile.
- Faible — `src/battle_anim.c:598-769, 871-1032` : monBG dynamique et statique dupliquent le calcul de couche et de partenaire; la version dynamique suit aussi des tasks de sync tandis que la statique réinitialise directement, augmentant les chances d’écarts d’état.
