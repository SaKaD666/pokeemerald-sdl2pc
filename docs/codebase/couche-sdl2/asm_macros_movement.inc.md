# `asm/macros/movement.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/movement.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commit `23cc9d1c9` : ajout de `enter_pokeball` pour les Pokémon followers)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur (`gas`) pour chaque action de mouvement des entités de l'overworld (marche, course, saut, vélo acrobatique, émoticônes, etc.).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage via [`asm/macros.inc`](asm_macros.inc.md) (`asm/macros.inc:4`).
- **Structures & état global :** Aucune donnée propre ; chaque macro génère un octet unique (`.byte \value`).
- **Fonctions clés :**
  - `create_movement_action name:req, value:req` (`asm/macros/movement.inc:1-5`) : méta-macro générant une macro `\name` qui émet `.byte \value`.
  - Instanciations (`asm/macros/movement.inc:7-167`) : associe chaque nom d'action (`face_down`, `walk_up`, `step_end`, etc.) à sa constante `MOVEMENT_ACTION_*`, incluant `enter_pokeball` (`asm/macros/movement.inc:167`, ajout fork).
- **Interactions avec le reste du dépôt :** Utilisé dans les scripts d'événements (`data/event_scripts.s`, scripts de cartes) avec `applymovement`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
