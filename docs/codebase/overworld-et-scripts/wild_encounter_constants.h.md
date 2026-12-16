# `include/constants/wild_encounter.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/wild_encounter.h`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Non identifié — le fichier est généré automatiquement depuis `src/data/wild_encounters.json` et `src/data/wild_encounters.constants.json.txt`; son ajout historique provient du système upstream `pret` de génération JSON.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header fournit les probabilités cumulatives de slots d'encounters terrestres, aquatiques, Rock Smash et pêche, ainsi que les nombres de slots consommés par `src/wild_encounter.c` et les écrans Pokédex utilisant les rencontres locales.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** le header est une sortie générée par `jsonproc`, déclenchée par les règles `json_data_rules.mk:10-12` via `make generated`. Il est inclus indirectement par `include/wild_encounter.h` puis compilé dans `src/wild_encounter.c`.
- **Structures & état global :** aucune structure mémoire n'est définie ici. Les macros représentent des seuils cumulés; `NUM_*_MONS_ENCOUNTER_SLOTS` décrit le nombre d'entrées attendues et `*_TOTAL` représente le maximum exclusif utilisé avec `Random() % TOTAL`.
- **Fonctions clés :** les blocs cumulent les valeurs du JSON avec `SLOT_0 + ... + SLOT_n`. Pour la pêche, les sous-groupes Old/Good/Super Rod sont préfixés séparément tout en conservant `NUM_FISHING_MONS_ENCOUNTER_SLOTS = 10`.
- **Interactions avec le reste du dépôt :** source `src/data/wild_encounters.json:4-38`; modèle `src/data/wild_encounters.constants.json.txt:8-28`; génération `json_data_rules.mk:10-12`; consommateurs principaux `src/wild_encounter.c:182-260`, `src/match_call.c` et `src/pokedex_area_screen.c`.

```mermaid
flowchart LR
    A[src/data/wild_encounters.json] --> C[jsonproc]
    B[src/data/wild_encounters.constants.json.txt] --> C
    C --> D[include/constants/wild_encounter.h]
    D --> E[src/wild_encounter.c]
    D --> F[pokedex_area_screen / match_call]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié. Les totaux courants correspondent aux sommes: land 100, eau 100, rock 100, pêche old 100/good 100/super 100. La somme des slots land/eau/rock est cohérente avec `NUM_*_MONS_ENCOUNTER_SLOTS`.

## 5. Oublis & parties incomplètes
- Rien à signaler. `NUM_ALTERING_CAVE_TABLES = 9` est une constante indépendante qui doit rester synchronisée avec les données Altera Cave dans le tableau JSON, sans autre calcul automatique visible dans ce header.

## 6. Code bizarre / à revoir
- Rien à signaler. Le header porte un avertissement explicite « DO NOT MODIFY » et doit être considéré comme un artefact généré, pas comme la source de vérité.
