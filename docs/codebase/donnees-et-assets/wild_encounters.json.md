# `wild_encounters.json`

## 1. Carte d'identité
- **Fichiers :** `src/data/wild_encounters.json`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — la base `pret` est conservée et le fichier sert désormais de source génératrice dans le pipeline JSON du port/fork.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier est la source de vérité des rencontres sauvages du jeu. Il décrit les probabilités de slots, les cartes et variants Altera Cave, les trois sections de Rod pour la pêche, puis les listes de Pokémon/niveaux pour les rencontres de terre, eau, Rock Smash et pêche. Il alimente les tables C générées utilisées en overworld et dans la Pokédex.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `make` appelle `jsonproc` via `json_data_rules.mk:4-12` pour produire `src/data/wild_encounters.h` et `include/constants/wild_encounter.h`. Les fonctions de `src/wild_encounter.c` puis lisent les structures générées selon la carte courante.
- **Structures & état global :** trois groupes existent: `gWildMonHeaders` pour les cartes, `gBattlePyramidWildMonHeaders` pour les étages Battle Pyramid et `gBattlePikeWildMonHeaders` pour les salles Battle Pike. Chaque entrée de map porte des pointeurs vers des `WildPokemonInfo` optionnels.
- **Fonctions clés :** les champs `encounter_rates` définissent les poids cumulés des slots. Chaque objet `mons` fournit `min_level`, `max_level` et `species`; `encounter_rate` fixe la densité locale. Le groupe fishing utilise `groups` pour répartir les 10 slots entre Old Rod, Good Rod et Super Rod.
- **Interactions avec le reste du dépôt :** dépend de `src/data/wild_encounters.json.txt` pour la génération des structs/header et de `src/data/wild_encounters.constants.json.txt` pour les macros de probabilité. Consommé par `src/wild_encounter.c`, `src/pokedex_area_screen.c`, `src/match_call.c` et les tables générées.

```mermaid
flowchart LR
    A[src/data/wild_encounters.json] --> B[jsonproc]
    C[src/data/wild_encounters.json.txt] --> B
    D[src/data/wild_encounters.constants.json.txt] --> E[jsonproc]
    B --> F[src/data/wild_encounters.h]
    E --> G[include/constants/wild_encounter.h]
    F --> H[src/wild_encounter.c]
    G --> H
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après parsing intégral des 12 217 lignes et validation automatique des comptes de slots/niveaux.
- Les neuf variantes Altera Cave répètent la même clé `MAP_ALTERING_CAVE` (`src/data/wild_encounters.json:10765-11317`). Cette duplication est prévue: `GetCurrentMapWildMonHeaderId` sélectionne une variante avec `i += VarGet(VAR_ALTERING_CAVE_WILD_SET)` (`src/wild_encounter.c:305-327`).

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Faible — les données mélangent plusieurs profils dans un seul document, notamment 116 cartes normales uniques plus neuf entrées séquentielles Altera Cave, sept groupes Battle Pyramid et quatre groupes Battle Pike. Le format reste lisible mais impose une correspondance stricte avec les enums de map, indices de Frontière et comptes de slots.
