# `tools/preproc/string_parser.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/preproc/string_parser.cpp`, `tools/preproc/string_parser.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — ajout du contexte `before '%.10s'` dans `RaiseError()` (commit `e38dfaa9`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Encode une chaîne littérale UTF-8 (avec séquences d'échappement `\n`, `\"`, `\\` et constantes entre accolades `{FOO}`, `{0x12}`, `{100H}`) en tableau d'octets GBA selon `g_charmap` (`charmap.txt`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Instancié et appelé par `CFile::TryConvertString()` ([`c_file.cpp`](c_file.cpp.md)) et `AsmFile::ReadString()` ([`asm_file.cpp`](asm_file.cpp.md)).
- **Structures & état global :**
  - `StringParser::Integer` (`tools/preproc/string_parser.h:35-39`) : paire `{value, size}` pour les entiers décimaux/hexadécimaux dans `{...}`.
  - Lit `g_charmap` (global défini dans [`preproc.cpp`](preproc.cpp.md)).
- **Fonctions clés :**
  - `StringParser::ParseString()` (`tools/preproc/string_parser.cpp:169-198`) : parcourt la chaîne entre guillemets et écrit les octets encodés dans `dest` (max `kMaxStringLength`).
  - `StringParser::ReadCharOrEscape()` (`tools/preproc/string_parser.cpp:30-94`) : décode un caractère UTF-8 ou une séquence `\x` via `g_charmap`.
  - `StringParser::ReadBracketedConstants()` (`tools/preproc/string_parser.cpp:97-166`) : résout les constantes `{IDENT}` et entiers `{0x..}` / `{123H}` / `{123W}` en little-endian.
- **Interactions avec le reste du dépôt :**
  - Appelé par `c_file.cpp` et `asm_file.cpp`.
  - Utilise `g_charmap` (`charmap.h`), `DecodeUtf8` (`utf8.h`) et `char_util.h`.

## 4. Défauts, bugs & risques techniques
- **Moyenne — Curseur non avancé sur `\"` et `\\` dans `ReadCharOrEscape` :** `tools/preproc/string_parser.cpp:40-57`. Après `m_pos++` (ligne 38), les branches `m_buffer[m_pos] == '"'` et `m_buffer[m_pos] == '\\'` retournent `sequence` sans incrémenter `m_pos`. Pour `\"`, la boucle `while (m_buffer[m_pos] != '"')` de `ParseString()` (`ligne 182`) s'arrête immédiatement sur le guillemet échappé ; pour `\\`, le second `\` est reconsidéré comme un nouvel échappement.
- **Faible — Risque de taille négative dans `RaiseError` :** `tools/preproc/string_parser.cpp:207-209`. Si `vsnprintf` tronque (`n >= bufferSize`), `bufferSize - n` passé à `snprintf(buffer + n, bufferSize - n, ...)` est négatif ou nul.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler.
