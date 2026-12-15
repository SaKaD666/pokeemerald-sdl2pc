# `gba_constants.inc`

## 1. Carte d'identité
- **Fichiers :** `constants/gba_constants.inc`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (le fichier est identique au point de base `537dee8`; l'historique `pret` ajoute les gardes d'inclusion dans `4439253f`.)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les constantes assembleur décrivant les modes du processeur ARM7TDMI, les régions mémoire GBA, les interruptions, la géométrie d'affichage, les offsets et adresses des registres matériels, ainsi que les champs DMA, OAM et blend. Les sources assembleur peuvent ainsi exprimer ces adresses et bits symboliquement plutôt qu'avec des valeurs immédiates dispersées.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fichier de directives GNU Assembler, sans code exécuté à lui seul. Il est inclus directement par `constants/constants.inc`, `src/crt0.s` et `src/m4a_1.s`; les autres sources assembleur l'obtiennent via l'agrégateur `constants/constants.inc`.
- **Structures & état global :** Aucun stockage ni état d'exécution. Les `.set` définissent des symboles d'assemblage; les gardes `GUARD_CONSTANTS_GBA_CONSTANTS_INC` évitent la redéfinition en cas d'inclusions répétées.
- **Fonctions clés :** Aucun symbole fonctionnel. `PSR_*` décrit les modes/flags ARM; `EWRAM_START`/`IWRAM_START`, `PLTT`, `VRAM` et `OAM` donnent les adresses de mémoire vidéo et de travail; `INTR_FLAG_*` et `OFFSET_REG_*` définissent les bits d'interruption et offsets des registres; `REG_*` calcule les adresses depuis `REG_BASE`; les familles `DMA_*`, `OAM_*` et `BLDCNT_*` décrivent les champs de contrôle correspondants.
- **Interactions avec le reste du dépôt :** `src/crt0.s` emploie notamment les offsets d'interruption et `INTR_FLAG_VBLANK`; `src/m4a_1.s` se sert de `VCOUNT_VBLANK` et `TOTAL_SCANLINES`; `src/libgcnmultiboot.s` emploie plusieurs offsets série/joybus/interruption. Les adresses de registres sont cohérentes avec leurs équivalents C `REG_OFFSET_*` dans [io_reg.h](../couche-sdl2/io_reg.h.md); le flux de démarrage assembleur est décrit dans [crt0.s](crt0.s.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et recoupement des offsets avec `include/gba/io_reg.h`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.