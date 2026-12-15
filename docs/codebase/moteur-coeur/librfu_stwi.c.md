# `librfu_stwi.c`

## 1. Carte d'identité
- **Fichiers :** `src/librfu_stwi.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret/pokeemerald` d'origine)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
`src/librfu_stwi.c` implémente la couche de transport bas niveau **STWI** (Serial Transfer Wireless Interface) de la bibliothèque **AGB-RFU** :
- Initialisation des interruptions SIO/Timer et de `gSTWIStatus` (`STWI_init_all`, `STWI_init_timer`).
- Réinitialisation matérielle de l'adaptateur (`AgbRFU_SoftReset`).
- Enregistrement des callbacks (`STWI_set_Callback_M`, `STWI_set_Callback_S`, `STWI_set_Callback_ID`).
- Construction et envoi des commandes STWI (`STWI_send_*REQ`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `src/librfu_rfu.c` lors des opérations sans-fil.
- **Structures & état global :**
  - `gSTWIStatus` (`struct STWIStatus *`, `COMMON_DATA`, `src/librfu_stwi.c:11`) : pointeur global vers l'état STWI.

## 4. Défauts, bugs & risques techniques
- **Copie et exécution de code en RAM (incompatible PC/NX) :** `STWI_init_all` (`src/librfu_stwi.c:20-21`) copie la fonction `IntrSIO32` via `DmaCopy16` dans `interruptStruct->block1` et cast le buffer en `IntrFunc` lorsque `copyInterruptToRam == TRUE`. Sur PC (mémoire non exécutable / DEP / NX), appeler ce pointeur provoquerait un crash (`SIGSEGV`).
- **Boucles d'attente active matérielles (blocage infini sur PC) :**
  - `AgbRFU_SoftReset` (`src/librfu_stwi.c:69-70`) boucle sur `while (*timerL <= 0x11)`.
  - `STWI_poll_CommandEnd` (`src/librfu_stwi.c:139-140`) boucle sur `while (gSTWIStatus->sending == 1);`, en attendant une interruption série qui ne survient jamais sur PC/SDL2.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `src/librfu_stwi.c:43,63` : écritures dans `REG_RCNT` (`0x100`, `0x80A0`) commentées comme bits non documentés.
