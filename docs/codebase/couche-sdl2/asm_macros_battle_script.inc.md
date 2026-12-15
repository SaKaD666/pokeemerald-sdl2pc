# `asm/macros/battle_script.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_script.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commit `270bc17ba` : conversion des `.quad` en `ptrvalue` ; commit `8050d599f` : ajout de `callnative` `0xf9` et `jumpifterrain` `0xfa`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Définit les macros assembleur (`gas`) correspondant aux opcodes du bytecode des scripts de combat (`data/battle_scripts_1.s`, `data/battle_scripts_2.s`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage des scripts de combat.
- **Structures & état global :** Aucune donnée propre ; chaque macro émet un opcode `B_SCR_OP_*` (1 octet) suivi de ses opérandes.
- **Fonctions clés :**
  - Commandes de combat : `attackcanceler`, `accuracycheck`, `damagecalc`, `typecalc`, `attackanimation`, `printstring`, `seteffectwithchance`, etc.
  - Ajouts du fork : `callnative` (`asm/macros/battle_script.inc:1442-1445`, opcode `0xf9`) et `jumpifterrain` (`asm/macros/battle_script.inc:1447-1451`, opcode `0xfa`).
- **Interactions avec le reste du dépôt :** Dépend de [`asm/macros/bit_width.inc`](asm_macros_bit_width.inc.md) (`ptrvalue`). Consommé par `data/battle_scripts_1.s` et `data/battle_scripts_2.s`, exécuté côté C par `src/battle_script_commands.c`.

## 4. Défauts, bugs & risques techniques
- **Troncature de pointeurs 64 bits dans `callnative` et `jumpifterrain` (`asm/macros/battle_script.inc:1444,1450`) :** Les macros `callnative` (`.4byte \func`) et `jumpifterrain` (`.4byte \jumpptr`) ajoutées par le commit `8050d599f` utilisent `.4byte` au lieu de `ptrvalue`. En build 64 bits (`VER_64BIT == 1`), un pointeur 64 bits est tronqué à 32 bits (ou provoque une erreur d'assemblage/linkage).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
