# `librfu_rfu.c`

## 1. Carte d'identité
- **Fichiers :** `src/librfu_rfu.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (portage 64 bits via `uintptr_t` à la ligne `1684`, suppression de chemins GBA inutilisés)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`src/librfu_rfu.c` implémente le cœur de la bibliothèque **AGB-RFU** (Adaptateur Sans-Fil GBA, 2232 lignes) :
- Gestion de l'état de liaison sans-fil (`gRfuLinkStatus`, `gRfuStatic`, `gRfuFixed`, `gRfuSlotStatusUNI`, `gRfuSlotStatusNI`).
- Construction et analyse des trames de niveau liaison (`rfu_constructSendLLFrame`, `rfu_STC_NI_constructLLSF`, `rfu_STC_UNI_constructLLSF`, `rfu_STC_PARENT_analyzeRecvPacket`, `rfu_STC_CHILD_analyzeRecvPacket`).
- Callbacks STWI (`rfu_CB_*`) pour la recherche d'enfants/parents, la connexion, la déconnexion et l'envoi/réception de données.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par la couche réseau sans-fil (`src/link_rfu_2.c`, `src/link_rfu_3.c`, `src/AgbRfu_LinkManager.c`) et par les callbacks STWI de `src/librfu_stwi.c`.
- **Structures & état global :**
  - `gRfuSlotStatusUNI[RFU_CHILD_MAX]`, `gRfuSlotStatusNI[RFU_CHILD_MAX]`, `gRfuLinkStatus`, `gRfuStatic`, `gRfuFixed` (`src/librfu_rfu.c:79-83`).
- **Adaptation 64 bits du fork :** `while ((uintptr_t)llf_p & 3)` (`src/librfu_rfu.c:1684`) utilise `uintptr_t` au lieu d'un cast `u32` pour vérifier l'alignement sur 4 octets.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Double déclaration identique :** `static void rfu_CB_pollConnectParent(u8 reqCommand, u16 reqResult);` est déclarée deux fois de suite (`src/librfu_rfu.c:49-50`).
