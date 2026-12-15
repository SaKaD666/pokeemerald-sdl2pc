# `dma3.h`

## 1. Carte d'identité
- **Fichier :** `include/dma3.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajout du suivi de budget par frame, de l'annulation/préservation de transferts et de l'API `Dma3Transfer` pour le portage SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Interface publique du gestionnaire de transferts DMA3 (`src/dma3_manager.c`). Elle fournit les macros de copie/remplissage par blocs (`Dma3CopyLarge*`, `Dma3FillLarge*`), la file de requêtes DMA3 exécutées en VBlank, ainsi que les extensions du fork pour le suivi des transferts asynchrones (`struct Dma3Transfer`) et la gestion de la bande passante par frame.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par les modules graphiques et de chargement (`bg.c`, `window.c`, `sprite.c`, `main.c`, `dma3_manager.c`, etc.).
- **Structures & état global :**
  - `enum Dma3TransferState` (`include/dma3.h:61-68`) : états `DMA3_TRANSFER_IDLE`, `PENDING`, `COMPLETED`, `REJECTED`, `CANCELLED`.
  - `struct Dma3Transfer` (`include/dma3.h:70-73`) : ticket de suivi d'un transfert asynchrone.
- **Fonctions & macros clés :**
  - Macros `Dma3CopyLarge_` / `Dma3FillLarge_` (`include/dma3.h:7-47`) : découpent les transferts en blocs de `MAX_DMA_BLOCK_SIZE` (`0x1000`).
  - File standard : `ClearDma3Requests`, `ProcessDma3Requests`, `RequestDma3Copy`, `RequestDma3Fill`, `CheckForSpaceForDma3Request`.
  - Extensions fork : `BeginDma3Frame`, `ReserveDma3FrameBytes`, `HasPendingDma3Write`, `CancelPendingDma3Writes`, `PreserveDma3CopySources`, `RequestDma3TrackedCopy*`, `IsDma3RequestWriting`, `IsDma3TransferWriting`, `CancelDma3TrackedCopy`.
- **Interactions avec le reste du dépôt :**
  - Implémenté dans `src/dma3_manager.c` ([dma3_manager.c](dma3_manager.c.md)).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `include/dma3.h:20-21, 41` : les macros `Dma3CopyLarge_` et `Dma3FillLarge_` effectuent de l'arithmétique de pointeurs sur `const void *` et `void *` (extension GNU C, valide avec `-std=gnu11` dans `Makefile:295`, mais non standard en C strict).
