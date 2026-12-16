# `starter_choose.c`

## 1. Carte d'identité
- **Fichiers :** `src/starter_choose.c`, `include/starter_choose.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration vers les API graphiques modernes SDL2, reset dynamique BG/GFX au démarrage, allocation protégée des buffers décompressés de tilemap/tiles et ajustements wide-field des offsets.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Cet écran affiche les trois Poké Balls de départ autour de Birch, permet à la sélection gauche/droite de parcourir Treecko/Torchic/Mudkip, anime le starter choisi et demande confirmation avant de retourner le choix au script. Il sert de pont entre `ChooseStarter()`/`CB2_ChooseStarter()` et `gMain.savedCallback`, typiquement `CB2_GiveStarter()`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `battle_setup.c:918-921` installe `CB2_ChooseStarter` comme callback principal et `CB2_GiveStarter` comme callback sauvegardé lorsque `ChooseStarter()` est appelé depuis le script. `CB2_ChooseStarter()` initialise les BG, fenêtres, palettes, feuilles sprite et crée une task principale.
- **Structures & état global :** la task principale contient la sélection, les IDs du Pokémon et du cercle; les sprites Poké Ball portent l’ID task et leur index via champs data. `sStarterMon` associe les trois indices aux espèces, `sPokeballCoords`/`sCursorCoords` positionnent les balles et la main. `sStarterLabelWindowId` conserve la fenêtre du nom/catégorie.
- **Fonctions clés :** `GetStarterPokemon()` borne les IDs à 0–2; `CB2_ChooseStarter()` initialise les graphismes; `Task_StarterChoose()` affiche le cadre et label; `Task_HandleStarterChooseInput()` déplace/confirme la sélection; `Task_HandleConfirmStarterInput()` donne ou refuse le choix; `CreateStarterPokemonLabel()`/`ClearStarterLabel()` gèrent la fenêtre dynamique; `CreatePokemonFrontSprite()` crée l’image Pokémon animée.
- **Interactions avec le reste du dépôt :** scripts Route101/Lab appellent `ChooseStarter`; `battle_setup.c` donne le Pokémon via `ScriptGiveMon`; `field_specials.c` lit `VAR_STARTER_MON`; `credits.c` l’utilise également. Dépend de la décompression, des sprites Pokémon, fenêtres, palettes, sons/cries et callbacks principaux.

```mermaid
flowchart TD
  A[ChooseStarter script] --> B[CB2_ChooseStarter]
  B --> C[Init BG/GFX/windows/sprites]
  C --> D[Task_StarterChoose]
  D --> E[Handle left/right/A]
  E -->|A| F[Create circle + Pokemon]
  F --> G[Wait animation]
  G --> H[Ask confirm]
  H -->|Yes| I[gSpecialVar_Result + savedCallback]
  H -->|No/B| J[Free Pokemon/circle]
  J --> D
```

## 4. Défauts, bugs & risques techniques
- **Critique — `src/starter_choose.c:522-528,578-585,663-664` — `CB2_ChooseStarter`, `Task_HandleStarterChooseInput`, `CreatePokemonFrontSprite` :** plusieurs créations de sprites utilisent directement l’ID retourné par `CreateSprite()`/`CreateMonPicSprite_Affine()` dans `gSprites` sans vérifier `MAX_SPRITES`; une panne de sprites provoque un déréférencement hors tableau.
- **Faible — `src/starter_choose.c:658-671` — `CreateStarterPokemonLabel` :** `AddWindow()` peut retourner `WINDOW_NONE`, mais `FillWindowPixelBuffer`, textes, tilemap et coordonnées sont traités sans vérifier l’ID; le mouvement/confirmation peut ensuite appeler `ClearStarterLabel()` sur une fenêtre invalide.
- **Faible — `src/starter_choose.c:439-465` — setup des graphismes :** les allocations des tiles/tilemaps sont vérifiées, mais un échec laisse les BG/affichage incomplets sans état d’erreur ni arrêt du callback; l’écran avance néanmoins vers les sprites/tâches.

## 5. Oublis & parties incomplètes
- Aucun chemin de rollback complet n’est fourni si `CreateTask()` échoue ou si les quatre sprites initiaux ne sont pas tous créés.
- La fenêtre du texte principal est initialisée à `WINDOW_NONE` seulement après création des sprites; aucun contrôle ne garantit que les allocations graphiques précédentes ont toutes réussi.
- Les offsets wide-field sont centralisés dans les macros, mais les templates historiques conservent des `baseBlock` fixes à `0x200/0x260/0x274` malgré le fork SDL2 moderne.

## 6. Code bizarre / à revoir
- **Faible — `src/starter_choose.c:466-470` — reset SDL2 :** `Bg_ResetDynamicResources(); Gfx_ResetLayers();` reste concaténé sur une ligne parmi les resets DMA/OAM/palette.
- **Faible — `src/starter_choose.c:356-360` — `GetStarterPokemon` :** toute valeur hors plage est silencieusement ramenée à Treecko; utile comme garde mais masque plutôt qu’il ne signale un index script invalide.
- **Faible — `src/starter_choose.c:433-438` — offsets wide-field :** les coordonnées GBA sont ajustées avec des décalages de vue calculés par différences entre tailles wide et GBA, une convention propre au fork mais sensible aux changements de viewport.
