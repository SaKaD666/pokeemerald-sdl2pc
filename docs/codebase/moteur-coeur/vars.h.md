# `vars.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/vars.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (remplacement de `VAR_UNUSED_0x404E` par `VAR_CURRENT_SEASON` à `0x404E` pour les palettes saisonnières)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit l'ensemble des identifiants de variables 16 bits (`u16`) utilisées par les scripts d'événements, les déclencheurs de carte, les sprites dynamiques et l'état du scénario.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fichier de constantes pur (`#define`), inclus par `event_data.c`, `global.h` (via `VARS_COUNT` pour dimensionner `SaveBlock1::vars`), les scripts et l'overworld.
- **Structures & état global :**
  - `TEMP_VARS_START` (`0x4000`) à `TEMP_VARS_END` (`0x400F`) : 16 variables temporaires remises à zéro à chaque chargement de carte.
  - `VAR_OBJ_GFX_ID_0`..`F` (`0x4010`..`0x401F`) : sprites dynamiques des PNJ/objets.
  - Variables persistantes (`0x4020` à `VARS_END` = `0x40FF`, soit `VARS_COUNT = 256` entrées `u16` dans `gSaveBlock1Ptr->vars`), incluant `VAR_CURRENT_SEASON` (`0x404E`) ajouté par le fork.
  - `SPECIAL_VARS_START` (`0x8000`) à `SPECIAL_VARS_END` (`0x8015`) : variables spéciales en RAM (`gSpecialVar_0x8000`..`VAR_RESULT`, `VAR_FACING`, `VAR_LAST_TALKED`, etc.), non sauvegardées.
- **Interactions avec le reste du dépôt :** Utilisé par `event_data.c`, `scrcmd.c`, `overworld.c`, `day_night.c` (pour `VAR_CURRENT_SEASON`) et les scripts `.inc`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
