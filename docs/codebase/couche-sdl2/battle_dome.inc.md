# `battle_dome.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_frontier/battle_dome.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Non — code `pret` d'origine (commentaires convertis en `/* */` dans `c760a1f40`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`dome_*`) pour le Dôme de Combat (Battle Dome), afin d'appeler les fonctions C correspondantes via `special CallBattleDomeFunction`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:11`. Chaque macro prépare `VAR_0x8004` (`BATTLE_DOME_FUNC_*`), éventuellement `VAR_0x8005` / `VAR_0x8006`, puis appelle `special CallBattleDomeFunction` (`src/battle_dome.c:2144`).
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006` (et `gStringVar1`/`gStringVar2` ou `VAR_RESULT` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `dome_init`, `dome_get`, `dome_set`, `dome_save` (`asm/macros/battle_frontier/battle_dome.inc:2-22`, `86-90`) : initialisation, lecture/écriture des données du Dôme et sauvegarde.
  - `dome_getroundtext`, `dome_getopponentname`, `dome_initopponentparty`, `dome_showopponentinfo`, `dome_setopponent`, `dome_setopponentgfx` (`asm/macros/battle_frontier/battle_dome.inc:25-70`) : gestion des adversaires et du tour en cours.
  - `dome_showtourneytree`, `dome_showprevtourneytree`, `dome_showstatictourneytree`, `dome_resolvewinners`, `dome_initresultstree`, `dome_inittrainers` (`asm/macros/battle_frontier/battle_dome.inc:49-83`, `135-144`) : arbre du tournoi, résolution des matchs et génération des dresseurs.
  - `dome_resetsketch`, `dome_restorehelditems`, `dome_reduceparty`, `dome_compareseeds`, `dome_getwinnersname` (`asm/macros/battle_frontier/battle_dome.inc:105-132`) : utilitaires d'équipe, objets tenus et classement.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:11`.
  - Dispatché côté C par `CallBattleDomeFunction` dans `src/battle_dome.c:2144` (enregistré dans `data/specials.inc:253`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- La macro `dome_incrementstreaks` est documentée comme inutilisée (`Unused`) dans `asm/macros/battle_frontier/battle_dome.inc:92`.

## 6. Code bizarre / à revoir
Rien à signaler.
