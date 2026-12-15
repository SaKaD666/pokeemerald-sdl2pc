# `librfu_sio32id.c`

## 1. Carte d'identité
- **Fichiers :** `src/librfu_sio32id.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret/pokeemerald` d'origine)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
`src/librfu_sio32id.c` implémente la détection matérielle de l'adaptateur sans-fil GBA (`AgbRFU_checkID`) via le protocole **Sio32ID** sur le port série 32 bits (`REG_SIODATA32`, `REG_SIOCNT`). Il échange la séquence d'identification `"NINTENDO"` (`Sio32ConnectionData`, `src/librfu_sio32id.c:20`) pour vérifier la présence du périphérique (`RFU_ID` = `0x00008001`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AgbRFU_checkID(u8 maxTries)` (`src/librfu_sio32id.c:23-57`) configure `gSTWIStatus->state = 10`, enregistre `Sio32IDIntr` comme callback ID, puis boucle jusqu'à `maxTries * 8` tentatives en appelant `Sio32IDMain()`.
- **Structures & état global :**
  - `gRfuSIO32Id` (`struct RfuSIO32Id`, `COMMON_DATA`, `src/librfu_sio32id.c:18`) : état de la machine Sio32ID (`MS_mode`, `state`, `count`, `send_id`, `recv_id`, `lastId`).
- **Fonctions clés :**
  - `AgbRFU_checkID` (`src/librfu_sio32id.c:23-57`) : lance la détection et attend un délai matériel via `REG_TMCNT_L`.
  - `Sio32IDInit` (`src/librfu_sio32id.c:59-69`) : réinitialise le port SIO en mode 32 bits.
  - `Sio32IDMain` (`src/librfu_sio32id.c:71-120`) : machine à états de détection.
  - `Sio32IDIntr` (`src/librfu_sio32id.c:122-171`) : handler d'interruption série.

## 4. Défauts, bugs & risques techniques
- **Boucle d'attente active matérielle (blocage infini sur PC) :** `AgbRFU_checkID` (`src/librfu_sio32id.c:46-47`) attend `while (regTMCNTL[0] < 32);` sur le timer matériel GBA. Sans incrémentation matérielle de `REG_TMCNT_L` sur PC/SDL2, tout appel avec `REG_IME != 0` bloque indéfiniment.
- **Dépassement de `u8` et variable `id` potentiellement non initialisée :** dans `AgbRFU_checkID` (`src/librfu_sio32id.c:27,37-38,56`), `maxTries *= 8` déborde si `maxTries >= 32` ; si `maxTries == 0`, la boucle `while (--maxTries != 0xFF)` ne s'exécute pas et `return id;` retourne une variable non initialisée.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Cast strict-aliasing sur registre :** `Sio32IDMain` (`src/librfu_sio32id.c:82`) utilise `*(vu8 *)&REG_SIOCNT |= SIO_ENABLE;`.
