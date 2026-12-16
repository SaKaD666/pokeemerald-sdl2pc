# `pokedex.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/pokedex.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — `NATIONAL_DEX_COUNT` a été étendu jusqu'à `NATIONAL_DEX_PECHARUNT=1025`; les ordres Hoenn/National modernes ont été complétés par macros/enum.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les deux espaces d'ordonnancement du Pokédex : l'ordre national complet et l'ordre Hoenn. Il fournit les IDs de chaque espèce, `NATIONAL_DEX_COUNT=1025`, `HOENN_DEX_COUNT`, les compteurs Kanto/Johto historiques et les IDs exclusifs/formes anciennes Unown.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les constantes sont utilisées comme numéros d'index dans les données Pokedex, les flags vu/capturé, les écrans du Pokédex, les mappings espèce→Pokédex et certains scripts.
- **Structures & état global :** `NATIONAL_DEX_NONE=0` précède les IDs National 1–1025. `HOENN_DEX_NONE=0` précède l'ordre Hoenn, dont les Pokémon hors Hoenn sont placés après `HOENN_DEX_DEOXYS` et restent exclus via `HOENN_DEX_COUNT`.
- **Fonctions clés :** aucune fonction n'est déclarée dans le header. Les macros alimentent `SpeciesToNationalPokedexNum`, `SpeciesToHoennPokedexNum`, `NationalToSpecies`, `HoennToNationalOrder` et les getters de Pokedex dans `src/pokemon.c:6938-7009` et `src/pokemon.c:7710-7731`.
- **Interactions avec le reste du dépôt :** `src/pokemon.c:524-2050` construit les tables espèce→Numéro National/Hoenn; `src/data/pokemon/pokedex_entries.h` indexe les fiches nationales; `src/data/pokemon/pokedex_orders.h` construit les tris alphabétique/heaviest/lightest/tallest/smallest; `src/pokedex.c` alloue et parcourt les listes avec `NATIONAL_DEX_COUNT`.

```mermaid
flowchart LR
  PokedexHeader[include/constants/pokedex.h] --> SpeciesMap[src/pokemon.c]
  PokedexHeader --> PokedexEntries[src/data/pokemon/pokedex_entries.h]
  PokedexHeader --> PokedexOrders[src/data/pokemon/pokedex_orders.h]
  SpeciesMap --> PokedexScreen[src/pokedex.c]
  PokedexEntries --> PokedexScreen
  PokedexOrders --> PokedexScreen
```

## 4. Défauts, bugs & risques techniques
- Moyen — les compteurs sont des valeurs terminales déduites manuellement plutôt que des compteurs calculés. `NATIONAL_DEX_COUNT` vaut `NATIONAL_DEX_PECHARUNT=1025` et `HOENN_DEX_COUNT` vaut `HOENN_DEX_DEOXYS`, tandis que les IDs de formes/hors-Pokedex sont mélangés aux tables. Une insertion ou une renumérotation peut produire un décalage silencieux entre ce header, les mappings `src/pokemon.c` et les tables Pokedex.
- Faible — les anciens Unown `OLD_UNOWN_*` vivent dans l'enum National sous une forme spéciale séparée des espèces normales. Comme le commentaire de `include/global.h:186-188` l'indique, les flags utilisent `NUM_SPECIES` alors que le Pokédex utilise seulement `NATIONAL_DEX_COUNT`; toute hypothèse de correspondance directe entre ces deux espaces est fragile.

## 5. Oublis & parties incomplètes
- Les formes Pokémon modernes peuvent avoir une valeur Pokedex égale à zéro dans `src/pokemon.c:2028-2048` afin d'indiquer qu'elles ne constituent pas une entrée propre. Cette règle n'est pas explicitée centralement dans `include/constants/pokedex.h` et repose sur les mappings manuels de `src/pokemon.c`.
- Certaines données Hoenn historiques placent explicitement des Pokémon absents du Pokédex après `HOENN_DEX_DEOXYS` dans `include/constants/pokedex.h:1273-1484`; elles restent numériées malgré leur exclusion par `HOENN_DEX_COUNT`, ce qui peut surprendre lors d'ajout d'espèces modernes.

## 6. Code bizarre / à revoir
- Faible — le début National utilise un `enum` continue jusqu'à Deoxys puis poursuit avec des `#define NATIONAL_DEX_TURTWIG 387`... `NATIONAL_DEX_PECHARUNT 1025`. Cette séparation reflète l'évolution historique du jeu mais rend difficile une garde automatique sur 386 vs 387 et augmente le risque d'un trou numérique.
- Faible — l'ordre Hoenn conserve explicitement une longue liste d'espèces hors Pokédex Hoenn après le bloc actif, en réutilisant les mêmes noms d'espèce que l'ordre National avec des espaces numériques distincts. La frontière est commentée seulement par `HOENN_DEX_COUNT` et un commentaire local.
