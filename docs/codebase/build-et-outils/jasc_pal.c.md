# `tools/gbagfx/jasc_pal.c`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/jasc_pal.c`, `tools/gbagfx/jasc_pal.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` d'origine ; marqué `Modifié (fork)` dans [l'inventaire de l'audit](../../audit/inventaire-audit.md) par rapport à la référence de l'inventaire)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Lecteur et écrivain de fichiers palette Paint Shop Pro (`.pal`, format texte `JASC-PAL` version `0100`) pour l'outil CLI `gbagfx`. Permet de convertir des palettes `.pal` vers `.gbapal` ou de les appliquer à des PNG lors du build.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `tools/gbagfx/main.c` lors des conversions impliquant des fichiers `.pal`.
- **Structures & état global :** Aucun état global. Remplit ou lit `struct Palette` (`tools/gbagfx/gfx.h`).
- **Fonctions clés :**
  - `ReadJascPaletteLine` (`jasc_pal.c:27`) : lit une ligne terminée par `\r\n` ou `\n` (max 11 caractères, rejette `\r` seul, `NUL` et `EOF` prématuré).
  - `ReadJascPalette` (`jasc_pal.c:71`) : vérifie l'en-tête `JASC-PAL` / `0100`, parse le nombre de couleurs (`[1, 256]`) et chaque triplet `R G B` (`[0, 255]`), puis vérifie l'absence de données résiduelles.
  - `WriteJascPalette` (`jasc_pal.c:161`) : écrit l'en-tête `JASC-PAL\r\n0100\r\n`, le nombre de couleurs et les triplets `R G B` au format CRLF.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`gbagfx_main.c`](gbagfx_main.c.md).
  - Utilise `ParseNumber` (`tools/gbagfx/util.h`) et `FATAL_ERROR` (`tools/gbagfx/global.h`).

## 4. Défauts, bugs & risques techniques
- **Pointeur `FILE *` non vérifié (`tools/gbagfx/jasc_pal.c:163-165`, `WriteJascPalette`) :** `fopen(path, "wb")` n'est pas vérifié contre `NULL` avant `fputs("JASC-PAL\r\n", fp)` (contrairement à `ReadJascPalette:77`). En cas d'échec d'ouverture en écriture, `fputs` provoque un crash (déréférencement de `NULL`).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Visibilité (`tools/gbagfx/jasc_pal.c:27`, `ReadJascPaletteLine`) :** Fonction non `static` bien qu'interne au fichier.
- **Typo (`tools/gbagfx/jasc_pal.c:88`) :** `"Unsuported JASC-PAL version.\n"`.
