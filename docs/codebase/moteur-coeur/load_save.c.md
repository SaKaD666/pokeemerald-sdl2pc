# `load_save.c`

## 1. Carte d'identité
- **Fichiers :** [`src/load_save.c`](../../../src/load_save.c), [`include/load_save.h`](../../../include/load_save.h)
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (BetterBag 8 poches dans `LoadedSaveData`, `LoadPlayerBag()`/`SavePlayerBag()`, gestion du follower dans `SaveObjectEvents()`/`LoadObjectEvents()`, `InitHeap(NULL, 0)`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère les structures de sauvegarde en RAM (`gSaveblock1`, `gSaveblock2`, `gPokemonStorage`) et leurs pointeurs actifs (`gSaveBlock1Ptr`, `gSaveBlock2Ptr`, `gPokemonStoragePtr`), l'anti-ASLR/déplacement périodique des blocs (`MoveSaveBlocks_ResetHeap`), le chiffrement XOR des données sensibles (argent, jetons, stats, sac, poudre baie) ainsi que la copie entre l'état actif en RAM et les blocs de sauvegarde (équipe, objets d'événements, sac).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Démarrage : `CheckForFlashMemory()` appelle `IdentifyFlash()` et initialise `gFlashMemoryPresent`.
  - Chargement / nouvelle partie : `SetSaveBlocksPointers()` positionne les pointeurs dans les structs `*ASLR`, puis `CopyPartyAndObjectsFromSave()` restaure équipe et PNJ.
  - Sauvegarde : `CopyPartyAndObjectsToSave()` appelé par [`save.c`](save.c.md) avant écriture Flash.
  - Changement de zone / reset heap : `MoveSaveBlocks_ResetHeap()` déplace les blocs et régénère `encryptionKey`.
- **Structures & état global :**
  - `gSaveblock2`, `gSaveblock1`, `gPokemonStorage` (`EWRAM_DATA`) encapsulés dans `*ASLR` avec marge `SAVEBLOCK_MOVE_RANGE` (128 octets).
  - `gSaveBlock2Ptr`, `gSaveBlock1Ptr`, `gPokemonStoragePtr`, `gFlashMemoryPresent` (`COMMON_DATA`).
  - `gLoadedSaveData` (`EWRAM_DATA`) : tampon des 8 poches du sac + courrier pendant les écrans/transitions.
- **Fonctions clés :**
  - `SetSaveBlocksPointers(u16 offset)` / `MoveSaveBlocks_ResetHeap()` : déplacent les blocs et mettent à jour les pointeurs du sac et des décorations.
  - `SaveObjectEvents()` / `LoadObjectEvents()` : sauvegardent `OBJ_EVENT_ID_FOLLOWER` comme inactif et le réactivent au chargement si `extra.asU16 != 0`.
  - `LoadPlayerBag()` / `SavePlayerBag()` : copient les 8 poches et réappliquent la clé de chiffrement.
  - `ApplyNewEncryptionKeyToHword()` / `ApplyNewEncryptionKeyToWord()`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`save.c`](save.c.md), [`main.c`](main.c.md), `overworld.c`, `new_game.c`, `item_menu.c`.
  - Appelle [`agb_flash.c`](agb_flash.c.md) (`IdentifyFlash`), [`malloc.c`](malloc.c.md) (`Alloc`, `Free`, `InitHeap`).

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- **Faible — Arithmétique sur `void *` (`src/load_save.c:81-83`) :** `SetSaveBlocksPointers()` effectue `(void *)(&gSaveblock2) + offset`, extension GNU C non standard ISO C.

## 5. Oublis & parties incomplètes
- Commentaires orphelins `// load player power-up items.` et `// save player power-up items.` (`src/load_save.c:268, 310`) laissés après la suppression de la poche PowerUp.

## 6. Code bizarre / à revoir
- `#define SAVEBLOCK_MOVE_RANGE 128` est défini à la fois dans `include/load_save.h:6` et `src/load_save.c:22`.
- `MoveSaveBlocks_ResetHeap()` (`src/load_save.c:134`) appelle `InitHeap(NULL, 0)` qui est un no-op sur PC (voir [`malloc.c`](malloc.c.md)).
