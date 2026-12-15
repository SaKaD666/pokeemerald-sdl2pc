# `source_file.cpp` / `source_file.h`

## 1. Carte d'identité
- **Fichiers :** `tools/scaninc/source_file.cpp`, `tools/scaninc/source_file.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajout de `GetIncgfxs()` et de `asm_incgfxs` dans `InnerUnion::AsmWrapper` pour le support `INCGFX`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`SourceFile` fournit une interface unifiée à `scaninc.cpp` pour analyser un fichier source (`.c`, `.h`, `.s` ou `.inc`) et en extraire les directives d'inclusion (`#include` / `.include`), les inclusions binaires (`INCBIN_*` / `.incbin`) et les directives graphiques (`INCGFX_*`), indépendamment du langage du fichier.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Instancié à chaque itération de la boucle de traitement dans [`scaninc.cpp`](scaninc.cpp.md) (`scaninc.cpp:120`).
- **Structures & état global :**
  - `enum class SourceFileType` (`source_file.h:29-35`) : `Cpp`, `Header`, `Asm`, `Inc`.
  - `union InnerUnion` (`source_file.h:56-67`) : contient soit un `CFile`, soit un `AsmWrapper` (`asm_incbins`, `asm_incgfxs`, `asm_includes`), construits par *placement new* et détruits explicitement dans `~SourceFile()`. Les constructeurs/opérateurs de copie et déplacement sont supprimés (`= delete`).
- **Fonctions clés :**
  - `GetFileType(std::string& path)` (`source_file.cpp:25-47`) : déduit `SourceFileType` depuis l'extension (`.c`, `.s`, `.h`, `.inc`), ou appelle `FATAL_ERROR` si l'extension est absente ou inconnue.
  - `GetDir(std::string& path)` (`source_file.cpp:49-57`) : extrait le répertoire parent (avec `/` final) ou `""`.
  - `SourceFile::SourceFile(std::string path)` (`source_file.cpp:59-91`) : dispatch vers `CFile` (`.c`/`.h`) ou `AsmFile` (`.s`/`.inc`) et collecte les dépendances.
  - `GetIncbins()`, `GetIncgfxs()`, `GetIncludes()`, `GetSrcDir()`, `FileType()` : accesseurs en lecture.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`scaninc.cpp`](scaninc.cpp.md).
  - Délègue l'analyse à `CFile` (`tools/scaninc/c_file.cpp`) et `AsmFile` (`tools/scaninc/asm_file.cpp`).

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **`asm_incgfxs` inutilisé (`tools/scaninc/source_file.cpp:75`, `source_file.h:60`) :** `incgfxs` est déclaré vide et passé à `AsmWrapper`, mais n'est jamais rempli dans la boucle `while` (`source_file.cpp:81-87`), les directives `INCGFX_*` n'étant gérées que côté C.

## 6. Code bizarre / à revoir
- **`GetFileType` limité à 4 extensions (`tools/scaninc/source_file.cpp:34-43`) :** Malgré le nom `SourceFileType::Cpp`, seules les extensions `.c`, `.s`, `.h`, `.inc` sont acceptées (toute autre extension déclenche `FATAL_ERROR`).
- **Gestion manuelle d'union (`tools/scaninc/source_file.h:56-67`) :** `InnerUnion` avec *placement new* et appels explicites aux destructeurs (`~CFile()`, `~set()`), fonctionnel mais plus verbeux et fragile qu'un `std::variant`.
