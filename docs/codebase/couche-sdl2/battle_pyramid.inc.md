# `battle_pyramid.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_frontier/battle_pyramid.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — conflits résolus lors du merge `pret` (`9aa2dc573`) ; aucune divergence fonctionnelle spécifique au portage SDL2.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`pyramid_*`) pour la Pyramide de Combat (Battle Pyramid), afin d'appeler les fonctions C correspondantes via `special CallBattlePyramidFunction`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:15`. Chaque macro prépare `VAR_0x8004` (`BATTLE_PYRAMID_FUNC_*`), éventuellement `VAR_0x8005`–`VAR_0x8007`, puis appelle `special CallBattlePyramidFunction` (`src/battle_pyramid.c:835`).
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006`, `VAR_0x8007` (et `VAR_RESULT` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `pyramid_init`, `pyramid_get`, `pyramid_set`, `pyramid_save` (`asm/macros/battle_frontier/battle_pyramid.inc:2-27`) : initialisation, données et sauvegarde.
  - `pyramid_setprize`, `pyramid_giveprize` (`asm/macros/battle_frontier/battle_pyramid.inc:30-39`) : gestion des prix.
  - `pyramid_seedfloor`, `pyramid_setitem`, `pyramid_hideitem`, `pyramid_settrainers`, `pyramid_showhint`, `pyramid_getlocation`, `pyramid_updatelight`, `pyramid_setfloorpal` (`asm/macros/battle_frontier/battle_pyramid.inc:42-86`, `95-98`) : génération d'étage, objets, lumière et palette.
  - `pyramid_clearhelditems`, `pyramid_resetparty` (`asm/macros/battle_frontier/battle_pyramid.inc:89-92`, `101-104`) : objets tenus et restauration de l'équipe.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:15`.
  - Dispatché côté C par `CallBattlePyramidFunction` dans `src/battle_pyramid.c:835` (déclaré dans `include/battle_pyramid.h:6`, enregistré dans `data/specials.inc:260`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- La macro `pyramid_giveprize` est documentée comme inutilisée (`Unused`) dans `asm/macros/battle_frontier/battle_pyramid.inc:35`.

## 6. Code bizarre / à revoir
Rien à signaler.
