# `tileset_anims.c`

## 1. Carte d'identité
- **Fichiers :** `src/tileset_anims.c`, `include/tileset_anims.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — migrations majeures vers les ressources graphiques modernes et les atlas dynamiques. Ajout du tampon de transfert de tuiles, du support des tilesets voisins dans le cache, de `Get/SetSecondaryTilesetAnimation`, `InitNeighborTilesetAnimation` et `AnimateNeighborTileset`, avec remplacement des références VRAM historiques par `UpdateBgTilesetFromVramOffset`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier pilote les animations de métatuiles des tilesets primaires et secondaires: fleurs/eau/cascades, drapeaux, ponts, lave, palettes, enseignes, gymnases, tapis/temples et effets Battle Frontier. Il sert aussi à propager les animations vers les tilesets voisins conservés par le cache caméra PC.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `overworld.c` appelle `InitTilesetAnimations` au chargement/changement de carte et `UpdateTilesetAnimations` à chaque tick principal. `TransferTilesetAnimsBuffer` transfère les mises à jour programmées. `field_camera.c` initialise/anime les tilesets secondaires voisins.
- **Structures & état global :** deux compteurs/callbacks pilotent la palette primaire; `sSecondaryTilesetAnimation` conserve compteur, période et callback; `sTilesetDMA3TransferBuffer[20]` accumule les copies source/destination/taille; `sNeighborAnimationTiles` pointe vers le cache secondaire voisin pendant l'écriture.
- **Fonctions clés :** `_InitPrimaryTilesetAnimation`/`_InitSecondaryTilesetAnimation` lisent les callbacks déclarés dans les headers tileset. `AppendTilesetAnimToBuffer` route les copies vers le tampon actif ou directement vers le cache voisin avec validation de bornes. `UpdateTilesetAnimations` avance les compteurs et programme les trames. `TransferTilesetAnimsBuffer` applique les trames à l'atlas/VRAM puis déclenche l'animation des voisins.
- **Interactions avec le reste du dépôt :** appelé par `overworld.c` et `field_camera.c`; dépend de `bg.c`/atlas GFX, `fieldmap.c`, `palette.c`, `task.c`, `battle_transition.c` et des callbacks définis dans `src/data/tilesets/headers.h`.

```mermaid
flowchart TD
    A[Chargement carte] --> B[InitTilesetAnimations]
    B --> C[Callback tileset primaire]
    B --> D[Callback tileset secondaire]
    E[Tick overworld] --> F[UpdateTilesetAnimations]
    F --> G[Avancer compteurs]
    G --> H[File d'animation]
    H --> I[TransferTilesetAnimsBuffer]
    I --> J[UpdateBgTilesetFromVramOffset]
    I --> K[TransferNeighborTilesetAnimations]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — tampon de 20 entrées sans remède de saturation** (`src/tileset_anims.c:552-581`) : `AppendTilesetAnimToBuffer` abandonne silencieusement toute trame une fois `sTilesetDMA3TransferBufferSize == 20`. Une modification des callbacks produisant plus de 20 copies sur un tick ne fait ni allocation ni erreur, mais certains morceaux du tileset peuvent rester à l'ancien cadre.
- **Faible — incrément du compteur secondaire sans garde de période nulle** (`src/tileset_anims.c:625-631`) : `AdvanceTilesetAnimation` fait `++counter >= period`; pour une structure initialisée avec `period == 0` sans callback, elle ne provoque pas de division ni de boucle, mais cette combinaison a une logique minimale non vérifiée et peut être difficile à distinguer d'une animation désactivée.
- **Faible — entrée neighbor validée mais copie source non vérifiée** (`src/tileset_anims.c:559-578`) : les bornes de destination sont vérifiées avant `memcpy`, mais `src` ou `size` sont supposés correspondre à une trame 4bpp valide. Une nouvelle constante erronée peut copier au-delà de ses données malgré une destination valide.

## 5. Oublis & parties incomplètes
- Plusieurs données historiques restent conservées avec des labels `Unused1/Unused2` et des espaces `tileset_anims_space_*` près des tableaux; elles ne sont pas référencées comme animations actives.
- Aucun TODO/FIXME central trouvé dans les fonctions actives.

## 6. Code bizarre / à revoir
- Faible — le fichier contient à la fois les données 4bpp, de grandes tables de frames, les machines à états et les adaptations SDL2 de transfert (`src/tileset_anims.c:1-1258`); une modification graphique nécessite de synchroniser assets, offsets, callbacks et buffer.
