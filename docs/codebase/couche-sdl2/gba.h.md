# `gba.h`

## 1. Carte d'identité
- **Fichier :** `include/gba/gba.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (uniquement changement de permissions `100644` -> `100755` dans le commit `40d09fdcfdeb52d1dba68baaf544ef1013aeaa78` ; aucun changement de contenu par rapport à `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header parapluie (*umbrella header*) de la couche d'abstraction matérielle GBA (`include/gba/`). Il regroupe en un seul `#include "gba/gba.h"` les définitions de base de la Game Boy Advance : constantes et zones mémoire (`defines.h`), registres d'entrées/sorties (`io_reg.h`), types entiers et structures GBA (`types.h`), structures multiboot (`multiboot.h`), appels système BIOS (`syscall.h`), macros utilitaires/DMA (`macro.h`) et macros de debug (`isagbprint.h`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au prétraitement par `include/global.h` (qui est lui-même inclus dans la quasi-totalité des fichiers `.c` du moteur) ainsi que directement par les pilotes matériels bas niveau.
- **Structures & état global :** Ne définit ni variable, ni fonction, ni structure propre ; il expose transitivement l'ensemble de l'API `include/gba/*` via le garde d'inclusion `GUARD_GBA_GBA_H`.
- **Fonctions clés :** Aucune (fichier d'inclusion pur, 12 lignes).
- **Interactions avec le reste du dépôt :**
  - **Appelants directs :** `include/global.h`, `include/gba/m4a_internal.h`, `include/siirtc.h`, `src/agb_flash.c`, `src/agb_flash_1m.c`, `src/agb_flash_dummy.c`, `src/agb_flash_le.c`, `src/agb_flash_mx.c`, `src/libisagbprn.c`, `src/multiboot.c`, `src/siirtc.c`.
  - **Dépendances incluses :** `include/gba/defines.h`, `include/gba/io_reg.h`, `include/gba/types.h`, `include/gba/multiboot.h`, `include/gba/syscall.h`, `include/gba/macro.h`, `include/gba/isagbprint.h`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **`include/gba/gba.h` (permissions `100755`) :** Le fichier possède le bit exécutable (`0755`) hérité du commit `40d09fdcfdeb52d1dba68baaf544ef1013aeaa78` (*attempt to integrate m4a*), ce qui est inutile pour un header C.
