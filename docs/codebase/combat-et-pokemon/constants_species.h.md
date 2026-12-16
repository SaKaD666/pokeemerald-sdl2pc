# `include/constants/species.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/species.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — le fork étend fortement la table jusqu'à `SPECIES_CUSTOM_END`, porte `NUM_SPECIES` à `SPECIES_EGG=1667`, puis ajoute les formes Unown modernes après cette limite.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header est la catalogue centrale des identifiants numériques d'espèces et formes Pokémon. Il fournit `SPECIES_NONE`, les espèces classiques/modernes, les formes alternatives, les formes Mega/Gigamax/Tera et les sentinelles `SPECIES_EGG`, `CUSTOM_START`, `CUSTOM_END`, puis les Unown hors plage normale.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** ce sont des macros préprocesseur utilisées à la compilation dans les tables Pokémon, scripts, graphiques, Pokédex, évolutions, combats, icônes et sauvegardes.
- **Structures & état global :** aucun état d'exécution; la plage principale va de `SPECIES_NONE=0` à `SPECIES_CUSTOM_END=1666`. `SPECIES_EGG=1667` est inclus comme valeur sentinelle et `NUM_SPECIES` vaut 1667, donc les espèces normales/formes sont considérées dans `[1, NUM_SPECIES)`, tandis que les Unown calculés commencent à `NUM_SPECIES+1`.
- **Fonctions clés :** aucune fonction déclarée. Les constantes alimentent les indexations de `gSpeciesNames`, `gSpeciesInfo`, les tableaux graphiques, les conversions Pokédex et les comparaisons d'espèce/œuf.
- **Interactions avec le reste du dépôt :** utilisée massivement par [src/pokemon.c](../../../src/pokemon.c), les données `src/data/pokemon/*`, [src/pokemon_icon.c](../../../src/pokemon_icon.c), les systèmes de combat, Pokédex, évolution et scripts. Les formes Unown suivent `SPECIES_UNOWN_B = NUM_SPECIES + 1`, jusqu'à `SPECIES_UNOWN_QMARK = NUM_SPECIES + 26`.

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/species.h:1665-1676`: `SPECIES_CUSTOM_START`/`SPECIES_CUSTOM_END` sont des identifiants réels dans la plage comptée par `NUM_SPECIES`, mais les systèmes consommateurs doivent les distinguer des espèces normales. Plusieurs tableaux les renseignent explicitement avec des assets placeholders; une base de données ou table omise les traitera comme des espèces valides.
- Faible — `include/constants/species.h:1674-1704`: `SPECIES_EGG` vaut `NUM_SPECIES`, puis les Unown commencent à `NUM_SPECIES+1`. Les fonctions appelantes doivent donc appliquer des règles distinctes pour `> NUM_SPECIES`, `== NUM_SPECIES` et les formes valides, sinon les sentinelles peuvent être indexées hors de tables conçues pour `NUM_SPECIES-1` espèces normales.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/species.h:1665-1673`: `CUSTOM_START`/`CUSTOM_END` ne sont pas documentés dans le header comme réservés à des placeholders; leurs rôles exacts sont seulement visibles indirectement dans les tables graphiques et données Pokémon.
- Rien d'autre confirmé: les 1668 définitions examinées ont des noms uniques et aucune valeur numérique dupliquée n'a été trouvée entre `0` et `1667`.

## 6. Code bizarre / à revoir
- Faible — `include/constants/species.h:1665-1676`: la plage moderne termine avec deux marqueurs custom avant une sentinelle œuf, sans comment documenting que ce sont des emplacements réservés.
- Faible — `include/constants/species.h:1678-1704`: les 26 identifiants Unown sont calculés arithmétiquement après `NUM_SPECIES`, tandis que les anciennes variantes Unown occupent déjà les IDs `252–276`; cette architecture historique/doctonnée doit rester cohérente avec les fonctions qui convertissent les lettres.
