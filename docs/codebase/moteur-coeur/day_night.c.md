# `day_night.c`

## 1. Carte d'identité
- **Fichiers :** `src/day_night.c`, `include/day_night.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — **Ajouté par le fork** (cycle jour/nuit complet : interpolation de teintes horaires, masques de fenêtres allumées, patch de pixels de tilesets en VRAM et halos lumineux GPU/scanline).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Implémente le système visuel jour/nuit dans l'overworld et en combat :
1. **Teinte globale (`DayNight_GetCurrentTint`) :** Interpole linéairement des coefficients RGB (`scaleR`, `scaleG`, `scaleB`, base `256 = 1.0x`) selon l'heure locale (`gLocalTime` via `RtcCalcLocalTime()`), avec 10 keyframes sur 24h (nuit, aube, matin, jour neutre, crépuscule, coucher de soleil) et une teinte fixe pour les cartes souterraines (`MAP_TYPE_UNDERGROUND`).
2. **Fenêtres et portes allumées la nuit (`DayNight_IsLitWindowActive`, `DayNight_IsWindowMetatile`) :** Active l'éclairage des fenêtres entre 18h30 (`1110`) et 06h00 (`360`) sur les cartes extérieures et souterraines, en identifiant les metatiles de fenêtres/portes par tileset (`General` + 13 tilesets secondaires).
3. **Patching des tilesets (`DayNight_PatchTilesetData`, `DayNight_EnsureTilesetVramPatched`) :** Remplace dynamiquement certains indices de pixels 4bpp dans les tilesets en VRAM (via `Bg_GetCharSheetPtr(0, ...)`) pour séparer les vitres des murs environnants.
4. **Halos lumineux (`DayNight_UpdateOverworldGlows`, `DayNight_FillGpuGlowData`) :** Scanne les metatiles visibles autour du joueur (`dx ∈ [-6, 19]`, `dy ∈ [0, 14]`) et remplit jusqu'à 64 sources lumineuses (`DAY_NIGHT_MAX_GLOWS`) consommées par le pipeline GPU Vulkan.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `DayNight_RefreshTime()` est appelé par `field_weather.c` et `battle_bg.c` pour synchroniser `gLocalTime` via `RtcCalcLocalTime()`.
  - `DayNight_UpdateOverworldGlows()` est appelé à chaque frame d'overworld depuis `overworld.c:1618` ; il appelle `DayNight_EnsureTilesetVramPatched()` puis reconstruit `sDayNightGlows`.
  - `DayNight_FillGpuGlowData()` est appelé par `src/platform/vulkan_video.c:1838` pour transférer les halos vers le shader compute GPU.
  - `DayNight_ApplyTintToPaletteRange()` est appelé par `battle_bg.c:912` pour teinter les palettes d'arrière-plan de combat.
- **Structures & état global :**
  - `sDayNightKeyframes[]` (`src/day_night.c:42`) : table statique de 10 keyframes `(minute, scaleR, scaleG, scaleB)`.
  - `sDayNightPaletteExemptMasks[64]` (`src/day_night.c:58`) : tableau de masques d'exemption (actuellement initialisé à `{0}`).
  - `sDayNightGlows[DAY_NIGHT_MAX_GLOWS]` et `sDayNightGlowCount` (`src/day_night.c:593-594`) : buffer statique des halos actifs (max 64).
- **Fonctions clés :**
  - `DayNight_GetCurrentTint()` (`src/day_night.c:79`) : retourne la teinte courante (fixe `{108, 112, 152}` en souterrain, interpolée sinon).
  - `DayNight_GetTintKey()` (`src/day_night.c:132`) : encode l'état fenêtres + RGB sur un `u32` pour détecter les changements de teinte dans `field_weather.c`.
  - `DayNight_GetPaletteExemptMask()` (`src/day_night.c:538`) : retourne le masque de couleurs exemptées de teinte pour une banque de palette (délègue à `DayNight_GetLitWindowMask()` pour les banques étendues `32..44`).
  - `DayNight_PatchTilesetData()` (`src/day_night.c:1278`) : applique les tables `TilesetPixelPatch` selon le tileset.
- **Interactions avec le reste du dépôt :**
  - Appelants : [`overworld.c`](../overworld-et-scripts/index.md), `field_camera.c`, `field_weather.c`, `event_object_movement.c`, `battle_bg.c`, `src/platform/vulkan_video.c`.
  - Dépendances : [`bg.c`](bg.c.md) (`Bg_GetCharSheetPtr`), [`palette.c`](palette.c.md) (`gPlttBufferUnfaded`, `gPlttBufferFaded`, `gPaletteFade`), `rtc.c` (`RtcCalcLocalTime`, `gLocalTime`), `fieldmap.c`, `field_camera.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Tableau d'exemption inutilisé :** `sDayNightPaletteExemptMasks[64]` (`src/day_night.c:58`) est entièrement à zéro (`{0}`), avec le commentaire `// Populated for glowing details/windows in later phases.`. Pour les banques `< 32`, `DayNight_GetPaletteExemptMask()` (`src/day_night.c:538`) retourne donc toujours `0`.

## 6. Code bizarre / à revoir
- **Fonction morte (`DayNight_ApplyGlowScanline`) :** `DayNight_ApplyGlowScanline(u16 *pixels, u16 vcount)` (`src/day_night.c:735-795`) n'a aucun appelant dans tout le dépôt (remplacée par le rendu GPU via `DayNight_FillGpuGlowData()` dans `src/platform/vulkan_video.c:1838`).
- **Asymétrie du paramètre `reverse` dans `DayNight_PatchTilesetData` :** `General`, `Rustboro` et `Mauville` (`src/day_night.c:1283-1288`) passent toujours `reverse = FALSE` (même le jour), alors que `Slateport`, `Fortree`, `Lilycove`, `Mossdeep`, `Sootopolis` et `Pacifidlog` (`src/day_night.c:1289-1300`) passent `!DayNight_IsLitWindowActive()` pour restaurer les pixels d'origine en journée.
