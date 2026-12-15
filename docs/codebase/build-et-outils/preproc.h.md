# `tools/preproc/preproc.h`

## 1. Carte d'identité
- **Fichier :** `tools/preproc/preproc.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header commun de l'outil `preproc` : définit la macro `FATAL_ERROR`, les constantes de limites (`kMaxPath`, `kMaxStringLength`, `kMaxCharmapSequenceLength`) et la déclaration `extern Charmap* g_charmap`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par tous les fichiers `.cpp`/`.h` de `tools/preproc/`.
- **Structures & état global :**
  - `FATAL_ERROR(format, ...)` (`tools/preproc/preproc.h:28-46`) : affiche sur `stderr` et quitte avec `std::exit(1)`.
  - `kMaxPath = 256`, `kMaxStringLength = 1024`, `kMaxCharmapSequenceLength = 16` (`tools/preproc/preproc.h:48-50`).
  - `extern Charmap* g_charmap` (`tools/preproc/preproc.h:52`) : défini dans [`preproc.cpp`](preproc.cpp.md).
- **Interactions avec le reste du dépôt :**
  - Inclus par `preproc.cpp`, `c_file.cpp`, `asm_file.cpp`, `charmap.cpp`, `string_parser.cpp`, `io.cpp`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
