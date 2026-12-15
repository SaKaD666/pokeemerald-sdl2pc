# `text.c`

## 1. Carte d'identité
- **Fichiers :** `src/text.c`, `include/text.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (coordonnées horizontales `x` / `currentX` élargies en `u16` pour SDL2, ajout de `TextPrinterCallback`, option `OPTIONS_TEXT_SPEED_INSTANT = 8` dans `sWindowVerticalScrollSpeeds`, migration `INCGFX_U8`/`INCGFX_U16`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Moteur de rendu de texte principal du jeu. Gère les *text printers* (un par fenêtre `WINDOWS_MAX`), le décodage des glyphes 2bpp vers les fenêtres 4bpp (`window.c`), la gestion des polices (`FONT_SMALL`, `FONT_NORMAL`, `FONT_SHORT`, `FONT_BRAILLE`, `FONT_NARROW`, `FONT_SMALL_NARROW`, `FONT_BOLD`), les codes de contrôle (`EXT_CTRL_CODE_*`), le défilement vertical, les flèches d'attente et le calcul de largeur de chaîne (`GetStringWidth`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `SetDefaultFontsPointer()` initialise `gFonts = sFontInfos`.
  - `AddTextPrinterParameterized()` / `AddTextPrinter()` créent un printer : si `speed == 0` ou `TEXT_SKIP_DRAW`, tout le texte est rendu immédiatement (jusqu'à `0x400` itérations) ; sinon le printer est enregistré dans `sTextPrinters[windowId]` et exécuté frame par frame par `RunTextPrinters()`.
- **Structures & état global :**
  - `sTextPrinters[WINDOWS_MAX]` (`EWRAM_DATA`, `src/text.c:39`) et `sTempTextPrinter` (`src/text.c:38`).
  - `gFonts`, `gDisableTextPrinters`, `gCurGlyph` (`struct TextGlyph` contenant `gfxBufferTop[16]` et `gfxBufferBottom[16]`), `gTextFlags` (`COMMON_DATA`, `src/text.c:46-49`).
  - `sFontHalfRowLookupTable[0x51]` (`src/text.c:41`) : table de correspondance 2bpp -> 4bpp générée par `GenerateFontHalfRowLookupTable()`.
- **Fonctions clés :**
  - `AddTextPrinter`, `RunTextPrinters`, `DeactivateAllTextPrinters`, `IsTextPrinterActive`.
  - `RenderFont` / `RenderText` (`src/text.c:353, 935`) : machine à états (`RENDER_STATE_HANDLE_CHAR`, `WAIT`, `CLEAR`, `SCROLL_START`, `SCROLL`, `WAIT_SE`, `PAUSE`).
  - `DecompressGlyphTile` (`src/text.c:527`) & `CopyGlyphToWindow` / `GLYPH_COPY` (`src/text.c:573, 597`) : décompression 2bpp -> 4bpp et copie dans `window->tileData`.
  - `GetStringWidth` (`src/text.c:1329`), `DrawKeypadIcon` (`src/text.c:1610`), `TextPrinterWaitWithDownArrow` (`src/text.c:866`).
- **Interactions avec le reste du dépôt :**
  - Appelle `window.c` (`CopyWindowToVram`, `FillWindowPixelRect`, `BlitBitmapRectToWindow`), `blit.c` (`FillBitmapRect4Bit`), `fonts.h` (données de glyphes), `sound.c` (`PlaySE`), `m4a.c` (`m4aMPlayStop`/`Continue`).

## 4. Défauts, bugs & risques techniques
- **Absence de vérification de bornes sur `windowId` dans `AddTextPrinter` (`src/text.c:298, 314`) :** `sTextPrinters[printerTemplate->windowId]` est indexé sans vérifier `windowId < WINDOWS_MAX`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Type punning sur `subStructFields` (`src/text.c:679`, `include/text.h:89`) :** `textPrinter->subStructFields` (`u8[7]`) est casté en `struct TextPrinterSubStruct *` dans chaque `FontFunc_*` (violation potentielle de *strict aliasing* en C).
- **Initialiseur vide `{}` pour `FONT_BOLD` dans `sMenuCursorDimensions` (`src/text.c:235`) :** Extension GCC non standard en C99/C11.
