# `tools/jsonproc/Makefile`

## 1. Carte d'identité
- **Fichiers :** `tools/jsonproc/Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (modifié en amont par `pret` dans `3d686116d` pour `.exe` et `3fe423a6f` pour `-std=c++17`, jamais modifié par le fork SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Makefile autonome chargé de compiler l'outil hôte `jsonproc` (génération de fichiers C/H à partir de JSON et de templates Inja) en exécutable natif (`jsonproc` ou `jsonproc.exe` sous Windows).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué récursivement par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES := ... jsonproc ...`).
- **Variables & cibles :**
  - `CXX ?= g++`, `CXXFLAGS := -Wall -std=c++17 -O2`, `INCLUDES := -I .` (`tools/jsonproc/Makefile:1-5`).
  - `SRCS := jsonproc.cpp` et `HEADERS := jsonproc.h inja.hpp nlohmann/json.hpp` (`tools/jsonproc/Makefile:7-9`).
  - Détection Windows via `ifeq ($(OS),Windows_NT)` pour définir `EXE := .exe` (`tools/jsonproc/Makefile:11-15`).
  - Cible `all: jsonproc$(EXE)` (`tools/jsonproc/Makefile:19-23`) compilant `jsonproc.cpp` avec `$(LDFLAGS)`.
  - Cible `clean` supprimant `jsonproc` et `jsonproc.exe` (`tools/jsonproc/Makefile:25-26`).
- **Interactions avec le reste du dépôt :** Appelé par [`make_tools.mk`](make_tools.mk.md) pour compiler [`jsonproc.cpp`](jsonproc.cpp.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `CXXFLAGS := ...` (`tools/jsonproc/Makefile:3`) écrase d'éventuels `CXXFLAGS` externes (contrairement à `CXX ?= g++` à la ligne 1).
