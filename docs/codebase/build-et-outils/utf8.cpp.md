# `tools/preproc/utf8.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/preproc/utf8.cpp`, `tools/preproc/utf8.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit le décodeur UTF-8 (`DecodeUtf8`) utilisé par `preproc` pour lire les caractères Unicode dans `charmap.txt` et dans les chaînes littérales des fichiers source C et ASM.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé à la demande par [`CharmapReader::ReadLhs()`](charmap.cpp.md) (`tools/preproc/charmap.cpp:147`) et [`StringParser::ReadCharOrEscape()`](string_parser.cpp.md) (`tools/preproc/string_parser.cpp:73`).
- **Structures & état global :**
  - `UnicodeChar` (`tools/preproc/utf8.h:26-30`) : `{ std::int32_t code; int encodingLength; }`.
  - `s_byteTypeTable` et `s_transitionTable` (`tools/preproc/utf8.cpp:27-61`) : automate fini déterministe (DFA) de Bjoern Hoehrmann pour la validation et le décodage UTF-8.
- **Fonctions clés :**
  - `DecodeUtf8(const char* s)` (`tools/preproc/utf8.cpp:64-92`) : décode un point de code UTF-8 à partir de `s` et retourne `{code, encodingLength}` (ou `code = -1` en cas d'encodage invalide).
- **Interactions avec le reste du dépôt :**
  - Appelé par `tools/preproc/charmap.cpp` et `tools/preproc/string_parser.cpp`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
