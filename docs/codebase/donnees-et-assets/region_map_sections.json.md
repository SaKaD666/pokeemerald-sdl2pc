# `region_map_sections.json`

## 1. Carte d'identité
- **Fichiers :** `src/data/region_map/region_map_sections.json`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — le fichier a été introduit comme source de vérité de la génération des constantes et des entrées de carte; certains champs ont ensuite été supprimés au profit des valeurs par défaut explicites du template.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce JSON décrit les 213 `MAPSEC_*` connus du projet, leurs noms affichés et, pour les sections présentes sur la carte régionale, leur position/largeur/hauteur. Il sert à générer à la fois les constantes `MAPSEC_*` et `gRegionMapEntries`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le build passe ce fichier à `jsonproc` via `json_data_rules.mk:15-22` avec les templates `region_map_sections.json.txt` et `region_map_sections.constants.json.txt`. Les sorties sont `src/data/region_map/region_map_entries.h` et `include/constants/region_map_sections.h`.
- **Structures & état global :** Le document contient un tableau `map_sections`; chaque objet possède au minimum `id` et peut fournir `name`, `name_clone`, `x`, `y`, `width` et `height`. Les valeurs absentes sont complétées par les templates.
- **Fonctions clés :** Les templates utilisent `id` pour les IDs enum, `name` pour les chaînes, `name_clone` pour éviter les déclarations dupliquées, et les quatre champs géométriques pour la table régionale.
- **Interactions avec le reste du dépôt :** Produit les constantes consommées par la grille `region_map_layout.h` et la table `region_map_entries.h`; ces données alimentent ensuite `src/region_map.c` et `src/pokedex_area_screen.c`.

```mermaid
flowchart LR
    A[region_map_sections.json] --> B[region_map_sections.json.txt]
    A --> C[region_map_sections.constants.json.txt]
    B --> D[region_map_entries.h]
    C --> E[region_map_sections.h]
    D --> F[gRegionMapEntries]
    E --> G[MAPSEC constants]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. La source contient 213 IDs uniques, aucune géométrie explicite hors bornes 28×15, et tous les IDs JSON sont présents dans les sorties générées précédemment auditées.

## 5. Oublis & parties incomplètes
- Faible — `src/data/region_map/region_map_sections.json:675-690`, symboles `MAPSEC_DYNAMIC`/plusieurs sections Kanto/FRLG: un nombre important d'entrées n'ont que `id`/`name` et dépendent des défauts du template (`x=0`, `y=0`, `width=1`, `height=1`). Cela est explicite dans l'historique du fork, mais ne fournit pas de métadonnée locale lisible pour chaque entrée par lecture directe du JSON.
- `MAPSEC_DYNAMIC` possède un nom vide: `src/data/region_map/region_map_sections.json`. Il s'agit vraisemblablement d'une entrée sentinelle/dynamique, conformément au champ vide généré comme chaîne vide.

## 6. Code bizarre / à revoir
- Les objets omettent volontairement les coordonnées géométriques par défaut depuis le commit `44c306989`; `src/data/region_map/region_map_sections.json.txt:20-37` les recalcule au lieu de les stocker. C'est un format compact vérifié, mais maintient une dépendance implicite aux valeurs par défaut du template.
