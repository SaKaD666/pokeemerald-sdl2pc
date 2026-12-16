# `decoration/header.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/decoration/header.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui/Non selon l’historique — le contenu a été déplacé depuis `include/` vers `src/data/`, puis nettoyé pour adopter le format des tables de données; aucun changement fonctionnel SDL2 identifiable dans les derniers commits affichés.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier construit la table centrale `gDecorations[]`, qui décrit les 121 IDs décoratifs de `DECOR_NONE` à `DECOR_REGISTEEL_DOLL`. Chaque entrée fournit l’ID, le nom, les permissions de placement, la forme, la catégorie, le prix, la description textuelle et les tiles d’affichage.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/decoration.c:208-210` après les tableaux graphiques et les descriptions; la table est utilisée dynamiquement par les menus, le placement et les scripts.
- **Structures & état global :** `gDecorations[]` est de type `const struct Decoration` défini dans `include/decoration.h:43-53`; elle contient 121 lignes, toutes avec `.id` correspondant à leur index nommé.
- **Fonctions clés :** `gDecorations[].description` alimente l’affichage de détail dans `shop.c:709`; `.name`, `.category`, `.price` alimentent boutiques, scripts, trocs et TV; `.permission`, `.shape` et `.tiles` pilotent le placement dans `decoration.c:1243-1267` et les bases secrètes.
- **Interactions avec le reste du dépôt :** dépend des constantes `DECOR_*` de `include/constants/decorations.h:4-125`, des chaînes `DecorDesc_*` de `src/data/decoration/description.h` et des tiles `DecorGfx_*` de `src/data/decoration/tiles.h`; exposée via `extern const struct Decoration gDecorations[]` à `decoration.c`, `shop.c`, `secret_base.c`, `trader.c`, `scrcmd.c`, `tv.c` et `rom_header_gf.c`.

```mermaid
flowchart LR
    A[DECOR constants] --> D[gDecorations]
    B[DecorDesc strings] --> D
    C[DecorGfx tiles] --> D
    D --> E[shop.c]
    D --> F[decoration.c]
    D --> G[secret_base.c]
    D --> H[trader.c / scrcmd.c / tv.c]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `DECOR_NONE` possède une vraie entrée nommée `SMALL DESK` avec le même descriptif/graphics que `DECOR_SMALL_DESK`, tout en ayant un prix nul: `src/data/decoration/header.h:3-12`. L’usage identifie généralement `DECOR_NONE` comme sentinelle vide, mais plusieurs fonctions peuvent néanmoins indexer cette entrée sans sémantique vide; `[À VÉRIFIER : les usages garantissant que DECOR_NONE n’est jamais affiché comme décoration]`.
