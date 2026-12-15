# `post_battle_event_funcs.c`

## 1. Carte d'identité
- **Fichiers :** `src/post_battle_event_funcs.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (code `pret/pokeemerald` d'origine)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`src/post_battle_event_funcs.c` contient les fonctions de transition déclenchées à l'issue d'un combat majeur ou d'une défaite :
- **`GameClear` (`src/post_battle_event_funcs.c:12-86`) :** gère la victoire contre le Maître de la Ligue Pokémon (soin de l'équipe, enregistrement du premier temps de Panthéon, configuration du warp de reprise à Bourg-en-Vol, attribution du Ruban Champion, émission TV *Spot The Cuties*, et transition vers `CB2_DoHallOfFameScreen`).
- **`SetCB2WhiteOut` (`src/post_battle_event_funcs.c:88-92`) :** bascule le jeu vers l'écran/procédure de défaite (`CB2_WhiteOut`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelées depuis les scripts d'événements (via `special`) ou les transitions de combat via `SetMainCallback2`.
- **Fonctions clés :**
  - `GameClear(void)` :
    1. Soigne l'équipe (`HealPlayerParty()`).
    2. Vérifie/active `FLAG_SYS_GAME_CLEAR` et positionne `gHasHallOfFameRecords`.
    3. Enregistre `GAME_STAT_FIRST_HOF_PLAY_TIME` si non encore défini.
    4. Active le warp de reprise (`SetContinueGameWarpStatus()`) vers la maison du joueur selon `gSaveBlock2Ptr->playerGender`.
    5. Parcourt `gPlayerParty` (`PARTY_SIZE` = 6) pour attribuer `MON_DATA_CHAMPION_RIBBON` aux Pokémon valides ne l'ayant pas encore, compte leurs rubans (`GetRibbonCount`), incrémente `GAME_STAT_RECEIVED_RIBBONS` et active `FLAG_SYS_RIBBON_GET`.
    6. Si le Pokémon ayant le plus de rubans dépasse `NUM_CUTIES_RIBBONS`, appelle `TryPutSpotTheCutiesOnAir`.
    7. Lance `SetMainCallback2(CB2_DoHallOfFameScreen)` et retourne `0`.
  - `SetCB2WhiteOut(void)` : appelle `SetMainCallback2(CB2_WhiteOut)` et retourne `FALSE`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
