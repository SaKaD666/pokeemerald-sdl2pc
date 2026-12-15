# `scanline_effect.c`

## 1. Carte d'identité
- **Fichiers :** `src/scanline_effect.c`, `include/scanline_effect.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajout de `ScanlineEffect_SetWindow0HorizontalBuffers`, `ScanlineEffect_SetWindowHorizontalPairBuffers`, `ReleaseWindowHorizontalDma` et `CopyFirstWindowPair` pour le support des fenêtres horizontales sous SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère les effets visuels par ligne de balayage (scanline / HBlank DMA) : déformation ondulatoire des arrière-plans (`ScanlineEffect_InitWave`), fenêtres horizontales (`WIN0H`/`WIN1H`) et double buffering des registres vidéo par scanline.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `ScanlineEffect_SetParams()` ou `ScanlineEffect_SetWindow*Buffers()` configurent les buffers source, la destination (`dmaDest`) et le contrôle DMA.
  - `ScanlineEffect_InitHBlankDmaTransfer()` est appelé à chaque VBlank pour programmer le DMA0 en mode HBlank (`DmaSet(0, ...)`), appliquer la première ligne manuellement (`setFirstScanlineReg()`), et permuter le buffer actif (`srcBuffer ^= 1`).
  - `ScanlineEffect_InitWave()` lance la tâche `TaskFunc_UpdateWavePerFrame` qui met à jour `gScanlineEffectRegBuffers` chaque frame.
- **Structures & état global :**
  - `gScanlineEffectRegBuffers[2][0x3C0]` (`EWRAM_DATA ALIGNED(4)`, `src/scanline_effect.c:17`) : double buffer de registres par scanline (les indices `>= 320` servent aussi de table d'onde précalculée pour `GenerateWave`).
  - `gScanlineEffect` (`EWRAM_DATA`, `src/scanline_effect.c:19`) : état courant du contrôleur de scanline.
  - `sShouldStopWaveTask` (`EWRAM_DATA static`, `src/scanline_effect.c:20`).
- **Fonctions clés :**
  - `ScanlineEffect_Stop`, `ScanlineEffect_Clear`, `ScanlineEffect_SetParams`, `ScanlineEffect_InitHBlankDmaTransfer`.
  - `ScanlineEffect_SetWindow0HorizontalBuffers`, `ScanlineEffect_SetWindowHorizontalPairBuffers`, `ReleaseWindowHorizontalDma`.
  - `ScanlineEffect_InitWave`, `TaskFunc_UpdateWavePerFrame`, `GenerateWave`.
- **Interactions avec le reste du dépôt :**
  - Appelle `gpu_regs.c` (`GetGpuWindowHorizontalDmaDest`, `ResetGpuWindowHorizontalBounds`), `task.c` (`CreateTask`, `DestroyTask`), `trig.c` (`gSineTable`), et `DmaSet`/`DmaStop`.

## 4. Défauts, bugs & risques techniques
- **Division par zéro potentielle dans `ScanlineEffect_InitWave` (`src/scanline_effect.c:279`) :** `256 / frequency` provoque un `SIGFPE` sur PC si `frequency == 0`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Boucle dupliquée dans `TaskFunc_UpdateWavePerFrame` (`src/scanline_effect.c:218-223` vs `228-233`) :** La copie de `gScanlineEffectRegBuffers[0][offset]` vers le buffer actif est dupliquée dans les deux branches du `if (tFramesUntilMove != 0)`.
