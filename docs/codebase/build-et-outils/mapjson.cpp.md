# `tools/mapjson/mapjson.cpp`

## 1. Carte d'identité
- **Fichier :** `tools/mapjson/mapjson.cpp`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — adaptation 64 bits (`ptrvalue`, `space64 4` pour l'alignement de `MapConnections`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Outil de build qui convertit les définitions JSON des cartes (`map.json`), groupes (`map_groups.json`) et layouts (`layouts.json`) en fichiers assembleur (`.inc`) et en-têtes C (`map_groups.h`, `layouts.h`, `map_event_ids.h`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Invoqué par `make` via `map_data_rules.mk` selon 4 modes CLI : `map`, `groups`, `layouts`, `event_constants`.
- **Structures & état global :**
  - `version` (`emerald`, `ruby`, `firered`) et `sep` (séparateur de chemin déduit) en variables globales (`tools/mapjson/mapjson.cpp:32-34`).
  - Utilise `json11::Json` pour parser les JSON.
- **Fonctions clés :**
  - `process_map()` (`tools/mapjson/mapjson.cpp:372-394`) : génère `header.inc`, `events.inc`, `connections.inc` pour une carte.
  - `process_groups()` (`tools/mapjson/mapjson.cpp:572-593`) : génère `groups.inc`, `connections.inc`, `headers.inc`, `events.inc` et `map_groups.h`.
  - `process_layouts()` (`tools/mapjson/mapjson.cpp:662-679`) : génère `layouts.inc`, `layouts_table.inc` et `layouts.h`.
  - `process_event_constants()` (`tools/mapjson/mapjson.cpp:396-436`) : génère `map_event_ids.h` (`#define` des `local_id` et `warp_id`).
- **Interactions avec le reste du dépôt :**
  - Dépend de `json11.cpp` et `mapjson.h`.
  - Invoqué par [map_data_rules.mk](map_data_rules.mk.md).

## 4. Défauts, bugs & risques techniques
- **Moyenne — Comportement indéfini (itérateur hors bornes) :** `tools/mapjson/mapjson.cpp:473, 476` (`generate_connections_text`). `connections_include_order.begin() + numeric_limits<int>::max()` forme un itérateur bien au-delà de `end()`, ce qui est un comportement indéfini en C++.
- **Faible — Lecture hors bornes si chemin sans séparateur :** `tools/mapjson/mapjson.cpp:363-366` (`infer_separator`). `filename[dir_pos]` lit à `string::npos` si `filename` ne contient ni `/` ni `\`.
- **Faible — Comportement indéfini si chaîne vide :** `tools/mapjson/mapjson.cpp:357-358` (`strip_trailing_separator`). `filename.back()` est appelé sans vérifier `!filename.empty()`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- `tools/mapjson/mapjson.cpp:208` (`generate_map_connections_text`) : `\tspace64 4` insère manuellement 4 octets de padding sur 64 bits entre le compteur `.4byte` et le pointeur `ptrvalue` de `MapConnections`.
