# `item.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/item.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — suppression du pocket Power Up séparé et expansion en Medicine/Battle Items, avec 7 poches au lieu de 8.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Déclare les identifiants logiques des poches d'objets et les indices internes du sac. Ces valeurs sont utilisées par `gItems`, `gBagPockets`, le menu sac, les scripts d'obtention et les systèmes qui déterminent la poche d'un objet.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les valeurs `POCKET_*` servent dans `src/data/items.h` pour affecter chaque objet à une poche; les valeurs `*_POCKET` indexent les tableaux `gBagPockets` et les offsets de sauvegarde dans `src/item.c`.
- **Structures & état global :** `POCKETS_COUNT=7`; les poches internes vont de 0 à 6 et la poche physique correspondante est gérée par `gBagPockets[POCKET_INDEX]` avec ses `BagPocket.itemSlots/capacity`.
- **Fonctions clés :** aucune fonction dans ce header. Les constantes gouvernent `GetItemPocket`, `SetBagItemsPointers`, `GetPocketByItemId`, les icônes de sac et les scripts `obtain_item.inc`.
- **Interactions avec le reste du dépôt :** `src/item.c` mappe les 7 poches; `src/item_menu.c` calcule la taille maximale et parcourt les poches; `src/item_menu_icons.c` associe une icône à chaque valeur; `src/data/items.h` assigne les poches; `data/scripts/obtain_item.inc` bufferise les noms de poche.

```mermaid
flowchart TD
  ItemData[src/data/items.h] -->|.pocket| PocketID[POCKET_*]
  PocketID --> Bag[GetItemPocket / gBagPockets]
  Bag --> ItemMenu[item_menu.c]
  PocketID --> Scripts[obtain_item.inc]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — alias Power Up dupliqué**: `POCKET_POWER_UP` vaut `POCKET_ITEMS` dans `include/constants/item.h:13`, tandis que `data/scripts/obtain_item.inc:20-27` contient encore des cases séparées pour `POCKET_ITEMS` et `POCKET_POWER_UP`. Les deux valeurs sont identiques après préprocessing, donc ces branches représentent un cas de switch dupliqué qui peut produire une cible script ambiguë/erreur selon le traitement de `switch`.
- **Faible — commentaire obsolète**: le header reste commenté « used in gItems », mais les constantes `*_POCKET` appartiennent aussi aux index internes du sac, une séparation qui pourrait masquer les deux espaces numériques.

## 5. Oublis & parties incomplètes
- Aucun code de compatibilité ni alias d'ancienne `POCKET_POWER_UP=6` n'est conservé pour les scripts; le fork a simplement réassigné l'alias à la poche Items, laissant les chemins script historiques dans `obtain_item.inc`.
- L'ancien compteur 8-poches a été remplacé par 7 sans sentinelle compile-time reliant `POCKETS_COUNT` aux neuf groupes `POCKET_*` visibles dans le header.

## 6. Code bizarre / à revoir
- `POCKET_*` est un espace externe de catégorie d'objet allant de 0 à 7, tandis que `*_POCKET` est un index interne 0 à 6. Ils sont voisins mais ne sont pas mathématiquement les mêmes valeurs (`POCKET_ITEMS=1`, `ITEMS_POCKET=0`).
