# `scaninc/asm_file.cpp` / `asm_file.h`

## 1. Carte d'identité
- **Fichiers :** `tools/scaninc/asm_file.cpp`, `tools/scaninc/asm_file.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (gestion des fichiers assembleur vides)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Analyseur lexical pour les fichiers `.s` et `.inc` utilisé par `scaninc` (`SourceFile`). Il parcourt le code assembleur ligne par ligne en sautant les commentaires (`;` et `/* ... */`) et les chaînes pour détecter les directives `.include` / `#include` et `.incbin` / `#incbin`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Instancié dans `SourceFile::SourceFile` (`tools/scaninc/source_file.cpp:73`) pour les fichiers `Asm` et `Inc`, puis interrogé en boucle via `ReadUntilIncDirective()`.
- **Structures & état global :**
  - `enum class IncDirectiveType` (`asm_file.h:27-32`) : `None`, `Include`, `Incbin`.
  - `AsmFile` : `m_buffer`, `m_pos`, `m_size`, `m_lineNum`, `m_path`.
- **Fonctions clés :**
  - `AsmFile::AsmFile(std::string path)` (`asm_file.cpp:26-55`) : charge le fichier en mémoire.
  - `ReadUntilIncDirective(std::string &path)` (`asm_file.cpp:62-113`) : cherche la prochaine directive `.incbin`/`.include` (ou `#incbin`/`#include`) en début de ligne.
  - `GetChar()`, `PeekChar()`, `MatchIncDirective()` (`asm_file.h:48-111`) : helpers inline de lecture et correspondance.
- **Interactions avec le reste du dépôt :**
  - Utilisé par [`source_file.cpp`](source_file.cpp.md).

## 4. Défauts, bugs & risques techniques
- **Fuite de descripteur et comportement indéfini sur fichier vide (`tools/scaninc/asm_file.cpp:41-42`, `asm_file.h:50, 85`) :** Si `m_size == 0`, le constructeur retourne sans appeler `std::fclose(fp)` et sans initialiser `m_pos`, `m_lineNum` ni `m_buffer`. Les appels suivants à `SkipTabsAndSpaces()` et `GetChar()` lisent `m_pos` non initialisé (UB).
- **Confusion `0xFF` / EOF dans `GetChar()` (`tools/scaninc/asm_file.h:53`, `asm_file.cpp:87`) :** `int c = m_buffer[m_pos++];` sur un `char` signé promeut l'octet `0xFF` en `-1`, ce que `ReadUntilIncDirective()` interprète à tort comme la fin de fichier (`if (c == -1)`).

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Violation de la règle des trois (`tools/scaninc/asm_file.h:34-38`) :** `AsmFile` possède un destructeur libérant `m_buffer` sans supprimer ni définir le constructeur de copie et l'opérateur d'affectation.
