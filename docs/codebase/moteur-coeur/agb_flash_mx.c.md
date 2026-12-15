# `agb_flash_mx.c`

## 1. Carte d'identité
- **Fichier :** `src/agb_flash_mx.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (nettoyage mineur dans `a735b6e58`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Implémente le pilote matériel GBA pour les puces Flash Macronix 1 Mbit (`MX29L010`, ID `0x09C2`) et le descripteur de secours `DefaultFlash` (ID `0x0000`). Ses fonctions sont également réutilisées par [agb_flash_le.c](agb_flash_le.c.md).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Référencé dans `sSetupInfos[]` de [agb_flash_1m.c](agb_flash_1m.c.md) lors de `IdentifyFlash()`. Inactif sur PC/SDL2 (`DUMMY_SAVE` utilisé à la place).
- **Structures & état global :**
  - `MX29L010` (`src/agb_flash_mx.c:15-34`) et `DefaultFlash` (`src/agb_flash_mx.c:36-55`) : `struct FlashSetupInfo`.
  - `mxMaxTime[]` (`src/agb_flash_mx.c:7-13`) : table de timeouts pour les timers matériels GBA.
- **Fonctions clés :**
  - `EraseFlashChip_MX()`, `EraseFlashSector_MX(sectorNum)`, `ProgramFlashByte_MX(sectorNum, offset, data)`, `ProgramFlashSector_MX(sectorNum, src)` : séquences de commandes JEDEC (`0x5555`/`0x2AAA`) sur `FLASH_BASE` avec changement de banque (`SwitchFlashBank`) et attente via `WaitForFlashWrite`.
- **Interactions avec le reste du dépôt :**
  - Référencé par [agb_flash_1m.c](agb_flash_1m.c.md) et [agb_flash_le.c](agb_flash_le.c.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte (code matériel GBA inactif sur PC/SDL2).

## 5. Oublis & parties incomplètes
Rien à signaler (pilote matériel GBA inactif sur PC/SDL2).

## 6. Code bizarre / à revoir
- **`REG_BASE` (`src/agb_flash_mx.c:5`) :** Déclaration `extern unsigned char REG_BASE[0x400]` spécifique au portage GBA/registre `REG_WAITCNT`.
