# `species_info.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/species_info.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — l'historique moderne conserve les données historiques puis étend les espaces espèces du fork, mais ce fichier ne reçoit aucune table explicite pour les espèces 412–1666.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier contient `gSpeciesInfo`, la table centrale des attributs propres à chaque Pokémon: statistiques de base, types, capture, expérience, EVs, objets portés, sexe, cycles d'œuf, amitié, croissance, groupes d'œuf, talents, fuite Safari et couleur.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les consommateurs accèdent à `gSpeciesInfo[species]` dans de nombreux chemins combat, daycare, évolution, génération de Pokémon sauvages et menus. `include/pokemon.h:390` expose le tableau; `include/pokemon.h:297-325` définit sa structure.
- **Structures & état global :** `const struct SpeciesInfo gSpeciesInfo[]` est indexé par `SPECIES_*`; `struct SpeciesInfo` contient les six statistiques, deux types, capture/exp, six EV, objets, sexe, cycles, amitié, croissance, groupes d'œuf, deux talents, fuite Safari et couleur.
- **Fonctions clés :** aucune fonction n'est définie. Les champs sont lus directement par les getters et fonctions moteur, notamment les types/talents/statistiques du battle AI, les taux d'expérience des pyramids/Pike et les groupes d'œuf du daycare.
- **Interactions avec le reste du dépôt :** dépend des constantes `SPECIES_*`, `TYPE_*`, `ABILITY_*`, items, egg groups, growth rates et couleurs; alimente `src/pokemon.c`, battle AI, daycare, battles, pyramids/Pike, trade et union room.

```mermaid
flowchart LR
  Constants[constants species/items/types] --> SpeciesInfo[src/data/pokemon/species_info.h]
  SpeciesInfo --> Pokemon[src/pokemon.c]
  SpeciesInfo --> Battle[battle AI/core]
  SpeciesInfo --> Daycare[src/daycare.c]
```

## 4. Défauts, bugs & risques techniques
- Critique — le fichier ne contient que 412 initialisateurs explicites, allant de `SPECIES_NONE` à `SPECIES_CHIMECHO`; `NUM_SPECIES` vaut 1667 dans `include/constants/species.h:1676`. Les IDs modernes 412–1666 ne reçoivent donc pas d'entrée explicite dans `gSpeciesInfo` et sont lus comme valeurs zéro/agrégat implicite si elles sont utilisées.
- Critique — exemples modernes connus sans entrée: `SPECIES_TURTWIG` (412), `SPECIES_SPRIGATITO` (1365), `SPECIES_PECHARUNT` (1521) et `SPECIES_CUSTOM_END` (1666), tous absents de `src/data/pokemon/species_info.h:37-11668`.
- Moyenne — 25 anciens IDs Unown sont initialisés avec `OLD_UNOWN_SPECIES_INFO` à `src/data/pokemon/species_info.h:7569-7617`; cette construction spéciale est cohérente pour ces espèces historiques, mais ne valide pas les espèces modernes.

## 5. Oublis & parties incomplètes
- Critique — aucune donnée dédiée de statistiques, types, capture, talents ou ressources n'est fournie pour les espèces modernes.
- Aucun `TODO`/`FIXME` local n'est présent, mais l'écart de 1255 espèces est une omission factuelle majeure.

## 6. Code bizarre / à revoir
- Faible — la table est sparse et dépend entièrement de l'agrégat implicite C pour tout ID moderne absent. Aucun `_Static_assert` ne garantit que l'index final `NUM_SPECIES-1` possède une initialisation explicite.
