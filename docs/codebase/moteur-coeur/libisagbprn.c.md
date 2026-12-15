# `libisagbprn.c`

## 1. Carte d'identité
- **Fichiers :** `src/libisagbprn.c` (déclarations dans `include/gba/isagbprint.h`)
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (synchro upstream `pret` : ajout de `LOG_HANDLER_MGBA_PRINT`, `LOG_HANDLER_NOCASH_PRINT`, intégration de `mini_printf.h`, suppression de l'allocation heap dans `MgbaPrintf`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les backends de logging et d'assertions de debug (`DebugPrintf`, `DebugAssert`, `AGBPrintInit`, `MgbaOpen`) pour émulateurs GBA (AGBPrint/VBA, NO$GBA, mGBA) lorsque `NDEBUG` n'est pas défini.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Initialisé au démarrage dans `src/main.c:177, 179` (`MgbaOpen()` ou `AGBPrintInit()`).
  - Appelé via les macros `DebugPrintf`, `DebugPrintfLevel` et `DebugAssert` (`include/gba/isagbprint.h:33-47`), elles-mêmes sélectionnées par `LOG_HANDLER` (`include/config.h`).
  - Tout le corps du fichier est encapsulé dans `#ifndef NDEBUG` (`src/libisagbprn.c:34-257`).
- **Structures & état global :**
  - `struct AGBPrintStruct` (`src/libisagbprn.c:24-30`) mappée directement à l'adresse GBA `0x9FE20F8`.
  - Adresses matérielles/émulateur codées en dur : `0x9FE209D` (flush), `0x9FE2FFE` (protect), `0x4FFFA00..0x4FFFA14` (NO$GBA), `0x4FFF600..0x4FFF780` (mGBA).
- **Fonctions clés :**
  - Backend AGBPrint (`src/libisagbprn.c:40-172`) : `AGBPrintInit`, `AGBPutc`, `AGBPrint`, `AGBPrintf`, `AGBPrintFlush`, `AGBAssert`.
  - Backend NO$GBA (`src/libisagbprn.c:177-209`) : `NoCashGBAPrint`, `NoCashGBAPrintf`, `NoCashGBAAssert`.
  - Backend mGBA (`src/libisagbprn.c:216-255`) : `MgbaOpen`, `MgbaClose`, `MgbaPrintf`, `MgbaAssert`.
- **Interactions avec le reste du dépôt :** `src/main.c`, `src/mini_printf.c` (`mini_vsnprintf`), `include/gba/isagbprint.h`, `include/config.h`.

## 4. Défauts, bugs & risques techniques
- **Adresses mémoire GBA en dur et crash sur PC (`src/libisagbprn.c:8-22, 42-255`) :** Si compilé sans `NDEBUG` sur PC, toute fonction déréférence des adresses physiques GBA (`0x9FE20F8`, `0x4FFF780`, etc.), provoquant un `SIGSEGV` immédiat.
- **Troncature de pointeur 64 bits (`src/libisagbprn.c:179`) :** `*(volatile u32 *)NOCASHGBAPRINTADDR2 = (u32)pBuf;` tronque `pBuf` en `u32` sur architecture 64 bits.
- **Assembleur ARM/Thumb non portable (`src/libisagbprn.c:166, 203, 249`) :** `asm(".hword 0xEFFF");` dans `AGBAssert`, `NoCashGBAAssert` et `MgbaAssert` est invalide sur x86_64/ARM64.

## 5. Oublis & parties incomplètes
- **Absence de backend PC/SDL2 (`src/libisagbprn.c:34-257`) :** Aucun `#ifdef PORTABLE` redirigeant `DebugPrintf`/`DebugAssert` vers `printf`, `stderr` ou `SDL_Log` ; le logging debug dépend entièrement de `NDEBUG` pour ne pas planter sur PC.

## 6. Code bizarre / à revoir
- **Faute de frappe dans les logs (`src/libisagbprn.c:170, 207, 253`) :** `"WARING FILE=..."` au lieu de `"WARNING FILE=..."` (d'origine `pret`).
