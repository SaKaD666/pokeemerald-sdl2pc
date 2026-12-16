# `asm/macros/contest_ai_script.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/contest_ai_script.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commit `270bc17ba` : conversion des `.quad` en `ptrvalue` pour le support dual 32/64 bits)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Définit les macros assembleur (`gas`) correspondant aux opcodes du bytecode des scripts d'IA des concours Pokémon (`data/contest_ai_scripts.s`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage de `data/contest_ai_scripts.s`.
- **Structures & état global :** Aucune donnée propre ; chaque macro émet un opcode (1 octet) suivi de ses opérandes.
- **Fonctions clés :** Macros d'évaluation et de branchement IA de concours (`score`, `get_appeal_num`, `if_appeal_num_*`, `get_excitement`, `if_excitement_*`, etc.) utilisant `ptrvalue` pour les adresses de saut.
- **Interactions avec le reste du dépôt :** Dépend de [`asm/macros/bit_width.inc`](asm_macros_bit_width.inc.md) (`ptrvalue`). Consommé par `data/contest_ai_scripts.s` et exécuté côté C par `src/contest_ai.c`.

## 4. Défauts, bugs & risques techniques
- **Macro `if_most_jamming_move` avec pseudo-mnemonique invalide.** `asm/macros/contest_ai_script.inc:297-300` utilise `.4bye \destination` au lieu de `.4byte`/`ptrvalue`; cette macro est sans appel confirmé dans `data/contest_ai_scripts.s` mais reste inutilisable correctement si invoquée.
- **Macro `get_completed_combo` mal formée.** `asm/macros/contest_ai_script.inc:542-545` déclare uniquement l’argument `mon:req`, mais émet `ptrvalue \destination` sans argument `destination` ni définition locale. La macro est également sans appel confirmé.

## 5. Oublis & parties incomplètes
- Les deux macros précédentes sont définies mais aucune invocation n’est trouvée dans `data/contest_ai_scripts.s`, donc les défauts restent latents hors macro. `asm/macros/contest_ai_script.inc:297-300,542-545`.

## 6. Code bizarre / à revoir
- Les opcodes 0x30 et 0x56 sont présents dans le dispatch C, mais leurs macros assembleur correspondantes sont défectueuses ou mal formées. `asm/macros/contest_ai_script.inc:297-300,542-545`, `src/contest_ai.c:203,241`.
