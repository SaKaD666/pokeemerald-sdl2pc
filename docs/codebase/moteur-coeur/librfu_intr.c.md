# `librfu_intr.c`

## 1. Carte d'identité
- **Fichiers :** `src/librfu_intr.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (adaptations C23 pour `Callback_Dummy_M` et corrections de warnings O3/LTO)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
`src/librfu_intr.c` implémente le gestionnaire d'interruption série 32 bits (`IntrSIO32`) de la bibliothèque **AGB-RFU** (Adaptateur Sans-Fil GBA). Il gère la machine à états du protocole STWI au niveau matériel (`REG_SIODATA32`, `REG_SIOCNT`, timers `REG_TMCNT_L`/`H`) en mode maître (`sio32intr_clock_master`) et esclave (`sio32intr_clock_slave`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `IntrSIO32()` (`src/librfu_intr.c:18-32`) est prévu pour être appelé par l'interruption série GBA (`INTR_FLAG_SERIAL`). Sur PC/SDL2, les interruptions matérielles SIO ne sont pas émulées.
- **Structures & état global :** Manipule `gSTWIStatus` (`struct STWIStatus *`) et les registres matériels `REG_SIODATA32`, `REG_SIOCNT`, `REG_TMCNT_L`/`H`, `REG_IME`, `REG_IF`.
- **Fonctions clés :**
  - `IntrSIO32` (`src/librfu_intr.c:18-32`) : aiguille vers `Callback_Dummy_ID`, `sio32intr_clock_master` ou `sio32intr_clock_slave`.
  - `sio32intr_clock_master` (`src/librfu_intr.c:34-153`) : envoie les paquets `txPacket` et reçoit `rxPacket` en mode maître.
  - `sio32intr_clock_slave` (`src/librfu_intr.c:155-330`) : reçoit les requêtes et renvoie les acquittements en mode esclave.
  - `handshake_wait` (`src/librfu_intr.c:332-343`) : attente active sur `REG_SIOCNT & SIO_MULTI_SI`.

## 4. Défauts, bugs & risques techniques
- **Boucles d'attente active matérielles (risque de blocage infini sur PC) :** `handshake_wait` (`src/librfu_intr.c:334-341`) boucle tant que `(REG_SIOCNT & SIO_MULTI_SI) != (slot << SIO_MULTI_SI_SHIFT)` ou `gSTWIStatus->timerActive != 1`, et `sio32intr_clock_slave` (`src/librfu_intr.c:319,323`) boucle sur `REG_TM0CNT_L`. Sans matériel SIO/Timer GBA, tout appel à `IntrSIO32()` provoquerait un blocage infini.

## 5. Oublis & parties incomplètes
- **Callbacks factices vides :** `Callback_Dummy_M`, `Callback_Dummy_S` et `Callback_Dummy_ID` (`src/librfu_intr.c:398-412`) ont un corps vide et n'invoquent jamais les pointeurs de fonction passés en paramètre.

## 6. Code bizarre / à revoir
Rien à signaler.
