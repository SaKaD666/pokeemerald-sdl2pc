# `tools/jsonproc/jsonproc.cpp`

## 1. Carte d'identité
- **Fichier :** `tools/jsonproc/jsonproc.cpp`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — filtrage des caractères non-alphanumériques dans `cleanString()`, adaptation build
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Outil de build qui génère des fichiers source C/header à partir de données JSON et de templates Inja (`inja.hpp` + `nlohmann/json.hpp`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué par `make` via `json_data_rules.mk` (`jsonproc <json> <template> <output>`).
- **Structures & état global :**
  - `customVars` (`tools/jsonproc/jsonproc.cpp:19`) : `std::map<string, string>` globale pour les callbacks `setVar`, `setVarInt`, `getVar`.
- **Fonctions clés :**
  - `main()` (`tools/jsonproc/jsonproc.cpp:31-133`) : configure `inja::Environment` (`set_trim_blocks(true)`), enregistre les callbacks (`doNotModifyHeader`, `subtract`, `setVar`, `setVarInt`, `getVar`, `concat`, `removePrefix`, `removeSuffix`, `isEmpty`, `isEmptyString`, `cleanString`) et exécute `env.write_with_json_file(...)`.
- **Interactions avec le reste du dépôt :**
  - Dépend de `inja.hpp`, `nlohmann/json.hpp`, `jsonproc.h`.
  - Invoqué par [json_data_rules.mk](json_data_rules.mk.md).

## 4. Défauts, bugs & risques techniques
- **Faible — Comportement indéfini sur `char` signé :** `tools/jsonproc/jsonproc.cpp:115-116` (`cleanString`). `isdigit(str[i])` et `isalnum(str[i])` sont appelés sans cast `(unsigned char)str[i]`, ce qui est indéfini si `char` est signé et qu'un octet UTF-8 négatif est rencontré.

## 5. Oublis & parties incomplètes
- `tools/jsonproc/jsonproc.cpp:114` : `// TODO: proper Unicode string normalization` dans `cleanString`.

## 6. Code bizarre / à revoir
- `tools/jsonproc/jsonproc.cpp:90-98` (`removeSuffix`) : utilise `rfind(suffix)` sans vérifier que l'occurrence est bien en fin de chaîne.
