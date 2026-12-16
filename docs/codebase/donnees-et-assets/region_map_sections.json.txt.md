# `region_map_sections.json.txt`

## 1. Carte d'identité
- **Fichiers :** `src/data/region_map/region_map_sections.json.txt`, données `src/data/region_map/region_map_sections.json`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — template Inja ajouté avec les générateurs JSON pour produire les entrées de carte sans modification directe du header généré.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce template génère `src/data/region_map/region_map_entries.h`, qui fournit les noms et la géométrie utilisée par la carte régionale pour chaque `MAPSEC_*`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** La règle `json_data_rules.mk:15-16` lance `jsonproc` sur le JSON et ce template pour produire `region_map_entries.h`; `region_map.o` déclare ce fichier comme dépendance de génération.
- **Structures & état global :** Chaque objet `map_section` peut fournir `name`, `name_clone`, `x`, `y`, `width` et `height`. Le résultat est `const struct RegionMapLocation gRegionMapEntries[]`.
- **Fonctions clés :** Le premier passage normalise un `name` vide en remplaçant sa valeur par l'ID; le deuxième crée les variables `sMapName_*` et les variantes `_Clone`. Le troisième génère les entrées avec des défauts `x=0`, `y=0`, `width=1`, `height=1`, ou une chaîne de nom vide typée si aucun nom n'est fourni.
- **Interactions avec le reste du dépôt :** Dépend des callbacks Inja de `tools/jsonproc/jsonproc.cpp:44-115`, notamment `cleanString`, `setVar`, `isEmptyString` et `doNotModifyHeader`. Produit `gRegionMapEntries`, déclaré dans `include/region_map.h:118` et consommé par `src/region_map.c` et `src/pokedex_area_screen.c`.

```mermaid
flowchart LR
    A[region_map_sections.json] --> B[region_map_sections.json.txt]
    B --> C[jsonproc]
    C --> D[region_map_entries.h]
    D --> E[gRegionMapEntries]
    E --> F[region_map.c / pokedex_area_screen.c]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification. Une régénération locale avec `jsonproc` produit exactement le fichier `src/data/region_map/region_map_entries.h` actuel (`cmp=0`).

## 5. Oublis & parties incomplètes
Rien à signaler. Les champs absents sont traités avec des valeurs par défaut explicites depuis le commit 44c306989.

## 6. Code bizarre / à revoir
- Le callback `cleanString` remplace tous les caractères non alphanumériques par `_` et traite les caractères Unicode comme non alphanumériques selon sa boucle octet par octet: `tools/jsonproc/jsonproc.cpp:109-120`. Le fork utilise ce mécanisme pour générer des noms cohérents, mais des futurs noms internationaux pourraient obtenir plusieurs underscores involontaires.
