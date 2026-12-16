# `heal_locations.json.txt`

## 1. Carte d'identité
- **Fichiers :** `src/data/heal_locations.json.txt`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui/Modifié — ajouté avec la génération automatique des constantes et données heal-location; aucun comportement SDL2 propre n’est codé ici.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce template Inja génère `src/data/heal_locations.h`, la table runtime utilisée pour résoudre une coordonnée de soin à partir d’une map, puis récupérer sa map, ses coordonnées X/Y et les données optionnelles de respawn.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `json_data_rules.mk:24-28` reconstruit `src/data/heal_locations.h` avec `jsonproc` à partir du JSON et de ce template, puis le header est inclus par `src/heal_location.c:5`.
- **Structures & état global :** `sHealLocations[NUM_HEAL_LOCATIONS - 1]` contient des `struct HealLocation` définies dans `include/heal_location.h:3-9`; les deux tableaux statiques optionnels sont produits pour les respawns après évanouissement.
- **Fonctions clés :** chaque boucle émet `[heal_location.id - 1]`; les champs `.mapGroup`, `.mapNum`, `.x` et `.y` sont convertis via `MAP_GROUP`, `MAP_NUM` et les valeurs JSON.
- **Interactions avec le reste du dépôt :** fourni à `src/heal_location.c:7-36`, qui expose les getters aux routines overworld, scripts, battle/post-battle et région map.

```mermaid
flowchart LR
    A[heal_locations.json] --> B[heal_locations.json.txt]
    B --> C[jsonproc]
    C --> D[src/data/heal_locations.h]
    D --> E[src/heal_location.c]
    E --> F[GetHealLocation/GetHealLocationByMap]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Les deux tableaux optionnels `sWhiteoutRespawnHealCenterMapIdxs` et `sWhiteoutRespawnHealerNpcIds` sont générés, mais aucune référence ni consommateur n’est trouvé dans le dépôt: `src/data/heal_locations.json.txt:11-27`, sortie `src/data/heal_locations.h:141-146`.

## 6. Code bizarre / à revoir
- Les champs optionnels `respawn_map`/`respawn_npc` sont prévus par des boucles Inja, mais le JSON actuel ne contient aucun champ de ce type: `src/data/heal_locations.json:1-136`. Leur génération produit donc actuellement des tableaux vides conservés sans usage identifié.
