# `flash_internal.h`

## 1. Carte d'identité
- **Fichier :** `include/gba/flash_internal.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (remplacement de l'adresse GBA `0xE000000` par `extern unsigned char FLASH_BASE[PORTABLE_FLASH_SIZE]`, et extension de `PORTABLE_FLASH_SECTOR_COUNT` à `36` secteurs soit 144 Kio pour supporter 1667 espèces et 2 secteurs pour `SaveBlock2`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Interface interne du pilote de sauvegarde Flash 1M GBA (`agb_flash*.c`), adaptée au portage PC/SDL2. Elle déclare le buffer RAM `FLASH_BASE` (émulant la mémoire Flash de la cartouche) ainsi que les structures `FlashSector`, `FlashType`, `FlashSetupInfo` et les pointeurs de fonctions de lecture/écriture/effacement utilisés par `save.c` et `load_save.c`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par les pilotes Flash (`src/agb_flash*.c`), le système de sauvegarde (`src/save.c`, `src/load_save.c`, `src/save_failed_screen.c`) et la couche plateforme (`src/platform/system.c`, `src/platform/sdl2.c`).
- **Structures & état global :**
  - `PORTABLE_FLASH_SECTOR_COUNT = 36`, `PORTABLE_FLASH_SIZE = 36 * 0x1000` (144 Kio, contre 32 secteurs / 128 Kio sur GBA).
  - `extern unsigned char FLASH_BASE[PORTABLE_FLASH_SIZE];` (`include/gba/flash_internal.h:6`), défini dans [`system.c`](system.c.md) (`src/platform/system.c:14`).
  - `FLASH_WRITE(addr, data)` écrit un octet `vu8` dans `FLASH_BASE + addr`.
  - Pointeurs de fonctions globaux (`ProgramFlashByte`, `ProgramFlashSector`, `EraseFlashChip`, `EraseFlashSector`, `WaitForFlashWrite`, `PollFlashStatus`) et descripteurs (`DUMMY_FLASH`, `MX29L010`, `LE26FV10N1TS`, `DefaultFlash`).
- **Fonctions clés :** Déclarations de `ReadFlash`, `SwitchFlashBank`, `ReadFlashId`, `StartFlashTimer`, `StopFlashTimer`, et variantes `*_MX` / `*_DUMMY`.
- **Interactions avec le reste du dépôt :**
  - **Définition de `FLASH_BASE` :** [`system.c`](system.c.md) (`src/platform/system.c:14`).
  - **Persistance disque :** [`sdl2.c`](sdl2.c.md) lit/écrit `FLASH_BASE` dans le fichier `.sav`.
  - **Moteur de sauvegarde :** `src/save.c`, `src/load_save.c`, `src/agb_flash*.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **`include/gba/flash_internal.h:27` (`TODO`) :** Commentaire d'origine `pret` (`// TODO: add support for anonymous unions/structs if possible`).

## 6. Code bizarre / à revoir
- **`include/gba/flash_internal.h` (permissions `100755`) :** Le fichier possède le bit exécutable inutilement.
