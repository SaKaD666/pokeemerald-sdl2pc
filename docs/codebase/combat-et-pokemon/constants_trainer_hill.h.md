# `constants/trainer_hill.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/trainer_hill.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Inconnu — l'historique disponible ne montre pas de modification nette après la synchronisation; aucun changement fonctionnel visible entre les références actuelles et les commits consultés.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header centralise les constantes numériques du Trainer Hill: identifiants d'étages, modes de défi, liste des fonctions dispatchées depuis les scripts, textes de combat, nombre d'entraîeurs/planchers, listes de prix, statuts du défi et dimensions 16×21 des étages.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus indirectement/directement par `trainer_hill.c`, les macros de scripts `asm/macros/trainer_hill.inc`, les structures de données `src/data/battle_frontier/trainer_hill.h` et plusieurs champs de sauvegarde dans `global.h`.
- **Structures & état global :** aucune structure ou allocation ici. Les constantes bornent `sChallengeData[NUM_TRAINER_HILL_MODES]`, `sHillFunctions[...]`, les deux trainers par étage, quatre étages internationaux et les dimensions de génération de carte.
- **Fonctions clés :** aucune fonction; les macro-constantes servent de contrat de synchronisation entre scripts, données statiques, sauvegarde et code C.
- **Interactions avec le reste du dépôt :** utilisée notamment par [trainer_hill.c](trainer_hill.md), `ereader_helpers.c`, `event_object_movement.c`, `fieldmap.c` et `asm/macros/trainer_hill.inc`. Les modes sont stockés dans un champ `u16 mode:2`, cohérent avec quatre valeurs 0–3.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler: les plages 0–3 des modes, 0–17 des fonctions et 1–6 des étages sont représentées partout par des constantes nommées; aucune entrée dans les tableaux liés n'a été trouvée avec un ID hors plage.

## 6. Code bizarre / à revoir
- `include/constants/trainer_hill.h:22-39`, symboles `TRAINER_HILL_FUNC_*`: les IDs sont repris dans `sHillFunctions[]` à partir de macro-constantes, mais aucun `#define` de borne maximale ou tableau `ARRAY_COUNT` n'est fourni ici. Une nouvelle fonction peut donc être ajoutée dans le tableau sans modifier explicitement ce header.
