# `agb_flash_1m.c`

## 1. Carte d'identité
- **Fichier :** `src/agb_flash_1m.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (nettoyage mineur de 2 lignes dans `a735b6e58` : *Remove unused GBA code paths and Makefile rules*).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Point d'entrée de détection et d'initialisation de la mémoire Flash 1 Mbit (128 Ko) pour la sauvegarde. `IdentifyFlash()` interroge l'identifiant matériel de la puce Flash et branche les pointeurs de fonctions globaux (`ProgramFlashByte`, `ProgramFlashSector`, `EraseFlashChip`, `EraseFlashSector`, `WaitForFlashWrite`) vers le pilote correspondant (`DUMMY_SAVE`, `MX29L010`, `LE26FV10N1TS` ou `DefaultFlash`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `IdentifyFlash()` (`src/agb_flash_1m.c:15-51`) est appelée au démarrage lors de l'initialisation de la sauvegarde dans `src/load_save.c:53`.
  - `WaitForFlashWrite_Common()` (`src/agb_flash_1m.c:53-88`) est référencée dans les tables de `agb_flash_le.c` et `agb_flash_mx.c` comme callback `WaitForFlashWrite`.
- **Structures & état global :**
  - `sSetupInfos[]` (`src/agb_flash_1m.c:7-13`) : table ordonnée des configurations Flash supportées (`DUMMY_SAVE`, `MX29L010`, `LE26FV10N1TS`, `DefaultFlash`).
  - Met à jour les globales définies dans `gba/flash_internal.h` : `ProgramFlashByte`, `ProgramFlashSector`, `EraseFlashChip`, `EraseFlashSector`, `WaitForFlashWrite`, `gFlashMaxTime`, `gFlash`.
- **Fonctions clés :**
  - `IdentifyFlash()` : configure `REG_WAITCNT` (no-op sur PC), lit `ReadFlashId()`, parcourt `sSetupInfos[]` jusqu'à trouver un `flashId` correspondant ou atteindre une entrée avec `makerId == 0`, puis initialise les pointeurs de fonctions. Retourne `0` si identifié, `1` sinon.
  - `WaitForFlashWrite_Common(phase, addr, lastData)` : boucle d'attente active (`PollFlashStatus`) avec gestion du timeout matériel (`gFlashTimeoutFlag`) et du bit d'erreur `0x20` (commande reset `FLASH_WRITE(0x5555, 0xF0)`).
- **Interactions avec le reste du dépôt :**
  - Appelé par `load_save.c:53`.
  - Utilise `agb_flash_dummy.c`, `agb_flash_mx.c`, `agb_flash_le.c` et `agb_flash.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Sur PC/SDL2, `IdentifyFlash()` sélectionne `DUMMY_SAVE` ; `WaitForFlashWrite_Common` n'est pas exécuté en pratique.

## 5. Oublis & parties incomplètes
- **`REG_WAITCNT` (`src/agb_flash_1m.c:21`) :** Écriture dans le registre matériel GBA de waitstates SRAM, sans effet sur le portage PC/SDL2.

## 6. Code bizarre / à revoir
- **`AgbLibFlashVersion` (`src/agb_flash_1m.c:5`) :** Chaîne `static const char` (`"FLASH1M_V103"`) inutilisée dans le code, reliquat de la signature ROM GBA de `libagbflash`.
