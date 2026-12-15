# `tools/preproc/Makefile`

## 1. Carte d'identité
- **Fichiers :** `tools/preproc/Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (modifié en amont par `pret` dans `3d686116d` pour `.exe` et `550e6688a` pour `io.cpp`/`io.h`, jamais modifié par le fork SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Makefile autonome chargé de compiler l'outil hôte `preproc` (préprocesseur de chaînes Pokémon, charmap, `INCBIN_*`/`INCGFX_*` et `enum` C pour l'assembleur) en exécutable natif (`preproc` ou `preproc.exe` sous Windows).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué récursivement par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES := ... preproc ...`).
- **Variables & cibles :**
  - `CXX ?= g++` et `CXXFLAGS := -std=c++11 -O2 -Wall -Wno-switch -Werror` (`tools/preproc/Makefile:1-3`).
  - `SRCS` (`asm_file.cpp`, `c_file.cpp`, `charmap.cpp`, `preproc.cpp`, `string_parser.cpp`, `utf8.cpp`, `io.cpp`) et `HEADERS` associés (`tools/preproc/Makefile:5-9`).
  - Détection Windows via `ifeq ($(OS),Windows_NT)` pour définir `EXE := .exe` (`tools/preproc/Makefile:11-15`).
  - Cible `all: preproc$(EXE)` (`tools/preproc/Makefile:19-23`) compilant toutes les sources avec `$(LDFLAGS)`.
  - Cible `clean` supprimant `preproc` et `preproc.exe` (`tools/preproc/Makefile:25-26`).
- **Interactions avec le reste du dépôt :** Appelé par [`make_tools.mk`](make_tools.mk.md) pour compiler [`preproc.cpp`](preproc.cpp.md) et ses modules associés.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `CXXFLAGS := ...` (`tools/preproc/Makefile:3`) écrase d'éventuels `CXXFLAGS` externes (contrairement à `CXX ?= g++` à la ligne 1).
