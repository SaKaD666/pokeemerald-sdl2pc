# `asm/macros/map.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/map.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commits `270bc17ba`, `023142903` : adaptation 32/64 bits via `ptrvalue` et `space64 4` pour aligner les structures avec `include/global.fieldmap.h`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur (`gas`) générant les données de cartes (scripts de carte, événements d'objets/PNJ, warps, triggers, panneaux, connexions et en-têtes), principalement émises par `mapjson` à partir des JSON de chaque carte.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage via [`asm/macros.inc`](asm_macros.inc.md) (`asm/macros.inc:5`), utilisé par `data/maps.s` et `data/map_events.s`.
- **Structures & état global :**
  - Compteurs internes `_num_npcs`, `_num_warps`, `_num_traps`, `_num_signs` réinitialisés par `reset_map_events` (`asm/macros/map.inc:135-140`).
  - Miroir des structures C de `include/global.fieldmap.h` (`ObjectEventTemplate`, `WarpEvent`, `CoordEvent`, `BgEvent`, `MapEvents`, `MapConnection`, `MapHeader`).
- **Fonctions clés :**
  - `map`, `map_script`, `map_script_2` (`asm/macros/map.inc:4-24`)
  - `object_event`, `clone_event`, `warp_def`, `coord_event`, `coord_weather_event` (`asm/macros/map.inc:27-88`)
  - `bg_event`, `bg_sign_event`, `bg_hidden_item_event`, `bg_secret_base_event` (`asm/macros/map.inc:93-124`)
  - `map_events`, `connection`, `map_header_flags` (`asm/macros/map.inc:127-169`)
- **Interactions avec le reste du dépôt :** Dépend de [`asm/macros/bit_width.inc`](asm_macros_bit_width.inc.md) (`ptrvalue`, `space64`) et [`asm/macros/asm.inc`](asm_macros_asm.inc.md) (`inc`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `clone_event` (`asm/macros/map.inc:48-60`) conserve `.space 8  /* Padding*/` sans `space64`, mais cette macro est marquée comme inutilisée dans Emerald (exclusive à FRLG).

## 6. Code bizarre / à revoir
Rien à signaler.
