# `decoration/icon.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/decoration/icon.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui/Modifié — le fichier provient du fork comme données décoratives historiques; les commits visibles documentent surtout les icônes et l’alignement LZ, sans modification SDL2 identifiable.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier associe les décorations aux images d’icône compactes utilisées dans les menus. Sur les 121 IDs, certaines entrées utilisent une paire de pointeur image/palette dédiée, tandis que les autres utilisent `NULL` pour basculer vers le rendu du meuble réel via son objet graphique.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/decoration.c:338`; la table est appelée par `AddDecorationIconObject` depuis les menus boutique, échange et autres interfaces décoratives.
- **Structures & état global :** `gDecorIconTable[][2]` contient 121 lignes; chaque ligne contient `[image, palette]` sous forme de `const u32 *`; 42 icônes sont définies et 78 entrées utilisent `(NULL, NULL)`.
- **Fonctions clés :** `GetDecorationIconPicOrPalette` borne les décorations hors plage vers `DECOR_NONE`; `AddDecorationIconObjectFromIconTable` décompresse l’image/palette et crée un sprite; `AddDecorationIconObjectFromObjectEvent` rend les objets sans icône dédiée à partir de `gDecorations[]` et de leurs tiles.
- **Interactions avec le reste du dépôt :** les symboles graphiques sont définis dans `src/data/graphics/decorations.h` et déclarés dans `include/graphics.h`; consommé par `AddDecorationIconObject` dans `src/decoration.c:2159-2186`, puis par `src/shop.c:799` et `src/field_specials.c:3000-3013`.

```mermaid
flowchart TD
    A[Décoration ID] --> B{ID hors plage ?}
    B -->|Oui| C[DECOR_NONE question mark]
    B -->|Non| D{gDecorIconTable[ID][0]}
    D -->|Pointeur| E[Décompression image/palette]
    D -->|NULL| F[Rendu depuis gDecorations.tiles]
    E --> G[Sprite d’icône]
    F --> G
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Les entrées `NULL/NULL` représentent 78 décorations, dont les détails sont rendus via les tiles réelles plutôt que des miniatures précomposées: `src/data/decoration/icon.h:1-124`, `src/decoration.c:2172-2177`. C’est un mécanisme documenté par la bifurcation de `AddDecorationIconObject`, pas une omission confirmée.
