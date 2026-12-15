# `tools/wav2agb/Makefile`

## 1. Carte d'identité
- **Fichiers :** `tools/wav2agb/Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (ajouté en amont par `pret` dans `d507b24ae` et nettoyé dans `4297a5ea8`, jamais modifié par le fork SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Makefile autonome chargé de compiler l'outil hôte `wav2agb` (conversion de fichiers `.wav` vers le format PCM/DPCM GBA) en exécutable natif (`wav2agb` ou `wav2agb.exe` sous Windows).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué récursivement par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES := ... wav2agb`).
- **Variables & cibles :**
  - `CXX ?= g++` et `CXXFLAGS := -Wall -Werror -std=c++17 -O2` (`tools/wav2agb/Makefile:1-3`).
  - `SRCS := $(wildcard *.cpp)` et `HEADERS := $(wildcard *.h)` (`tools/wav2agb/Makefile:5-6`).
  - Détection Windows via `ifeq ($(OS),Windows_NT)` pour définir `EXE := .exe` et `BINARY = wav2agb$(EXE)` (`tools/wav2agb/Makefile:8-12`).
  - Cible `all: $(BINARY)` (`tools/wav2agb/Makefile:16-20`) et `clean` (`tools/wav2agb/Makefile:22-23`).
- **Interactions avec le reste du dépôt :** Appelé par [`make_tools.mk`](make_tools.mk.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `CXXFLAGS := ...` (`tools/wav2agb/Makefile:3`) écrase d'éventuels `CXXFLAGS` externes (contrairement à `CXX ?= g++` à la ligne 1).
