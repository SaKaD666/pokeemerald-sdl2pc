# `asm/macros.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commit `bd67e4006` : ajout de `.include "asm/macros/bit_width.inc"` pour le support dual 32/64 bits)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Point d'entrée central des macros assembleur (`gas`) utilisées par les scripts de données, les scripts d'événements, les animations de combat et les fichiers assembleur bas niveau.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage via `.include "asm/macros.inc"`.
- **Structures & état global :** Aucune donnée ni symbole propre ; le fichier se limite à 17 directives `.include`.
- **Fonctions clés :** Agrège les sous-fichiers de macros :
  - `asm/macros/asm.inc`, `asm/macros/bit_width.inc` (ajout fork : `space64`, `ptrvalue` conditionnés par `VER_64BIT`), `asm/macros/function.inc`
  - `asm/macros/movement.inc`, `asm/macros/map.inc`, `asm/macros/field_effect_script.inc`
  - `asm/macros/trainer_hill.inc`, `asm/macros/battle_tent.inc` et les 9 fichiers `asm/macros/battle_frontier/*.inc`
- **Interactions avec le reste du dépôt :** Inclus par 12 fichiers `.s` (`data/battle_ai_scripts.s`, `data/battle_anim_scripts.s`, `data/battle_scripts_1.s`, `data/battle_scripts_2.s`, `data/contest_ai_scripts.s`, `data/event_scripts.s`, `data/field_effect_scripts.s`, `data/map_events.s`, `data/maps.s`, `data/mystery_gift.s`, `src/libgcnmultiboot.s`, `src/m4a_1.s`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
