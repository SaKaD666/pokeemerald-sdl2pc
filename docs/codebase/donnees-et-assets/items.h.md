# `items.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/items.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — étendu fortement avec les objets modernes et Méga-Gemmes; les anciens IDs Emerald restent présents puis les nouveaux IDs 377–502 sont ajoutés avec des définitions majoritairement placeholder.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient la table centrale `gItems[]`, qui associe chaque ID objet à son nom, prix, effet tenu, description, poche, mode d'utilisation hors combat et usage/comportement en combat. `src/item.c` inclut cette table et expose les getters utilisés par les sacs, boutiques, menus objets, routines de combat et stockage.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/item.c:20` inclut `src/data/items.h` après les définitions communes. Les getters `GetItemName`, `GetItemPrice`, `GetItemPocket`, `GetItemFieldFunc`, etc. lisent `gItems[]` à `src/item.c:880-949`.
- **Structures & état global :** `gItems[]` est une désignation indexée; chaque élément est `struct Item` avec nom, `itemId`, prix, hold-effect, paramètre, description, importance, registrabilité, poche, type, fonction de champ, usage combat, fonction combat et `secondaryId`: `include/item.h:10-26`.
- **Fonctions clés :** `SanitizeItemId` ramène tout ID `>= ITEMS_COUNT` à `ITEM_NONE`: `src/item.c:872-877`. Les accès uniformes passent ensuite par ce getter avant lecture de `gItems[]`: `src/item.c:880-949`. La table contient aussi les callbacks réels anciens tels que `ItemUseOutOfBattle_Medicine`, `ItemUseInBattle_PokeBall` et les usages correspondants.
- **Interactions avec le reste du dépôt :** les constantes sont définies dans `include/constants/items.h:377-502`, avec `ITEMS_COUNT=503`: `include/constants/items.h:547`. Cette table est consommée par les sacs et menus via `src/item.c`, les boutiques via `src/shop.c`, les menus de bag/Pokédex et tous les systèmes qui demandent une propriété objet par ID.
- **Historique du fork :** l'ajout historique majeur est le commit `9f14a643a9cff41f2e2757659a0ce23ecb454d43` (« Extend items constants and tables to 503 items »), qui ajoute toute la plage moderne à la fin de la table.

```mermaid
flowchart LR
    A[Constantes ITEM_*] --> B[gItems[]]
    B --> C[SanitizeItemId]
    C --> D[GetItem*]
    D --> E[Sacs / magasins / combat / stockage]
```

## 4. Défauts, bugs & risques techniques
- Incomplet confirmé mais pas une corruption mémoire locale: les objets 377–502 sont surtout des placeholders avec prix `1000`, poche `POCKET_ITEMS`, type `ITEM_USE_BAG_MENU` et description « A held item. », sans hold-effect ni callbacks adaptés: `src/data/items.h:4537-5674`, `include/constants/items.h:377-502`. Dans les systèmes dépendant de l'effet tenu ou de l'usage bataille, ces objets peuvent donc être consommés comme objets génériques au lieu d'avoir leur logique réelle.
- Une partie des objets étendus utilise des champs omis; les valeurs numériques restent zéro par défaut dans `struct Item`, ce qui peut être correct pour certains objets neutres mais masque l’absence de configuration explicite pour les tens et les callbacks: `include/item.h:10-26`.

## 5. Oublis & parties incomplètes
- Les extensions modernes utilisent massivement des descriptions uniformes « A held item. » et ne déclarent ni `.holdEffect`, ni `.holdEffectParam`, ni `.fieldUseFunc`, ni `.battleUsage`: `src/data/items.h:4537-5674`. Cela concerne notamment les nouvelles pierres et Méga-Gemmes de la plage fork.
- Les entrées 377–386 sont des clés/parties supplémentaires suivies immédiatement d’objets modernes sans aucune séparation documentaire nette avec les objets Emerald historiques: `src/data/items.h:4537-4550`, `include/constants/items.h:377-386`.

## 6. Code bizarre / à revoir
- La valeur par défaut du prix `1000` est répétée pour des dizaines d’objets modernes pourtant différents par nature, signe d’une extension append-only provisoire plutôt que de données authentiques: `src/data/items.h:4537-5674`.
- La description factice `A held item.` est réutilisée sur l’ensemble des Méga-Gemmes modernes, alors que les vraies Gemmes devraient avoir des effets propres ou au moins des métadonnées spécifiques: `src/data/items.h:4560-5674`.
