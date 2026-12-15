# `asm/macros/contest_ai_script.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/contest_ai_script.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commit `270bc17ba` : conversion des `.quad` en `ptrvalue` pour le support dual 32/64 bits)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur (`gas`) correspondant aux opcodes du bytecode des scripts d'IA des concours Pokémon (`data/contest_ai_scripts.s`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage de `data/contest_ai_scripts.s`.
- **Structures & état global :** Aucune donnée propre ; chaque macro émet un opcode (1 octet) suivi de ses opérandes.
- **Fonctions clés :** Macros d'évaluation et de branchement IA de concours (`score`, `get_appeal_num`, `if_appeal_num_*`, `get_excitement`, `if_excitement_*`, etc.) utilisant `ptrvalue` pour les adresses de saut.
- **Interactions avec le reste du dépôt :** Dépend de [`asm/macros/bit_width.inc`](asm_macros_bit_width.inc.md) (`ptrvalue`). Consommé par `data/contest_ai_scripts.s` et exécuté côté C par `src/contest_ai.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte (aucun `.quad` ou `.4byte` résiduel).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
