# `decoration/tilemaps.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/decoration/tilemaps.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui/Modifié — principalement reformatage, renommage/libellés historiques et remplacement de tailles constantes; aucun mécanisme SDL2 spécifique identifié.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier décrit les projections en tiles des dix formes de décorations utilisées lors du placement dans une base secrète. Pour chaque forme, il fournit les offsets destination, les coordonnées X/Y du tile graphique source et le nombre de tiles à recopier.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/decoration.c:339`, puis consulté par `SetDecorSelectionMetatiles` à chaque construction de l’aperçu de placement.
- **Structures & état global :** les tableaux statiques `sDecorTilemap_*_Tiles`, `_Y` et `_X` sont assemblés dans `sDecorTilemaps[DECORSHAPE_COUNT]`; `DECORSIZE(width,height)` calcule `width*height*4`, soit le nombre d’entrées correspondantes.
- **Fonctions clés :** `SetDecorSelectionMetatiles` lit `shape`, puis copie `size` metatiles depuis `data->decoration->tiles[y]` à l’offset destination `tiles[i]` en utilisant `x[i]` et `y[i]`.
- **Interactions avec le reste du dépôt :** reçoit `shape` et `tiles[]` depuis `gDecorations[]` dans `src/data/decoration/header.h`; les formes viennent de `include/decoration.h:14-26`; les métatiles sont obtenues via `gTilesetPointer_SecretBaseRedCave` dans `src/decoration.c:2008-2021`.

```mermaid
flowchart LR
    A[gDecorations shape/tiles] --> B[SetDecorSelectionMetatiles]
    C[sDecorTilemaps shape] --> B
    C --> D[tiles destination]
    C --> E[y source]
    C --> F[x source]
    B --> G[data->tiles placement preview]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Les formes verticales/horizontales réutilisent des tableaux stockés sous une autre orientation: `DECORSHAPE_1x2` utilise les `Tiles` de `2x1`, tandis que `DECORSHAPE_2x4` utilise ceux de `4x2`, avec des tableaux `_Y/_X` propres: `src/data/decoration/tilemaps.h:212-227`. Cette réutilisation est cohérente avec les dimensions inversées et les entrées ont le même nombre d’éléments que leurs tailles calculées.
