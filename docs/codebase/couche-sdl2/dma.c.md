# `dma.c`

## 1. Carte d'identité
- **Fichiers :** `src/platform/dma.c`, `include/platform/dma.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — Ajouté par le fork (`pokeemerald-sdl2`), puis modifié pour ajouter `HasEnabledDma()`, l'invalidation des caches BG/OAM (`InvalidateDmaDestination`), un chemin rapide `memcpy` pour `DMA_SRC_INC` + `DMA_DEST_INC`/`DMA_DEST_RELOAD`, et la vérification `dmaNum < 0` dans `DmaSet()`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Émule les 4 canaux DMA de la GBA (`DMA0`–`DMA3`). Intercepte les appels `DmaSet()` du moteur de jeu, maintient l'état des transferts (`DMAList`, `DMASet`), exécute les transferts immédiats (`DMA_NOW`) ou périodiques (`DMA_HBLANK`, `DMA_VBLANK`), et invalide les caches de tilemaps BG et de ressources OAM lorsque la destination est modifiée.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `DmaSet()` (`src/platform/dma.c:144-167`) est appelé par les macros `DmaCopy*` / `DmaFill*` / `DmaStop` du jeu. Il enregistre le transfert dans `DMASet[dmaNum]`, `REG_DMA0CNT[dmaNum * 3]` et `DMAList[dmaNum]`, puis déclenche immédiatement `RunDMAs(DMA_NOW)`.
  - `RunDMAs(DMA_HBLANK)` est appelé par `RunDMAsAndVBlank()` (`src/platform/system.c:23`) et par le renderer Vulkan (`src/platform/vulkan_video.c:3214`).
  - `HasEnabledDma(DMA_HBLANK)` (`src/platform/dma.c:47-58`) est interrogé par `src/platform/vulkan_video.c:3190` pour éviter de lancer les transferts HBlank si aucun canal n'est actif.
- **Structures & état global :**
  - `DMAList[DMA_COUNT]` (`struct DMATransfer`, `DMA_COUNT = 4`) : état courant de chaque canal DMA (`src`, `dst`, `size`, `control`).
  - `DMASet[DMA_COUNT]` : copie initiale des paramètres pour recharger `dst` lors d'un `DMA_REPEAT` avec `DMA_DEST_RELOAD`.
- **Fonctions clés :**
  - `InvalidateDmaDestination()` (`src/platform/dma.c:23-45`) : calcule la plage mémoire cible (en tenant compte de `DMA_DEST_DEC` et `DMA_DEST_FIXED`) et appelle `InvalidateBgTilemapRamRange()`, `InvalidateBgTilemapVramRange()` et `InvalidateOamResourceHandles()`.
  - `RunDMAs(u32 type)` (`src/platform/dma.c:60-142`) : synchronise `DMA_ENABLE` avec `REG_DMA0CNT`, invalide la destination, exécute soit un `memcpy` rapide (`DMA_SRC_INC` vers `DMA_DEST_INC`/`DMA_DEST_RELOAD`), soit une boucle 16/32 bits gérant incrément/décrément/fixe, puis gère `DMA_REPEAT` ou désactive le canal.
  - `HasEnabledDma(u32 type)` (`src/platform/dma.c:47-58`) : vérifie si au moins un canal actif correspond au type de déclenchement.
  - `DmaSet()` (`src/platform/dma.c:144-167`) : configure un canal DMA et lance `RunDMAs(DMA_NOW)`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`system.c`](system.c.md) (`RunDMAsAndVBlank`), `src/platform/vulkan_video.c` (`HasEnabledDma`, `RunDMAs`), et tout le moteur via `DmaSet()`.
  - Appelle `InvalidateBgTilemapRamRange()`, `InvalidateBgTilemapVramRange()` (`src/bg.c`) et `InvalidateOamResourceHandles()` (`src/sprite.c`).

## 4. Défauts, bugs & risques techniques
- **`DMA_VBLANK` jamais exécuté (`include/platform/dma.h:10`) :** `DMA_VBLANK` est défini dans l'enum mais n'est jamais passé à `RunDMAs()` dans tout le dépôt (`system.c:23` appelle `RunDMAs(DMA_HBLANK)` à la place).
- **Taille `0` non traitée comme `0x4000` / `0x10000` (`src/platform/dma.c:81, 87`) :** Sur GBA, un compteur DMA à `0` signifie `0x4000` transferts (`0x10000` pour DMA3). Ici `dma->size == 0` n'exécute aucun transfert.
- **`memcpy` sur pointeur `volatile` sans garantie de non-chevauchement (`src/platform/dma.c:82`) :** Le chemin rapide `memcpy((void *)dma->dst, dma->src, bytes)` retire le qualificatif `volatile` de `dma->dst`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Commentaire `// TODO` obsolète (`src/platform/dma.c:106`) :** `else if (((dma->control) & DMA_DEST_MASK) == DMA_DEST_RELOAD) // TODO` alors que le rechargement `DMA_DEST_RELOAD` est bien implémenté aux lignes 131-134.
- **Format `%d` pour un `u32` (`src/platform/dma.c:148`, `DmaSet`) :** `fprintf(stderr, "... control=%d\n", ..., control)` affiche un `u32` en signé décimal.
