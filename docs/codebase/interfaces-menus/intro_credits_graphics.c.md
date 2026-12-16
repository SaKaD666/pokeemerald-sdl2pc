# `intro_credits_graphics.c`

## 1. Carte d'identité
- **Fichiers :** `src/intro_credits_graphics.c`, `include/intro_credits_graphics.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — ajout de création et destruction dynamique des tile sheets/maps SDL2, décodage des tilemaps avec slices 32×32/64×32, chargement des assets depuis la ROM par offsets et adaptation des tailles de palettes/sprites. La logique de scrolling/crédits reste d'origine.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier fournit les graphiques communs de la scène 2 de l'intro et des crédits : herbe, nuages, arbres, maisons, joueurs Brendan/May, bicyclettes, Flygon/Latios/Latias, palettes et animations. Il crée aussi les décors en mouvement et les tâches qui scrollent les quatre BG pendant les trajets à vélo.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `intro.c` appelle `LoadIntroPart2Graphics(1)` et les créateurs de sprites. `credits.c` appelle `LoadCreditsSceneGraphics`, `SetCreditsSceneBgCnt`, `CreateBicycleBgAnimationTask` et les créateurs joueurs/Flygon selon la scène.
- **Structures & état global :** `IntroCreditsSpriteMetadata` décrit animation, OAM shape/size, position, priorité et vitesse horizontale des nuages/arbres/maisons. Trois variables EWRAM pilotent la base/offset vertical et l'état frozen/destroy/normal. Les tables globales exportées contiennent les sheets/palettes joueurs, vélo, rivaux et crédits.
- **Fonctions clés :**
  - `LoadIntroPart2Graphics` / `LoadCreditsSceneGraphics` : charge palettes, tiles/tilemaps, sprite sheets et décors selon scène.
  - `SetIntroPart2BgCnt` / `SetCreditsSceneBgCnt` : configure les BG GBA/SDL2.
  - `CreateBicycleBgAnimationTask` : scroll fixe BG1/BG2/BG3 en 16.16 avec offsets reprises en 16 bits.
  - `CreateMovingScenerySprites` : crée les nuages/arbres/maisons et configure shape/size/palette/animation.
  - `CreateIntroBrendanSprite`, `CreateIntroMaySprite`, `CreateIntroFlygonSprite` : crée les paires joueur+vélo ou Flygon split en deux sprites.
  - `IntroCreditsGraphics_InitRomGraphics` : initialise les pointeurs assets depuis les offsets ROM et les tableaux exportés.
- **Interactions avec le reste du dépôt :** appelé directement par `intro.c` et `credits.c`; dépend de `platform/gfx.c`, `malloc.c`, `decompress.c`, `gpu_regs.c`, `sprite.c`, `palette.c`, `task.c`, `rom_graphics.c` et des graphiques intro/crédits.

```mermaid
flowchart LR
    A[intro.c / credits.c] --> B[Load scene graphics]
    B --> C[SDL2/GBA BG + palettes]
    C --> D[Create moving scenery]
    C --> E[Create player/bicycle/Flygon sprites]
    D --> F[Bicycle BG animation task]
    E --> F
```

## 4. Défauts, bugs & risques techniques
- **Critique — `src/intro_credits_graphics.c:1367-1371,1376-1377` — initialisation hors bornes des sprite sheets —** les tableaux `gSpriteSheet_CreditsBrendan`, `gSpriteSheet_CreditsMay`, `gSpriteSheet_CreditsBicycle`, les sheets Latios/Latias et rival sont déclarés avec deux éléments (sheet réelle plus sentinel) aux lignes 642-721, mais l'initialiseur écrit l'élément `[2]`. C'est une écriture hors tableau, donc les pointeurs `data` réels restent à `NULL` ou non initialisés; les scènes crédits peuvent charger des sheets vides et le fork peut écrire de la mémoire adjacente selon le layout compile.
- **Moyenne — `src/intro_credits_graphics.c:1168-1192,1252-1261,1265-1315` — ID sprites sans garde —** `CreateMovingScenerySprites`, les créateurs de joueur/vélo et les créateurs Flygon prennent l'ID retourné puis indexent `gSprites[sprite]` sans vérifier `MAX_SPRITES`; une saturation du pool peut déréférencer un ID invalide.
- **Moyenne — `src/intro_credits_graphics.c:744-823` — allocation SDL2 tilemap/tile sheet —** `CreateIntroCreditsTileSheet` alloue `tilesBuf` sans vérifier `Alloc`; `Gfx_CreateTileSheet` peut échouer puis le code appelle quand même `Gfx_GetSheetPtr`, et les map buffers utilisent les retours non vérifiés uniformément avant décompression/mise à jour.
- **Faible — `src/intro_credits_graphics.c:1320-1377` — offsets ROM absolus —** tous les pointeurs assets sont dérivés d'adresses ROM figées et aucune vérification de longueur/version n'accompagne `Platform_GetRomData` avant les décompressions.

## 5. Oublis & parties incomplètes
- `src/intro_credits_graphics.c:69,613-625,672-691,1298-1306` conserve `sUnused[0xF0]`, une sheet Flygon Latios unused, les sheets Latios/Latias unused et `CreateIntroFlygonSprite_Unused` sans appel actif.
- Les branches GBA sont conservées pour chaque loader tandis que le fork utilise surtout les chemins SDL2; elles restent nécessaires aux builds non-SDL2 mais représentent des variantes parallèles à maintenir.

## 6. Code bizarre / à revoir
- **Faible — `src/intro_credits_graphics.c:1320-1377` — initialisation assets indexée —** les pointeurs ROM sont une liste de littéraux absolus mélangée à des affectations dans des tableaux dont les indices/sentinelles ont déjà montré une incohérence `[2]`; cela rend les erreurs d'index très difficiles à détecter sans assertions statiques.
- **Faible — `src/intro_credits_graphics.c:1050-1073,1180-1192` — décorrélation wide/GBA —** les offsets de scène sont convertis selon `IsFrameViewGbaSize`, mais le scrolling garde des valeurs 16.16 et des wrap de largeur distincts; le comportement wide dépend de plusieurs seuils historiques.
