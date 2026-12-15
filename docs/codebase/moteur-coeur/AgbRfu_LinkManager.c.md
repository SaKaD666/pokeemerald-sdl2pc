# `AgbRfu_LinkManager.c`

## 1. Carte d'identité
- **Fichiers :** `src/AgbRfu_LinkManager.c`, `include/AgbRfu_LinkManager.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine ; `include/AgbRfu_LinkManager.h` n'a reçu qu'une mise à jour de signatures amont)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gestionnaire de liaison sans fil GBA (Wireless Adapter / RFU — *Radio Frequency Unit*). Il encapsule la machine à états de bas niveau (`librfu`) pour gérer l'initialisation du module RFU, la recherche et la connexion parent/enfant (`MODE_P_C_SWITCH`), la récupération de lien perdu, le changement d'horloge maître/esclave AGB, et la remontée d'événements vers le jeu via `LMAN_callback` et `MSC_callback`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Initialisé par `rfu_LMAN_initializeManager` (`src/AgbRfu_LinkManager.c:68`) depuis `src/link_rfu_2.c:2652, 2662, 2670`.
  - Avancé à chaque frame par `rfu_LMAN_manager_entity(Random2())` (`src/link_rfu_2.c:2049`) et synchronisé en VBlank par `rfu_LMAN_syncVBlank` (`src/link_rfu_2.c:2580`).
- **Structures & état global :**
  - `LINK_MANAGER lman` (`src/AgbRfu_LinkManager.c:17`, défini dans `include/AgbRfu_LinkManager.h:150-181`) : état global du gestionnaire (`COMMON_DATA`), contenant les flags de connexion, timers VBlank (`VBL_TIMER`), paramètres d'initialisation (`INIT_PARAM *`) et les deux pointeurs de callback `LMAN_callback` et `MSC_callback`.
- **Fonctions clés :**
  - `rfu_LMAN_initializeManager` / `rfu_LMAN_endManager` (`src/AgbRfu_LinkManager.c:68-87`)
  - `rfu_LMAN_initializeRFU` (`src/AgbRfu_LinkManager.c:89-102`)
  - `rfu_LMAN_establishConnection`, `rfu_LMAN_CHILD_connectParent`, `rfu_LMAN_stopManager`
  - `rfu_LMAN_manager_entity`, `rfu_LMAN_syncVBlank`, `rfu_LMAN_REQ_sendData`
- **Interactions avec le reste du dépôt :**
  - Appelé principalement par `src/link_rfu_2.c` et `src/link.c:246`.
  - S'appuie sur `librfu` (`rfu_REQ_*`, `rfu_setMSCCallback`, `rfu_setREQCallback`).

## 4. Défauts, bugs & risques techniques
- **Bug 64 bits dans `rfu_LMAN_endManager` (`src/AgbRfu_LinkManager.c:85`) :**
  `CpuFill16(0, &lman, sizeof(struct linkManagerTag) - 8);`
  Cette soustraction de `8` octets suppose que les deux derniers champs de `struct linkManagerTag` (`LMAN_callback` et `MSC_callback`, `include/AgbRfu_LinkManager.h:179-180`) occupent `8` octets au total (pointeurs 32 bits sur GBA). Sur PC 64 bits (`VER_64BIT`), chaque pointeur de fonction fait `8` octets (soit `16` octets au total) : `CpuFill16` écrase donc `lman.LMAN_callback` avec `NULL` au lieu de le préserver. Il faudrait utiliser `offsetof(struct linkManagerTag, LMAN_callback)`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
