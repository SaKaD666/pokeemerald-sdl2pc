# `tools/preproc/preproc.cpp`

## 1. Carte d'identité
- **Fichier :** `tools/preproc/preproc.cpp`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — support `INCGFX` (`-g`), compatibilité Windows (`_setmode` binaire sur `stdout`), support `enum` (`-e`), correction numéros de ligne dans les macros
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Point d'entrée CLI du préprocesseur `preproc`, qui transforme les fichiers source C (`.c`, `.i`) et assembleur (`.s`) avant compilation : encodage des chaînes via `charmap.txt`, expansion des directives `.string`/`.braille`/`.include`/`.enum` en assembleur, et gestion de `INCBIN`/`INCGFX` en C.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué par le `Makefile` sur chaque fichier `.c` et `.s` avant le compilateur C ou l'assembleur.
- **Structures & état global :**
  - `g_charmap` (`tools/preproc/preproc.cpp:36`) : instance globale de `Charmap` chargée depuis `CHARMAP_FILE`.
  - `std::stack<AsmFile>` dans `PreprocAsmFile` (`tools/preproc/preproc.cpp:56`) pour gérer les `.include` imbriqués.
- **Fonctions clés :**
  - `main()` (`tools/preproc/preproc.cpp:168-231`) : parse `-i` (stdin), `-e` (enum ASM), `-g PATH` (racine `INCGFX`), charge `g_charmap`, puis dispatche vers `PreprocAsmFile` (`.s`) ou `PreprocCFile` (`.c`/`.i`).
  - `PreprocAsmFile()` (`tools/preproc/preproc.cpp:54-133`) : boucle sur la pile de fichiers ASM et traite les directives `Include`, `String`, `Braille`, `Enum`, `Macro`, `Unknown`.
  - `PreprocCFile()` (`tools/preproc/preproc.cpp:135-139`) : instancie `CFile` et appelle `cFile.Preproc()`.
- **Interactions avec le reste du dépôt :**
  - Dépend de `asm_file.cpp`, `c_file.cpp`, `charmap.cpp`, `preproc.h`.

## 4. Défauts, bugs & risques techniques
- **Moyenne — Fallthrough non intentionnel dans `PreprocAsmFile` :** `tools/preproc/preproc.cpp:101-130`. `case Directive::Macro:` n'a pas de `break;` et tombe dans `case Directive::Unknown:`. Lorsque `!isStdin`, `stack.top().OutputLine()` est appelé à la ligne 111 puis la ligne suivante est consommée directement par `Directive::Unknown` sans passer par `GetDirective()`.
- **Faible — Mauvais argument dans les messages d'erreur :** `tools/preproc/preproc.cpp:213, 227` (`main`). `FATAL_ERROR` affiche `argv[1]` au lieu de `source` (`argv[optind + 0]`), ce qui affiche le drapeau (ex. `"-i"`) si des options sont passées.

## 5. Oublis & parties incomplètes
- `tools/preproc/preproc.cpp:203` (`main`) : `g_charmap = new Charmap(charmap);` n'est jamais libéré avant `return 0;` (fuite mineure en fin de processus).

## 6. Code bizarre / à revoir
- Rien à signaler.
