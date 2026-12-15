# `frontier_util.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_frontier/frontier_util.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — conflits résolus lors des merges de synchronisation `pret` (`9dc350d73`, `6b1b49332`) ; aucune divergence fonctionnelle spécifique au portage SDL2.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`frontier_*`) utilisées par les scripts de la Zone de Combat (Battle Frontier) pour invoquer les fonctions utilitaires C via `special CallFrontierUtilFunc`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:17`. Chaque macro prépare les registres de script (`VAR_0x8004` pour l'ID de fonction `FRONTIER_UTIL_FUNC_*`, puis `VAR_0x8005` / `VAR_0x8006` pour les arguments) et appelle `special CallFrontierUtilFunc` (`src/frontier_util.c:787`).
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006` (et `VAR_RESULT` / `STR_VAR_1` / `STR_VAR_2` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `frontier_getstatus`, `frontier_get`, `frontier_set` (`asm/macros/battle_frontier/frontier_util.inc:2-26`) : lecture/écriture des données et statut du challenge.
  - `frontier_setpartyorder`, `frontier_saveparty`, `frontier_restorehelditems`, `frontier_resetsketch` (`asm/macros/battle_frontier/frontier_util.inc:29-51`, `125-153`) : gestion de l'équipe, des objets tenus et de Gribouille.
  - `frontier_results`, `frontier_checkairshow`, `frontier_getbrainstatus`, `frontier_isbrain`, `frontier_givepoints`, `frontier_getsymbols`, `frontier_givesymbol`, `frontier_incrementstreak`, `frontier_setbrainobj` (`asm/macros/battle_frontier/frontier_util.inc:54-159`) : résultats, TV, Brain, Points de Combat, symboles et séries.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:17`.
  - Dispatché côté C par `CallFrontierUtilFunc` dans `src/frontier_util.c:787`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
