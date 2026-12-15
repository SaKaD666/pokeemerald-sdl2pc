# `tools/rsfont/Makefile`

## 1. Carte d'identité
- **Fichiers :** `tools/rsfont/Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (modifié en amont par `pret` dans `3d686116d` pour `.exe` et `f8b3a1c65` pour `pkg-config libpng`, jamais modifié par le fork SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Makefile autonome chargé de compiler l'outil hôte `rsfont` (conversion de polices PNG) en exécutable natif (`rsfont` ou `rsfont.exe` sous Windows).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué récursivement par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES := ... rsfont ...`).
- **Variables & cibles :**
  - `CC ?= gcc`, `CFLAGS = -Wall -Wextra -Werror -std=c11 -O2 -DPNG_SKIP_SETJMP_CHECK` complété par `pkg-config --cflags libpng` (`tools/rsfont/Makefile:1-4`).
  - `LIBS = -lpng -lz` et `LDFLAGS += $(shell pkg-config --libs-only-L libpng)` (`tools/rsfont/Makefile:6-7`).
  - `SRCS = main.c convert_png.c util.c font.c` (`tools/rsfont/Makefile:9`).
  - Détection Windows via `ifeq ($(OS),Windows_NT)` pour définir `EXE := .exe` (`tools/rsfont/Makefile:13-17`).
  - Cible `all: rsfont$(EXE)` (`tools/rsfont/Makefile:19-23`) et `clean` (`tools/rsfont/Makefile:25-26`).
- **Interactions avec le reste du dépôt :** Appelé par [`make_tools.mk`](make_tools.mk.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `CFLAGS = ...` (`tools/rsfont/Makefile:3`) écrase d'éventuels `CFLAGS` externes (contrairement à `CC ?= g++` / `CC ?= gcc` à la ligne 1).
