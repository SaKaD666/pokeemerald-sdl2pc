# `agb_flash_dummy.c`

## 1. Carte d'identité
- **Fichier :** `src/agb_flash_dummy.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajouté par le fork pour le portage PC/SDL2, nettoyé dans `a735b6e58`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Implémente le pilote Flash virtuel (`DUMMY_SAVE`) utilisé sur PC/SDL2 à la place d'une puce Flash GBA physique. Il simule les opérations de lecture/écriture/effacement de secteurs sur le buffer RAM `FLASH_BASE` (taille `PORTABLE_FLASH_SIZE`, `PORTABLE_FLASH_SECTOR_COUNT` secteurs de 4096 octets).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Sélectionné au démarrage par `IdentifyFlash()` dans [agb_flash_1m.c](agb_flash_1m.c.md) lorsque `ReadFlashId()` retourne l'ID `0xCCCC` (`{ 0xCC, 0xCC }`).
  - Ses callbacks sont ensuite appelés par `agb_flash.c` et `save.c` lors des sauvegardes.
- **Structures & état global :**
  - `DUMMY_SAVE` (`src/agb_flash_dummy.c:14-33`) : `struct FlashSetupInfo` pointant vers les 5 fonctions `*_DUMMY` et `dummyMaxTime`.
  - Opère directement sur `FLASH_BASE` et lit la géométrie depuis `gFlash->sector`.
- **Fonctions clés :**
  - `EraseFlashChip_DUMMY()` (`src/agb_flash_dummy.c:41-45`) : remplit `FLASH_BASE` avec `0xFF`.
  - `EraseFlashSector_DUMMY(sectorNum)` (`src/agb_flash_dummy.c:47-54`) : vérifie `sectorNum < gFlash->sector.count` puis remplit le secteur avec `0xFF`.
  - `ProgramFlashByte_DUMMY(sectorNum, offset, data)` (`src/agb_flash_dummy.c:56-63`) : vérifie les bornes secteur/offset et écrit un octet.
  - `ProgramFlashSector_DUMMY(sectorNum, src)` (`src/agb_flash_dummy.c:66-73`) : vérifie `sectorNum` et copie `gFlash->sector.size` octets depuis `src`.
  - `WaitForFlashWrite_DUMMY(...)` (`src/agb_flash_dummy.c:35-39`) : stub retournant `0` immédiatement.
- **Interactions avec le reste du dépôt :**
  - Référencé par [agb_flash_1m.c](agb_flash_1m.c.md) (`sSetupInfos[0]`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les bornes `sectorNum` et `offset` sont vérifiées avant chaque accès mémoire.

## 5. Oublis & parties incomplètes
- **`WaitForFlashWrite_DUMMY` (`src/agb_flash_dummy.c:35-39`) :** Stub volontaire retournant `0` (les écritures RAM sur PC étant instantanées).

## 6. Code bizarre / à revoir
- **`#include <stdio.h>` (`src/agb_flash_dummy.c:4`) :** Inclusion inutilisée.
