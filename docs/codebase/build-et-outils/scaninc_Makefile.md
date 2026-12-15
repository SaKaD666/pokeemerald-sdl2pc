# `tools/scaninc/Makefile`

## 1. Carte d'identité
- **Fichiers :** `tools/scaninc/Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (modifié en amont par `pret` dans `3d686116d` pour le support `.exe` sous Windows, jamais modifié par le fork SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Makefile autonome chargé de compiler l'outil hôte `scaninc` (détection des dépendances `#include` / `.incbin` / `.include` pour le Makefile principal) en exécutable natif (`scaninc` ou `scaninc.exe` sous Windows).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué récursivement par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES := ... scaninc ...`).
- **Variables & cibles :**
  - `CXX ?= g++` et `CXXFLAGS = -Wall -Werror -std=c++11 -O2` (`tools/scaninc/Makefile:1-3`).
  - `SRCS = scaninc.cpp c_file.cpp asm_file.cpp source_file.cpp` et `HEADERS := scaninc.h asm_file.h c_file.h source_file.h` (`tools/scaninc/Makefile:5-7`).
  - Détection Windows via `ifeq ($(OS),Windows_NT)` pour définir `EXE := .exe` (`tools/scaninc/Makefile:11-15`).
  - Cible `all: scaninc$(EXE)` (`tools/scaninc/Makefile:17-21`) et `clean` (`tools/scaninc/Makefile:23-24`).
- **Interactions avec le reste du dépôt :** Appelé par [`make_tools.mk`](make_tools.mk.md) pour compiler `scaninc.cpp` et ses modules associés.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `CXXFLAGS = ...` (`tools/scaninc/Makefile:3`) écrase d'éventuels `CXXFLAGS` externes (contrairement à `CXX ?= g++` à la ligne 1).
