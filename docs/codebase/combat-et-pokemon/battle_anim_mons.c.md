# `battle_anim_mons.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_anim_mons.c`, `include/battle_anim.h` (fonctions/structures publiques)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — coordonnées `u16` SDL2 pour éviter les wrap à 256, positions plateformes/doubles adaptées, écrans large, matrices OAM SDL2, feuilles de sprites dynamiques et copie graphique via `Gfx_*`/`GetSpriteTilePtrByTile`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les primitives centrales des animations de combat: coordonnées des battlers, dimensions/hauteurs/elevation des sprites, positionnement des sprites temporaires, translations linéaires/arcs rapides, transformations affines, priorités, palettes, fonds de bataille et clone/création de sprites Pokémon temporaires.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé directement par presque tous les fichiers `battle_anim_*.c`, par les visual tasks/scripts battle et par les créations de sprites temporaires Role Play/Snatch.
- **Structures & état global :** `gBattleAnimArgs`, `gSprites`, `gTasks`, `gBattleSpritesDataPtr`, `gBattlerPositions`, `gBattlerSpriteIds`, parties/player/enemy, coordonnées/matrices OAM, buffers BG animation et `gMonSpritesGfxPtr`.
- **Fonctions clés :** `GetBattlerSpriteCoord/Coord2/Attr` calculent positions/attributs; `SetAverageBattlerPositions` fournit le centre double battle; `InitSpritePosToAnimTarget/Attacker` initialise les sprites; `Init/AnimTranslateLinear*` effectuent les déplacements fixed-point; `SetSpriteRotScale` applique les matrices; `GetBattleAnimBg*` centralisent les ressources BG; `CloneBattlerSpriteWithBlend` clone un battler; `CreateAdditionalMonSpriteForMoveAnim` décompresse sprite/palette dans une feuille dynamique.
- **Interactions avec le reste du dépôt :** Tous les modules `battle_anim_*`, [battle_anim.c](battle_anim.c.md), `battle.c`, `battle_bg.c`, `sprite.c`, `bg.c`, `palette.c`, `decompress.c`, `trig.c`, `platform/gfx.h` et `data/battle_anim_scripts.s`.

```mermaid
flowchart TD
  Script[data/battle_anim_scripts.s] --> Task[Visual task / callback]
  Task --> Coord[GetBattlerSpriteCoord*]
  Task --> Sprite[InitSpritePos*/translation]
  Coord --> Anim[Arc/linear/rotScale]
  Sprite --> Anim
  Anim --> GPU[Palette/BG/OAM/sheets]
  GPU --> Cleanup[Destroy/free matrix/palette]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_anim_mons.c:806-824,1082-1099,1211-1239,1271-1282` : les initialiseurs d’arc/translation divisent ou décalent selon `sprite->data[0]` sans garde contre zéro. Un callback mal initialisé peut produire une division entière par zéro dans `InitAnimArcTranslation`, `InitSpriteDataForLinearTranslation`, `InitAnimLinearTranslation` ou les variantes rapides.
- Moyenne — `src/battle_anim_mons.c:2069-2135` : `CreateAdditionalMonSpriteForMoveAnim` ne vérifie pas `spriteId == MAX_SPRITES` ni `id` dans le tableau de deux templates avant les accès; en cas d’échec de palette/sprite ou d’argument externe invalide, il peut indexer une sentinelle ou hors tableau, puis accéder à `gSprites[spriteId]` en concours.
- Moyenne — `src/battle_anim_mons.c:880-917` : `GetBattlerAtPosition` peut retourner `i == gBattlersCount` sans correspondance trouvée, et `GetBattlerSpriteCoord` indexe directement `sBattlerCoords[][][GetBattlerPosition(battler)]`; les deux fonctions ne valident pas les entrées/positions quand battler ou position sont invalides.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_anim_mons.c:1161-1180,1492-1493,2015-2018` : plusieurs helpers sont explicitement `UNUSED` ou conservés sans appel actif (`AnimTranslateLinear_WithFollowup_SetCornerVecX`, `GetSpritePalIdxByPosition`, `SetPriorityForVisibleBattlers`) dans les chemins vérifiés.

## 6. Code bizarre / à revoir
- Faible — `src/battle_anim_mons.c:1082-1278` : les quatre familles de translations utilisent des encodages fixed-point incompatibles (signes dans le bit faible, `<<8` ou `<<4`) avec des casts `u16`; les différences sont historiques et difficiles à auditer sans un contrat unique.
- Faible — `src/battle_anim_mons.c:2069-2135` : `CreateAdditionalMonSpriteForMoveAnim` mélange chargement palette/pokepic, décompression buffer, feuille SDL2, copie sheet, création sprite et gestion Contest dans une seule fonction sans compensation complète en cas d’échec intermédiaire.
