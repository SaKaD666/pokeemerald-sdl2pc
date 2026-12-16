# `include/constants/pokemon_size_record.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/pokemon_size_record.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Non — ajoutée par le projet amont pokemerald-expansion fusionné dans l'historique du dépôt; elle est un header de constantes partagé entre le C et les scripts.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header nomme les quatre résultats possibles de la comparaison d'un Pokémon présenté au record de taille Seedot ou Lotad. Il remplace les valeurs littérales `0` à `3` renvoyées par `CompareMonSize()` et permet aux scripts `.inc` de choisir les branches correspondant à aucune sélection, à une autre espèce/œuf, à un plus petit Pokémon ou à un nouveau record.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** enum compilée séparément dans `src/pokemon_size_record.c` et dans `data/event_scripts.s`; les valeurs sont utilisées au retour du special `CompareSeedotSize` ou `CompareLotadSize` puis dans les scripts map par `goto_if_eq`.
- **Structures & état global :** aucune structure ou variable globale. L'énumération définit implicitement les valeurs `0`, `1`, `2`, `3`.
- **Fonctions clés :** `COMPARE_SIZE_NONE` (aucun choix), `COMPARE_SIZE_INCORRECT_SPECIES` (œuf ou mauvaise espèce), `COMPARE_SIZE_SMALLER` (taille inférieure ou égale) et `COMPARE_SIZE_LARGER` (nouveau record). Ces constantes sont consommées par `CompareMonSize()` dans [src/pokemon_size_record.c](../../../src/pokemon_size_record.c).
- **Interactions avec le reste du dépôt :** la branche C consomme les noms dans `src/pokemon_size_record.c:104-133`; les scripts map Seedot/Lotad les comparent dans [data/maps/SootopolisCity_LotadAndSeedotHouse/scripts.inc](../../../data/maps/SootopolisCity_LotadAndSeedotHouse/scripts.inc). `data/event_scripts.s:45` inclut ce header pour rendre les symboles disponibles à l'assembleur de scripts.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. L'énumération reste limitée à quatre états et les correspondances sont vérifiées dans le C comme dans les scripts.

## 5. Oublis & parties incomplètes
Rien à signaler. Il n'y a ni valeur sentinelle supplémentaire ni stub dans ce header.

## 6. Code bizarre / à revoir
Rien à signaler. Les valeurs implicites `0..3` sont documentées par les noms; un éventuel changement manuel nécessiterait toutefois de rester cohérent avec `gSpecialVar_Result` et les scripts appelants.
