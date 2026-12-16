# `region_map_sections.constants.json.txt`

## 1. Carte d'identité
- **Fichiers :** `src/data/region_map/region_map_sections.constants.json.txt`, source JSON `src/data/region_map/region_map_sections.json`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ce template Inja a été ajouté pour générer `include/constants/region_map_sections.h` depuis le JSON lors de la migration des sections de carte.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce template génère l'enum `MAPSEC_*` utilisé comme identifiant canonique des sections de carte. Il fournit aussi `MAPSEC_NONE`, `MAPSEC_COUNT`, les constantes Met Location spéciales et les bornes Kanto.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** La règle `json_data_rules.mk:21-22` le fait traiter par `jsonproc` avec `region_map_sections.json` pour produire `include/constants/region_map_sections.h`.
- **Structures & état global :** Il boucle sur `map_sections`, émet chaque `map_section.id` dans un enum séquentiel, puis ajoute les sentinelles `MAPSEC_NONE` et `MAPSEC_COUNT`. Les IDs JSON sont donc la source de l'ordre numérique historique.
- **Fonctions clés :** `jsonproc` substitue `{{ map_section.id }}` et les blocs Inja; le fichier généré définit les valeurs utilisées par la grille, la table de noms et tous les consommateurs `MAPSEC_*`.
- **Interactions avec le reste du dépôt :** Dépend de `src/data/region_map/region_map_sections.json`; alimente `include/constants/region_map_sections.h`, `region_map_entries.h`, `region_map_layout.h` et les autres sources incluant les constantes de section.

```mermaid
flowchart LR
    A[region_map_sections.json] --> C[jsonproc]
    B[constants.template] --> C
    C --> D[include/constants/region_map_sections.h]
    D --> E[region_map_entries.h]
    D --> F[region_map_layout.h]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les 213 identifiants JSON correspondent tous aux 213 IDs générés attendus; les seules différences sont les sentinelles explicitement ajoutées `MAPSEC_NONE` et les trois constants Met Location hors enum.

## 5. Oublis & parties incomplètes
Rien à signaler. Le template conserve les noms et bornes Kanto nécessaires au fichier généré.

## 6. Code bizarre / à revoir
Rien à signaler. Comme les deux fichiers générés portent une directive de modification directe interdite, les corrections doivent passer par le JSON ou les templates associés.
