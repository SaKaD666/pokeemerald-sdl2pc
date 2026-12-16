# `decoration/tiles.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/decoration/tiles.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui/Modifié — les historiques visibles remplacent les indices numériques par des labels de métatiles, normalisent les noms `OBJECT_EVENT` et nettoient les constantes de tileset; aucune logique SDL2 spécifique ajoutée.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les identifiants de métatiles ou d’object-events utilisés pour rendre les 120 décorations réelles. Chaque tableau `DecorGfx_*` est référencé par `gDecorations[]` et traduit la forme graphique d’un meuble en une liste ordonnée de tiles.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/decoration.c:207` avant la table centrale `gDecorations[]`; les pointeurs sont lus lors du placement, du rendu des aperçus et du chargement des sprites.
- **Structures & état global :** 120 tableaux `const u16 DecorGfx_*[]`; les décorations au sol utilisent `DECOR_TILE(METATILE_SecretBase_*)`, qui soustrait `NUM_TILES_IN_PRIMARY`, tandis que les poupées/coussins utilisent directement `OBJ_EVENT_GFX_*`.
- **Fonctions clés :** `DECOR_TILE(name)` convertit un label de métatile du tileset Secret Base en index local primaire; `gDecorations[].tiles[]` est parcouru par `decoration.c:1243-1260` pour écrire les métatiles dans la map et par les fonctions de projection de prévisualisation.
- **Interactions avec le reste du dépôt :** les tableaux sont référencés exactement une fois dans les 120 entrées réelles de `src/data/decoration/header.h`; les labels de métatile proviennent des définitions générées du tileset Secret Base et les `OBJ_EVENT_GFX_*` proviennent des constantes graphiques des personnages.

```mermaid
flowchart LR
    A[METATILE/OBJECT_EVENT labels] --> B[DecorGfx arrays]
    B --> C[gDecorations[].tiles]
    C --> D[decoration.c placement/map]
    C --> E[Secret base object graphics]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `DECOR_NONE` n’a pas de tableau `DecorGfx_NONE` propre dans ce fichier: `gDecorations[DECOR_NONE]` réutilise `DecorGfx_SMALL_DESK` dans `src/data/decoration/header.h:3-12`. C’est cohérent avec la sentinelle déjà remarquée, mais il faut préserver cette dépendance implicite si `DECOR_NONE` est rendu directement.
