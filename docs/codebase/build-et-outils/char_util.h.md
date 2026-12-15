# `tools/preproc/char_util.h`

## 1. Carte d'identité
- **Fichier :** `tools/preproc/char_util.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — ajout de `IsAsciiWhitespace()` (commit `e38dfaa9`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit des fonctions `inline` de classification de caractères ASCII (`IsAscii`, `IsAsciiAlpha`, `IsAsciiDigit`, `IsAsciiHexDigit`, `IsAsciiAlphanum`, `IsAsciiPrintable`, `IsAsciiWhitespace`, `IsIdentifierStartingChar`, `IsIdentifierChar`) indépendantes de la locale système pour `preproc`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header-only inclus par `c_file.cpp`, `asm_file.cpp`, `charmap.cpp` et `string_parser.cpp`.
- **Structures & état global :** Aucun état global.
- **Fonctions clés :** Prédicats `inline bool ...(unsigned char c)` opérant directement sur les valeurs ASCII.
- **Interactions avec le reste du dépôt :**
  - Utilisé par `c_file.cpp`, `asm_file.cpp`, `charmap.cpp`, `string_parser.cpp`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
