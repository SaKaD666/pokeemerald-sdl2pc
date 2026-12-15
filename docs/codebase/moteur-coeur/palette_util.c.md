# `palette_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/palette_util.c`, `include/palette_util.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — Synchronisation `pret` (`59d315734` : mise à jour des noms de paramètres dans `include/palette_util.h`), sans modification spécifique au portage SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit deux systèmes d'animation de palettes (`RouletteFlashUtil` et `PulseBlend`) ainsi que deux utilitaires de remplissage de tilemap (`FillTilemapRect`, `SetTilemapRect`). Utilisé notamment par la Roulette (`src/roulette.c`) et l'effet de pulsation de la Tour Mirage (`src/mirage_tower.c`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `PulseBlend` : initialisé via `InitPulseBlend()` / `InitPulseBlendPaletteSettings()`, activé par `MarkUsedPulseBlendPalettes()`, mis à jour à chaque frame par `UpdatePulseBlend()` (ex. `src/mirage_tower.c:271,294-295`).
  - `RouletteFlashUtil` : géré par `RouletteFlash_Reset()`, `RouletteFlash_Add()`, `RouletteFlash_Enable()`, `RouletteFlash_Run()`, `RouletteFlash_Stop()`.
  - `FillTilemapRect()` : utilisé dans `src/roulette.c:1336-1357` pour effacer des zones de tilemap 32×32.
- **Structures & état global :**
  - `struct PulseBlend` (16 `PulseBlendPalette` + masque `usedPulseBlendPalettes`).
  - `struct RouletteFlashUtil` (16 `RouletteFlashPalette` + `flags`).
  - Manipule directement `gPlttBufferFaded`, `gPlttBufferUnfaded` et `gPaletteFade.active` (`src/palette.c`).
- **Fonctions clés :**
  - `RouletteFlash_FadePalette` / `RouletteFlash_FlashPalette` : altèrent `gPlttBufferFaded` soit par incrément RGB 5 bits, soit par remplacement direct.
  - `UpdatePulseBlend` : appelle `BlendPalette()` selon `fadeType` (0 : linéaire, 1 : aller-retour, 2/-2 : bascule).

## 4. Défauts, bugs & risques techniques
- **`MarkUsedPulseBlendPalettes` et `UnmarkUsedPulseBlendPalettes` décalent à gauche au lieu de droite (`src/palette_util.c:316, 355`) :** Dans la branche `else` (`multiSelection == TRUE`), `pulseBlendPaletteSelector <<= 1;` décale le masque vers la gauche au lieu de `>>= 1` (contrairement à `UnloadUsedPulseBlendPalettes` à la ligne 295).
- **`UnmarkUsedPulseBlendPalettes` efface toujours le bit 0 en mode simple (`src/palette_util.c:333-346`) :** Lorsque `!multiSelection`, `j` reste à `0` et `pulseBlend->usedPulseBlendPalettes &= ~(1 << j);` efface le bit 0 au lieu du bit `pulseBlendPaletteSelector & 0xF`.
- **Comparaison signée/non-signée dans `UpdatePulseBlend` (`src/palette_util.c:391-394`) :** `maxBlendCoeff` est un champ de bits signé (`s8 :4`) alors que `blendCoeff` est non signé (`u8 :4`) ; pour `maxBlendCoeff >= 8`, la condition `blendCoeff++ == maxBlendCoeff` n'est jamais vraie (bug `pret` documenté en commentaire).

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Fonctions `UNUSED` (code mort) :** `RouletteFlash_Remove` (`src/palette_util.c:42`), `FillTilemapRect_Unused` (`src/palette_util.c:472`) et `SetTilemapRect_Unused` (`src/palette_util.c:488`).
