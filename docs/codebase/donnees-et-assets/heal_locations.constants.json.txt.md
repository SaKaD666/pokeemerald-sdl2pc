# `heal_locations.constants.json.txt`

## 1. Carte d'identité
- **Fichiers :** `src/data/heal_locations.constants.json.txt`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui/Modifié — ce template a été ajouté lors de la génération automatique des constantes de lieux de soin; aucun code d’exécution spécifique au port SDL2 n’y apparaît.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce template Inja génère `include/constants/heal_locations.h`. Il transforme les IDs JSON de `src/data/heal_locations.json` en une énumération C utilisée par les scripts, les sauvegardes et les routines de respawn/soin.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `json_data_rules.mk:31-32` déclare `include/constants/heal_locations.h` comme cible auto-générée depuis le JSON et ce template via `jsonproc`.
- **Structures & état global :** le template n’émet que `enum`; `HEAL_LOCATION_NONE` précède les 22 IDs JSON, puis `NUM_HEAL_LOCATIONS` termine la plage.
- **Fonctions clés :** la boucle Inja `for heal_location in heal_locations` émet chaque `heal_location.id`; aucune condition d’exécution n’est présente dans le template.
- **Interactions avec le reste du dépôt :** les constantes alimentent `src/heal_location.c`, les scripts et les appels de lieux de soin; le même JSON alimente aussi `src/data/heal_locations.h` via `heal_locations.json.txt`.

```mermaid
flowchart LR
    A[heal_locations.json] --> B[heal_locations.constants.json.txt]
    B --> C[jsonproc]
    C --> D[include/constants/heal_locations.h]
    D --> E[scripts/field_specials/heal_location.c]
    A --> F[heal_locations.json.txt]
    F --> C
    C --> G[src/data/heal_locations.h]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Le fichier doit être traité comme source de génération, pas comme sortie finale: `src/data/heal_locations.constants.json.txt:1-14`; l’en-tête généré contient explicitement `DO NOT MODIFY` dans `include/constants/heal_locations.h:1-6`. Une modification directe de l’en-tête serait écrasée par `jsonproc`.
