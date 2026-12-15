# `flags.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/flags.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajout de `FLAG_TEMP_HIDE_FOLLOWER` à `TEMP_FLAGS_START + 0xE` et `FLAG_SAFE_FOLLOWER_MOVEMENT` à `SPECIAL_FLAGS_START + 0x5` pour le portage des Pokémon suiveurs)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit l'ensemble des identifiants de drapeaux booléens (flags) utilisés par les scripts d'événements, la visibilité des PNJ/objets, la progression du scénario, les dresseurs vaincus, les rematches, les drapeaux quotidiens et les drapeaux spéciaux en RAM.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fichier de constantes pur (`#define`), inclus par `event_data.c`, les scripts, l'overworld et `global.h` (via `FLAGS_COUNT` pour dimensionner `SaveBlock1::flags`).
- **Structures & état global :**
  - `TEMP_FLAGS_START` (`0x0`) à `TEMP_FLAGS_END` (`0x1F`) : drapeaux temporaires réinitialisés à chaque chargement de carte (dont `FLAG_TEMP_HIDE_FOLLOWER` à `0xE` ajouté par le fork).
  - Drapeaux persistants (`0x20` à `DAILY_FLAGS_END`, incluant `TRAINER_FLAGS_START`, `REMATCH_FLAGS_START`, `SYS_FLAGS`, `DAILY_FLAGS_START`) : stockés dans `gSaveBlock1Ptr->flags` (`FLAGS_COUNT = DAILY_FLAGS_END + 1`).
  - `SPECIAL_FLAGS_START` (`0x4000`) à `SPECIAL_FLAGS_END` (`0x407F`) : stockés en RAM (`sSpecialFlags` dans `event_data.c`), non sauvegardés (dont `FLAG_SAFE_FOLLOWER_MOVEMENT` à `0x4005` ajouté par le fork).
- **Interactions avec le reste du dépôt :** Dépend de `constants/opponents.h` et `constants/rematches.h`. Utilisé par `event_data.c`, `scrcmd.c`, `overworld.c`, `field_control_avatar.c` et l'ensemble des scripts `.inc`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Commentaire obsolète (`include/constants/flags.h:1651`) :** Le commentaire `// FLAG_SPECIAL_FLAG_0x4005 - 0x407F also exist and are unused` n'a pas été mis à jour après l'attribution de `0x4005` à `FLAG_SAFE_FOLLOWER_MOVEMENT` (`include/constants/flags.h:1650`).

## 6. Code bizarre / à revoir
Rien à signaler.
