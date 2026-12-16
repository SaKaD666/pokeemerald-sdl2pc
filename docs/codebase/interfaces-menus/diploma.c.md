# `diploma.c`

## 1. Carte d'identité
- **Fichiers :** `src/diploma.c`, `include/diploma.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration vers les ressources graphiques SDL2 modernes, remplacement du vidage VRAM fixe par `Bg_ResetDynamicResources`/`Gfx_ResetLayers`, ajout d'une phase asynchrone `CB2_FinishDiplomaSetup` et passage en vue GBA sur les plateformes wide-screen.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module affiche le diplôme Pokédex obtenu depuis le bureau ou une action spéciale. Il choisit entre le diplôme National complet ou le diplôme Hoenn, décompresse ses tiles/tilemap, affiche le texte et revient au champ après A/B.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `Special_ShowDiploma` dans `src/pokedex.c:4940` appelle `SetMainCallback2(CB2_ShowDiploma)` puis verrouille les contrôles. `CB2_ShowDiploma` réinitialise les registres, BGs, DMA OAM/palette, initialise deux BGs/windows, charge les tiles et installe `CB2_FinishDiplomaSetup`. Une fois les DMA temporaires terminés, elle décompresse le tilemap, affiche le texte et crée `Task_DiplomaFadeIn`.
- **Structures & état global :** `sDiplomaTilemapPtr` est un buffer EWRAM de 0x1000 `u8` utilisé comme tilemap du BG1. Deux palettes Hoenn/National sont données à la décompression; le tilemap contient les deux écrans 32×32 et `DisplayDiplomaText` décale BG1 de 32 tiles pour National.
- **Fonctions clés :**
  - `CB2_ShowDiploma` : reset système, allocation du tilemap, init des BG/windows, lancement du chargement de tuiles.
  - `CB2_FinishDiplomaSetup` : attend les données temporaires, décompresse le tilemap, affiche le texte et démarre le fade-in.
  - `MainCB2` : exécute tasks/sprites et palette fade.
  - `Task_DiplomaWaitForKeyPress` : attend A/B puis lance le fade-out.
  - `Task_DiplomaFadeOut` : attend les copies DMA, libère windows/BG/buffer, restaure la vue écran et revient au champ.
  - `DisplayDiplomaText` : interroge `HasAllMons`, choisit National/Hoenn et affiche le texte localisé.
- **Interactions avec le reste du dépôt :** appelé depuis `Special_ShowDiploma` dans `src/pokedex.c`; dépend de `HasAllMons`, des chaînes Pokédex, des modules BG/window/palette/task, du decompress, du framedraw SDL2 et de `CB2_ReturnToFieldFadeFromBlack`.

```mermaid
flowchart LR
    A[Special_ShowDiploma] --> B[CB2_ShowDiploma]
    B --> C[Alloc tilemap + init BG/window]
    C --> D[CB2_FinishDiplomaSetup]
    D --> E[Task_DiplomaFadeIn]
    E --> F[Task_DiplomaWaitForKeyPress]
    F -->|A/B| G[Task_DiplomaFadeOut]
    G --> H[CB2_ReturnToFieldFadeFromBlack]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — `src/diploma.c:84` — `CB2_ShowDiploma` :** l'allocation de `sDiplomaTilemapPtr` n'est pas vérifiée avant `InitDiplomaBg` puis `SetBgTilemapBuffer(1, sDiplomaTilemapPtr)` et `LZDecompressWram`; une panne mémoire déréférence ou fournit un pointeur nul.
- **Faible — `src/diploma.c:91-106` — `CB2_FinishDiplomaSetup` :** le callback est aussi appelé directement depuis `CB2_ShowDiploma`; si le DMA temporaire est encore occupé, `CB2_FinishDiplomaSetup` renvoie sans afficher le diplôme, puis s'installe comme callback. Ce double chemin est valide mais sensible aux appels répétés du callback principal.

## 5. Oublis & parties incomplètes
- **Faible — `src/diploma.c:69-71` — reset GPU :** le commentaire `why doesn't this one use the dma manager either?` reste avant deux remplissages DMA OAM/palette fixes sans justification vérifiée du choix historique.
- **Rien à signaler.**

## 6. Code bizarre / à revoir
- **Faible — `src/diploma.c:145-151` — choix National/Hoenn :** le diplôme National repose sur un offset horizontal littéral de `32 * TILE_WIDTH`, tandis que Hoenn remet BG1 à 0; le second écran du tilemap est codé par convention et non nommé.
