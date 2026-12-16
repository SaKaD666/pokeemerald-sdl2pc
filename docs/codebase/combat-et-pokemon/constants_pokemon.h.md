# `pokemon.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/pokemon.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout de `TYPE_FAIRY=18` et passage de `NUMBER_OF_MON_TYPES` de 18 à 19; le reste conserve les constantes combat/Pokémon historiques.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header centralise les constantes fondamentales des Pokémon : types, groupes œuf, natures, stats, rubans, niveaux, sexes, amitié, IV/EV, flags de moves, courbes d'expérience, évolutions et dimensions des sprites.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros sont utilisées à la compilation dans les structures `Pokemon`, `BattlePokemon`, les données espèces, les scripts d'évolution, les calculs de stats/EV/IV, les menus et les tables d'efficacité.
- **Structures & état global :** les domaines principaux sont les types 0–18 avec `TYPE_NONE=255`, les natures 0–24, les stats 0–5 plus précision/esquive 6–7, les sexes 0/254/255, les niveaux 1–100, les EV par stat 0–255 et le total 510.
- **Fonctions clés :** aucune fonction n'est déclarée. Les constantes interviennent dans `GetMonData/SetMonData`, les calculs de statut et statistique, `GetNature`, `GetEvolutionTargetSpecies`, `ItemEffectToMonEv`, les flags de move et les tableaux d'efficacité.
- **Interactions avec le reste du dépôt :** `src/pokemon.c`, `src/data/pokemon/species_info.h`, `src/data/pokemon/evolution.h`, `src/battle_main.c`, `src/battle_util.c`, `src/party_menu.c` et les écrans résumé utilisent massivement ces constantes.

```mermaid
flowchart LR
  PokemonConstants[include/constants/pokemon.h] --> SpeciesData[src/data/pokemon/species_info.h]
  PokemonConstants --> Evolution[src/data/pokemon/evolution.h]
  PokemonConstants --> PokemonCore[src/pokemon.c]
  PokemonConstants --> Battle[src/battle_main.c]
  SpeciesData --> Battle
  PokemonCore --> Menus[Menus / résumé]
```

## 4. Défauts, bugs & risques techniques
- Moyen — l'ajout de `TYPE_FAIRY=18` après `TYPE_DARK=17` peut entrer en collision avec des tables ou des masques qui supposent encore 18 types réels ou une plage 0–17. Le fork met à jour `NUMBER_OF_MON_TYPES=19` et l'efficacité Fairy dans `src/battle_main.c:450-461`, mais il n'existe aucune garde compile-time prouvant que toutes les tables associées incluent l'entrée 18.
- Faible — plusieurs sous-espaces sont codés par valeurs de sentinelle hors plage: `TYPE_NONE=255`, `MON_FEMALE=254`, `MON_GENDERLESS=255`, `MON_ALREADY_KNOWS_MOVE=0xFFFE`, `MON_HAS_MAX_MOVES=0xFFFF`, `LEVEL_UP_END=0xFFFF`. Une confusion de type de stockage (`u8` vs `u16`) peut produire des conversions inattendues dans les fonctions appelantes.

## 5. Oublis & parties incomplètes
- Le header ne contient aucune sentinelle pour les évolutions inconnues au-delà de `EVOS_PER_MON=5` ni aucune validation centrale reliant les types, natures, groupes œuf et stats à leurs tableaux correspondants.
- `FRIENDSHIP_EVENT_VITAMIN` et `FRIENDSHIP_EVENT_BATTLE_ITEM` restent explicitement commentés comme inutilisés dans les chemins concernés, avec le traitement reporté à `PokemonUseItemEffects`.

## 6. Code bizarre / à revoir
- Moyen — les types physiques/spéciaux historiques utilisent `TYPE_MYSTERY=9` comme séparateur via `IS_TYPE_PHYSICAL`/`IS_TYPE_SPECIAL` dans `include/battle.h:489-490`. Avec `TYPE_FAIRY=18`, Fairy est spéciale, mais l'architecture conserve le type placeholder Mystery au milieu de la plage 0–18 et plusieurs fonctions le traitent comme une valeur spéciale interne.
- Faible — les domaines de stats mélangent les six stats Pokémon (`NUM_STATS=6`) avec les statistiques de battle précision/esquive (`STAT_ACC=6`, `STAT_EVASION=7`) et `NUM_BATTLE_STATS=8`, sans types forts ni garde centralisée contre un index hors tableau.
