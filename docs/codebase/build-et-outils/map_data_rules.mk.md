# `map_data_rules.mk`

## 1. Carte d'identité
- **Fichiers :** `map_data_rules.mk`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (hérite des évolutions `pret` pour `map_event_ids.h` et `heal_locations`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les règles Make qui génèrent les fichiers `.inc` et headers de constantes `.h` des cartes et layouts à partir des fichiers JSON (`map.json`, `map_groups.json`, `layouts.json`) via l'outil `mapjson`, ainsi que la compilation de `maps.o` et `map_events.o`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Inclus par [`Makefile`](Makefile.md) (`Makefile:441`).
  - Ajoute `map_groups.h`, `layouts.h` et `map_event_ids.h` à `AUTO_GEN_TARGETS` (`map_data_rules.mk:12-14`).
- **Règles principales :**
  - `mapjson map` (`map_data_rules.mk:30-31`) : génère `header.inc`, `events.inc` et `connections.inc` pour chaque carte.
  - `mapjson groups` (`map_data_rules.mk:33-34`) : génère les tables globales de groupes/connexions/événements/headers et `map_groups.h`.
  - `mapjson layouts` (`map_data_rules.mk:36-37`) : génère `layouts.inc`, `layouts_table.inc` et `layouts.h`.
  - `mapjson event_constants` (`map_data_rules.mk:41-43`) : génère `map_event_ids.h` à partir de tous les `map.json`.
  - Compilation de `maps.o` et `map_events.o` (`map_data_rules.mk:22-27`) via `$(PREPROC)` → `$(CPP)` → `$(PREPROC) -ie` → `$(ASM_PSEUDO_OP_CONV)` → `$(AS)` → `$(FIX_UNDERSCORE)`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Dépendance manquante sur `layouts.json` (`map_data_rules.mk:30-31`) :** La règle `$(MAPS_OUTDIR)/%/header.inc ...: $(MAPS_DIR)/%/map.json` passe `$(LAYOUTS_DIR)/layouts.json` à `$(MAPJSON)` sans le déclarer comme prérequis.

## 6. Code bizarre / à revoir
Rien à signaler.
