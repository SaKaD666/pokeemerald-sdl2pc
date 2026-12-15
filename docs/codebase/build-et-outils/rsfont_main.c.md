# `tools/rsfont/main.c`

## 1. Carte d'identité
- **Fichiers :** `tools/rsfont/main.c`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (code d'origine `pokeruby` / `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Point d'entrée de l'outil CLI `rsfont` (Ruby/Sapphire Font converter), compilé par `make_tools.mk`. Il permet de convertir des fichiers de police GBA (`1bpp` ou `4bpp`) vers PNG et inversement, selon un nombre de glyphes et un type de disposition (`layout` 0, 1 ou 2).

Dans `pokeemerald-sdl2pc`, `rsfont` est compilé dans `TOOL_NAMES` (`make_tools.mk:8`), mais n'est appelé par aucune règle de build du dépôt (héritage `pokeruby`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Exécuté en ligne de commande : `rsfont INPUT_FILE OUTPUT_FILE NUM_GLYPHS LAYOUT_TYPE`.
- **Structures & état global :** Manipule une variable locale `struct Image image` (`tools/rsfont/gfx.h:40-48`) sur la pile, sans état global.
- **Fonctions clés :**
  - `ExtensionToBpp(const char *extension)` (`tools/rsfont/main.c:30-37`) : associe `"1bpp"` → `1`, `"4bpp"` → `4`, sinon `0`.
  - `main(int argc, char **argv)` (`tools/rsfont/main.c:39-93`) : valide les arguments, détermine le sens de conversion (`toPng`), vérifie l'incompatibilité `bpp == 1 && layout == 2`, puis appelle `ReadFont`/`WritePng` ou `ReadPng`/`WriteFont`.
- **Interactions avec le reste du dépôt :**
  - Dépend de `tools/rsfont/global.h` (`FATAL_ERROR`), `tools/rsfont/util.h` (`GetFileExtension`, `ParseNumber`), `tools/rsfont/gfx.h` (`struct Image`), `tools/rsfont/convert_png.h` (`ReadPng`, `WritePng`) et `tools/rsfont/font.h` (`ReadFont`, `WriteFont`).
  - Compilé via `tools/rsfont/Makefile` et référencé dans [`make_tools.mk`](make_tools.mk.md).

## 4. Défauts, bugs & risques techniques
- **Absence de validation de `numGlyphs` (`tools/rsfont/main.c:59-60`) :** `ParseNumber(argv[3], NULL, 10, &numGlyphs)` accepte `0` ou des valeurs négatives sans vérification (contrairement à `layout` qui est borné entre `0` et `2`), ce qui est transmis directement à `ReadFont` / `WriteFont`.
- **`struct Image image` non initialisée (`tools/rsfont/main.c:80,89`) :** `image` est déclarée sur la pile sans initialisation (`= {0}`), et `image.pixels` n'est pas libéré avant la fin de `main` (sans impact réel à la terminaison du processus).

## 5. Oublis & parties incomplètes
- **Outil inutilisé dans le build :** `rsfont` est compilé par `make_tools.mk:8` mais n'est invoqué nulle part dans les règles de build de `pokeemerald-sdl2pc`.

## 6. Code bizarre / à revoir
- **`return 0;` manquant (`tools/rsfont/main.c:93`) :** `main` se termine sans `return 0;` explicite (valide en C99+, mais peu soigné).
- **Arguments supplémentaires ignorés (`tools/rsfont/main.c:41`) :** `argc < 5` laisse passer les invocations avec plus de 5 arguments sans avertissement.
- **Indentation mixte (`tools/rsfont/main.c:41-53` vs `55-93`) :** Mélange de tabulations et d'espaces.
