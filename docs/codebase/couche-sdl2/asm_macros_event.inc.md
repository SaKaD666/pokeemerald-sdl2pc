# `asm/macros/event.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/event.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commit `270bc17ba` : conversion des `.quad` en `ptrvalue` pour le support dual 32/64 bits ; commit `23cc9d1c9` : ajout de `callfunc` opcode `0xe3` pour les Pokémon followers)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit l'ensemble des macros assembleur (`gas`) correspondant aux opcodes du bytecode des scripts d'événements (`data/event_scripts.s` et scripts de cartes).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage des scripts d'événements.
- **Structures & état global :**
  - Inclut `data/script_cmd_table.inc` et `data/specials.inc` (`ALLOCATE_SCRIPT_CMD_TABLE = 0`, `ALLOCATE_SPECIAL_TABLE = 0`) pour récupérer les constantes `SCR_OP_*` et `SPECIAL_*`.
  - Suit `_last_implicit_waitstate` (`asm/macros/event.inc:7`).
- **Fonctions clés :**
  - Contrôle de flux : `nop`, `end`, `return`, `call`, `goto`, `goto_if`, `call_if`, `gotostd`, `callstd`, etc.
  - Mémoire & variables : `loadword`, `loadbyte`, `setptr`, `setvar`, `addvar`, `subvar`, `copyvar`, `setflag`, `clearflag`, etc.
  - Appels natifs : `callnative`, `callfunc` (`asm/macros/event.inc:1738-1741`, opcode `0xe3` + `ptrvalue \func`, ajout fork).
  - Interactions monde/UI : mouvements, dialogues, météo, combats, sons, écrans.
- **Interactions avec le reste du dépôt :** Dépend de [`asm/macros/bit_width.inc`](asm_macros_bit_width.inc.md) (`ptrvalue`). Consommé par `data/event_scripts.s` et exécuté côté C par `src/scrcmd.c` / `src/script.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte (aucun `.quad` ou `.4byte` résiduel).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
