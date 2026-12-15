# `battle_pike.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_frontier/battle_pike.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Non — code `pret` d'origine (commentaires convertis en `/* */` dans `c760a1f40`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`pike_*`) pour le Reptile de Combat (Battle Pike), afin d'appeler les fonctions C correspondantes via `special CallBattlePikeFunction`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:14`. Chaque macro prépare `VAR_0x8004` (`BATTLE_PIKE_FUNC_*`), éventuellement `VAR_0x8005` / `VAR_0x8006`, puis appelle `special CallBattlePikeFunction` (`src/battle_pike.c:542`).
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006` (et `VAR_RESULT` / `gStringVar4` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `pike_init`, `pike_get`, `pike_set`, `pike_save`, `pike_inchallenge` (`asm/macros/battle_frontier/battle_pike.inc:8-24`, `57-61`, `94-97`, `168-171`) : initialisation, données et sauvegarde.
  - `pike_setnextroom`, `pike_isfinalroom`, `pike_setroomobjects`, `pike_getroomtype`, `pike_sethintroom`, `pike_gethintroomid`, `pike_gethint` (`asm/macros/battle_frontier/battle_pike.inc:2-42`, `100-115`) : gestion des salles et indices.
  - `pike_getstatus`, `pike_getstatusmon`, `pike_healonetwomons`, `pike_getnpcmsg`, `pike_flashscreen`, `pike_nohealing`, `pike_ispartyfullhealth` (`asm/macros/battle_frontier/battle_pike.inc:64-91`, `143-153`) : événements de salle, soins et statuts.
  - `pike_cleartrainerids`, `pike_gettrainerintro`, `pike_getbrainstatus`, `pike_prequeenheal`, `pike_savehelditems`, `pike_resethelditems` (`asm/macros/battle_frontier/battle_pike.inc:118-165`) : dresseurs, Reine Pike et objets tenus.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:14`.
  - Dispatché côté C par `CallBattlePikeFunction` dans `src/battle_pike.c:542` (déclaré dans `include/battle_pike.h:4`, enregistré dans `data/specials.inc:259`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `pike_inwildmonroom` (`asm/macros/battle_frontier/battle_pike.inc:45-48`) et `pike_exitwildmonroom` (`51-54`) positionnent/effacent un booléen qui n'est jamais lu.

## 6. Code bizarre / à revoir
Rien à signaler.
