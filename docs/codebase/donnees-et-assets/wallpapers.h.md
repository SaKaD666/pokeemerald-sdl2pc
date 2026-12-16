# `wallpapers.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/wallpapers.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — commit fork notable: les seize fonds standard ne sont plus encodés comme assets locaux dans ce fichier; `sWallpapers` est initialisé à NULL puis patché depuis une table GBA ROM chargée en RAM. Les ressources Walda restent définies ici.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier décrit les IDs de fonds PC, les couleurs des titres, les pointeurs de données standard, les icônes Walda et les deux motifs Walda « Horizontal »/« Ribbon ». Il fournit les tableaux lus par `pokemon_storage_system.c` pour afficher les boîtes du PC.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `pokemon_storage_system.c` inclut ce fichier comme partie de son unité, puis choisit `sWallpapers[wallpaperId]` ou `sWaldaWallpapers[patternId]` lors du chargement du fond d'une boîte. Pour les fonds standard, `src/platform/rom_graphics.c:189-206` remplit les pointeurs après chargement de la ROM GBA.
- **Structures & état global :** `sWallpapers[16]` utilise `struct Wallpaper { tiles, tilemap, palettes }` défini dans `pokemon_storage_system.c:343-348`. `sWaldaWallpapers[16]` ne contient que deux motifs actifs; `sWaldaWallpaperIcons[30]` fournit les icônes compressées disponibles.
- **Fonctions clés :** `WALLPAPER_ENTRY_G(name)` référence les ressources globales de `src/graphics.c`; `PatchWallpapers` lit trois pointeurs ROM par entrée, convertit les offsets via `RomPtr` et remplit `sWallpapers`; `LoadWallpaperGfx` décompresse ensuite le tilemap, les tiles et applique les palettes.
- **Interactions avec le reste du dépôt :** consommé par `src/pokemon_storage_system.c:5484-5517,9791-9860`; lié à `include/graphics.h:4890-4898`, `src/graphics.c:1535-1555`, `src/platform/rom_graphics.c:189-206,303-309`, `walda_phrase.c` et la sauvegarde `struct WaldaPhrase`.

```mermaid
flowchart TD
    A[Chargement ROM GBA] --> B[PatchWallpapers]
    B --> C[sWallpapers 16 pointeurs]
    C --> D[LoadWallpaperGfx]
    E[sWaldaWallpapers] --> D
    F[sWaldaWallpaperIcons] --> D
    D --> G[Tilemap/tiles/palette PC]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — les seize fonds standard sont initialisés à NULL puis dépendent entièrement du patch GBA depuis l'offset fixe `0x5775B8` (`src/data/wallpapers.h:67-84`, `src/platform/rom_graphics.c:189-206,308`). Le patch ne valide ni le pointeur ROM du motif ni la présence de tous les champs: une ROM inattendue ou un chargement raté peut laisser des pointeurs NULL puis provoquer une décompression/déréférence dans `LoadWallpaperGfx` (`src/pokemon_storage_system.c:5487-5493`).

## 5. Oublis & parties incomplètes
- Rien à signaler. Quatorze des seize motifs Walda sont des entrées NULL; seuls Horizontal et Ribbon ont des données (`src/data/wallpapers.h:130-152`). Cette limitation correspond aux motifs activables calculés par l'algorithme historique et doit être recoupée avec les bornes déjà protégées par `SetWaldaWallpaperPatternId`.

## 6. Code bizarre / à revoir
- Faible — `WALLPAPER_ENTRY(name)` existe mais ne produit que des entrées NULL (`src/data/wallpapers.h:64-65,67-84`); elle est conservée alors qu'aucune entrée standard ne l'utilise après le patch ROM. Cela crée une surface morte mais explicite.
