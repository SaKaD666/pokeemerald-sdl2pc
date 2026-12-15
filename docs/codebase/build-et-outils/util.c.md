# `tools/gbagfx/util.c`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/util.c`, `tools/gbagfx/util.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` d'origine)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit les utilitaires de bas niveau de `gbagfx` : lecture/écriture complète de fichiers binaires, parsing sécurisé d'entiers et extraction d'extensions de chemin.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `main.c`, `gfx.c`, `jasc_pal.c` et `font.c` dans `tools/gbagfx/`.
- **Structures & état global :** Aucun état global.
- **Fonctions clés :**
  - `ParseNumber` (`util.c:12`) : wrapper autour de `strtol` avec vérification `ERANGE` et bornes `INT_MIN`/`INT_MAX`.
  - `GetFileExtension` / `GetFileExtensionAfterDot` (`util.c:40`, `53`) : recherche le dernier `.` dans `path`.
  - `ReadWholeFile` / `ReadWholeFileZeroPadded` (`util.c:68`, `94`) : lit un fichier entier en mémoire (avec padding nul optionnel).
  - `WriteWholeFile` (`util.c:120`) : écrit un tampon complet dans un fichier binaire.
- **Interactions avec le reste du dépôt :**
  - Utilisé par [`gbagfx_main.c`](gbagfx_main.c.md), [`gfx.c`](gfx.c.md), [`jasc_pal.c`](jasc_pal.c.md), [`font.c`](font.c.md).

## 4. Défauts, bugs & risques techniques
- **Fichiers vides (`tools/gbagfx/util.c:86, 112, 127`) :** `fread(buffer, 0, 1, fp)` et `fwrite(buffer, 0, 1, fp)` retournent `0` lorsque `*size == 0` ou `bufferSize == 0`, déclenchant `FATAL_ERROR`.
- **`ftell` non vérifié (`tools/gbagfx/util.c:77, 103`) :** Un retour `-1L` de `ftell` n'est pas contrôlé avant `malloc`/`calloc`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
