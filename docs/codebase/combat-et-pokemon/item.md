# `src/item.c`

## 1. Carte d'identité
- **Fichiers :** `src/item.c`, `include/item.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout des poches Médecine/Battle Items, extension des capacités de sac jusqu'à 999, suppression ultérieure de la pocket Power-Up et adaptations Battle Pyramid.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module centralise l'inventaire: pointeurs des poches, quantités cryptées du sac, ajout/retrait, espace disponible, tri/compactage, PC, Pyramid Bag, noms/prix/descriptions et getters de propriétés d'objet.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetBagItemsPointers()` relie les poches à `gSaveBlock1Ptr`; les fonctions sont appelées par les menus objets, shops, scripts, combat, utilisation de terrain, Pyramid et Pokémon/partie.
- **Structures & état global :** `gBagPockets[]` conserve pointeurs/capacités des sept poches; les slots chiffrés sont dans `gSaveBlock1Ptr`; les prix/hold effects/poche/type/callbacks viennent de `gItems[]` dans `src/data/items.h`.
- **Fonctions clés :** `Check/Add/RemoveBagItem`, versions PC/Pyramid, compactage/tri/déplacement de slots, `ClearBag`, `SanitizeItemId()` et getters `GetItem*`.
- **Interactions avec le reste du dépôt :** dépend de `item_menu.c`, `shop.c`, `item_use.c`, `battle_pyramid*.c`, `pokemon*.c`, `save.c`, `malloc.c`; consume les constantes `ITEM_*`, poches, effets tenus et capacités.

```mermaid
flowchart LR
  Caller[Menus / Scripts / Combat] --> Check[CheckBagHasItem/Space]
  Check --> AddRemove[AddBagItem / RemoveBagItem]
  AddRemove --> Sac[gSaveBlock1Ptr bag pockets]
  Caller --> Getter[GetItemName/Price/Pocket/Effect]
  Getter --> Table[gItems[]]
  Caller --> Pyramid[Pyramid Bag]
  Pyramid --> Save[gSaveBlock2Ptr->frontier.pyramidBag]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/item.c:245-327,727-814`: `AddBagItem()` et les versions Pyramid allouent des copies temporaires avec `AllocZeroed()`/`Alloc()` sans vérifier le résultat avant `memcpy()` ou écriture.
- Moyenne — `src/item.c:592-609,679-686`: les getters de position utilisent `pocketId - 1` et `GetItemPocket(itemId) - 1` sans bornes locales sur l'ID de poche ou la position.
- Faible — `src/item.c:730-764,788-814`: les fonctions Pyramid utilisent `gSaveBlock2Ptr->frontier.lvlMode` comme index des tableaux de sac sans validation locale du niveau de mode.

## 5. Oublis & parties incomplètes
- Faible — `include/item.h:19`: `registrability` est conservé dans la structure mais explicitement marqué unused; `GetItemRegistrability()` est aussi marqué Unused.
- Faible — `src/item.c:872-950`: les getters sanitisent les IDs hors plage vers `ITEM_NONE`, mais plusieurs fonctions d'inventaire ne passent pas systématiquement par cette normalisation avant l'index de poche.

## 6. Code bizarre / à revoir
- Faible — `src/item.c:274-323`: logique de distribution sur plusieurs slots duplique les capacités 999; les branches TMHM/berries refusent les copies, mais les branches normales répartissent jusqu'à plusieurs slots sans mécanisme typé.
- Faible — `src/item.c:750-776`: Pyramid Bag ajoute avec la constante littérale `99` au lieu d'utiliser `MAX_BAG_ITEM_CAPACITY`/`MAX_PYRAMID...`, malgré la migration vers 999 ailleurs.
