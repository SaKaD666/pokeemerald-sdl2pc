# `pokenav_main_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_main_menu.c`, `include/pokenav.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — la fiche charge désormais les graphismes PokéNav depuis les patches ROM/SDL2, étend le tilemap du header à 40 colonnes et adapte sprites, palette et positions à l’affichage élargi.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit le cadre graphique permanent du PokéNav: BG principal, barre d’aide, icône Navgear tournante, headers gauche principaux/sous-menus, fades, glissements haut/bas des bandeaux et gestion des palettes/sprites communs aux sous-écrans.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `InitPokenavMainMenu()` alloue `POKENAV_SUBSTRUCT_MAIN_MENU`, réinitialise sprites/palettes et lance `LoopedTask_InitPokenavMenu`. `pokenav.c` enclenche et ferme ce menu via les callbacks centraux.
- **Structures & état global :** `Pokenav_MainMenu` conserve callback actif générique, tâche courante, fenêtre help bar, masque palettes, trois groupes de sprites (Navgear et deux headers x2) et buffer tilemap `BG_SCREEN_SIZE*2` sous SDL2.
- **Fonctions clés :** `LoopedTask_InitPokenavMenu()` initialise BG/fenêtres/ressources; `ExpandPokenavHeaderTilemap()` remplit les colonnes 21–39; `PokenavFadeScreen()` pilote les fades; `SlideMenuHeaderUp/Down()` anime le BG; `LoadLeftHeaderGfxForIndex()` charge une vignette principale ou sous-menu; `CreateLeftHeaderSprites()` crée les quatre sprites de header.
- **Interactions avec le reste du dépôt :** dépend des patches ROM (`src/platform/rom_graphics.c:249-265`) pour remplir les pointeurs d’assets headers initialement NULL, et sert toutes les transitions Condition, Rubans, Match Call et région via `Load/Show/Hide/Slide`.

```mermaid
flowchart TD
  A[InitPokenavMainMenu] --> B[Reset sprites/palettes]
  B --> C[LoopedTask_InitPokenavMenu]
  C --> D[Load BG/header 40x32]
  D --> E[Init help bar]
  E --> F[Create Navgear + headers]
  F --> G[SetActiveMenuLoopTasks]
  G --> H{Sous-menu}
  H --> I[Load/Show left header]
  H --> J[Slide + help bar]
  H --> K[Fade palette]
  K --> L[Shutdown/Cleanup]
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `InitPokenavMainMenuResources()` puis `CreateLeftHeaderSprites()` récupèrent directement les IDs retournés par `CreateSprite()` et les placent dans `gSprites` sans valider `< MAX_SPRITES` dans `src/pokenav_main_menu.c:575-579,654-692`. Un échec de sprite entraîne un pointeur hors tableau et peut casser cleanup ou callbacks.
- **Moyenne — confirmé:** `CleanupPokenavMainMenuResources()` suppose que `spinningPokenav` existe et `DestroySprite()` est appelé directement dans `src/pokenav_main_menu.c:583-589,629-635`. Si l’allocation sprite échoue ou l’init est interrompu, la fermeture peut détruire un pointeur invalide.
- **Faible — confirmé:** `SetActiveMenuLoopTasks()` reçoit des pointeurs `void *` puis les stocke comme `void (*)`/`u32 (*)` dans `src/pokenav_main_menu.c:429-434`; aucune vérification ni typage ne garantit la compatibilité des callbacks fournis.
- **Faible — confirmé:** `Pokenav_AllocAndLoadPalettes()` ignore un échec individuel sans retourner d’état dans `src/pokenav_main_menu.c:503-516`; les fonctions suivantes continuent avec une palette `IndexOfSpritePaletteTag()` potentiellement absente.

## 5. Oublis & parties incomplètes
- `sBlueLightCopy[]` est conservée explicitement comme copie inutilisée de tiles dans `src/pokenav_main_menu.c:48-49`; aucune référence extérieure n’est confirmée.
- `Pokenav_MainMenu.unused` est écrit sans lecture utile dans `src/pokenav_main_menu.c:20-29,431-443` et constitue un reliquat d’ancien état GBA/fork.
- Aucun test local ne vérifie `sPokenavHeaderBuf[0x1000]` contre la taille décompressée réelle des sous-headers avant `LZ77UnCompWram` dans `src/pokenav_main_menu.c:762-779`; la taille est supposée tenir dans le buffer 8 Ko.

## 6. Code bizarre / à revoir
- Plusieurs tables de headers restent exposées en variables non `const` uniquement pour être repatchées par `PatchPokenav()` dans `src/pokenav_main_menu.c:136-207, src/platform/rom_graphics.c:249-265`.
- `CopyPaletteIntoBufferUnfaded()` duplique un wrapper très simple autour de `CpuCopy16` dans `src/pokenav_main_menu.c:495-501`, probablement une séparation historique GBA/SDL2.
- `SlideMenuHeaderUp/Down` anime un même BG par bornes fixes `0x2000`/384 en coordonnées 8.8 dans `src/pokenav_main_menu.c:464-490`.
