# `battle_arena.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_frontier/battle_arena.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Non — code `pret` d'origine (commentaires convertis en `/* */` dans `c760a1f40`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`arena_*`) pour le Dojo de Combat (Battle Arena), afin d'appeler les fonctions C correspondantes via `special CallBattleArenaFunction`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:10`. Chaque macro prépare `VAR_0x8004` (`BATTLE_ARENA_FUNC_*`), éventuellement `VAR_0x8005` / `VAR_0x8006`, puis appelle `special CallBattleArenaFunction` (`src/battle_arena.c:378`).
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006` (et `STR_VAR_1` / `VAR_RESULT` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `arena_init`, `arena_get`, `arena_set`, `arena_save` (`asm/macros/battle_frontier/battle_arena.inc:2-31`) : initialisation, lecture/écriture des données d'arène et sauvegarde.
  - `arena_setprize`, `arena_giveprize`, `arena_gettrainername` (`asm/macros/battle_frontier/battle_arena.inc:34-49`) : gestion des prix (marquées *Unused*) et du nom de l'adversaire.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:10`.
  - Dispatché côté C par `CallBattleArenaFunction` dans `src/battle_arena.c:378` (déclaré dans `include/battle_arena.h:6`, enregistré dans `data/specials.inc:257`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Les macros `arena_get`, `arena_setprize` et `arena_giveprize` sont documentées comme inutilisées (`Unused`) dans `asm/macros/battle_frontier/battle_arena.inc:7`, `33`, `39`.

## 6. Code bizarre / à revoir
Rien à signaler.
