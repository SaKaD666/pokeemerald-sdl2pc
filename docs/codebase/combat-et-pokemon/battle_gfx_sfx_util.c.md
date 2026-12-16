# `battle_gfx_sfx_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_gfx_sfx_util.c`, `include/battle_gfx_sfx_util.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migrations VRAM vers les API `Gfx_*`/`Bg_*`, remplacement des buffers globaux de décompression par des tableaux locaux, adaptation de la copie des tuiles Pokémon transformées par `GetSpriteTileVram`, et mise à jour de l’affinité sprite via les helpers SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les utilitaires graphiques, sonores et de sprites utilisés autour de la boucle battle. Il couvre les choix automatiques du Battle Palace, les animations de statut/table/special, le chargement des Pokémon et entraîneurs, les healthboxes, les ombres ennemies, les transformations/Substitute/Castform, la musique de faible HP et les allocations temporaires des graphismes de Pokémon.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** allocaté au démarrage du battle par `battle_main.c`, alimenté progressivement par les contrôleurs battle et les callbacks d’animation, puis libéré à la sortie du battle. Certaines fonctions sont aussi reprises par les écrans reshow, Contest, évolution, éclosion et trade.
- **Structures & état global :** `gBattleSpritesDataPtr` (`BattleSpriteData`) porte les données battler, healthbox, animation et barres; `gMonSpritesGfxPtr` (`MonSpritesGfx`) possède les buffers de sprites de quatre battlers et les `SpriteTemplate`/`SpriteFrameImage`. Le fichier manipule aussi `gBattleStruct`, `gSprites`, `gBattlerSpriteIds`, les buffers battle, les pallettes et l’API sonore.
- **Fonctions clés :** `AllocateBattleSpritesData`/`FreeBattleSpritesData` gèrent l’état battle; `ChooseMoveAndTargetInBattlePalace` sélectionne une catégorie Nature puis délègue au BattleAI; `TryHandleLaunchBattleTableAnimation`/`InitAndLaunchSpecialAnimation` synchronisent les scripts avec les flags de battler; `BattleLoadOpponentMonSpriteGfx`/`BattleLoadPlayerMonSpriteGfx` décompressent images et palettes; `BattleInitAllSprites` avance une initialisation par étapes; `HandleSpeciesGfxDataChange` gère Transform/Castform; `FillAroundBattleWindows` étend les couleurs de tuiles autour des fenêtres; `AllocateMonSpritesGfx`/`FreeMonSpritesGfx` gèrent les graphismes Pokémon temporaires.
- **Interactions avec le reste du dépôt :** appelé depuis [battle_main.c](battle_main.c.md), `reshow_battle_screen.c`, les contrôleurs battle, `battle_anim_effects_3.c`, Contest, evolution_scene, trade, egg_hatch et pokeblock_feed. Dépend de `battle.h`, `battle_interface.c`, `battle_anim.c`, `bg.c`, `palette.c`, `sprite.c`, `decompress.c`, `pokemon.c`, `m4a.c` et des tables graphiques/sons.

```mermaid
flowchart TD
  BattleMain[battle_main.c] --> Alloc[AllocateBattleSpritesData / AllocateMonSpritesGfx]
  Alloc --> Init[BattleInitAllSprites]
  Init --> Controllers[Contrôleurs battler]
  Controllers --> Load[BattleLoad*MonSpriteGfx]
  Controllers --> Anim[TryHandleLaunchBattleTableAnimation]
  Anim --> Script[gAnimScriptCallback]
  Controllers --> Transform[HandleSpeciesGfxDataChange]
  BattleMain --> Reshow[reshow_battle_screen.c]
  Reshow --> Fill[FillAroundBattleWindows]
  BattleMain --> Free[FreeBattleSpritesData / FreeMonSpritesGfx]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_gfx_sfx_util.c:194-201,228-236` : `ChooseMoveAndTargetInBattlePalace` contient, hors `BUGFIX`, une mauvaise lecture du groupe Support: les deux tests utilisent le masque Defense, ce qui fausse le choix préféré et peut déplacer une sélection vers un groupe aléatoire. Voir `include/config.h:48` : `BUGFIX` est désactivé par défaut.
- Moyenne — `src/battle_gfx_sfx_util.c:89-96` : `AllocateBattleSpritesData` alloue la racine puis quatre sous-structures sans vérifier leur adresse avant les écritures suivantes; en cas de mémoire insuffisante, les pointeurs peuvent être dereférencés depuis `battle_main.c:610`.
- Moyenne — `src/battle_gfx_sfx_util.c:1310-1332` : `AllocateMonSpritesGfx` alloue `gMonSpritesGfxPtr`, `firstDecompressed` et `barFontGfx` sans garde d’échec, puis initialise les pointeurs et modèles; une allocation échouée peut produire des null dereferences ou des free partiels incohérents.
- Moyenne — `src/battle_gfx_sfx_util.c:721-732` : hors `BUGFIX`, `DecompressTrainerBackPic` affirme que les données non compressées seront décompressées sans crash grâce à des octets zéro dans l’en-tête; ce comportement dépend donc des pixels/assets et peut devenir instable lors d’une substitution ou d’une recompilation.
- Faible — `src/battle_gfx_sfx_util.c:1000-1008` : `HandleSpeciesGfxDataChange` copie les tuiles Pokémon avec `GetSpriteTileVram` puis ignore silencieusement `dest == NULL`; la palette continue d’être chargée même si les pixels n’ont pas été copiés, produisant un battler visuellement obsolète sans erreur explicite.
- Faible — `src/battle_gfx_sfx_util.c:1274-1297` : `FillAroundBattleWindows` demande `0x360` octets puis écrit exactement jusqu’à `0x360` à partir de l’offset `0x240`; le helper vérifie cette taille à présent, mais toute modification future de l’offset/format 64x32 peut dépasser silencieusement l’hypothèse du sheet.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_gfx_sfx_util.c:701-736,745-746` : `BattleGfxSfxDummy1`, `BattleGfxSfxDummy2`, `BattleGfxSfxDummy3` et `BattleLoadAllHealthBoxesGfxAtOnce` sont des restes/stubs explicitement sans comportement utile ou inutilisés. Aucun appel actif n’a été trouvé pour ces deux dernières fonctions au-delà de leur définition.
- Faible — `src/battle_gfx_sfx_util.c:383-389` : `UnusedDoBattleSpriteAffineAnim` est explicitement marqué `UNUSED` et n’a pas de chemin appelant actif identifié.
- Rien d’autre à signaler pour les registres GBA ou interruptions dans ce fichier: les opérations VRAM historiques sont désormais médiées par les API SDL2 BG/sprite.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_gfx_sfx_util.c:111-245` : le choix Battle Palace réutilise lourdement `var1`/`var2` sous des macros locales (`maxGroupNum`, `selectedMoves`, `randSelectGroup`, etc.), rendant les sections de comptage, masques et branchements difficiles à auditer.
- Faible — `src/battle_gfx_sfx_util.c:722-729` : le choix entre copie directe sous `BUGFIX` et décompression sous la variante vanilla ajoute un comportement d’assets historique à une fonction de chargement déjà sensible aux formats de données.
- Faible — `src/battle_gfx_sfx_util.c:631-633,687-689` : les commentaires `transform’s white/pink color` utilisent `RGB_WHITE` dans les deux cas, avec un comportement visuel blanc attendu pour les transformations, malgré les mots de commentaire opposés.
