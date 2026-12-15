# `battle_palace.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_frontier/battle_palace.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — conflits résolus lors du merge `pret` (`9dc350d73`) ; aucune divergence fonctionnelle spécifique au portage SDL2.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`palace_*`) pour le Palace de Combat (Battle Palace), afin d'appeler les fonctions C correspondantes via `special CallBattlePalaceFunction`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:13`. Chaque macro prépare `VAR_0x8004` (`BATTLE_PALACE_FUNC_*`), éventuellement `VAR_0x8005` / `VAR_0x8006`, puis appelle `special CallBattlePalaceFunction` (`src/battle_palace.c:79`).
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006` (et `gStringVar4` / `VAR_RESULT` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `palace_init`, `palace_get`, `palace_set`, `palace_save` (`asm/macros/battle_frontier/battle_palace.inc:2-20`, `47-51`) : initialisation, lecture/écriture des données et sauvegarde.
  - `palace_getcomment`, `palace_setopponent`, `palace_getopponentintro`, `palace_incrementstreak` (`asm/macros/battle_frontier/battle_palace.inc:23-44`) : commentaires du couloir, adversaire et série de victoires.
  - `palace_setprize`, `palace_giveprize` (`asm/macros/battle_frontier/battle_palace.inc:54-63`) : macros inutilisées de gestion des prix.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:13`.
  - Dispatché côté C par `CallBattlePalaceFunction` dans `src/battle_palace.c:79` (enregistré dans `data/specials.inc:254`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Les macros `palace_setopponent`, `palace_setprize` et `palace_giveprize` sont documentées comme inutilisées (`Unused`) dans `asm/macros/battle_frontier/battle_palace.inc:28`, `53`, `59`.

## 6. Code bizarre / à revoir
- `asm/macros/battle_frontier/battle_palace.inc:56` (`palace_setprize`) et `62` (`palace_giveprize`) appellent `special CallBattleArenaFunction` au lieu de `CallBattlePalaceFunction` (copier-coller `pret` sans impact car ces macros sont inutilisées).
