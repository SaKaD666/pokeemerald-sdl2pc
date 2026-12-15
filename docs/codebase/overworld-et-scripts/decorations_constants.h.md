# `include/constants/decorations.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/decorations.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout historique de `NUM_DECORATIONS` par le portage Trader; le catalogue des IDs décoratifs provient du code `pret` historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header donne les identifiants numériques de toutes les décorations utilisables dans les chambres du joueur, les bases secrètes, les menus Shop/Trader, la Télévision et les scripts. `DECOR_NONE` représente une entrée vide et les macros `DECOR_*` servent d'indices dans `gDecorations[]` et dans les inventaires sauvegardés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** constante incluse par `decoration.c`, `decoration_inventory.c`, `secret_base.c`, `field_specials.c`, `tv.c`, `shop.c` et `trader.c`; les scripts chargent les mêmes valeurs dans les variables de spécialités.
- **Structures & état global :** aucune structure définie ici. La table centrale correspondante est `gDecorations[]` dans `src/data/decoration/header.h`, indexée avec ces IDs; les catégories sont définies séparément dans `include/decoration.h`.
- **Fonctions clés :** aucune fonction. Le symbole important est `NUM_DECORATIONS`, utilisé comme borne supérieure valide pour les IDs décoratifs, avec `DECOR_NONE` comme absence d'objet.
- **Interactions avec le reste du dépôt :** [`decoration.c`](./decoration.c.md) place et affiche les décorations, [`decoration_inventory.c`](./decoration_inventory.c.md) conserve les IDs par catégorie, `secret_base.c` restaure les décorations des bases, `trader.c`/`shop.c` exposent les IDs aux échanges et boutiques, et `tv.c` lit les décorations stockées pour les émissions.

```mermaid
flowchart LR
    A[decorations.h] --> B[Décorations scripts / shops / trader]
    A --> C[Inventaires et sauvegarde]
    A --> D[Table gDecorations]
    D --> E[Nom, catégorie, forme, prix, tuiles]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler pour le catalogue actuel : les 120 IDs sont séquentiels, `DECOR_REGISTEEL_DOLL` est l'ID final et la table `gDecorations[]` possède une entrée désignée pour cet index.

## 6. Code bizarre / à revoir
- **Faible — `NUM_DECORATIONS` signifie l'identifiant maximal, pas un nombre** (`include/constants/decorations.h:125`) : la macro vaut `DECOR_REGISTEEL_DOLL` (120), donc sa valeur n'est pas le nombre d'entrées du tableau — celui-ci est généralement `NUM_DECORATIONS + 1` à cause de `DECOR_NONE`. Les comparaisons actuelles utilisent `<= NUM_DECORATIONS`/`> NUM_DECORATIONS` comme borne supérieure (`src/trader.c:81-110`, `src/secret_base.c:533`) et sont correctes en pratique, mais un usage futur comme `ARRAY_COUNT` ou compteur de boucle serait trompeur.
