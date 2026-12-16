# `item_effects.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/item_effects.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — le fichier porte l'évolution historique prétagée du format d'effets d'objet, notamment les noms `ITEM4_HEAL_PP`, `ITEM6_HEAL_*`, `ITEM_EFFECT_ARG_START` et `ITEM6_ADD_EV/SUBTRACT_EV`; aucun changement SDL2 spécifique au PC n'a été identifié.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Le header définit les masques binaires du tableau `u8` décrivant l'effet d'un objet, ainsi que les valeurs catégories utilisées par `GetItemEffectType`. Il sépare six champs génériques (`ITEM0` à `ITEM5`) puis un bloc d'arguments commençant à l'offset `ITEM_EFFECT_ARG_START=6`. Ces constantes servent à l'utilisation des objets hors combat et en combat, aux soins/soins PP, aux changements d'EV, aux statuts, aux objets statistiques et aux objets de montée de niveau.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les masques sont lus uniquement au moment de l'utilisation ou de l'inspection d'un objet. `GetItemEffectType` les teste dans `src/party_menu.c:5308-5373`, tandis que `ExecuteTableBasedItemEffect_` les applique dans `src/pokemon.c:6075-6200` et dans les sections suivantes du fichier.
- **Structures & état global :** les données sont des tableaux `const u8` de 6 à 10 octets, généralement créés dans `src/data/pokemon/item_effects.h`; les offsets 0 à 5 sont des masques de champs et les octets à partir de 6 sont des arguments item-spécifiques.
- **Fonctions clés :** aucune fonction n'est déclarée dans ce header. `ITEM_EFFECT_ARG_START` borne la boucle générique de `ExecuteTableBasedItemEffect_` dans `src/pokemon.c:6144`; `ITEM_EFFECT_*` fournit les catégories utilisées par `GetItemEffectType`, les menus de médecine et les callbacks d'objet; les constantes `ITEM6_*` interprètent les valeurs négatives/sentinelles des montants de soin ou de PP.
- **Interactions avec le reste du dépôt :** le header est inclus par `src/pokemon.c`, `src/party_menu.c`, `src/item_use.c` et `src/battle_ai_switch_items.c`; il complète les données de `src/data/pokemon/item_effects.h`, les identifiants réels de `include/constants/items.h` et les API de `include/pokemon.h`/`include/item.h`.

```mermaid
flowchart LR
  ItemTable[src/data/pokemon/item_effects.h] -->|tableau u8| Pokemon[src/pokemon.c]
  ItemEffects[include/constants/item_effects.h] -->|masques| Pokemon
  ItemEffects --> PartyMenu[src/party_menu.c]
  PartyMenu -->|GetItemEffectType| ItemUse[src/item_use.c]
  ItemUse -->|callbacks| Pokemon
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- Les sentinelles HP `((u8)-1)`, `((u8)-2)` et `((u8)-3)` dépendent de la conversion définie vers `u8`, qui produit 255, 254 et 253 sur l'ABI à octets usuels; elles sont ensuite interprétées comme négatives par les fonctions appelantes comme attendu dans `src/pokemon.c:6075-6200` et `src/data/pokemon/item_effects.h:26-43`. Aucun décalage natif non défini n'a été identifié dans les chemins vérifiés.

## 5. Oublis & parties incomplètes
- Rien à signaler. Toutes les constantes ITEM0–ITEM6 et les catégories `ITEM_EFFECT_*` sont utilisées ou correspondent à des champs du format défini dans `src/data/pokemon/item_effects.h`.

## 6. Code bizarre / à revoir
- Faible — le format est entièrement encodé par des macros `ITEM0_*` à `ITEM6_*` et des valeurs brutes sans enum ni garde compile-time reliant les 6 champs génériques à la taille des tableaux. Cette organisation est compacte mais fragile lors d'une insertion de nouveau champ ou d'un décalage d'offset dans `include/constants/item_effects.h:6-66`.
