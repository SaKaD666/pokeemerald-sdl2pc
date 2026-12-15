# `battle_tent.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_tent.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — conflits résolus lors du merge `pret` (`9dc350d73`) ; aucune divergence fonctionnelle spécifique au portage SDL2.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld pour les trois Tentes de Combat (Verdanturf, Fallarbor, Slateport), afin d'appeler leurs fonctions C respectives via `special CallVerdanturfTentFunction`, `CallFallarborTentFunction` et `CallSlateportTentFunction`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:8`. Chaque macro prépare `VAR_0x8004` (`*_TENT_FUNC_*`), éventuellement `VAR_0x8005` / `VAR_0x8006`, puis appelle le `special` correspondant.
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006` (et `STR_VAR_1` / `STR_VAR_4` / `VAR_RESULT` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `verdanturftent_*` et `battletent_getopponentintro` (`asm/macros/battle_tent.inc:4-52`) : gestion de la Tente de Verdanturf (et intro d'adversaire partagée pour les 3 tentes).
  - `fallarbortent_*` (`asm/macros/battle_tent.inc:58-100`) : gestion de la Tente de Fallarbor.
  - `slateporttent_*` (`asm/macros/battle_tent.inc:106-166`) : gestion de la Tente de Slateport (incluant la location/échange de Pokémon façon Usine de Combat).
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:8`.
  - Dispatché côté C par `CallVerdanturfTentFunction`, `CallFallarborTentFunction` et `CallSlateportTentFunction` dans `src/battle_tent.c` (enregistrés dans `data/specials.inc`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Macros documentées comme inutilisées (`Unused`) : `verdanturftent_setprize` (`asm/macros/battle_tent.inc:15`), `verdanturftent_setopponentgfx` (`23`), `fallarbortent_setprize` (`69`) et `slateporttent_setprize` (`117`).

## 6. Code bizarre / à revoir
Rien à signaler.
