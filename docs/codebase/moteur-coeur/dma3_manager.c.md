# `dma3_manager.c`

## 1. Carte d'identité
- **Fichiers :** `src/dma3_manager.c`, `include/dma3.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (passage de `MAX_DMA_REQUESTS` à 128, budget VBlank `DMA3_VBLANK_BUDGET = 40 KiB`, suivi de transferts `struct Dma3Transfer`, `PreserveDma3CopySources()` avec copie `malloc`, `HasPendingDma3Write()` / `CancelPendingDma3Writes()`, et notification `NotifyBgDma3WriteQueued()`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
File d'attente circulaire des transferts DMA3 (copies et remplissages 16/32 bits) exécutés pendant le VBlank dans la limite d'un budget de 40 KiB par frame, avec suivi d'état (`Dma3Transfer`) et protection contre l'écrasement des buffers sources/destinations en attente.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `ClearDma3Requests()` (`src/dma3_manager.c:154`) est appelé au démarrage (`AgbMain`, `src/main.c:165`) et au reset (`PortableSoftReset`, `src/main.c:457`). Il annule les publications BG/field en attente et libère les `ownedSource`.
  - Les producteurs soumettent des requêtes via `RequestDma3Copy`, `RequestDma3Fill`, `RequestDma3TrackedCopy*`.
  - `ProcessDma3Requests()` (`src/dma3_manager.c:180`) est appelé à chaque VBlank par `VBlankIntr()` (`src/main.c:371`) et exécute les requêtes jusqu'à épuisement ou dépassement du budget `DMA3_VBLANK_BUDGET` (40 KiB).
- **Structures & état global :**
  - `sDma3Requests[128]` (`src/dma3_manager.c:27`) : file circulaire de `struct Dma3Request`.
  - `sDma3RequestCursor`, `sDma3ManagerLocked`, `sDma3BytesTransferred`, `sWritingDma3Request`.
- **Fonctions clés :**
  - `ProcessDma3Requests` (`src/dma3_manager.c:180`) : dépile et exécute `Dma3CopyLarge*` / `Dma3FillLarge*`.
  - `QueueDma3Copy` (`src/dma3_manager.c:248`) / `RequestDma3Fill` (`src/dma3_manager.c:350`) : ajoute une requête et notifie `NotifyBgDma3WriteQueued()`.
  - `PreserveDma3CopySources` (`src/dma3_manager.c:128`) : duplique via `malloc` les sources pointant dans un buffer sur le point d'être libéré/réutilisé.
  - `CancelDma3TrackedCopy` (`src/dma3_manager.c:57`) / `CancelPendingDma3Writes` (`src/dma3_manager.c:103`) : annule les requêtes en attente.
- **Interactions avec le reste du dépôt :**
  - Piloté par [`main.c`](main.c.md) (`AgbMain`, `VBlankIntr`, `PortableSoftReset`).
  - Notifie `bg.c` (`ClearPendingBgTilemapPublications`, `NotifyBgDma3WriteQueued`) et `field_camera.c` (`CancelPendingFieldTilemapCopy`).

## 4. Défauts, bugs & risques techniques
- **Absence de vérification de bornes dans `CheckForSpaceForDma3Request` (`src/dma3_manager.c:386-406`) :** Si `index < -1` ou `index >= MAX_DMA_REQUESTS` (128), `sDma3Requests[index]` accède hors limites.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
