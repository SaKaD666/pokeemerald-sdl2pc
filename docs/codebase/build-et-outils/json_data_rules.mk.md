# `json_data_rules.mk`

## 1. Carte d'identité
- **Fichiers :** `json_data_rules.mk`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (hérite des évolutions `pret` pour la génération de constantes depuis JSON)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les règles Make qui transforment les fichiers de données JSON (`wild_encounters.json`, `region_map_sections.json`, `heal_locations.json`) et leurs templates Inja (`.json.txt`) en headers C (`.h`) via `jsonproc`, et les enregistre dans `AUTO_GEN_TARGETS` pour `make generated`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Inclus par [`Makefile`](Makefile.md) (`Makefile:442`).
  - Ses 6 cibles sont ajoutées à `AUTO_GEN_TARGETS`, exécuté par `make generated` dès le parsing du `Makefile` (`Makefile:363, 447`).
- **Cibles générées (`$(JSONPROC) $^ $@`) :**
  - `src/data/wild_encounters.h` et `include/constants/wild_encounter.h` (`json_data_rules.mk:4-12`).
  - `src/data/region_map/region_map_entries.h` et `include/constants/region_map_sections.h` (`json_data_rules.mk:14-22`).
  - `src/data/heal_locations.h` et `include/constants/heal_locations.h` (`json_data_rules.mk:24-32`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Variable `c_dep` inutilisée (`json_data_rules.mk:8, 18, 28`) :** `c_dep += ...` est défini sur `wild_encounter.o`, `region_map.o` et `heal_location.o`, mais `c_dep` n'est référencé nulle part dans [`Makefile`](Makefile.md) (les dépendances sont gérées par `scaninc` via `.d`).
