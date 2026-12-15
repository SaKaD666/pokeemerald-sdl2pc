# `tools/preproc/asm_file.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/preproc/asm_file.cpp`, `tools/preproc/asm_file.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — support des `enum` C (`ParseEnum`, `ParseLineSkipInEnum`, `FindLastLineNumber`, `SkipWhitespaceAndEol`), directive `.macro` (`Directive::Macro`), lecture via `ReadFileToBuffer` (`io.cpp`), et correctifs Windows (`\r\n` dans `SkipWhitespaceAndEol`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Prétraite les fichiers assembleur (`.s` ou `stdin`) avant leur passage à l'assembleur (`as`) :
- Supprime les commentaires (`@` et `/* ... */`) tout en préservant les chaînes littérales.
- Détecte et parse les directives `.include`, `.string`, `.braille`, `enum` (C-style) et `.macro`.
- Encode les chaînes `.string` via `StringParser` (`charmap.txt`) avec padding optionnel, et les chaînes `.braille` via une table dédiée.
- Émet les directives de localisation `# <ligne> "<fichier>"` pour `gas`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Instancié et empilé dans `std::stack<AsmFile>` par `PreprocAsmFile()` dans [`tools/preproc/preproc.cpp`](preproc.cpp.md) (`tools/preproc/preproc.cpp:54-133`).
- **Structures & état global :**
  - `enum class Directive` (`tools/preproc/asm_file.h:29-37`) : `Include`, `String`, `Braille`, `Enum`, `Macro`, `Unknown`.
  - `m_buffer` / `m_size` / `m_pos` / `m_lineNum` / `m_lineStart` : état du curseur dans le fichier courant.
- **Fonctions clés :**
  - `AsmFile::RemoveComments()` (`tools/preproc/asm_file.cpp:65-124`) : remplace les commentaires `@` et `/* ... */` par des espaces dès le constructeur.
  - `AsmFile::GetDirective()` (`tools/preproc/asm_file.cpp:147-163`) : identifie la directive courante en début de ligne.
  - `AsmFile::ReadString()` / `AsmFile::ReadBraille()` (`tools/preproc/asm_file.cpp:246-278, 286-423`) : parse les chaînes `.string` (avec padding) et `.braille`.
  - `AsmFile::ParseEnum()` (`tools/preproc/asm_file.cpp:515-609`) : convertit les `enum { ... };` C en directives `.equiv` pour l'assembleur.
  - `AsmFile::OutputLine()` / `AsmFile::OutputLocation()` (`tools/preproc/asm_file.cpp:486-512, 648-651`) : écrit les lignes non transformées et les marqueurs `# ligne "fichier"`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`tools/preproc/preproc.cpp`](preproc.cpp.md).
  - Utilise `StringParser` (`string_parser.cpp`), `ReadFileToBuffer` (`io.cpp`), `char_util.h`, `utf8.h`, et `include/constants/characters.h`.

## 4. Défauts, bugs & risques techniques
- **Moyenne — Lecture hors bornes (`m_buffer[-1]`) dans `FindLastLineNumber` :** `tools/preproc/asm_file.cpp:746`. La condition `while (m_buffer[pos] != '#' && pos >= 0)` évalue `m_buffer[pos]` avant de tester `pos >= 0`. Si aucun `#` n'est présent avant `m_pos`, `pos` atteint `-1` et `m_buffer[-1]` est lu hors bornes.
- **Faible — Absence de frontière d'identifiant dans `CheckForDirective` :** `tools/preproc/asm_file.cpp:128-143, 157`. `CheckForDirective("enum")` reconnaît tout préfixe `enum` (ex. `enum_foo`), même si `ParseEnum()` tente ensuite de revenir en arrière (`fallbackPosition - 4`).

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- `tools/preproc/asm_file.cpp:815-853` (`AsmFile::ReadInteger`) : méthode privée définie et déclarée (`asm_file.h:79`) mais jamais appelée (code mort).
