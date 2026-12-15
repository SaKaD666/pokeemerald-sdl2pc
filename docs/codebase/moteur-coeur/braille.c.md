# `braille.c`

## 1. Carte d'identité
- **Fichier :** `src/braille.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajout de `OPTIONS_TEXT_SPEED_INSTANT = 8` dans `sScrollDistances` via `4a5f4a6e4` et migration `INCBIN` -> `INCGFX_U16` via `fed3b0c81`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Implémente le moteur de rendu de la police Braille (glyphes 16×16 pixels) utilisée pour les messages Braille des énigmes des Golems (Regirock, Regice, Registeel) via `ScrCmd_braillemessage`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `FontFunc_Braille(struct TextPrinter *textPrinter)` (`src/braille.c:21-197`) est enregistrée dans `gFonts` (`text.c`) et appelée à chaque frame par le `TextPrinter` tant que l'impression n'est pas terminée (`RENDER_FINISH`).
- **Structures & état global :**
  - `sScrollDistances[]` (`src/braille.c:11-16`) : vitesses de défilement vertical selon `optionsTextSpeed` (`1`, `2`, `4`, `8`).
  - `sFont_Braille[]` (`src/braille.c:17`) : données graphiques de la police Braille (`graphics/fonts/braille.png`, `.fwjpnfont`).
  - Lit/écrit `gCurGlyph`, `gTextFlags`, `gFonts`, `gSaveBlock2Ptr->optionsTextSpeed`.
- **Fonctions clés :**
  - `FontFunc_Braille()` : machine à états (`RENDER_STATE_HANDLE_CHAR`, `WAIT`, `CLEAR`, `SCROLL_START`, `SCROLL`, `WAIT_SE`, `PAUSE`) gérant les codes de contrôle texte (`EXT_CTRL_CODE_*`), le défilement via `ScrollWindow()` + `CopyWindowToVram()` ([window.c](window.c.md)) et l'accélération par A/B.
  - `DecompressGlyph_Braille(glyph)` (`src/braille.c:199-208`) : décompresse 4 tuiles 8×8 (16×16 px) dans `gCurGlyph.gfxBufferTop` / `gfxBufferBottom`.
  - `GetGlyphWidth_Braille(...)` (`src/braille.c:210-213`) : retourne toujours `16`.
- **Interactions avec le reste du dépôt :**
  - Appelé par `text.c` (`gFonts[FONT_BRAILLE]`).
  - Appelle [window.c](window.c.md) (`FillWindowPixelBuffer`, `ScrollWindow`, `CopyWindowToVram`), `text.c`, `sound.c` (`IsSEPlaying`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Indexation non bornée de `sScrollDistances` (`src/braille.c:168,175,176`) :** `gSaveBlock2Ptr->optionsTextSpeed` est utilisé directement comme index dans `sScrollDistances` (4 entrées) sans garde de borne.
