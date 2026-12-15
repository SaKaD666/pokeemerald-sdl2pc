# `include/constants/trainers.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/trainers.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (merges `pret` + permissions `40d09fdcf` ; contenu issu de `pret/pokeemerald`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Centralise les constantes liées aux dresseurs : IDs spéciaux (`TRAINER_PLAYER`, `TRAINER_FRONTIER_BRAIN`, `TRAINER_SECRET_BASE`, `TRAINER_LINK_OPPONENT`, `TRAINER_UNION_ROOM`), sprites front/back (`TRAINER_PIC_*`, `TRAINER_BACK_PIC_*`), classes de dresseurs (`FACILITY_CLASS_*`, `RS_FACILITY_CLASS_*`, `TRAINER_CLASS_*`), musiques de rencontre (`TRAINER_ENCOUNTER_MUSIC_*`) et drapeaux de format d'équipe (`F_TRAINER_FEMALE`, `F_TRAINER_PARTY_*`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par `src/battle_setup.c`, `src/battle_main.c`, `src/trainer_see.c`, `src/data/trainers.h` et les contrôleurs de combat.
- **Structures & état global :**
  - Inclut `constants/opponents.h` et `constants/battle_frontier_trainers.h` (`include/constants/trainers.h:4-5`).
  - IDs spéciaux (`include/constants/trainers.h:9-17`), sprites (`19-120`), classes (`122-353`), musiques de rencontre (`355-368`), drapeaux (`370-376`).
- **Interactions avec le reste du dépôt :** Sert de référence unique pour les données de dresseurs et l'initialisation des combats contre dresseurs.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
