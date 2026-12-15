# `include/constants/trainer_types.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/trainer_types.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (changement de permissions dans `40d09fdcf` ; contenu issu de `pret/pokeemerald`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les 4 types de comportement de dresseur sur la carte (`TRAINER_TYPE_NONE` = `0`, `TRAINER_TYPE_NORMAL` = `1`, `TRAINER_TYPE_SEE_ALL_DIRECTIONS` = `2`, `TRAINER_TYPE_BURIED` = `3`) utilisés dans `struct ObjectEvent` et lors de la détection de ligne de vue.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par `src/trainer_see.c`, `src/event_object_movement.c`, `src/field_control_avatar.c` et les données de cartes.
- **Structures & état global :** 4 `#define` (`include/constants/trainer_types.h:4-7`).
- **Interactions avec le reste du dépôt :** Détermine comment `CheckForTrainersWantingBattle` et le rendu des PNJ dresseurs traitent un `ObjectEvent`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
