# `maps.s`

## 1. Carte d'identité
- **Fichiers :** `data/maps.s`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ajout historique de `#include "constants/global.h"`; le reste du fork conserve la structure d’agrégation GBA. L’historique vérifié ne montre aucune réécriture SDL2 propre à ce fichier.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`data/maps.s` est le fichier assembleur agrégateur des données de cartes. Il rassemble les layouts binaires, les structures de layout, les headers des cartes, leurs groupes et leurs connexions, puis compile le tout dans l’objet `maps.o`. Ce bloc constitue une grande table de données consommée par le moteur overworld et le chargement des cartes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `map_data_rules.mk:22-24` compile `data/maps.s` en `build/.../data/maps.o` dans la chaîne `PREPROC → CPP → PREPROC -ie → ASM_PSEUDO_OP_CONV → AS → FIX_UNDERSCORE`. Il ne contient ni fonction ni boucle runtime.
- **Structures & état global :** le fichier expose, via ses includes, les layouts (`gMapLayouts` et les structures générées), les headers de cartes, `gMapGroup_*`, les groupes de cartes et les tableaux de connexions. Les données sont placées dans la section `.rodata` par `data/maps.s:12`.
- **Fonctions clés :** aucune fonction C n’est définie. Les blocs clés sont les `\.include` des fichiers générés depuis JSON : `layouts.inc`, `layouts_table.inc`, `headers.inc`, `groups.inc` et `connections.inc` (`data/maps.s:14-18`).
- **Interactions avec le reste du dépôt :** les constantes viennent notamment de `constants/global.h`, `constants/layouts.h`, `constants/map_types.h`, `constants/maps.h`, `constants/weather.h`, `constants/region_map_sections.h`, `constants/songs.h` et `constants/trainer_hill.h` (`data/maps.s:1-7`). `asm/macros.inc` fournit les macros assembleur/ponctuation et `constants/constants.inc` fournit les constantes symboliques (`data/maps.s:8-9`). La règle Make dépend aussi de tous les headers/inc générés par `mapjson` (`map_data_rules.mk:22`). Le flux générateur est documenté dans [map_data_rules.mk.md](../build-et-outils/map_data_rules.mk.md) et [mapjson.cpp.md](../build-et-outils/mapjson.cpp.md).

```mermaid
flowchart LR
    A[map_groups.json] --> B[mapjson groups]
    C[layouts.json] --> D[mapjson layouts]
    E[Chaque map.json] --> F[mapjson map]
    B --> G[groups.inc]
    B --> H[headers.inc/connections.inc]
    D --> I[layouts.inc/layouts_table.inc]
    F --> J[header.inc par carte]
    F --> K[connections.inc par carte]
    G --> L[data/maps.s]
    H --> L
    I --> L
    J --> L
    K --> L
    L --> M[PREPROC/CPP/assembleur]
    M --> N[maps.o .rodata]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture complète du fichier, vérification de sa règle de compilation et lecture des cinq flux générateurs directement inclus. La faiblesse connue de dépendance implicite de `layouts.json` appartient à `map_data_rules.mk:30-31` et a déjà été audité dans [map_data_rules.mk.md](../build-et-outils/map_data_rules.mk.md); elle ne provient pas d’une erreur interne de `data/maps.s`.

## 5. Oublis & parties incomplètes
- Rien à signaler dans `data/maps.s` lui-même. Les fichiers `*.inc` inclus sont en grande partie générés à partir des JSON et portent explicitement la mention « DO NOT MODIFY ».

## 6. Code bizarre / à revoir
- `data/maps.s` est volontairement une façade d’assembly très mince : les huit lignes d’includes/constants (`data/maps.s:1-9`) puis les cinq agrégations (`data/maps.s:12-18`) sont normales pour séparer les données JSON du format `.rodata` attendu par le moteur.
