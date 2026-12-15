# `agb_flash_le.c`

## 1. Carte d'identité
- **Fichier :** `src/agb_flash_le.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit le descripteur matériel `LE26FV10N1TS` pour la puce Flash Sanyo 1 Mbit (128 Ko, ID `0x1362`) sur GBA.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Référencé dans `sSetupInfos[]` de [agb_flash_1m.c](agb_flash_1m.c.md) lors de `IdentifyFlash()`. Sur PC/SDL2, ce pilote n'est pas sélectionné (`DUMMY_SAVE` est utilisé à la place).
- **Structures & état global :**
  - `leMaxTime[]` (`src/agb_flash_le.c:5-11`) : table de timeouts pour les timers matériels GBA.
  - `LE26FV10N1TS` (`src/agb_flash_le.c:13-32`) : `struct FlashSetupInfo` réutilisant les fonctions `ProgramFlashByte_MX`, `ProgramFlashSector_MX`, `EraseFlashChip_MX`, `EraseFlashSector_MX` (`agb_flash_mx.c`) et `WaitForFlashWrite_Common` ([agb_flash_1m.c](agb_flash_1m.c.md)).
- **Interactions avec le reste du dépôt :**
  - Référencé par [agb_flash_1m.c](agb_flash_1m.c.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler (pilote matériel GBA inactif sur PC/SDL2).

## 6. Code bizarre / à revoir
Rien à signaler.
