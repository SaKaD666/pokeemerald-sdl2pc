# `CMakeLists.txt` (agbplay)

## 1. Carte d'identité
- **Fichiers :** `deps/agbplay/CMakeLists.txt`
- **Module :** `build-et-outils` (sous-module `agbplay`)
- **Modifié dans le fork :** Oui (`AGBPLAY_CORE_ONLY` ajouté pour permettre de ne construire que la bibliothèque utilisée par le portage)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Point d'entrée CMake du sous-module agbplay. Il ajoute toujours le cœur `src/agbplay`, puis ajoute par défaut les utilitaires, les exécutables console/GUI/CLI et les tests. Le portage du jeu utilise le mode cœur seul afin de construire et lier `libagbplay.a` sans les interfaces autonomes d'agbplay.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par CMake avec `deps/agbplay` comme source (via `build-lib.sh` ou la génération de build du projet). La bibliothèque cœur est ajoutée à chaque configuration (`CMakeLists.txt:8`). Si `AGBPLAY_CORE_ONLY` est désactivé, le projet configure également les sous-projets utilitaire, console non-Windows, GUI, CLI et tests (`CMakeLists.txt:9-16`).
- **Structures & état global :** Aucun état C/C++ ici. `ENABLE_ADDRESS_SANITIZER` et `AGBPLAY_CORE_ONLY` sont des options CMake, initialisées à `OFF` (`CMakeLists.txt:5-6`).
- **Fonctions clés :** `project(agbplay VERSION 1.0.0)` déclare le projet; `add_subdirectory("src/agbplay")` enregistre la bibliothèque cœur. Le bloc `if(NOT AGBPLAY_CORE_ONLY)` exclut tous les autres sous-projets dans la configuration minimaliste.
- **Interactions avec le reste du dépôt :** `deps/agbplay/build-lib.sh:10-15` configure `AGBPLAY_CORE_ONLY=ON` et `build-lib.sh:71-72` construit la cible `agbplay`. Celle-ci est définie comme bibliothèque statique dans `src/agbplay/CMakeLists.txt:35`; le Makefile parent référence son archive via `Makefile:192` et ajoute les headers agbplay via `Makefile:193`.
- **Historique du fork :** Le commit `6aba56e` introduit l'option `AGBPLAY_CORE_ONLY` et regroupe les sous-projets hors cœur dans sa condition. Le dépôt parent référence le sous-module au commit `1e58103`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.

**Limite de portée :** cette fiche audite uniquement le `CMakeLists.txt` racine, pas les 162 fichiers suivis du sous-module ni leurs implémentations.