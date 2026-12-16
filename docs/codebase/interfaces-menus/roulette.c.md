# `roulette.c`

## 1. Carte d'identité
- **Fichiers :** `include/roulette.h`, `include/constants/roulette.h`, `src/roulette.c`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — migration vers les API graphiques modernes/SDL2, décompression locale dédiée et réaffectation des tilemaps/BG
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente intégralement le jeu de roulette du Casino. Il initialise la table selon les mises et le tarif spécial, affiche roue/grille/crédits, gère paris/sélections, lance jusqu’à six balles, calcule les gains avec multiplicateurs et restitue les pièces/retourne au script de champ.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `PlayRoulette()` verrouille le champ, affiche la fenêtre pièces et crée `Task_PrintRouletteEntryMsg`. Après validation de mise, `Task_InitRoulette` initialise les BG, palettes, sprites et la boucle `Task_StartPlaying`.
- **Structures & état global :** `sRoulette` centralise table, mise minimum, hits, sélection, rotation, état des six balles, IDs sprites, tâches, utilitaire de flash et buffers tilemap. `sRouletteDecompBuf[0x2000]` sert aux décompressions temporaires de sprites/graphismes.
- **Fonctions clés :** `InitRouletteBgAndWindows()` alloue l’état et décompresse la grille; `InitRouletteTableData()` applique table/tarif/mises; `Task_HandleBetGridInput()` pilote le pari; `Task_InitBallRoll()`/`Task_RollBall()` pilotent les balles et leur RNG; `RecordHit()`/`GetMultiplier()` calculent gains; `ExitRoulette()` et `Task_ExitRoulette()` font l’évacuation/finalise pièces.
- **Interactions avec le reste du dépôt :** utilise la couche pièces, TV, RTC/heure locale, hasard, sprites/BG/fenêtres, sons, scripts Game Corner et les assets `graphics/roulette/*`.

```mermaid
flowchart TD
  A[PlayRoulette] --> B[Task_PrintRouletteEntryMsg]
  B --> C{Coins suffisants ?}
  C -->|Non| D[Retour script]
  C -->|Oui| E[InitRouletteBgAndWindows]
  E --> F[Init table/grid/sprites]
  F --> G[Task_StartPlaying]
  G --> H[Sélection pari]
  H --> I[Roll 6 balles]
  I --> J[Record hits + payout]
  J --> K{Encore jouer ?}
  K -->|Oui| G
  K -->|Non| L[ExitRoulette]
  L --> M[SetCoins + ReturnFromRoulette]
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `InitRouletteBgAndWindows()` alloue `sRoulette` puis déréfence immédiatement plusieurs champs sans contrôle du pointeur: `src/roulette.c:1102-1116`. Toute pénurie heap provoque un crash avant l’ouverture de l’interface.
- **Critique — confirmé:** de nombreuses fonctions créent des sprites puis indexent directement `gSprites[spriteId]` sans vérifier `MAX_SPRITES`: `src/roulette.c:3529-3537,3559-3580,3627-3633,3735-3755,3864-3867,4359-4397`. Une panne de sprites peut donc donner des ID invalides et des déréférencements hors tableau.
- **Moyenne — confirmé:** `InitRouletteBgAndWindows()` décompresse `gridTilemap` dans `malloc_and_decompress()` sans vérifier explicitement le résultat avant affectation, puis certaines fonctions utilisent ce pointeur: `src/roulette.c:1115-1116,1118-1125`. Un échec peut laisser un pointeur NULL au dessin du tilemap.

## 5. Oublis & parties incomplètes
- Plusieurs symboles de structures sont explicitement commentés non lus (`unk0`, `ballTravelDist`, champs `GridSelection`, ID table) mais participent à l’empreinte EWRAM/ROM; `src/roulette.c:273,284-301`.
- `LoadOrFreeMiscSpritePalettesAndSheets(TRUE)` est commentée « Unused » et ne semble être qu’un chemin de libération legacy: `src/roulette.c:3509-3526`.

## 6. Code bizarre / à revoir
- La roulette conserve jusqu’à `MAX_SPRITES` dans un tableau `u8 spriteIds[MAX_SPRITES]`, centralisant plus de 64 slots graphiques avec plusieurs IDs marqués unused: `src/roulette.c:318-320,223-250`.
- Plusieurs fonctions de stress/repositionnement du sprite roulent avec des masques, offsets de 8 bits et données `s16/u8` historiques, par exemple le packing des balles/instances Shroomish/Taillow: `src/roulette.c:4359-4397`.
