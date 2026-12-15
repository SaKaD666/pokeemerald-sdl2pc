# `tools/preproc/charmap.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/preproc/charmap.cpp`, `tools/preproc/charmap.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — suppression d'espaces en fin de ligne (commit `333523e5`, cosmétique).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Charge et parse le fichier `charmap.txt` au démarrage de `preproc` afin de fournir la table de correspondance entre caractères UTF-8, séquences d'échappement (`\n`, `\p`, etc.), constantes nommées (`{PLAYER}`, etc.) et séquences d'octets GBA.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Instancié une fois dans `main()` de [`tools/preproc/preproc.cpp`](preproc.cpp.md) (`g_charmap = new Charmap(charmap);`), puis consulté par `StringParser` lors de l'encodage des chaînes C et ASM.
- **Structures & état global :**
  - `Charmap` (`tools/preproc/charmap.h:29-62`) : stocke `m_chars` (`std::map<std::int32_t, std::string>`), `m_escapes[128]` (`std::string[128]`), et `m_constants` (`std::map<std::string, std::string>`).
  - `CharmapReader` (`tools/preproc/charmap.cpp:44-66`) : classe interne qui lit le fichier, supprime les commentaires `@` et parse chaque ligne `LHS = XX YY ...`.
- **Fonctions clés :**
  - `Charmap::Charmap(std::string filename)` (`tools/preproc/charmap.cpp:372-408`) : boucle de parsing remplissant `m_chars`, `m_escapes` et `m_constants`.
  - `Charmap::Char()`, `Charmap::Escape()`, `Charmap::Constant()` (`tools/preproc/charmap.h:34-57`) : accesseurs utilisés par `StringParser`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`tools/preproc/preproc.cpp`](preproc.cpp.md) et `StringParser` (`string_parser.cpp`).
  - Utilise `DecodeUtf8` (`utf8.h`) et `char_util.h`.

## 4. Défauts, bugs & risques techniques
- **Moyenne — Fallthrough non intentionnel sur `'\\'` dans `ReadLhs` :** `tools/preproc/charmap.cpp:172-176`. `case '\\': lhs.type = LhsType::Char;` n'a pas de `break;` et tombe dans `case '"': RaiseError("cannot escape double quote");`. Définir `'\\'` dans `charmap.txt` échoue systématiquement.
- **Faible — Absence de vérification de bornes dans `Charmap::Escape` :** `tools/preproc/charmap.h:44-47, 60`. `m_escapes` a une taille de `128`, mais `Escape(unsigned char code)` indexe directement `m_escapes[code]` sans vérifier `code < 128`.
- **Faible — Fichier vide rejeté dans `CharmapReader` :** `tools/preproc/charmap.cpp:86-87`. Si `m_size == 0`, `std::fread(m_buffer, 0, 1, fp)` retourne `0 != 1` et déclenche `FATAL_ERROR`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler.
