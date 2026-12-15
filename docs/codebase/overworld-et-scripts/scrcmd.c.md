# `scrcmd.c`

## 1. Carte d'identité
- **Fichiers :** `src/scrcmd.c`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout de `ScrCmd_callfunc` et de commandes natives utilisées par les followers; commandes d'objets adaptées pour les cartes connectées via `GetImplicitObjectMap`; l'historique retire le conditionnel `PORTABLE` de `ScrCmd_copyvar` et utilise partout `VarGet`, qui tolère les identifiants ne désignant pas une variable sauvegardée.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Fournit les fonctions C appelées par les opcodes de scripts du jeu. Les commandes y lisent leurs opérandes dans `ScriptContext.scriptPtr`, puis pilotent les systèmes du terrain : contrôles de flux, variables/flags, objets, mouvements, messages et menus, inventaire, météo, audio, warps, combats et état sauvegardé. Ce fichier est le pont entre le bytecode produit par les macros d'événements et les API du moteur; il n'exécute pas lui-même la boucle d'interprétation.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `RunScriptCommand` de `src/script.c` lit l'octet opcode puis appelle l'entrée correspondante de `gScriptCmdTable`, assemblée depuis `data/script_cmd_table.inc`. Les macros de `asm/macros/event.inc` émettent ces opcodes et leurs paramètres. Les scripts sont déclenchés par le contexte global de l'overworld, des scripts immédiats et des contextes spécialisés comme `src/mystery_event_script.c`. Une commande renvoie `FALSE` pour laisser l'interpréteur poursuivre, ou `TRUE` lorsqu'elle a installé une fonction native, suspendu le contexte ou déclenché une transition nécessitant de rendre la main.
- **Structures & état global :** Les handlers reçoivent `struct ScriptContext` (`include/script.h`) et avancent `ctx->scriptPtr` avec les fonctions `ScriptRead*`. Le fichier conserve `gRamScriptRetAddr` en EWRAM, l'offset de relocation `sAddressOffset`, les temporisateurs d'attente et les identifiants de mouvement/effet de terrain, ainsi que l'identifiant de fenêtre Braille. Les effets de bord sont principalement transmis aux états sauvegardés et systèmes globaux du moteur.
- **Fonctions clés :**
  - `ScrCmd_goto`, `ScrCmd_call`, `ScrCmd_return`, leurs variantes conditionnelles et standard, ainsi que les variantes `vgoto`/`vcall`, assurent les branchements du bytecode; les commandes `special`, `specialvar`, `callnative` et `callfunc` invoquent du code C.
  - `ScrCmd_setvar`, `ScrCmd_copyvar`, comparaisons, flags, `ScrCmd_random` et les handlers d'inventaire/manipulation Pokémon exposent les données du jeu aux scripts.
  - Les handlers `ScrCmd_warp*`, `ScrCmd_applymovement*`, `ScrCmd_addobject`/`removeobject`, `ScrCmd_lock*`, et ceux des effets de terrain traduisent les commandes en actions sur la carte.
  - Les commandes de dialogue, menus, argent/pièces, musique et attente (`ScrCmd_message`, `ScrCmd_multichoice`, `ScrCmd_wait*`, etc.) interagissent avec les systèmes UI/audio et mettent au besoin le script en attente.
  - `GetImplicitObjectMap` choisit la carte implicite des objets pour les scripts d'objets connectés; les commandes `*at` conservent une carte explicitement fournie par le bytecode.
- **Interactions avec le reste du dépôt :** `src/script.c` fournit l'interpréteur et les lecteurs d'opérandes; `data/script_cmd_table.inc` associe les opcodes aux fonctions de ce fichier; `asm/macros/event.inc` définit la forme binaire des commandes. Les handlers délèguent notamment à `src/overworld.c`, `src/event_data.c`, `src/field_control_avatar.c`, `src/event_object_movement.c` (mouvement des objets), `src/berry.c`, `src/battle_setup.c` et aux modules de menus, texte et audio. Les nouveaux appels `ScrCmd_callfunc` sont employés par `data/scripts/follower.inc`; `ScriptContext_SetupObjectScript` est appelé pour les interactions avec les objets de cartes connectées depuis `src/field_control_avatar.c` et `src/battle_setup.c`.

## 4. Défauts, bugs & risques techniques

- **Faible — `ScrCmd_random`** (`src/scrcmd.c:481-486`) : calcule `Random() % max` sans traiter `max == 0`, ce qui entraîne une division par zéro en C. L'opérande est libre dans la macro `random` (`asm/macros/event.inc:1213-1216`) et `VarGet` peut aussi lire une variable dont la valeur vaut zéro (`src/event_data.c:176-181`); un script mal paramétré ou une variable nulle déclenche donc le défaut.
- **Faible — `ScrCmd_gotostd`, `ScrCmd_callstd`, `ScrCmd_gotostd_if`, `ScrCmd_callstd_if`** (`src/scrcmd.c:237-280`) : calculent `&gStdScripts[index]` avant de vérifier l'index contre `gStdScripts_End`. Si un opcode fournit un index hors table, le calcul du pointeur sort des limites de l'objet avant le garde.

## 5. Oublis & parties incomplètes

- **Faible — commandes d'interface volontairement inactives en Emerald :** `ScrCmd_drawbox` ne fait qu'un retour sans dessiner la boîte (`src/scrcmd.c:1415-1423`); `ScrCmd_erasebox` et `ScrCmd_drawboxtext` consomment les opérandes puis ne réalisent aucune action (`src/scrcmd.c:1445-1464`); `ScrCmd_showelevmenu` est un no-op hérité des ascenseurs de Ruby/Sapphire, non présents dans Emerald (`src/scrcmd.c:2189-2195`). Ce sont des commandes non implémentées plutôt que des stubs du port SDL2.

## 6. Code bizarre / à revoir

- **Faible — `ScrCmd_setberrytree`** (`src/scrcmd.c:1961-1971`) : les branches `berry == 0` et `else` appellent exactement `PlantBerryTree(treeId, berry, growthStage, FALSE)`; la condition est redondante.
- **Faible — `ScrCmd_hidemoneybox`** (`src/scrcmd.c:1808-1814`; macro `hidemoneybox` dans `asm/macros/event.inc:1252-1256`) : le handler ne consomme pas les deux octets de coordonnées, mais la macro les émet à zéro. Comme l'opcode zéro est `SCR_OP_NOP`, ils sont interprétés comme deux no-op lors de la suite du script; ce padding évite le décalage, mais rend le format dépendant de cette valeur d'opcode.
