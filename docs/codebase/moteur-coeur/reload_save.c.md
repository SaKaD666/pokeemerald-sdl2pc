# `reload_save.c`

## 1. Carte d'identité
- **Fichiers :** [`src/reload_save.c`](../../../src/reload_save.c), [`include/reload_save.h`](../../../include/reload_save.h)
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajouté dans le fork ; `InitHeap(NULL, 0)` adapté suite à la suppression de `gHeap`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Recharge proprement la partie depuis la dernière sauvegarde après une erreur de connexion Link (`src/link.c:1764`), en réinitialisant l'état graphique, les requêtes DMA3, les pointeurs de sauvegarde et le callback principal (`CB2_ContinueSavedGame`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé uniquement par `src/link.c:1764` via `ReloadSave()`.
- **Structures & état global :** Manipule `REG_IME`, `gMain.inBattle`, `gSaveFileStatus`, `gSaveBlock2Ptr->optionsSound`.
- **Fonctions clés :**
  - `ReloadSave(void)` : coupe `VBlankCallback`, vide DMA3 et buffers de tuiles, réinitialise `EWRAM`, restaure les pointeurs de sauvegarde (`SetSaveBlocksPointers(GetSaveBlocksPointersBaseOffset())`), recharge la sauvegarde (`LoadGameSave(SAVE_NORMAL)`), applique `Sav2_ClearSetDefault()` si vide/corrompue, puis bascule sur `CB2_ContinueSavedGame`.
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/link.c`.
  - Appelle [`main.c`](main.c.md), [`dma3_manager.c`](dma3_manager.c.md), [`bg.c`](bg.c.md), [`gpu_regs.c`](gpu_regs.c.md), [`load_save.c`](load_save.c.md), [`save.c`](save.c.md), [`malloc.c`](malloc.c.md).

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `REG_IME` (`src/reload_save.c:17-18, 25`) et `RegisterRamReset(RESET_EWRAM)` (`src/reload_save.c:23`) sont des reliquats GBA sans effet sur PC.

## 6. Code bizarre / à revoir
- `InitHeap(NULL, 0)` (`src/reload_save.c:34`) est un no-op sur PC (voir [`malloc.c`](malloc.c.md)).
