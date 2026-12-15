# `config.h`

## 1. Carte d'identité
- **Fichier :** `include/config.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (historique `pret` amont : ajout du support `mgba printf` et `CHAR_DEC_SEPARATOR`, aucune modification spécifique au portage SDL2)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header de configuration globale du projet. Il centralise les options de compilation conditionnelle liées au débogage (`NDEBUG`, handlers d'impression), à la langue/unités (`ENGLISH`, `UNITS_IMPERIAL`/`UNITS_METRIC`, séparateur décimal) et aux correctifs de bugs ou de comportements indéfinis (`BUGFIX`, `UBFIX`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus en tout premier dans `include/global.h:14` (avant les headers GBA pour que `NDEBUG` neutralise les macros de print dans `include/gba/isagbprint.h`), ainsi que dans `src/libisagbprn.c:4`, `src/mini_printf.c:38` et les scripts assembleur `data/event_scripts.s:1`, `data/battle_ai_scripts.s:1`, `data/contest_ai_scripts.s:1`.
- **Structures & état global :** Aucune structure ni variable ; uniquement des directives `#define`.
- **Macros clés :**
  - `NDEBUG` (`include/config.h:9`) : activée par défaut, désactive les fonctions `AGBPrint` / `MGBA` / `NoCash` dans `include/gba/isagbprint.h`. Si commentée, active `PRETTY_PRINT_HANDLER` (`PRETTY_PRINT_MINI_PRINTF`) et `LOG_HANDLER` (`LOG_HANDLER_MGBA_PRINT`).
  - `ENGLISH` (`include/config.h:37`) : active `UNITS_IMPERIAL` et `CHAR_DEC_SEPARATOR CHAR_PERIOD` (sinon `UNITS_METRIC` et `CHAR_COMMA`).
  - `BUGFIX` (`include/config.h:48`) : commentée par défaut.
  - `UBFIX` (`include/config.h:52-56`) : activée automatiquement si `MODERN` (défini à `1` par `Makefile:1`) ou `BUGFIX` est défini ; également passée via `-D UBFIX` dans `Makefile:295`.
- **Interactions avec le reste du dépôt :**
  - `Makefile` ([Makefile](../build-et-outils/Makefile.md)) fournit `MODERN=1` et `-D UBFIX` à la compilation.
  - `include/global.h` inclut `config.h` avant tout autre header moteur.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
