# `intro.c`

## 1. Carte d'identité
- **Fichiers :** `src/intro.c`, `include/intro.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — le port SDL2 charge les ressources d'introduction depuis la ROM native via offsets explicites `rom + 0x...`, remplit les tables de sprite comprimées dynamiquement et fournit des chemins `PLATFORM_SDL2` pour les couches BG. Les machines de scène et l'ordre visuel restent largement hérités de pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier produit l'écran copyright, le logo Game Freak, la scène à vélo, l'affrontement Groudon/Kyogre/Rayquaza et retourne ensuite au titre. Il gère les timers globaux de cinématique, sprites animés, tilemaps/palettes, effets scanline/zoom et le démarrage du multiboot GameCube sur l'écran copyright.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_InitCopyrightScreenAfterBootup` démarre le copyright après le boot et initialise sauvegarde/heap une fois la scène terminée. `CB2_InitCopyrightScreenAfterTitleScreen` relance le copyright depuis le titre. `MainCB2_Intro` exécute tasks/sprites/palettes; toute touche active termine la cinématique via `MainCB2_EndIntro`, tandis que les tasks passent de scène en scène avec `gIntroFrameCounter`.
- **Structures & état global :** timers globaux `gIntroFrameCounter`, genre aléatoire `sIntroCharacterGender`, offset Flygon `sFlygonYOffset`, pointeurs ROM des palettes/tilemaps/GFX et tables SDL2 de GfxHandle. Les tasks stockent IDs sprites et états scène dans `data[]`; les sprites réutilisent les champs pour états animation, matrices, delays et task IDs.
- **Fonctions clés :**
  - `SetUpCopyrightScreen` / `CB2_InitCopyrightScreen*` : initialisation copyright, fade et multiboot GameCube.
  - `Task_Scene1_*` : logo, gouttes d'eau, panoramique plantes/Flygon.
  - `Task_Scene2_*` : vélo, Manectric/Torchic/Volbeat/Flygon.
  - `Task_Scene3_*` : Poké Ball, Groudon, Kyogre, nuages, éclairs, Rayquaza et sortie.
  - `PanFadeAndZoomScreen` / `PanFadeAndZoomLegendaries` : affine BG2/BG1 zoom/panorama.
  - `CreateWaterDrop`, `CreateGameFreakLogoSprites`, createurs de sprites légendaires/confettis : réservations matrices et sprites.
- **Interactions avec le reste du dépôt :** appelé depuis le démarrage/titre via `intro.h`; dépend de `title_screen.c`, `main.c`, `task.c`, `sprite.c`, `palette.c`, `scanline_effect.c`, `gpu_regs.c`, `intro_credits_graphics.h`, `platform/rom_graphics.c`, assets intro et callbacks GameCube multiboot.

```mermaid
flowchart LR
    A[Boot or title] --> B[Copyright screen]
    B --> C[Scene 1 GF logo/plants]
    C --> D[Scene 2 bike/Pokemon]
    D --> E[Scene 3 Groudon/Kyogre/Rayquaza]
    E --> F[MainCB2_EndIntro]
    F --> G[Title callback]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — `src/intro.c:2422-2451,2446-2449` — bulles Kyogre —** hors `BUGFIX`, `CreateKyogreBubbleSprites_Fins` assigne aux bulles des nageoires les délais du premier set (`sKyogreBubbleData[i][2]`) au lieu du second set; cela provoque des timings/spawn différents de l'intention. Avec `BUGFIX`, la branche corrige explicitement le défaut.
- **Moyenne — `src/intro.c:1357,1395,1430,1488,1549-1562,2171-2176,2422-2451,2661-2678,3237-3277,3524-3545` — créations de sprites/matrices —** plusieurs fonctions vérifient la réserve/matrice mais déréférencent ensuite les IDs `CreateSprite` sans contrôle uniforme `MAX_SPRITES`; une saturation peut écraser le pool/NULL. `CreateWaterDrop` et `CreateGameFreakLogoSprites` sont particulièrement multi-création.
- **Faible — `src/intro.c:209-227,1046-1066` — graphiques par offsets ROM —** les pointeurs intro sont initialisés depuis des offsets absolus dans une ROM chargée par `platform/rom_graphics.c`; si l'image ROM/version diffère ou si l'initialisation n'est pas appelée avant la scène, les pointeurs peuvent référencer des données incompatibles sans validation locale.

## 5. Oublis & parties incomplètes
- `src/intro.c:182,232,200-207,916,656-659` conserve plusieurs données/tables/animations explicitement UNUSED ou commentées comme inutilisées (`sUnusedVar`, `sUnusedData`, palettes/tiles/streaks, templates Presents, animations LookBack/LookForward et Slow).
- `src/intro.c:3519` conserve `unused` dans `CreateGameFreakLogoSprites` sans utilisation active.
- Les branches alternatives GBA restent dans plusieurs chargements BG mais les build actifs utilisent les chemins SDL2; elles sont conservées comme legacy.

## 6. Code bizarre / à revoir
- **Faible — `src/intro.c:209-227` — offsets ROM codés en dur —** la fonction initialisation stocke seize pointeurs depuis des adresses absolues `0x5DFF90..0x5E494C`, sans table/constantes nommées ni vérification de la taille ROM.
- **Faible — `src/intro.c:2441-2451` — set de bulles —** le taskId est ignoré dans le créateur fins et `sUnk=64` n'est jamais lu dans `SpriteCB_KyogreBubbles`, selon le commentaire local.
- **Faible — `src/intro.c:240-247,1430-1431,3237-3277` — champs sprite génériques —** la cinématique stocke états, timers, IDs, matrices et offsets dans des macros `data[]`/`sState` réutilisées selon la scène, sans types dédiés.
