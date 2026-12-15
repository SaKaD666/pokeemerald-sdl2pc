# `tools/mapjson/Makefile`

## 1. Carte d'identité
- **Fichiers :** `tools/mapjson/Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (modifié en amont par `pret` dans `3d686116d` pour le support `.exe` sous Windows, jamais modifié par le fork SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Makefile autonome chargé de compiler l'outil hôte `mapjson` (génération des données de cartes, connexions et événements depuis JSON) en exécutable natif (`mapjson` ou `mapjson.exe` sous Windows).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué récursivement par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES := ... mapjson ...`).
- **Variables & cibles :**
  - `CXX ?= g++` et `CXXFLAGS := -Wall -std=c++11 -O2` (`tools/mapjson/Makefile:1-3`).
  - `SRCS := json11.cpp mapjson.cpp` et `HEADERS := mapjson.h` (`tools/mapjson/Makefile:5-7`).
  - Détection Windows via `ifeq ($(OS),Windows_NT)` pour définir `EXE := .exe` (`tools/mapjson/Makefile:9-13`).
  - Cible `all: mapjson$(EXE)` (`tools/mapjson/Makefile:17-21`) compilant les sources avec `$(LDFLAGS)`.
  - Cible `clean` supprimant `mapjson` et `mapjson.exe` (`tools/mapjson/Makefile:23-24`).
- **Interactions avec le reste du dépôt :** Appelé par [`make_tools.mk`](make_tools.mk.md) pour compiler [`mapjson.cpp`](mapjson.cpp.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `json11.h` est absent de `HEADERS` (`tools/mapjson/Makefile:7`).

## 6. Code bizarre / à revoir
- `CXXFLAGS := ...` (`tools/mapjson/Makefile:3`) écrase d'éventuels `CXXFLAGS` externes (contrairement à `CXX ?= g++` à la ligne 1).
