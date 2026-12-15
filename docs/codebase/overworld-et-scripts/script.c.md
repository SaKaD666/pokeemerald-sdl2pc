# `script.c`

## 1. Carte d'identité
- **Fichiers :** `src/script.c`, `include/script.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout du contexte de carte d'objet (`hasObjectMap`, `objectMapGroup`, `objectMapNum`) utilisé pour résoudre les objets des cartes connectées; adaptation des données de contexte et de `ScriptReadPointer` à `uintptr_t`/aux pointeurs 64 bits; remplacement du `svc 2` ARM par une boucle `continue` dans le cas sentinelle `gNullScriptPtr`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Implémente l'interpréteur commun des scripts de terrain : il gère l'exécution des opcodes via une table de fonctions, les appels/retours et sauts, les scripts natifs, les données des enregistrements de scripts sauvegardés (RAM scripts) et le dispatch des scripts associés à l'en-tête de carte. Il fournit aussi l'API du contexte global utilisé par l'overworld et des contextes isolés employés notamment pour les scripts de Mystery Event.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `ScriptContext_Init` initialise le contexte global pendant les transitions de carte (`src/overworld.c:1687` et autres appels); `CB2_Overworld` appelle `ScriptContext_RunScript` à chaque frame via `OverworldBasic` (`src/overworld.c:1613`). `ProcessPlayerFieldInput` tente les scripts de frame par `TryRunOnFrameMapScript` (`src/field_control_avatar.c:160`). Les scripts de chargement, transition, reprise et retour terrain sont dispatchés pendant les chemins de chargement de carte (`src/fieldmap.c:142,151`; `src/overworld.c:946,963,1003,2334,2371`). Les opcodes de base sont implémentés dans `src/scrcmd.c`; le même interpréteur `RunScriptCommand` est également employé avec une table distincte par `src/mystery_event_script.c`.
- **Structures & état global :** `ScriptContext` (`include/script.h`) contient le pointeur d'instruction, un mode bytecode/natif/arrêté, une pile de 20 adresses de retour, les bornes de table de commandes et quatre mots `uintptr_t` de données. `src/script.c` conserve un contexte global, un contexte immédiat, un statut running/waiting/shutdown et l'état de verrouillage des contrôles. `RamScriptData` réserve 995 octets pour le script dans `gSaveBlock1Ptr->ramScript` (`include/global.h:679-693`).
- **Fonctions clés :**
  - `InitScriptContext`, `SetupBytecodeScript`, `SetupNativeScript`, `RunScriptCommand` initialisent et font avancer un contexte, en exécutant les fonctions de la table d'opcodes.
  - `ScriptJump`, `ScriptCall`, `ScriptReturn` gèrent les transferts de contrôle; `ScriptReadByte` (macro du header), `ScriptReadHalfword`, `ScriptReadWord`, `ScriptReadQuadWord` et `ScriptReadPointer` consomment les opérandes dans le flux.
  - `ScriptContext_SetupScript`, `ScriptContext_RunScript`, `ScriptContext_Stop` et `ScriptContext_Enable` gèrent le cycle de vie du contexte global et la suspension/réactivation à travers les commandes d'attente.
  - `MapHeaderGetScriptTable`, `MapHeaderCheckScriptTable` et les wrappers `RunOn*MapScript` parcourent et exécutent les tables de scripts de la carte.
  - `InitRamScript`, `GetRamScript`, `ValidateSavedRamScript` et `GetSavedRamScriptIfValid` stockent, associent à une carte/un objet et valident le script sauvegardé par checksum.
- **Interactions avec le reste du dépôt :** `src/overworld.c` pilote l'initialisation et l'exécution par frame; `src/fieldmap.c` lance des scripts de carte; `src/field_control_avatar.c` choisit les scripts d'interaction et applique `GetRamScript`; `src/scrcmd.c` fournit les commandes de terrain et la table `gScriptCmdTable` décrite par `data/script_cmd_table.inc`; `src/mystery_event_script.c` réutilise `ScriptContext` avec sa propre table. Les définitions de `ScriptContext` sont dans `include/script.h`, celles de `RamScriptData` et les macros de lecture/tailles de pointeurs dans `include/global.h`.

## 4. Défauts, bugs & risques techniques

- **Faible — `ScriptCall`** (`src/script.c:130-140,158-162`) : `ScriptPush` signale l'épuisement de la pile, mais `ScriptCall` ignore ce retour et bascule quand même vers la cible. Après 19 adresses empilées, un appel imbriqué supplémentaire n'enregistre pas son adresse de retour; le `return` correspondant dépile alors une adresse plus ancienne ou termine le contexte.
- **Faible — `RunScriptCommand`** (`src/script.c:112-119`) : l'octet d'opcode sert à indexer `ctx->cmdTable` avant la comparaison à `cmdTableEnd`. Un bytecode corrompu ou invalide avec un opcode hors de la table effectue donc une indexation hors limites avant que le garde ne puisse arrêter l'exécution.

## 5. Oublis & parties incomplètes

Rien à signaler après vérification des fonctions de ce fichier.

## 6. Code bizarre / à revoir

- **Faible — `RunScriptCommand`** (`src/script.c:100-110`; définition de `gNullScriptPtr` dans `src/scrcmd.c:76`) : le test du pointeur sentinelle suit un retour immédiat lorsque `scriptPtr == NULL`, alors que `gNullScriptPtr` vaut `NULL`; sa boucle `continue` est donc inaccessible. Le fork l'a substituée à `svc 2` (HALT), mais ce chemin de halt ne peut plus être atteint.
