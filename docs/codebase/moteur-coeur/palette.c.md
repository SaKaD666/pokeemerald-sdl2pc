# `palette.c`

## 1. Carte d'identité
- **Fichiers :** `src/palette.c`, `include/palette.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — extension de `PaletteMask` à `u64` (`PALETTES_BG_FULL`, `PALETTES_OBJECTS_FULL`), helpers de masques/banques (`StorePaletteMask`, `LoadPaletteMask`, `ObjPaletteBank`, `ObjPaletteMask`, `PaletteBankOffset`), fondu haute précision sur `PLATFORM_SDL2` (`BlendPaletteFine`, `BlendPalettesFine`, `sFadeYFine`/`sFadeTargetYFine`/`sFadeStepFine`), et branchement de `BlendPalettes()` vers `Gfx_SetPaletteFade(Gfx_GetLegacyPalette(bank), coeff, color)`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gère les palettes couleurs BG et OBJ (256 couleurs BG + 256 couleurs OBJ, étendues à 64 banques dans le fork via `PaletteMask` 64 bits) : chargement/décompression vers les buffers `gPlttBufferUnfaded` et `gPlttBufferFaded`, transfert DMA vers la mémoire palette (`PLTT`), et exécution des fondus logiciels (`NORMAL_FADE`, `FAST_FADE`), matériels (`HARDWARE_FADE` via `BLDCNT`/`BLDY`) et progressifs par tâche (`BlendPalettesGradually`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Les écrans et callbacks (`MainCB2`, transitions, menus, combat) appellent `LoadPalette`, `LoadCompressedPalette`, `FillPalette`, `BeginNormalPaletteFade`, `BeginFastPaletteFade`, `BeginHardwarePaletteFade` ou `BlendPalettes`.
  - `UpdatePaletteFade()` est appelé chaque frame dans la boucle de l'état courant ; il met à jour `gPlttBufferFaded` (en alternant BG et OBJ via `gPaletteFade.objPaletteToggle`) et positionne `sPlttBufferTransferPending`.
  - `TransferPlttBuffer()` est appelé en VBlank (ou juste après mise à jour) pour copier `gPlttBufferFaded` vers `(void *)PLTT` via `DmaCopy16Defvars(3, ...)` et appeler `TransferFieldPaletteWeather()`.
- **Structures & état global :**
  - `gPlttBufferUnfaded[PLTT_BUFFER_SIZE]` et `gPlttBufferFaded[PLTT_BUFFER_SIZE]` (`EWRAM_DATA`, `ALIGNED(4)`).
  - `gPaletteFade` (`struct PaletteFadeControl`) : état du fondu actif (mode, masque 64 bits `multipurpose1`, compteurs, couleur de fondu).
  - `sFadeYFine`, `sFadeTargetYFine`, `sFadeStepFine` : état statique 8.4 bits ajouté par le fork pour lisser les fondus normaux.
  - `sPaletteStructs[NUM_PALETTE_STRUCTS]` : système hérité inutilisé (`PaletteStruct_Run` marqué `UNUSED`).
- **Fonctions clés :**
  - `LoadCompressedPalette`, `LoadPalette`, `FillPalette` : remplissent `gPlttBufferUnfaded` et `gPlttBufferFaded`, et notifient `ClearFieldPaletteWeather()`.
  - `BeginNormalPaletteFade` / `UpdateNormalPaletteFade` : orchestrent le fondu logiciel normal ; sur ce fork, `UpdateNormalPaletteFade` utilise `BlendPalettesFine()` au lieu de `BlendPalettes()`.
  - `BeginFastPaletteFade` / `UpdateFastPaletteFade` : fondu rapide ±2 par composante RGB, avec synchronisation météo (`RecordFieldPaletteFastFade`, `RestoreFieldPaletteWeather`).
  - `BeginHardwarePaletteFade` / `UpdateHardwarePaletteFade` / `UpdateBlendRegisters` : pilote `REG_OFFSET_BLDCNT` et `REG_OFFSET_BLDY` via `SetGpuReg()`.
  - `BlendPalettes` / `BlendPalettesUnfaded` : applique un fondu immédiat sur les banques sélectionnées et appelle `Gfx_SetPaletteFade()` sur `PLATFORM_SDL2`.
  - `BlendPalettesGradually` / `Task_BlendPalettesGradually` : fondu asynchrone via `CreateTask()`.
- **Interactions avec le reste du dépôt :**
  - Appelle `LZDecompressWram` (`decompress.c`), `BlendPalette` (`util.c`), `SetGpuReg` ([`gpu_regs.c`](gpu_regs.c.md)), `CreateTask`/`DestroyTask` ([`task.c`](task.c.md)), `Gfx_SetPaletteFade`/`Gfx_GetLegacyPalette` (`platform/gfx.c`), et les hooks `field_weather.c` (`ClearFieldPaletteWeather`, `RecordFieldPaletteBlend`, `TransferFieldPaletteWeather`, `RestoreFieldPaletteWeather`, `RecordFieldPaletteFastFade`).

## 4. Défauts, bugs & risques techniques
- **Symbole `extern` non défini :** `include/palette.h:101` déclare `extern u32 gPlttBufferTransferPending;`, mais `src/palette.c:69` définit `static EWRAM_DATA u32 sPlttBufferTransferPending = 0;` — toute unité de compilation qui référencerait `gPlttBufferTransferPending` provoquerait une erreur de linkage.
- **Incohérence entre `BlendPalettesFine` et `Gfx_SetPaletteFade` :** `BlendPalettes()` (`src/palette.c:918-921`) propage le fondu vers le renderer GPU via `Gfx_SetPaletteFade(Gfx_GetLegacyPalette(bank), coeff, color)`, mais `BlendPalettesFine()` (`src/palette.c:207-219`), utilisé par `UpdateNormalPaletteFade()` (`src/palette.c:510`), ne le fait pas.

## 5. Oublis & parties incomplètes
- **Système `PaletteStruct` inutilisé :** `PaletteStruct_Run` (`src/palette.c:288`), `PaletteStruct_SetUnusedFlag` (`src/palette.c:461`) et `PaletteStruct_ClearUnusedFlag` (`src/palette.c:468`) sont marqués `UNUSED` et ne sont jamais appelés (héritage `pret`).
- **Helpers `BlendPalettesGradually` inutilisés :** `IsBlendPalettesGraduallyTaskActive` (`src/palette.c:1067`) et `DestroyBlendPalettesGraduallyTask` (`src/palette.c:1080`) sont marqués `UNUSED`.

## 6. Code bizarre / à revoir
- **Double affectation redondante :** `ResetPaletteFadeControl()` (`src/palette.c:444` et `src/palette.c:450`) assigne `gPaletteFade.multipurpose2 = 0;` deux fois (commenté `// assign same value twice` d'origine `pret`).
- **Utilisation de `sFadeYFine` global sans réinitialisation dans `ResetPaletteFadeControl()` :** `sFadeYFine`, `sFadeTargetYFine` et `sFadeStepFine` (`src/palette.c:180-182`) ne sont réinitialisés que dans `BeginNormalPaletteFade()`, pas dans `ResetPaletteFadeControl()`.
