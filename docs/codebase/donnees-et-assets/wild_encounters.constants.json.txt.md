# `wild_encounters.constants.json.txt`

## 1. Carte d'identité
- **Fichiers :** `src/data/wild_encounters.constants.json.txt`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — template de génération upstream intégré au pipeline JSON du dépôt/fork.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce template génère les seuils cumulatifs de probabilités d'encounter et les compteurs de slots utilisés par `src/wild_encounter.c`, `src/match_call.c` et les écrans liés aux rencontres locales.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `json_data_rules.mk:10-12` exécute `jsonproc` sur `src/data/wild_encounters.json` et ce template pour produire `include/constants/wild_encounter.h`.
- **Structures & état global :** aucune donnée runtime n'est définie; seules des macros préprocesseur sont produites. Chaque `*_SLOT_n` cumule les poids précédents; `*_TOTAL` est le maximum exclusif du tirage modulo.
- **Fonctions clés :** pour les champs sans sous-groupe, la boucle cumule directement les `encounter_rates`. Pour les champs avec `groups`, elle crée des noms comme `FISHING_MONS_GOOD_ROD`, génère les slots indexés et les totaux spécifiques, puis ajoute `NUM_*_ENCOUNTER_SLOTS` pour le nombre de slots.
- **Interactions avec le reste du dépôt :** source JSON `src/data/wild_encounters.json:4-38`; sortie `include/constants/wild_encounter.h`; consommé notamment par `src/wild_encounter.c:182-260` et `src/match_call.c:1704-1736`.

```mermaid
flowchart LR
    A[src/data/wild_encounters.json] --> B[jsonproc]
    C[constants template] --> B
    B --> D[ENCOUNTER_CHANCE_* macros]
    B --> E[NUM_*_ENCOUNTER_SLOTS macros]
    D --> F[wild_encounter.c / match_call.c]
    E --> F
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après reproduction complète avec `jsonproc`; le fichier généré correspond byte-à-byte au header actuellement suivi (`cmp = 0`).

## 5. Oublis & parties incomplètes
- Rien à signaler. Le seul nombre indépendant hors données JSON est `NUM_ALTERING_CAVE_TABLES 9`, placé directement dans le template.

## 6. Code bizarre / à revoir
- Faible — le template conserve plusieurs variables temporaires Inja (`field_name`, `previous_slot`, variables par type/groupe) dont la portée et l'effet peuvent être difficiles à lire (`src/data/wild_encounters.constants.json.txt:17-22`). Elles sont nécessaires aux sous-groupes de cannes, mais rendent les erreurs de génération silencieusement visibles seulement dans le header produit.
