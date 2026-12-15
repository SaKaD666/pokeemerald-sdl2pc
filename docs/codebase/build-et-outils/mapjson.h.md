# `tools/mapjson/mapjson.h`

## 1. Carte d'identité
- **Fichiers :** `tools/mapjson/mapjson.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (code d'origine `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header de l'outil `mapjson` définissant la macro `FATAL_ERROR(...)` pour afficher un message d'erreur sur `stderr` et quitter avec le code `1`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `tools/mapjson/mapjson.cpp`.
- **Structures & état global :** Aucun.
- **Interactions avec le reste du dépôt :**
  - Inclus par `tools/mapjson/mapjson.cpp`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Ordre `using std::exit` (`tools/mapjson/mapjson.h:7-9`) :** `using std::exit;` est placé avant `#include <cstdlib>`, ce qui repose sur une inclusion transitive non garantie par le standard C++.
