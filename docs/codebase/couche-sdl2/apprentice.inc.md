# `apprentice.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_frontier/apprentice.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — conflits résolus lors du merge `pret` (`9dc350d73`) ; aucune divergence fonctionnelle spécifique au portage SDL2.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`apprentice_*`) pour le système d'Apprenti de la Zone de Combat, afin d'appeler les fonctions C correspondantes via `special CallApprenticeFunction`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:9`. Chaque macro prépare `VAR_0x8004` (`APPRENTICE_FUNC_*`), éventuellement `VAR_0x8005` / `VAR_0x8006`, puis appelle `special CallApprenticeFunction` (`src/apprentice.c:722`), suivi de `waitstate` pour les menus/messages interactifs.
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006` (et `VAR_RESULT`, `STR_VAR_1`–`STR_VAR_3` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `apprentice_gavelvlmode`, `apprentice_setlvlmode`, `apprentice_answeredquestion`, `apprentice_reset`, `apprentice_save`, `apprentice_shiftsaved`, `apprentice_setgfx` (`asm/macros/battle_frontier/apprentice.inc:2-20`, `51-54`, `141-162`) : cycle de vie et sauvegarde de l'Apprenti.
  - `apprentice_menu`, `apprentice_msg`, `apprentice_buff`, `apprentice_openbag` (`asm/macros/battle_frontier/apprentice.inc:22-27`, `42-48`, `95-112`, `128-132`) : dialogues, menus et recommandation d'objet.
  - `apprentice_shufflespecies`, `apprentice_randomizequestions`, `apprentice_getquestion`, `apprentice_getnumpartymons`, `apprentice_setpartymon`, `apprentice_initquestion`, `apprentice_freequestion`, `apprentice_setmove`, `apprentice_setleadmon`, `apprentice_trysetitem` (`asm/macros/battle_frontier/apprentice.inc:30-40`, `63-92`, `115-138`) : questions, choix des Pokémon, capacités et objets.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:9`.
  - Dispatché côté C par `CallApprenticeFunction` dans `src/apprentice.c:722` (déclaré dans `include/apprentice.h:22`, enregistré dans `data/specials.inc:424`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `apprentice_shouldcheckgone` (`asm/macros/battle_frontier/apprentice.inc:57-60`) et `apprentice_shouldleave` (`153-156`) sont documentées comme retournant toujours `TRUE` sans effet de bord (vestiges de debug ou fonctions neutralisées).

## 6. Code bizarre / à revoir
Rien à signaler.
