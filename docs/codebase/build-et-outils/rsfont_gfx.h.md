# `tools/rsfont/gfx.h` & `global.h`

## 1. Carte d'identité
- **Fichiers :** `tools/rsfont/gfx.h`, `tools/rsfont/global.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (code d'origine `pokeruby` / `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Headers de base de l'outil `rsfont` :
- `gfx.h` définit les structures `struct Color`, `struct Palette` (256 couleurs max) et `struct Image` (dimensions, profondeur, pointeur `pixels`, palette et transparence).
- `global.h` définit les macros utilitaires `FATAL_ERROR(...)` (affichage sur `stderr` + `exit(1)`) et `UNUSED`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par tous les fichiers `.c` de `tools/rsfont/`.
- **Structures & état global :**
  - `struct Color`, `struct Palette`, `struct Image` (`tools/rsfont/gfx.h:27-48`).
- **Interactions avec le reste du dépôt :**
  - Inclus par [`tools/rsfont/main.c`](rsfont_main.c.md), [`tools/rsfont/font.c`](rsfont_font.c.md), [`tools/rsfont/convert_png.c`](rsfont_convert_png.c.md) et [`tools/rsfont/util.c`](rsfont_util.c.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
