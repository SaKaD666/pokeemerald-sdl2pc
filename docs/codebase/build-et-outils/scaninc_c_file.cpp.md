# `scaninc/c_file.cpp` / `c_file.h`

## 1. Carte d'identité
- **Fichiers :** `tools/scaninc/c_file.cpp`, `tools/scaninc/c_file.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajout de `CheckIncgfx()`, `ReadString()`, `m_incgfxs` pour le support `INCGFX_*`, gestion des fichiers vides)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Analyseur lexical léger pour les fichiers `.c` et `.h` utilisé par `scaninc` (`SourceFile`). Il parcourt le code source en ignorant les espaces, commentaires et littéraux de chaîne afin d'extraire les `#include "..."`, `INCBIN_U8/U16/U32(...)` et `INCGFX_U8/U16/U32(...)`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Instancié dans `SourceFile::SourceFile` (`tools/scaninc/source_file.cpp:68`) pour les fichiers `Cpp` et `Header`, suivi immédiatement de `FindIncbins()`.
- **Structures & état global :**
  - `m_buffer`, `m_size`, `m_pos`, `m_lineNum`, `m_path`.
  - Ensembles de sortie : `m_incbins` (`std::set<std::string>`), `m_incgfxs` (`std::set<Incgfx>`), `m_includes` (`std::set<std::string>`).
- **Fonctions clés :**
  - `CFile::CFile(std::string path)` (`c_file.cpp:24-54`) : charge le fichier entier en mémoire avec un octet nul terminal.
  - `FindIncbins()` (`c_file.cpp:61-107`) : boucle principale qui saute les chaînes/caractères et appelle `SkipWhitespace()`, `CheckInclude()`, `CheckIncbin()`, `CheckIncgfx()`.
  - `CheckInclude()`, `CheckIncbin()`, `CheckIncgfx()` : détectent les directives et extraient les chemins/arguments.
  - `ReadPath()`, `ReadString()` : lisent une chaîne entre guillemets (en rejetant `\r`, `\n`, `\`, `\0`).
- **Interactions avec le reste du dépôt :**
  - Utilisé par [`source_file.cpp`](source_file.cpp.md).
  - Doit rester synchronisé avec [`c_file.cpp`](c_file.cpp.md) (`tools/preproc/c_file.cpp`) pour la syntaxe de `INCGFX_*`.

## 4. Défauts, bugs & risques techniques
- **Fuite de descripteur et comportement indéfini sur fichier vide (`tools/scaninc/c_file.cpp:39-40, 65`) :** Si `m_size == 0`, le constructeur retourne immédiatement sans appeler `std::fclose(fp)` et sans initialiser `m_pos`, `m_lineNum` ni `m_buffer`. Dans `FindIncbins()`, `while (m_pos < m_size)` lit `m_pos` non initialisé (UB ; si `m_pos < 0`, déréférencement de `m_buffer` non initialisé).
- **Absence de vérification de frontière d'identifiant (`tools/scaninc/c_file.cpp:212-233, 280-301`) :** `CheckIncbin()` et `CheckIncgfx()` peuvent reconnaître `INCBIN_U8` ou `INCGFX_U8` au milieu d'un identifiant plus long (ex. `FOO_INCBIN_U8(...)`).

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Violation de la règle des trois (`tools/scaninc/c_file.h:30-35`) :** `CFile` possède un destructeur libérant `m_buffer` mais ne supprime ni ne définit le constructeur de copie et l'opérateur d'affectation.
