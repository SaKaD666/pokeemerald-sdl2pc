# `include/constants/comparison_operators.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/comparison_operators.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajouté lors du merge `pret/pokeemerald` PR `#2334`, commit `ebd27892f`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit l'énumération `enum ComparisonOperators` (`0` à `5` + `COMPARISON_OPERATORS_COUNT = 6`) utilisée par le moteur de scripts (opcodes de comparaison conditionnelle) et les comparaisons génériques pour remplacer les entiers magiques.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par `src/scrcmd.c` et les scripts/fonctions de comparaison.
- **Structures & état global :** `enum ComparisonOperators` (`include/constants/comparison_operators.h:4-13`) : `LESS_THAN` (`0`), `EQUAL` (`1`), `GREATER_THAN` (`2`), `LESS_THAN_OR_EQUAL` (`3`), `GREATER_THAN_OR_EQUAL` (`4`), `NOT_EQUAL` (`5`), `COMPARISON_OPERATORS_COUNT` (`6`).
- **Interactions avec le reste du dépôt :** Utilisé par `src/scrcmd.c` (`Compare` / `ScrCmd_compare_*`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
