# `decoration/description.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/decoration/description.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Non — le fichier provient du déplacement des données vers `src/data`; l’historique récent ne montre que des modifications sans changement de contenu ou des commits de portage.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier contient les 120 chaînes descriptives des meubles et objets décoratifs utilisés dans les boutiques décoratives et les interfaces de base secrète. Chaque symbole `DecorDesc_*` décrit un objet pour l’affichage de détail dans les menus.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/decoration.c:208`, avant `src/data/decoration/header.h` qui construit `gDecorations[]`.
- **Structures & état global :** aucune structure locale; les tableaux `const u8 DecorDesc_*[]` sont référencés par le champ `description` de `struct Decoration` dans `include/decoration.h:43-53`.
- **Fonctions clés :** les chaînes sont consommées indirectement par `gDecorations[].description`, puis affichées par `shop.c:709` dans les menus de décoration et copiées/référencées par les autres systèmes décoratifs.
- **Interactions avec le reste du dépôt :** lié aux constantes `DECOR_*` de `include/constants/decorations.h:4-125`, aux pointeurs graphiques `DecorGfx_*` de `src/data/decoration/tiles.h`, et à la table centrale `gDecorations[]` de `src/data/decoration/header.h`.

```mermaid
flowchart LR
    A[include/constants/decorations.h] --> B[description.h strings]
    C[tiles.h graphics] --> D[header.h gDecorations]
    B --> D
    D --> E[shop.c decorations UI]
    D --> F[decoration.c placement]
    D --> G[secret_base.c/trader.c]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Toutes les descriptions sont des tableaux globalement exportés au lieu d’être regroupés dans une table de pointeurs: `src/data/decoration/description.h:1-573`. Ce style correspond à l’architecture historique de `gDecorations` et n’est pas un défaut fonctionnel.
