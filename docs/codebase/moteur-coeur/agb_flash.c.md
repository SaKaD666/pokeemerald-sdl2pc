# `agb_flash.c`

## 1. Carte d'identité
- **Fichiers :** [`src/agb_flash.c`](../../../src/agb_flash.c), [`include/agb_flash.h`](../../../include/agb_flash.h)
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`ReadFlashId()` retourne `0xCCCC`, `ReadFlash()` délègue à `Platform_ReadFlash()`, `SetReadFlash1()` et `VerifyFlashSector_Core()` vidés/stubbés, `COMMON_DATA` sur les pointeurs de fonctions).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Couche d'abstraction matérielle de la mémoire Flash 1M (sauvegarde GBA). Elle expose les pointeurs de fonctions (`ProgramFlashSector`, `ProgramFlashByte`, `EraseFlashSector`, `EraseFlashChip`, etc.) initialisés par `IdentifyFlash()` (`src/agb_flash_1m.c`), ainsi que `ReadFlash()` et `ProgramFlashSectorAndVerify()` utilisés par [`save.c`](save.c.md) et `save_failed_screen.c`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Initialisation au démarrage via `IdentifyFlash()` (`src/load_save.c:53`), qui appelle `ReadFlashId()` (`0xCCCC`) et configure les pointeurs de fonctions.
  - Lecture : `ReadFlash()` -> `Platform_ReadFlash()` (`src/platform/sdl2.c`).
  - Écriture : `ProgramFlashSectorAndVerify()` tente jusqu'à 3 fois `ProgramFlashSector()` puis `VerifyFlashSector()`.
- **Structures & état global :**
  - Pointeurs de fonctions globaux (`COMMON_DATA`) : `PollFlashStatus`, `WaitForFlashWrite`, `ProgramFlashSector`, `ProgramFlashByte`, `EraseFlashChip`, `EraseFlashSector`, `gFlash`, `gFlashMaxTime`.
  - État timer GBA : `sTimerNum`, `sTimerCount`, `sTimerReg`, `sSavedIme`, `gFlashTimeoutFlag`.
- **Fonctions clés :**
  - `ReadFlashId()` : retourne `0xCCCC` en dur.
  - `ReadFlash()` : redirige vers `Platform_ReadFlash()`.
  - `ProgramFlashSectorAndVerify()` / `ProgramFlashSectorAndVerifyNBytes()` : boucle de 3 tentatives d'écriture + vérification.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`save.c`](save.c.md), `src/load_save.c`, `src/save_failed_screen.c`, `src/agb_flash_1m.c`, `src/agb_flash_mx.c`.
  - Appelle `Platform_ReadFlash()` (`src/platform/sdl2.c`).

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte (sur PC, `ReadFlash` passe par `Platform_ReadFlash` et les timers GBA ne sont pas utilisés par le backend SDL2).

## 5. Oublis & parties incomplètes
- **Stubs SDL2 :** `SetReadFlash1()` (`src/agb_flash.c:90-92`) est vide et `VerifyFlashSector_Core()` (`src/agb_flash.c:109-112`) retourne `0` sans vérifier les données.
- **Code GBA résiduel :** `StartFlashTimer()`, `StopFlashTimer()`, `SetFlashTimerIntr()` et `SwitchFlashBank()` (`src/agb_flash.c:24-30, 50-83`) manipulent encore les registres GBA (`REG_IME`, `REG_IE`, `REG_IF`, `REG_TMCNT_L`, `FLASH_WRITE`) ; `sTimerReg` reste `NULL` si `SetFlashTimerIntr()` n'est pas appelé.

## 6. Code bizarre / à revoir
- `ReadFlashId()` (`src/agb_flash.c:39-42`) retourne une constante magique `0xCCCC` sans commentaire explicatif.
- `VerifyFlashSector()` et `VerifyFlashSectorNBytes()` (`src/agb_flash.c:114-116`) sont déclarées localement dans le `.c` plutôt que dans un header.
