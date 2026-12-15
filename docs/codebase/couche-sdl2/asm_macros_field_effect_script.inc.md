# `asm/macros/field_effect_script.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/field_effect_script.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commits `4783c9583`, `270bc17ba` : conversion des pointeurs en `ptrvalue` pour le support dual 32/64 bits)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les 8 macros assembleur (`gas`) correspondant aux opcodes de `gFieldEffectScriptFuncs` pour les scripts d'effets visuels de l'overworld (`data/field_effect_scripts.s`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au moment de l'assemblage de `data/field_effect_scripts.s`.
- **Structures & état global :** Aucune donnée propre ; chaque macro émet un index d'opcode (1 octet, `0` à `7`) suivi de ses opérandes pointeurs.
- **Fonctions clés :** `field_eff_loadtiles`, `field_eff_loadfadedpal`, `field_eff_loadpal`, `field_eff_callnative`, `field_eff_end`, `field_eff_loadgfx_callnative`, `field_eff_loadtiles_callnative`, `field_eff_loadfadedpal_callnative` (`asm/macros/field_effect_script.inc:3-44`).
- **Interactions avec le reste du dépôt :** Dépend de [`asm/macros/bit_width.inc`](asm_macros_bit_width.inc.md) (`ptrvalue`). Consommé par `data/field_effect_scripts.s` et exécuté côté C par `src/field_effect.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
