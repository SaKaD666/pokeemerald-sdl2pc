# `tools/rsfont/util.c`

## 1. Carte d'identité
- **Fichiers :** `tools/rsfont/util.c`, `tools/rsfont/util.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (code d'origine `pokeruby` / `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fonctions utilitaires de l'outil `rsfont` : analyse d'entiers (`ParseNumber`), extraction d'extension de fichier (`GetFileExtension`) et lecture/écriture complète de fichiers en mémoire (`ReadWholeFile`, `WriteWholeFile`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par [`tools/rsfont/main.c`](rsfont_main.c.md) (`ParseNumber`, `GetFileExtension`) et [`tools/rsfont/font.c`](rsfont_font.c.md) (`ReadWholeFile`, `WriteWholeFile`).
- **Structures & état global :** Aucun état global.
- **Fonctions clés :**
  - `ParseNumber` (`tools/rsfont/util.c:12-38`) : wrapper autour de `strtol` avec vérification de dépassement `INT_MIN..INT_MAX`.
  - `GetFileExtension` (`tools/rsfont/util.c:40-59`) : retourne un pointeur sur la sous-chaîne après le dernier `.`.
  - `ReadWholeFile` / `WriteWholeFile` (`tools/rsfont/util.c:61-85,113-124`) : lecture/écriture binaire complète avec arrêt sur erreur via `FATAL_ERROR`.
  - `ReadWholeFileZeroPadded` (`tools/rsfont/util.c:87-111`) : variante avec padding nul, non utilisée dans `rsfont`.
- **Interactions avec le reste du dépôt :**
  - Utilisé par [`tools/rsfont/main.c`](rsfont_main.c.md) et [`tools/rsfont/font.c`](rsfont_font.c.md).

## 4. Défauts, bugs & risques techniques
- **`ftell` non vérifié et fichier vide (`tools/rsfont/util.c:70,79,96,105`) :** `ftell(fp)` peut retourner `-1L` en cas d'erreur, passé directement à `malloc`/`calloc`. De plus, si `*size == 0`, `fread(buffer, 0, 1, fp)` retourne `0` (`!= 1`) et déclenche `FATAL_ERROR`.
- **`GetFileExtension` sur chemin avec `.` dans un dossier (`tools/rsfont/util.c:47-58`) :** Un chemin sans extension mais contenant un `.` dans un répertoire parent (ex. `./build/font`) retourne `"/build/font"` au lieu de `NULL`.

## 5. Oublis & parties incomplètes
- **Code mort (`tools/rsfont/util.c:87-111`) :** `ReadWholeFileZeroPadded` n'est appelée nulle part dans `tools/rsfont/`.

## 6. Code bizarre / à revoir
- Rien à signaler.
