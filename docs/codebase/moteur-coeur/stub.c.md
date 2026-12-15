# `stub.c`

## 1. Carte d'identité
- **Fichiers :** `src/stub.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (fichier ajouté par le fork pour fournir des implémentations factices des symboles matériels GBA/GameCube/RFU/MultiBoot non portés)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
`src/stub.c` centralise les stubs (fonctions factices ou vides) nécessaires à l'édition de liens du portage natif PC/SDL2 lorsque les sous-systèmes matériels d'origine de la GBA ne sont pas implémentés :
- **Liaison série / sans-fil / Union Room** (`HandleLinkConnection`, `Task_InitUnionRoom`, `InitRFUAPI`, `rfu_initializeAPI`).
- **MultiBoot GBA et GameCube** (`MultiBoot`, `MultiBootInit`, `MultiBootMain`, `MultiBootStartProbe`, `MultiBootStartMaster`, `MultiBootCheckComplete`, `GameCubeMultiBoot_*`).
- **Système / BIOS / Flash** (`RegisterRamReset`, `IntrMain`, `VerifyFlashSector`, `VerifyFlashSectorNBytes`).

Les anciens stubs audio `m4a` (lignes 113-221) et la majorité des stubs `rfu_*` (lignes 24-110) ont été commentés au fil du portage (remplacés respectivement par la couche audio SDL2 et par les fichiers `librfu_*.c`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé directement par le moteur cœur (`src/main.c` pour `RegisterRamReset`, `HandleLinkConnection`, `IntrMain`), la sauvegarde Flash (`src/agb_flash.c` pour `VerifyFlashSector`), la liaison/RFU (`src/link.c`, `src/link_rfu_2.c` pour `InitRFUAPI`), l'Union Room (`src/union_room.c` pour `Task_InitUnionRoom`) et le programme Berry Fix (`src/berry_fix_program.c` pour `MultiBootInit`).
- **Macros internes :**
  - `STUB_FUNC(func)` (`src/stub.c:6`) : affiche `"function \"...\" is a stub"` sur `stdout` via `puts()`.
  - `STUB_FUNC_BLOCK(func, block)` (`src/stub.c:7`) : affiche le message puis exécute `block`.
  - `STUB_FUNC_QUIET(func)` (`src/stub.c:8`) : fonction vide silencieuse.
  - `STUB_FUNC_QUIET_BLOCK(func, block)` (`src/stub.c:9`) : exécute `block` silencieusement (utilisé pour retourner `0`).
- **État global :**
  - `u32 IntrMain[0x200] = {0};` (`src/stub.c:15`) : tableau factice remplaçant le vecteur d'interruption matériel GBA (`crt0.s`), copié dans `IntrMain_Buffer` par `src/main.c:314`.

## 4. Défauts, bugs & risques techniques
- **Comportement indéfini (fonctions `int` sans `return`) :** `MultiBoot` (`src/stub.c:13`), `MultiBootMain` (`src/stub.c:223`) et `MultiBootCheckComplete` (`src/stub.c:226`) sont déclarées avec un type de retour `int`, mais utilisent `STUB_FUNC(...)` qui ne contient aucune instruction `return`. Tout appelant lisant la valeur de retour déclenche un comportement indéfini en C.
- **Incompatibilité de signature / UB potentiel (`rfu_initializeAPI`) :** `include/librfu.h:487` déclare `u16 rfu_initializeAPI(u32 *APIBuffer, u16 buffByteSize, IntrFunc *sioIntrTable_p, bool8 copyInterruptToRam);`, alors que `src/stub.c:22` la définit comme `void rfu_initializeAPI()` (mauvais type de retour `void` au lieu de `u16`, et liste de paramètres vide).

## 5. Oublis & parties incomplètes
- **Fonctionnalités matérielles non portées :** `HandleLinkConnection` (`src/stub.c:11`) retourne systématiquement `0`, `Task_InitUnionRoom` (`src/stub.c:12`) est vide, `RegisterRamReset` (`src/stub.c:14`) ne réinitialise pas la mémoire, et les fonctions `GameCubeMultiBoot_*` (`src/stub.c:16-21`) ainsi que `MultiBoot*` (`src/stub.c:222-226`) sont des stubs.
- **Vérification Flash court-circuitée :** `VerifyFlashSectorNBytes` et `VerifyFlashSector` (`src/stub.c:111-112`) retournent toujours `0` (succès) sans vérifier les données écrites.

## 6. Code bizarre / à revoir
- **Gros blocs de code mort commenté :** Les lignes `src/stub.c:24-110` (stubs `rfu_*`) et `src/stub.c:113-221` (stubs audio `m4a` / `ply_*`) ainsi que la ligne `src/stub.c:227` (`//STUB_FUNC(IntrFunc IntrSIO32(void))`) sont commentées et pourraient être supprimées.
