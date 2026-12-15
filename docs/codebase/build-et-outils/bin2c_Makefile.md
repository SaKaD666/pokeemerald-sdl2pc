# `tools/bin2c/Makefile`

## 1. Carte d'identité
- **Fichiers :** `tools/bin2c/Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (modifié en amont par `pret` dans le commit `3d686116d` pour le support `.exe` sous Windows, jamais modifié par le fork SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Makefile autonome chargé de compiler l'outil hôte [`bin2c.c`](bin2c.c.md) en exécutable natif (`bin2c` ou `bin2c.exe` sous Windows).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué récursivement par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES := bin2c ...`).
- **Variables & cibles :**
  - `CC ?= gcc` et `CFLAGS = -Wall -Wextra -Werror -std=c11 -O2` (`tools/bin2c/Makefile:1-3`).
  - Détection Windows via `ifeq ($(OS),Windows_NT)` pour définir `EXE := .exe` (`tools/bin2c/Makefile:9-13`).
  - Cible `all: bin2c$(EXE)` (`tools/bin2c/Makefile:15-16`) compilant `bin2c.c` avec `$(LDFLAGS)` (`tools/bin2c/Makefile:18-19`).
  - Cible `clean` supprimant `bin2c` et `bin2c.exe` (`tools/bin2c/Makefile:21-22`).
- **Interactions avec le reste du dépôt :** Appelé par [`make_tools.mk`](make_tools.mk.md) pour compiler [`bin2c.c`](bin2c.c.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `CFLAGS = ...` (`tools/bin2c/Makefile:3`) écrase d'éventuels `CFLAGS` externes (contrairement à `CC ?= gcc` à la ligne 1).
