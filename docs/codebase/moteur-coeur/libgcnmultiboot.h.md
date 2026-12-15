# `libgcnmultiboot.h`

## 1. Carte d'identité
- **Fichiers :** `include/libgcnmultiboot.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (header conservé/ajouté dans le fork pour l'intro ; l'historique antérieur ne montre qu'une correction de garde et un changement de permissions.)
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Déclare l'état et les fonctions du protocole GameCube MultiBoot par JOY Bus, qui permet à une GameCube d'envoyer une image exécutable à la GBA. Ce protocole est distinct du MultiBoot GBA déclaré dans `include/multiboot.h`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/intro.c:1212-1214` transmet les interruptions série à `GameCubeMultiBoot_HandleSerialInterrupt`. Lors de l'initialisation de l'écran de copyright, `SetUpCopyrightScreen()` enregistre ce callback puis appelle `GameCubeMultiBoot_Init`; ses appels à `GameCubeMultiBoot_Main()` suivent l'état du transfert, et `GameCubeMultiBoot_ExecuteProgram()` n'est appelé qu'à l'état prêt (`src/intro.c:1249-1274`).
- **Structures & état global :** `struct GcmbStruct` occupe 0x2C octets : un `u16` contenant les deux compteurs aux offsets 0 et 1, l'état volatile `gcmb_field_2` à l'offset 2, puis le remplissage couvrant les données privées manipulées par l'assembleur jusqu'à l'offset 0x2B. `src/intro.c:186` définit `gMultibootProgramStruct`, initialisé à zéro. Les types `u16` et `vu8` proviennent de `include/gba/types.h` via `global.h`, inclus avant ce header par `src/intro.c`.
- **Fonctions clés :** `GameCubeMultiBoot_Main` traite la progression et les données transférées; `GameCubeMultiBoot_Init` initialise la session JOY Bus; `GameCubeMultiBoot_HandleSerialInterrupt` sert de handler série; `GameCubeMultiBoot_ExecuteProgram` transfère le contrôle à l'image reçue; `GameCubeMultiBoot_Quit` désactive le mode JOY Bus. Elles sont implémentées dans `src/libgcnmultiboot.s` pour la cible GBA.
- **Interactions avec le reste du dépôt :** `src/intro.c` est le seul consommateur C du header. Pour les builds portables, `Makefile:380-389` exclut `C_ASM_OBJS` lorsque `PORTABLE=1`, et `src/stub.c:16-21` fournit des implémentations vides des symboles GameCube MultiBoot. La boucle SDL2 ne déclenche pas les callbacks série (`src/main.c:348-351, 411-418`). La fiche connexe [main.c](main.c.md) documente la simulation des interruptions.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Faible — Protocole absent en mode portable :** `Makefile:380-389` exclut l'implémentation `src/libgcnmultiboot.s` pour `PORTABLE=1`; les fonctions associées sont des stubs vides (`src/stub.c:16-21`). En outre, `SetSerialCallback()` ne reçoit pas de déclenchement série dans la boucle SDL2 (`src/main.c:348-351, 411-418`). Le transfert GameCube MultiBoot et l'exécution d'une image transférée ne fonctionnent donc pas sur PC/SDL2.

## 6. Code bizarre / à revoir
Rien à signaler.