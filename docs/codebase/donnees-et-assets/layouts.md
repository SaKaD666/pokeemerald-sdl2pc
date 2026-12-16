# `data/layouts/`

## 1. Carte d'identité
- **Fichiers :** `data/layouts/layouts.json`, `data/layouts/layouts.inc`, `data/layouts/layouts_table.inc`, 882 fichiers `.bin` dans les sous-répertoires de `data/layouts/`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — les données sont issues du dépôt historique mais plusieurs layouts ont été ajoutés/réétiquetés; `layouts.json` contient notamment les ajouts Battle Frontier, îles événement, layouts « clean » et variantes du fork. L’historique vérifié confirme surtout des modifications de labellisation plutôt qu’une nouvelle implémentation SDL2.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce répertoire décrit les dimensions, les données de bordure et de blocs, ainsi que les paires de tilesets primaires/secondaires de toutes les cartes. `layouts.json` est la source éditable; `tools/mapjson/mapjson.cpp` génère `layouts.inc`, `layouts_table.inc` et `include/constants/layouts.h`. Ces structures sont finalement référencées par `gMapLayouts` et utilisées par le chargement de la grille overworld.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `map_data_rules.mk:36-37` appelle `mapjson layouts` dès que `layouts.json` change. `generate_layout_headers_text` produit les labels `_Border`, `_Blockdata` et `*_Layout` dans `layouts.inc`; `generate_layouts_table_text` produit `gMapLayouts`; `generate_layouts_constants_text` produit les IDs `LAYOUT_*` (`tools/mapjson/mapjson.cpp:590-648`).
- **Structures & état global :** chaque entrée JSON fournit `id`, `name`, `width`, `height`, `primary_tileset`, `secondary_tileset`, `border_filepath` et `blockdata_filepath`. La structure runtime est `struct MapLayout` dans `include/global.fieldmap.h:79-87` : deux dimensions 32 bits, pointeurs vers border/map, puis les deux structures de tileset.
- **Fonctions clés :** `process_layouts` orchestre la génération des trois sorties (`tools/mapjson/mapjson.cpp:670-678`). `generate_layout_headers_text` encode la structure finale et les blobs `.incbin` (`tools/mapjson/mapjson.cpp:590-623`). `generate_layouts_table_text` construit `gMapLayouts` dans l’ordre JSON (`tools/mapjson/mapjson.cpp:628-640`). `GetMapLayout` choisit la table native pour le chargement courant (`src/overworld.c:655-665`).
- **Interactions avec le reste du dépôt :** les `.bin` sont inclus dans `data/layouts/layouts.inc`, puis `data/maps.s:14-15` l’inclut dans la section `.rodata`. `GetMapLayout` fournit `gMapHeader.mapLayout` dans `src/overworld.c:659-665`; `InitMapLayoutData` vérifie les dimensions et copie chaque ligne depuis `mapLayout->map` dans `src/fieldmap.c:195-220`. Les fiches liées sont [maps.s.md](maps.s.md), [map_data_rules.mk.md](../build-et-outils/map_data_rules.mk.md) et [mapjson.cpp.md](../build-et-outils/mapjson.cpp.md).

```mermaid
flowchart LR
    A[layouts.json 441 entrées] --> B[mapjson layouts]
    B --> C[layouts.inc + .incbin]
    B --> D[layouts_table.inc + gMapLayouts]
    B --> E[include/constants/layouts.h]
    F[882 fichiers binaires] --> C
    C --> G[data/maps.s]
    D --> G
    G --> H[maps.o .rodata]
    H --> I[GetMapLayout]
    I --> J[InitMapGrid/InitBackupMapLayoutData]
```

## 4. Défauts, bugs & risques techniques
- **20 fichiers `map.bin` dépassent exactement de 2 octets leur taille théorique `width * height * 2`.** Validation de toutes les entrées JSON: `data/layouts/layouts.json:744-752` et autres entrées 1×1; le runtime copie seulement `width * height * 2` octets ligne par ligne (`src/fieldmap.c:211-220`), donc les deux octets supplémentaires ne sont pas lus par cette boucle normale. Pour `CaveOfOrigin_Unused_B4F_Lava`, le fichier fait 724 octets pour 19×19×2=722; l’excédent reste vraisemblablement un alignement/fin de fichier. Aucun débordement confirmé car `InitBackupMapLayoutData` borne la copie aux dimensions déclarées.
- Aucune entrée JSON ne pointe vers un fichier `.bin` absent: les 441 entrées ont été vérifiées, ainsi que leurs `border_filepath` et `blockdata_filepath`.

## 5. Oublis & parties incomplètes
- Plusieurs layouts sont explicitement nommés « unused » ou « Unused » dans `layouts.json`, notamment les salles Contest/Cave/coliseum. Cette convention représente des données présentes dans les fichiers historiques, pas une omission détectée: elles restent néanmoins dans la table `gMapLayouts` avec leurs IDs.
- Rien d’incomplet détecté dans les 441 entrées; 882 fichiers binaires sont couverts dans la validation automatisée du catalogue.

## 6. Code bizarre / à revoir
- Les fichiers générés portent des avertissements « DO NOT MODIFY »: `data/layouts/layouts.inc:1-3`, `data/layouts/layouts_table.inc:1-3`. Ils doivent être régénérés avec `mapjson`, ce qui est appliqué par `map_data_rules.mk:36-37`.
- Plusieurs layouts 1×1, comme `UnusedContestRoom1_Layout`, occupent un fichier `map.bin` de 4 octets pour une surface théorique de 2 octets (`data/layouts/layouts.json:745-752`). C’est cohérent avec l’alignement utilisé par la chaîne de génération, mais mérite une relecture si des outils externes convertissent ces `.bin` sans préserver les padding octets.
