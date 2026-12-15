# `librfu.h`

## 1. Carte d'identité
- **Fichiers :** `include/librfu.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (mises à jour C23 et synchronisation des prototypes depuis `pret/pokeemerald`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
`include/librfu.h` est l'en-tête principal de la bibliothèque officielle **AGB-RFU** (Adaptateur Sans-Fil GBA, `LIBRFU_VERSION 1026`). Il définit :
- Les codes de commandes STWI (`ID_RESET_REQ`, `ID_DATA_TX_REQ`, `ID_SC_START_REQ`, etc.).
- Les constantes matérielles et de protocole (`RFU_ID`, `RFU_CHILD_MAX`, `RFU_API_BUFF_SIZE_RAM`/`ROM`, `TYPE_UNI`/`TYPE_NI`, etc.).
- Les structures d'état et de communication (`struct RfuStatus`, `struct RfuLinkStatus`, `struct RfuFixed`, `struct STWIStatus`, etc.).
- Les prototypes des fonctions `rfu_*` et `AgbRFU_checkID` implémentées dans `src/librfu_*.c`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/librfu_rfu.c`, `src/librfu_intr.c`, `src/librfu_sio32id.c`, `src/librfu_stwi.c`, ainsi que par la couche réseau/sans-fil (`src/link_rfu_2.c`, `src/link_rfu_3.c`, `src/union_room.c`, etc.).
- **Incohérence avec `src/stub.c` :** `include/librfu.h:487` déclare `u16 rfu_initializeAPI(u32 *APIBuffer, u16 buffByteSize, IntrFunc *sioIntrTable_p, bool8 copyInterruptToRam);`, alors que `src/stub.c:22` définit `void rfu_initializeAPI()`.

## 4. Défauts, bugs & risques techniques
- **Conflit de prototype avec `src/stub.c` :** `rfu_initializeAPI` (`include/librfu.h:487` vs `src/stub.c:22`) présente un type de retour différent (`u16` vs `void`).

## 5. Oublis & parties incomplètes
- **TODOs d'origine :** `include/librfu.h:9-13` mentionne la vérification des champs `volatile` et du nommage des champs.

## 6. Code bizarre / à revoir
Rien à signaler.
