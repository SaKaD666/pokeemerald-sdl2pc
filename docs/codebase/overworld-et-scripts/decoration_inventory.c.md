# `decoration_inventory.c`

## 1. Carte d'identité
- **Fichiers :** `src/decoration_inventory.c`, `include/decoration_inventory.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Inconnu / non identifié — l'historique récent visible ne contient que des changements amonts du header ou des synchronisations; aucune modification fonctionnelle fork ciblée n'a été trouvée.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module maintient les huit inventaires de décoration catégorisés. Il relie ces inventaires aux tableaux de sauvegarde, ajoute/retrait/vérifie les objets, compresse les emplacements libres et fournit les compteurs utilisés par les menus, boutiques, scripts et échanges.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetDecorationInventoriesPointers` est appelée par `load_save.c` après le déplacement des pointeurs de sauvegarde. `ClearDecorationInventories` est appelée par `new_game.c`. Les scripts appellent les opérations d'ajout/retrait/espace; les boutiques appellent `DecorationAdd`; le Trader retire puis ajoute des objets lors d'un échange; les menus décorations utilisent les compteurs et la condensation.
- **Structures & état global :** `gDecorationInventories[DECORCAT_COUNT]` associe chaque catégorie à un tableau `u8[]` de sauvegarde et sa taille. Les tableaux sont les champs `decorationDesks`, `Chairs`, `Plants`, `Ornaments`, `Mats`, `Posters`, `Dolls` et `Cushions` de `gSaveBlock1Ptr`, respectivement de tailles 10/10/10/30/30/10/40/10.
- **Fonctions clés :** `SetDecorationInventoriesPointers` fixe les huit pointeurs vers la sauvegarde. `ClearDecorationInventories` remplit les emplacements avec `DECOR_NONE`. `GetFirstEmptyDecorSlot` recherche un emplacement libre. `DecorationAdd` vérifie `DECOR_NONE`, calcule la catégorie puis ajoute. `DecorationRemove` vide puis compresse la catégorie. `CondenseDecorationsInCategory` trie les IDs par ordre croissant tout en plaçant les valeurs libres à la fin. Les compteurs parcourent les tableaux sans modifier la sauvegarde.
- **Interactions avec le reste du dépôt :** utilise [`decoration.c`](./decoration.c.md) pour les catégories et métadonnées `gDecorations`; appelé par `scrcmd.c`, `shop.c`, `trader.c`, `decoration.c`, `load_save.c` et `new_game.c`. Les données sont persistées dans `gSaveBlock1Ptr` (`include/global.h:1085-1092`).

```mermaid
flowchart TD
    A[Load/new save] --> B[Set or clear inventory pointers]
    B --> C{Script/shop/trader/menu operation}
    C --> D[Check/Add/Remove decoration]
    D --> E[Category array in gSaveBlock1Ptr]
    E --> F[Condense category]
    F --> G[Update menu counts]
```

## 4. Défauts, bugs & risques techniques
- **Faible — aucun garde sur l'identifiant de décoration** (`src/decoration_inventory.c:41-101`) : `CheckHasDecoration`, `DecorationAdd`, `DecorationCheckSpace` et `DecorationRemove` utilisent directement `gDecorations[decor]`. Les scripts passent un ID variable stocké dans une variable de jeu et le Trader peut recevoir une sélection externe. Une valeur hors table peut produire une lecture hors bornes avant de revenir à un cas invalide.
- **Faible — `s8` utilisé pour les indices** (`src/decoration_inventory.c:35-44`) : les tailles maximales sont 40 ou moins, donc le type signé est suffisant actuellement, mais `GetFirstEmptyDecorSlot` mélange explicitement une recherche 0–size avec `-1`; ce contrat est correct mais fragile si les inventories dépassent 127.

## 5. Oublis & parties incomplètes
Rien à signaler. Toutes les catégories de `DECORCAT_COUNT` disposent d'un pointeur et d'une taille explicites; les chemins d'ajout/retrait/comptage sont reliés.

## 6. Code bizarre / à revoir
- **Faible — condensation répétée au lieu d'une suppression compacte directe** (`src/decoration_inventory.c:114-129`) : deux boucles réalisent un tri par sélection partiel à chaque condensation, en plus de la branche « trouver puis supprimer puis condenser » dans `DecorationRemove`. Le tri est déterministe mais moins lisible qu'un parcours compact.
