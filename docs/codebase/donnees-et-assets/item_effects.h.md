# `item_effects.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/item_effects.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — l'historique fork conserve surtout les noms historiques prét de ce catalogue et des ajouts de documentation/labels; aucun changement SDL2 spécifique au PC ni réécriture native du format n'a été identifié.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier construit le catalogue de données des effets utilisables des objets Pokémon, depuis les potions et objets de soin jusqu'aux vitamines, objets EV, baies et pierres évolution. Il expose `gItemEffectTable`, indexée par la différence `itemId - ITEM_POTION`, et fournit à chaque objet une entrée `const u8[]` encodée avec les masques définis dans `include/constants/item_effects.h`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** le header est inclus dans `src/pokemon.c:2620` puis son tableau est consulté lorsque le menu objet ou le moteur Pokémon demande l'effet d'un objet. Les appels principaux passent par `ExecuteTableBasedItemEffect_` dans `src/pokemon.c`, `GetItemEffectType` dans `src/party_menu.c:5308-5373`, l'utilisation d'objets en combat et la logique IA de `src/battle_ai_switch_items.c:792-921`.
- **Structures & état global :** les entrées sont des tableaux `const u8` de tailles 6 à 10 octets. Les offsets 0–5 portent des masques génériques (boosts, status, soins, EV, amitié, PP) et les octets à partir de 6 sont des arguments spécifiques. `gItemEffectTable` fournit un pointeur pour chaque objet de `ITEM_POTION` jusqu'à `MAX_BERRY_INDEX`, avec `LAST_BERRY_INDEX` explicitement associé à `NULL`.
- **Fonctions clés :** aucune fonction n'est définie. Les blocs `VITAMIN_FRIENDSHIP_CHANGE`, `STAT_BOOST_FRIENDSHIP_CHANGE` et `EV_BERRY_FRIENDSHIP_CHANGE` factorisent les tableaux d'amitié. Les objets individuels définissent les montants ou flags, puis les index de `gItemEffectTable` associent chaque constante `ITEM_*` à son tableau.
- **Interactions avec le reste du dépôt :** les consommateurs incluent `src/pokemon.c`, `src/party_menu.c`, `src/item_use.c`, `src/battle_ai_switch_items.c` et les traitements Enigma Berry. Les données reposent sur `include/constants/item_effects.h`, `include/constants/items.h` et les structures Pokémon d'`include/pokemon.h`.

```mermaid
flowchart LR
  Items[include/constants/items.h] -->|IDs contigus| Table[src/data/pokemon/item_effects.h]
  Effects[include/constants/item_effects.h] -->|masques offsets| Table
  Table --> Pokemon[src/pokemon.c]
  Table --> Party[src/party_menu.c]
  Table --> BattleAI[src/battle_ai_switch_items.c]
  Berry[Enigma Berry] --> Pokemon
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- Les valeurs négatives encodées par `((u8)-10)` dans les changements EV et les sentinelles HP/PP sont des constantes entières définies puis converties en `u8`; elles sont relues comme `s8` ou comparées aux sentinelles nominales par les fonctions appelantes. Cette correspondance a été vérifiée avec `include/constants/item_effects.h` et `src/pokemon.c:6075-6200`; aucun comportement C indéfini lié au portage natif n'a été confirmé.

## 5. Oublis & parties incomplètes
- Rien à signaler dans le catalogue lui-même. Les entrées couvrent les objets historiques prévus entre `ITEM_POTION` et `MAX_BERRY_INDEX`; les objets modernes hors de cette plage ne passent pas par `gItemEffectTable` selon `include/constants/items.h:607`.

## 6. Code bizarre / à revoir
- Faible — les effets et arguments sont encodés par offsets numériques (`[0]` à `[9]`) sans `_Static_assert` vérifiant les longueurs réelles ou l'alignement avec les macro-masques. La convention est cohérente avec `include/constants/item_effects.h:6-66`, mais reste fragile en cas d'ajout de champ.
- Faible — plusieurs objets utilisent des valeurs brutes ou des shifts au lieu des constantes homonymes, notamment `gItemEffect_DireHit`, `gItemEffect_XDefend`, `gItemEffect_XAccuracy` et les flûtes. Ces expressions correspondent aux masques documentés dans `include/constants/item_effects.h` et sont commentées localement, mais sont moins lisibles que des constantes complètes.
