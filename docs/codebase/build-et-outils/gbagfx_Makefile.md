# `tools/gbagfx/Makefile`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (modifié en amont par `pret` dans `f8b3a1c65` pour `pkg-config libpng` et `9d170c7e3` pour `CC ?= gcc`, jamais modifié par le fork SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Makefile autonome chargé de compiler l'outil hôte `gbagfx` (conversion PNG/4bpp/8bpp/palettes/LZ77/RL/Huffman) en exécutable natif (`gbagfx` ou `gbagfx.exe` sous Windows), avec une cible debug optionnelle `gbagfx-debug$(EXE)`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué récursivement par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES := ... gbagfx ...`).
- **Variables & cibles :**
  - `CC ?= gcc`, `CFLAGS = -Wall -Wextra -Werror -Wno-sign-compare -std=c11 -O2 -DPNG_SKIP_SETJMP_CHECK` complété par `pkg-config --cflags libpng` (`tools/gbagfx/Makefile:1-4`).
  - `LIBS = -lpng -lz` et `LDFLAGS += $(shell pkg-config --libs-only-L libpng)` (`tools/gbagfx/Makefile:6-7`).
  - Cibles `all: gbagfx$(EXE)`, `gbagfx-debug$(EXE)` (avec `-DDEBUG`) et `gbagfx$(EXE)` (`tools/gbagfx/Makefile:19-26`).
  - Cible `clean` supprimant `gbagfx` et `gbagfx.exe` (`tools/gbagfx/Makefile:28-29`).
- **Interactions avec le reste du dépôt :** Appelé par [`make_tools.mk`](make_tools.mk.md) pour compiler [`gbagfx_main.c`](gbagfx_main.c.md) et ses modules associés.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `clean` (`tools/gbagfx/Makefile:28-29`) ne supprime pas `gbagfx-debug` / `gbagfx-debug.exe`.
- `options.h` (voir [`options.h`](options.h.md)) est absent de la liste des dépendances d'en-têtes des cibles `gbagfx-debug$(EXE)` et `gbagfx$(EXE)` (`tools/gbagfx/Makefile:22, 25`).

## 6. Code bizarre / à revoir
- `-Wno-sign-compare` (`tools/gbagfx/Makefile:3`) masque les comparaisons signé/non-signé dans `gbagfx`, et `CFLAGS = ...` écrase d'éventuels `CFLAGS` externes.
