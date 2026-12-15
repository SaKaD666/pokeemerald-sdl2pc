# `scaninc.cpp` / `scaninc.h`

## 1. Carte d'identité
- **Fichiers :** `tools/scaninc/scaninc.cpp`, `tools/scaninc/scaninc.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajout du mode `-M` pour générer des fichiers `.d` Make, support de `-g` et des directives `INCGFX_*` générant dynamiquement des règles `$(GFX)` avec garde `ifndef` pour GNU Make)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
`scaninc` est l'outil de résolution de dépendances du système de build. Avant la compilation de chaque fichier `.c`, `.s` ou `.inc`, le `Makefile` l'invoque pour parcourir récursivement les `#include`, `.include`, `INCBIN_*` et `INCGFX_*`, et générer soit une liste brute de dépendances sur `stdout`, soit un fichier `.d` complet contenant les règles de dépendance Make pour l'objet `.o`, le fichier `.d` lui-même, les règles factices (anti-erreur lors de suppression de fichiers) et les règles de conversion graphique `$(GFX)`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Exécuté à la demande par `Makefile` (`Makefile:486,497,507,518`) via `$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) $(INCLUDE_SCANINC_ARGS) ... $<` pour produire les fichiers `.d`.
- **Structures & état global :**
  - `struct Incgfx` (`scaninc.h:59-71`) : `{ source, extensions, arguments }` avec un `operator<` personnalisé.
  - File de travail locale `std::queue<std::string> filesToProcess`, ensembles `dependencies` et `dependencies_includes` (`std::set<std::string>`), et table `dependencies_gfx_rules` (`std::map<std::string, std::pair<std::string, std::string>>`).
- **Fonctions clés :**
  - `CanOpenFile(std::string path)` (`scaninc.cpp:36-45`) : teste l'existence/lisibilité d'un fichier via `std::fopen(..., "rb")`.
  - `main(int argc, char **argv)` (`scaninc.cpp:49-254`) : parse les options (`-I`, `-M`, `-g`), parcourt récursivement les fichiers via `SourceFile`, résout les chemins d'inclusion, construit les cibles `INCGFX` (en synchronie avec `tools/preproc/c_file.cpp`) et écrit le fichier `.d` ou affiche les dépendances.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`Makefile`](Makefile.md).
  - S'appuie sur `SourceFile` (`tools/scaninc/source_file.cpp` / `source_file.h`).
  - Doit rester strictement synchronisé avec [`c_file.cpp`](c_file.cpp.md) (`tools/preproc/c_file.cpp`) pour le nommage des cibles `INCGFX`.

## 4. Défauts, bugs & risques techniques
- **Relation d'ordre invalide dans `Incgfx::operator<` (`tools/scaninc/scaninc.h:65-70`) :** `operator<` utilise `source < rhs.source || extensions < rhs.extensions || arguments < rhs.arguments` sans vérifier l'égalité des champs précédents. Cela viole l'ordre faible strict (*strict weak ordering*) exigé par `std::set<Incgfx>` (utilisé dans `c_file.h:47` et `source_file.cpp:75`), entraînant un comportement indéfini (boucles, corruption d'arbre ou doublons).
- **Comportement indéfini avec `std::isalnum(c)` (`tools/scaninc/scaninc.cpp:134`) :** `c` est un `char` (signé sur la plupart des plateformes). Passer un caractère négatif (non-ASCII) à `std::isalnum` sans cast en `unsigned char` est un comportement indéfini en C++.
- **Absence de vérification d'ouverture de fichier (`tools/scaninc/scaninc.cpp:199`) :** `std::ofstream output(make_outfile);` n'est pas vérifié (`is_open()` / `fail()`), ce qui peut entraîner une écriture silencieusement perdue si le répertoire cible n'existe pas ou n'est pas accessible en écriture.
- **Calcul fragile de `object_file` (`tools/scaninc/scaninc.cpp:108-109`) :** Si `make_outfile` ne contient aucun point `.`, `find_last_of(".")` retourne `std::string::npos` (`-1`), donc `ext_pos + 1` vaut `0` et `object_file` devient `"o"`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Assainissement incomplet du nom de variable Make (`tools/scaninc/scaninc.cpp:235-242`) :** `gfx_var_name` supprime `#`, `:` et `=`, mais pas les espaces ni d'autres caractères potentiellement invalides dans un nom de variable GNU Make.
- **Passage de `USAGE` comme chaîne de format (`tools/scaninc/scaninc.cpp:98,105`) :** `FATAL_ERROR(USAGE)` passe `USAGE` directement comme argument `format` à `fprintf` (sans risque actuellement car `USAGE` ne contient pas de `%`, mais `FATAL_ERROR("%s", USAGE)` serait plus sûr).
