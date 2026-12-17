# `tools/gbagfx/options.h` & `global.h`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/options.h`, `tools/gbagfx/global.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` d'origine ; `options.h` marqué `Modifié (fork)` dans [l'inventaire de l'audit](../../audit/inventaire-audit.md) par rapport à la référence de l'inventaire)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Headers utilitaires de l'outil CLI `gbagfx` :
- `options.h` définit les structures `struct GbaToPngOptions` et `struct PngToGbaOptions` passées par `main.c` aux fonctions de conversion.
- `global.h` définit les macros `FATAL_ERROR` (affichage sur `stderr` + `exit(1)`) et `UNUSED` (avec prise en charge MSVC et GCC/Clang).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus à la compilation par `main.c` et les autres modules de `tools/gbagfx/`.
- **Structures & état global :** `struct GbaToPngOptions` (`options.h:9-20`) et `struct PngToGbaOptions` (`options.h:22-32`).
- **Interactions avec le reste du dépôt :**
  - Inclus par [`gbagfx_main.c`](gbagfx_main.c.md), [`gfx.c`](gfx.c.md), [`convert_png.c`](convert_png.c.md), [`jasc_pal.c`](jasc_pal.c.md), [`font.c`](font.c.md), [`lz.c`](lz.c.md), [`rl.c`](rl.c.md), [`huff.c`](huff.c.md), [`util.c`](util.c.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
