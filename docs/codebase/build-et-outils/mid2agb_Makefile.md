# `tools/mid2agb/Makefile`

## 1. Carte d'identité
- **Fichiers :** `tools/mid2agb/Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (modifié en amont par `pret` dans le commit `3d686116d` pour le support `.exe` sous Windows, jamais modifié par le fork SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Makefile autonome chargé de compiler l'outil hôte `mid2agb` (conversion MIDI vers assembleur GBA) en exécutable natif (`mid2agb` ou `mid2agb.exe` sous Windows).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué récursivement par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES := ... mid2agb ...`).
- **Variables & cibles :**
  - `CXX ?= g++` et `CXXFLAGS := -std=c++11 -O2 -Wall -Wno-switch -Werror` (`tools/mid2agb/Makefile:1-3`).
  - Liste des sources (`agb.cpp`, `error.cpp`, `main.cpp`, `midi.cpp`, `tables.cpp`) et des en-têtes associés (`tools/mid2agb/Makefile:5-7`).
  - Détection Windows via `ifeq ($(OS),Windows_NT)` pour définir `EXE := .exe` (`tools/mid2agb/Makefile:9-13`).
  - Cible `all: mid2agb$(EXE)` (`tools/mid2agb/Makefile:17-21`) compilant toutes les sources en une seule passe avec `$(LDFLAGS)`.
  - Cible `clean` supprimant `mid2agb` et `mid2agb.exe` (`tools/mid2agb/Makefile:23-24`).
- **Interactions avec le reste du dépôt :** Appelé par [`make_tools.mk`](make_tools.mk.md) pour compiler [`mid2agb_main.cpp`](mid2agb_main.cpp.md) et ses modules associés.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `CXXFLAGS := ...` (`tools/mid2agb/Makefile:3`) écrase d'éventuels `CXXFLAGS` externes (contrairement à `CXX ?= g++` à la ligne 1).
