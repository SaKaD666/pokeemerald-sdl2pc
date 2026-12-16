# `pokemon_summary_screen.c`

## 1. Carte d'identité
- **Fichiers :** `include/pokemon_summary_screen.h`, `src/pokemon_summary_screen.c`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptations 16:9/native, nouvelles couleurs IV/EV, icône Physique/Spéciale/Statut, couleurs/types et disposition étendue des pages
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair implémente l’écran résumé Pokémon utilisé depuis les équipes, le stockage, les échanges, les Battle Tents, les appreneurs de capacités et d’autres interfaces. Il affiche quatre pages (infos, stats, attaques combat, attaques concours), permet le changement de Pokémon, l’édition du positionnement des attaques et le remplacement d’une attaque dans les modes concernés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ShowPokemonSummaryScreen()` initialise `sMonSummaryScreen`, configure le mode/page, crée le gestionnaire graphique si nécessaire et bascule sur `CB2_InitSummaryScreen`. `CB2_InitSummaryScreen()` appelle `LoadGraphics()` sur plusieurs frames, puis crée une task `Task_HandleInput` ou `Task_SetHandleReplaceMoveInput`.
- **Structures & état global :** `sMonSummaryScreen` contient la liste actuelle, Pokémon courant, résumé extrait, indices/page, mode, sprites, fenêtres, buffers tilemap, drapeaux et callback de retour. `gLastViewedMonIndex` conserve la sélection au closing; `sMoveSlotToReplace` communique l’emplacement retenu.
- **Fonctions clés :** `ShowPokemonSummaryScreen()` initialise le contexte; `LoadGraphics()` prépare BG, fenêtres, graphismes, données Pokémon et sprites; `ExtractMonDataToSummaryStruct()` extrait les données sur plusieurs frames; `ChangeSummaryPokemon()` change de Pokémon; `ChangePage()` pilote les transitions; `SwapMonMoves()`/`SwapBoxMonMoves()` réordonnent les attaques; `CloseSummaryScreen()` restaure le callback appelant et libère les ressources.
- **Interactions avec le reste du dépôt :** largement appelé depuis les menus équipe, PC stockage, Trade, Battle Factory/Tent et appreneur de capacité. Utilise les API Pokémon/box, sprites, fenêtres, tilemaps/BG, sprite markings, balles, types, nature/IV/EV, attaques et maladies.

```mermaid
flowchart TD
  A[Appel ShowPokemonSummaryScreen] --> B[Alloc et initialisation sMonSummaryScreen]
  B --> C[CB2_InitSummaryScreen]
  C --> D[LoadGraphics sur plusieurs frames]
  D --> E[Création sprite/tilemaps/fenêtres]
  E --> F{Mode}
  F -->|Normal| G[Task_HandleInput]
  F -->|Select move| H[Task_SetHandleReplaceMoveInput]
  G --> I[Changement Pokémon/Page/Sortie]
  H --> J[Sélection/remplacement attaque]
  I --> K[CloseSummaryScreen]
  J --> K
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `ShowPokemonSummaryScreen()` alloue `sMonSummaryScreen` avec `AllocZeroed()` puis déréfence immédiatement ses champs sans contrôle du pointeur: `src/pokemon_summary_screen.c:1197-1222`. Toute pénurie heap mène à un crash avant l’installation du callback.
- **Critique — confirmé:** plusieurs créations de sprite ne vérifient pas `SPRITE_NONE` avant d’écrire/configurer `gSprites`: catégorie, balle, statut, sélecteurs et sprites de type. Exemples: `src/pokemon_summary_screen.c:4583-4602,4624-4638`. En cas d’échec, les indices restent invalides et peuvent indexer hors `gSprites` dans les callbacks ou cleanup.
- **Moyenne — confirmé:** `RemoveAndCreateMonMarkingsSprite()` appelle `DestroySprite(sMonSummaryScreen->markingsSprite)` sans vérifier que le pointeur a été créé: `src/pokemon_summary_screen.c:4576-4580`. Un échec préalable dans `CreateMonMarkingsSprite()` laisse potentiellement un pointeur NULL puis la tâche de changement de Pokémon peut déréférencer ce chemin.

## 5. Oublis & parties incomplètes
- Plusieurs fenêtres dynamiques suivent un tableau `windowIds`; le nettoyage et les branches d’échec doivent être vérifiés car `AddWindowFromTemplateList()` peut retourner `WINDOW_NONE`, mais les fonctions utilisent surtout les constantes de label fixes.
- `PokeSummary.OTName` possède 17 octets et est rempli via `GetMonData(MON_DATA_OT_NAME)`, avec conversion internationale; aucune validation locale de terminaison n’est ajoutée au fichier.

## 6. Code bizarre / à revoir
- `CreateMonSprite()` reçoit explicitement un paramètre `unused` et utilise `LoadMonGfxAndSprite()` dans l’ouverture moderne: `src/pokemon_summary_screen.c:4488-4519`. La fonction est historiquement conservée mais son chemin actif mérite une clarification.
- `UseSummarySpriteOffset()` applique un décalage de coordonnées à tous les sprites mais masque les échecs dans les fonctions appelantes; les IDs sont centralisés dans un tableau dense dont les plages sont implicites: `src/pokemon_summary_screen.c:112-116,4299-4305`.
