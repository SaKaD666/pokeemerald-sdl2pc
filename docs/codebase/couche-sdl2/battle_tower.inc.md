# `battle_tower.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_frontier/battle_tower.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Non — code `pret` d'origine (commentaires convertis en `/* */` dans `c760a1f40`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`tower_*`) pour la Tour de Combat (Battle Tower) et les Tentes de Combat, afin d'appeler les fonctions C correspondantes via `special CallBattleTowerFunc`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:16`. Chaque macro renseigne `VAR_0x8004` (`BATTLE_TOWER_FUNC_*`), éventuellement `VAR_0x8005` / `VAR_0x8006`, puis déclenche `special CallBattleTowerFunc` (`src/battle_tower.c:901`).
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006` (et `VAR_RESULT`, `STR_VAR_4`, `VAR_OBJ_GFX_ID_E` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `tower_init`, `tower_get`, `tower_set`, `tower_save` (`asm/macros/battle_frontier/battle_tower.inc:2-22`, `43-47`) : initialisation, lecture/écriture des données et sauvegarde.
  - `tower_setopponent`, `tower_setbattlewon`, `tower_giveribbons`, `tower_getopponentintro` (`asm/macros/battle_frontier/battle_tower.inc:25-40`, `50-54`) : gestion des adversaires, victoires et rubans.
  - `tower_loadpartners`, `tower_dopartnermsg`, `tower_loadlinkopponents`, `tower_closelink`, `tower_setpartnergfx`, `tower_setinterviewdata` (`asm/macros/battle_frontier/battle_tower.inc:57-91`) : gestion du mode Multi / Link et de l'interview.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:16`.
  - Dispatché côté C par `CallBattleTowerFunc` dans `src/battle_tower.c:901` (déclaré dans `include/battle_tower.h:53`, enregistré dans `data/specials.inc:252`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
