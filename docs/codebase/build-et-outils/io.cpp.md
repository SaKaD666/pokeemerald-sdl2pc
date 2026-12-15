# `tools/preproc/io.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/preproc/io.cpp`, `tools/preproc/io.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — ajouté par le fork (commit `550e6688`, factorisation depuis `c_file.cpp` pour supporter `stdin` dans `asm_file.cpp`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit la fonction utilitaire `ReadFileToBuffer()` pour charger intégralement un fichier source (ou `stdin`) en mémoire dans un tampon terminé par `'\0'`, utilisé par `preproc`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par les constructeurs de [`CFile`](c_file.cpp.md) (`tools/preproc/c_file.cpp:45`) et [`AsmFile`](asm_file.cpp.md) (`tools/preproc/asm_file.cpp:34`).
- **Structures & état global :**
  - `CHUNK_SIZE` (`tools/preproc/io.h:4`) : taille de bloc de lecture fixée à `4096` octets.
- **Fonctions clés :**
  - `ReadFileToBuffer(const char *filename, bool isStdin, long *size)` (`tools/preproc/io.cpp:7-51`) : lit par blocs de `CHUNK_SIZE` via `std::fread`, agrandit le tampon via `realloc`, ajoute `'\0'` à `buffer[*size]`, ferme `fp` et retourne le pointeur `char*`.
- **Interactions avec le reste du dépôt :**
  - Appelé par `tools/preproc/c_file.cpp` et `tools/preproc/asm_file.cpp`.

## 4. Défauts, bugs & risques techniques
- **Moyenne — Incompatibilité d'allocateur avec `AsmFile::~AsmFile()` :** `tools/preproc/io.cpp:19, 38` alloue le tampon avec `malloc`/`realloc`, alors que `AsmFile::~AsmFile()` (`tools/preproc/asm_file.cpp:58`) le libère avec `delete[] m_buffer` (comportement indéfini en C++, et fuite mémoire si `m_size == 0`). `CFile::~CFile()` (`tools/preproc/c_file.cpp:66`) utilise correctement `free(m_buffer)`.
- **Faible — Fermeture de `stdin` :** `tools/preproc/io.cpp:49` appelle `std::fclose(fp)` même lorsque `isStdin == true`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler.
