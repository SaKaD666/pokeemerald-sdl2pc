# `start_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/start_menu.c`, `include/start_menu.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration SDL2 des fenêtres Safari/Pyramide/sauvegarde vers `WINDOW_BASE_BLOCK_AUTO`, ajout de resets modernes `Bg_ResetDynamicResources()`/`Gfx_ResetLayers()` dans la sauvegarde après combat link et inclusion des API graphiques SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit le menu START selon le contexte courant (overworld, Safari, link, Union Room, Battle Pike/Pyramid, partenaire multijoueur), ferme ou ferme temporairement le menu, ouvre Pokedex/Pokemon/sac/PokeNav/carte joueur/sauvegarde/options/vol, puis conserve les branches de sauvegarde et de retraite Pyramid. Il fournit aussi les sauvegardes déclenchées par scripts et les écrans de sauvegarde après combat link.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `field_control_avatar.c:195` appelle `ShowStartMenu()` sur START; `field_screen_effect.c:444-462` peut rouvrir le menu au retour de champ. `ShowStartMenu()` gèle le joueur puis crée `Task_ShowStartMenu` via `CreateStartMenuTask`; `Task_ShowStartMenu` délègue l’état courant à `gMenuCallback`.
- **Structures & état global :** `gMenuCallback` est le callback actif partagé avec les écrans et sauvegardes. L’EWRAM locale conserve la position du curseur, les actions disponibles, les IDs des fenêtres Safari/Pyramide/sauvegarde, le callback de dialogue de sauvegarde, son timer et son état de complétion. `sStartMenuItems` associe chaque enum d’action à son texte et callback.
- **Fonctions clés :** `BuildStartMenuActions()` construit l’action selon le contexte; `InitStartMenuStep()` construit progressivement fenêtre/actions; `HandleStartMenuInput()` pilote le menu; les callbacks `StartMenu*Callback()` ferment ou remplacent l’écran; `SaveStartCallback()`/`RunSaveCallback()`/`SaveCallback()` pilotent la confirmation et l’écriture; `HideStartMenu()` nettoie les fenêtres et déverrouille les contrôles; `CB2_SetUpSaveAfterLinkBattle()` initialise une sauvegarde dédiée après un combat link.
- **Interactions avec le reste du dépôt :** appelants champ, scripts spéciaux et écrans Battle Frontier; dépendance forte de `menu.c` pour `AddStartMenuWindow`, `GetStartMenuWindowId`, `RemoveStartMenuWindow`, de `window.c`/`text.c` pour les fenêtres, de `save.c`/`load_save.c` pour l’écriture, et des callbacks Pokedex, bag, party, PokeNav, options, trainer card et Pyramid.

```mermaid
flowchart TD
  A[START / field callback] --> B[ShowStartMenu]
  B --> C[CreateStartMenuTask]
  C --> D[BuildStartMenuActions]
  D --> E[InitStartMenuStep]
  E --> F[HandleStartMenuInput]
  F -->|A| G[Callback action]
  G -->|Navigation| H[Party/Bag/Pokedex/Options/...]
  G -->|Save| I[SaveStartCallback]
  I --> J[RunSaveCallback]
  J -->|Cancel| K[Rebuild menu]
  J -->|Success/Error| L[Close + unlock]
  F -->|START/B| M[HideStartMenu]
  M --> N[Unfreeze + unlock]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — `src/start_menu.c:444-480,513-520` — `ShowSafariBallsWindow`, `ShowPyramidFloorWindow` :** `AddWindow()` peut retourner `WINDOW_NONE`, mais l’ID est ensuite utilisé immédiatement pour tilemap, frame, texte et VRAM sans garde; une pénurie de fenêtre peut donc produire un déréférencement/cleanup invalide.
- **Faible — `src/start_menu.c:1033-1040` — `SaveConfirmSaveCallback` :** hors `UBFIX`, la fonction peut supprimer `GetStartMenuWindowId()` égal à `WINDOW_NONE`; la garde est uniquement préservée par `UBFIX`, activé sur le build moderne. Le chemin reste sensible aux appels directs hors menu START/script.
- **Faible — `src/start_menu.c:1228-1230` — `BattlePyramidConfirmRetireCallback` :** l’ID fenêtre est retiré sans vérifier `GetStartMenuWindowId() != WINDOW_NONE`, contrairement à la garde voisine du sauvegarde normale.

## 5. Oublis & parties incomplètes
- `src/start_menu.c:292-296` contient `SetDexPokemonPokenavFlags()` marqué explicitement `unused`; sa seule fonction est de positionner les trois flags.
- `src/start_menu.c:823-829` contient `ShowBattlePyramidStartMenu()` commentée « Functionally unused »; elle reste exportée dans `include/start_menu.h` et a un chemin Battle Pyramid qui semble distinct du menu principal.
- Aucun rollback local n’est visible si `AddWindow()` échoue dans les fenêtres supplémentaires ou si `DrawStdWindowFrame()` échoue après allocation du menu principal.

## 6. Code bizarre / à revoir
- **Faible — `src/start_menu.c:1495-1499` — `AppendToList` :** l’ajout écrit `list[*pos]` puis incrémente la position sans vérifier que `*pos` reste inférieur à `ARRAY_COUNT(sCurrentStartMenuActions)`; le tableau est borné à 9 mais aucun invariant n’est garanti par cette API publique.
- **Faible — `src/start_menu.c:1261-1262` — sauvegarde link SDL2 :** `Bg_ResetDynamicResources(); Gfx_ResetLayers();` sont concaténés sur une seule ligne, comme dans d’autres écrans migrés; le reset est difficile à auditer isolément des assets chargés ensuite.
- **Faible — `src/start_menu.c:1033-1038` — branches de correction UBFIX :** la logique historique ajoute une garde syntaxiquement sous `#ifdef UBFIX`, laissant le comportement dépendant de la configuration moderne; `include/config.h:48-55` définit UBFIX automatiquement en mode MODERN.
