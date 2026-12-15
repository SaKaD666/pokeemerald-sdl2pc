# `gpu_regs.c`

## 1. Carte d'identité
- **Fichiers :** `src/gpu_regs.c`, `include/gpu_regs.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajout de la gestion des fenêtres horizontales >255 px pour la résolution SDL2 via `sGpuWindowHorizontalBounds` / `SetGpuWindowHorizontalRange` / `SetCenteredGbaWindow0`, et synchronisation vers `Gfx_SyncBgLayerFromCnt` lors de l'écriture de `BG0CNT..BG3CNT` dans `SetGpuReg`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gère le buffering et la synchronisation des registres matériels GPU/PPU (`DISPCNT`, `DISPSTAT`, `BGxCNT`, `WIN0H`/`WIN1H`, etc.) et des interruptions (`REG_IE`). Évite les écritures directes pendant le scanline actif en mettant les modifications en file d'attente jusqu'au VBlank (`CopyBufferedValuesToGpuRegs`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `InitGpuRegManager()` (`src/gpu_regs.c:84`) est appelé au démarrage par `AgbMain()` (`src/main.c:148`).
  - `SetGpuReg()` / `SetGpuRegBits()` / `ClearGpuRegBits()` écrivent dans `sGpuRegBuffer` ; si le PPU est en VBlank (`vcount >= DISPLAY_HEIGHT && vcount < DISPLAY_SCANLINE_COUNT - 2`) ou en `DISPCNT_FORCED_BLANK`, la valeur est copiée immédiatement vers `REG_BASE + regOffset`, sinon elle est ajoutée à `sGpuRegWaitingList`.
  - `CopyBufferedValuesToGpuRegs()` (`src/gpu_regs.c:119`) est appelé à chaque VBlank par `VBlankIntr()` (`src/main.c:370`) pour flusher `sGpuRegWaitingList`.
- **Structures & état global :**
  - `sGpuRegBuffer[0x60]` (`src/gpu_regs.c:14`) : buffer miroir des registres GPU (`ALIGNED(2)`).
  - `sGpuRegWaitingList[0x60]` (`src/gpu_regs.c:15`) : file des offsets en attente (`EMPTY_SLOT = 0xFF`).
  - `sGpuWindowHorizontalBounds[2]` / `sBufferedGpuWindowHorizontalBounds[2]` (`src/gpu_regs.c:22-27`) : bornes horizontales 32 bits (`left << 16 | right`) pour dépasser la limite GBA 8 bits (255 px) sur SDL2.
  - `sRegIE`, `sShouldSyncRegIE`, `sGpuRegBufferLocked`.
- **Fonctions clés :**
  - `SetGpuReg` (`src/gpu_regs.c:172`) : met à jour le buffer, planifie/applique l'écriture et synchronise `Gfx_SyncBgLayerFromCnt` pour `BG0CNT..BG3CNT`.
  - `SetGpuWindowHorizontalRange` (`src/gpu_regs.c:180`) : gère les fenêtres `WIN0H`/`WIN1H` au-delà de 255 px.
  - `SetCenteredGbaWindow0` (`src/gpu_regs.c:72`) : configure `WIN0` centré sur le viewport GBA (`GBA_VIEW_X`, `GBA_VIEW_Y`).
  - `EnableInterrupts` / `DisableInterrupts` (`src/gpu_regs.c:245, 253`) : met à jour `REG_IE` et les bits `DISPSTAT_VBLANK_INTR` / `DISPSTAT_HBLANK_INTR`.
- **Interactions avec le reste du dépôt :**
  - Initialisé et flushé par [`main.c`](main.c.md) (`AgbMain`, `VBlankIntr`).
  - Appelle `Gfx_SyncBgLayerFromCnt` ([`gfx.c`](../couche-sdl2/gfx.c.md)).

## 4. Défauts, bugs & risques techniques
- **Absence de vérification de bornes sur `regOffset` (`src/gpu_regs.c:210-231`) :** `GetGpuReg()`, `SetGpuRegBits()` et `ClearGpuRegBits()` indexent `sGpuRegBuffer[regOffset]` sans vérifier `regOffset < GPU_REG_BUF_SIZE` (`0x60`), contrairement à `SetGpuRegValue()` (`src/gpu_regs.c:158`).
- **Absence de vérification de bornes sur `window` (`src/gpu_regs.c:45-70`) :** `GetGpuWindowHorizontalDmaDest()`, `GetGpuWindowHorizontalBounds()`, `SetGpuWindowHorizontalBounds()` et `ResetGpuWindowHorizontalBounds()` indexent `sGpuWindowHorizontalBounds[window]` sans vérifier `window < GPU_WINDOW_COUNT` (2).

## 5. Oublis & parties incomplètes
- **`SetGpuReg_ForcedBlank()` ne synchronise pas `Gfx_SyncBgLayerFromCnt` (`src/gpu_regs.c:196-208`) :** Contrairement à `SetGpuReg()` (`src/gpu_regs.c:176-177`), `SetGpuReg_ForcedBlank()` n'appelle pas `Gfx_SyncBgLayerFromCnt()` lors de l'écriture dans `BG0CNT..BG3CNT`.

## 6. Code bizarre / à revoir
Rien à signaler.
