# `berry_blender.c`

## 1. Carte d'identité
- **Fichiers :** `src/berry_blender.c`, `include/berry_blender.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — migration moderne GFX/Sprite/BG, adaptation du viewport/atlas SDL2, puis nettoyage des chemins GBA historiques.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente le Berry Blender local/LINK: sélection des baies, synchronisation jusqu’à quatre joueurs, animation centrale/flèches, timings/RPM/scores, classement, calcul du Pokébloc, ajout à la case et répétition de partie.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `DoBerryBlending` alloue `sBerryBlender` puis ouvre `CB2_LoadBerryBlender`; selon `gSpecialVar_0x8004`, `CB2_StartBlenderLink` ou Local initialise la partie. Les tasks/callbacks Link pilotent les commandes, puis `PrintBlendingResults` calcule le Pokébloc et retourne au champ/menu.
- **Structures & état global :** `sBerryBlender` contient states, joueurs, IDs flèches/sprite/score, baies sélectionnées, scores, RPM, timers, palettes/tiles, données TV/records et buffers. `gSendCmd/gRecvCmds` transportent les entrées Link; `gInGameOpponentsNo` détermine NPC/local.
- **Fonctions clés :** `InitLocalPlayers/SetPlayerIdMaps/ProcessLinkPlayerCmds`; `LoadBerryBlenderGfx/InitBlenderBgs/DrawBlenderCenter`; scoring et progress bar; `PrintBlendingResults/PrintBlendingRanking`; `CalculatePokeblock`/`TryAddContestLinkTvShow`; play-again Link/local; cleanup `ReleaseBlenderDisplay`.
- **Interactions avec le reste du dépôt :** dépend de `link.c`, `link_rfu.c`, `task.c`, `sprite.c`, `bg.c`, `palette.c`, `window.c`, `berry.c`, `item.c`, `pokeblock.c`, `tv.c`, `battle_records.c`, `save.c` et les callbacks de script/field.

```mermaid
stateDiagram-v2
    [*] --> SelectBerry
    SelectBerry --> LocalStart: NPC opponents
    SelectBerry --> LinkStart: 0 opponent
    LocalStart --> Countdown
    LinkStart --> LinkSync
    LinkSync --> Countdown
    Countdown --> BlendInput
    BlendInput --> Scores
    Scores --> Results
    Results --> Pokeblock
    Pokeblock --> PlayAgain
    PlayAgain --> SelectBerry
    PlayAgain --> FieldCallback
```

## 4. Défauts, bugs & risques techniques
- **Allocation principale sans garde.** `DoBerryBlending` alloue `sBerryBlender` puis déréférence les champs sans vérifier NULL à `src/berry_blender.c:1061-1070`; `CB2_CheckPlayAgain` peut aussi réallouer sans garde à `src/berry_blender.c:1287-1295`. Une échec mémoire peut crasher directement.
- **Création de flèches/sprites sans contrôle d’ID.** Plusieurs boucles créent quatre flèches puis déréférencent immédiatement `gSprites[...]` à `src/berry_blender.c:1108-1114,1339-1343,1681-1687,2027-2035,3729-3739`. `CreateSprite` peut retourner `MAX_SPRITES`; aucun contrôle n’est effectué avant usage.
- **Nombre de joueurs depuis input variable.** `InitLocalPlayers(gSpecialVar_0x8004)` reçoit un nombre externe de NPC/option, et les structures bouclent sur `BLENDER_MAX_PLAYERS` tout en indexant mappings/scores à `src/berry_blender.c:1061-1070,1287-1295`. Une valeur hors de la plage attendue doit être vérifiée avant les mappings.
- **Calcul Pokébloc ajoute sans confirmer la place.** Dans les résultats, `AddPokeblock(&pokeblock)` est appelé sans vérifier son booléen de retour à `src/berry_blender.c:3598-3608`; le chemin play-again vérifie la case avant partie, mais une case peut devenir pleine pendant l’écran ou le calcul peut échouer dans une autre race.

## 5. Oublis & parties incomplètes
- Champs `unused0/unused1/unused2/unused3`, `unk0/unk1`, pal palette, textes, animations et fonctions Debug sont explicitement unused/never read à `src/berry_blender.c:147-188,257-262,2388-2511`.
- Deux tableaux de noms/animations conservent des variants jamais sélectionnés; seules certaines animations/effets sont actives à `src/berry_blender.c:737-740`.

## 6. Code bizarre / à revoir
- Les commandes Link réutilisent des champs numériques (`BLENDER_COMM_SCORE/STOP_TYPE/RESP`) selon les états local/Link, ce qui dépend de plusieurs enums similaires à `include/berry_blender.h:3-10`.
- La structure `BerryBlender` mélange debugging, sprites, game block, TV, palettes, tilemaps, DMA/temps et états Link dans une seule grosse allocation à `src/berry_blender.c:147-188`.
