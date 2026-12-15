# `international_string_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/international_string_util.c`, `include/international_string_util.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret` d'origine)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit des utilitaires de mesure, d'alignement et de conversion de chaînes de caractères (notamment pour les noms/surnoms internationaux JPN/ENG, le calcul de largeur des menus et le remplissage de fenêtres).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fonctions utilitaires appelées à la demande par les interfaces, menus, Pokénav Match Call, Pokédex et scripts.
- **Structures & état global :**
  - Lit `gPokedexEntries[]` (`src/international_string_util.c:11, 88`) et `gWindows[windowId]` (`src/international_string_util.c:220`).
- **Fonctions clés :**
  - `GetStringCenterAlignXOffset*` / `GetStringRightAlignXOffset` / `GetStringWidthDifference` (`src/international_string_util.c:13-35`) : calcul d'offsets d'alignement en pixels.
  - `GetMaxWidthInMenuTable` / `GetMaxWidthInSubsetOfMenuTable` / `Intl_GetListMenuWidth` (`src/international_string_util.c:37-84`) : calcul de largeur de menus en tuiles (plafonné à 28 tuiles pour `Intl_GetListMenuWidth`).
  - `PadNameString`, `ConvertInternationalPlayerName*`, `ConvertInternationalContestantName`, `TVShowConvertInternationalString`, `GetNicknameLanguage` (`src/international_string_util.c:122-213`) : gestion des codes de contrôle `EXT_CTRL_CODE_JPN` / `EXT_CTRL_CODE_ENG` et padding de noms.
  - `FillWindowTilesByRow` (`src/international_string_util.c:216-233`) : remplit une zone rectangulaire de tuiles 4bpp avec `CpuFastFill8(0x11, ...)` (utilisé par Pokénav Match Call).
- **Interactions avec le reste du dépôt :** Dépend de `string_util.c`, `text.c`, `window.c`, `pokedex.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
