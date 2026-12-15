# `recorded_battle.c`

## 1. Carte d'identité
- **Fichiers :** `src/recorded_battle.c`, `include/recorded_battle.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (synchronisation `pret` uniquement ; aucune logique spécifique SDL2)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Enregistre et rejoue les combats (Tour de Combat, Combat Link, Zone de Combat) en capturant la graine RNG (`gRecordedBattleRngSeed`), les équipes, les informations des dresseurs, les drapeaux de combat et la séquence d'actions de chaque combattant (`sBattleRecords`), puis en sérialisant le tout dans un secteur de sauvegarde dédié (`SECTOR_ID_RECORDED_BATTLE`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `RecordedBattle_Init(B_RECORD_MODE_RECORDING | B_RECORD_MODE_PLAYBACK)` initialise les buffers d'actions.
  - Pendant un combat enregistré, `RecordedBattle_SetBattlerAction()` et `RecordedBattle_ClearBattlerAction()` enregistrent/annulent les actions ; `RecordedBattle_CopyBattlerMoves()` et `RecordedBattle_CheckMovesetChanges()` gèrent la réorganisation des attaques en combat.
  - En fin de combat, `MoveRecordedBattleToSaveData()` sérialise `struct RecordedBattleSave` avec checksum (`CalcByteArraySum`) via `TryWriteSpecialSaveSector(SECTOR_ID_RECORDED_BATTLE, ...)`.
  - Pour la lecture, `PlayRecordedBattle(CB2_After)` charge la sauvegarde via `CopyRecordedBattleFromSave()`, restaure les variables globales (`SetVariablesForRecordedBattle`), sauvegarde les équipes courantes (`RecordedBattle_SaveParties`), et lance `CB2_InitBattle` après 128 frames (`Task_StartAfterCountdown`).
- **Structures & état global :**
  - `struct RecordedBattleSave` (`src/recorded_battle.c:34-63`) : vérifiée par `STATIC_ASSERT(sizeof(struct RecordedBattleSave) <= SECTOR_COUNTER_OFFSET)` (`src/recorded_battle.c:66`).
  - Buffers `EWRAM_DATA` : `sBattleRecords[MAX_BATTLERS_COUNT][BATTLER_RECORD_SIZE]` (`BATTLER_RECORD_SIZE = 664`), `sSavedPlayerParty`, `sSavedOpponentParty`, `sPlayers[MAX_LINK_PLAYERS]`.
- **Interactions avec le reste du dépôt :**
  - Utilisé par les contrôleurs et la boucle de combat (`battle_main.c`, `battle_controllers.c`), la sauvegarde spéciale (`save.c`), et la Zone de Combat (`frontier_util.c`, `battle_frontier_2.c`).

## 4. Défauts, bugs & risques techniques
- **Sous-dépassement potentiel et écriture hors bornes :** Dans `RecordedBattle_ClearBattlerAction()` (`src/recorded_battle.c:195-206`), `sBattlerRecordSizes[battler]--` est exécuté *avant* de tester `if (sBattlerRecordSizes[battler] == 0)`. Si la fonction est appelée alors que `sBattlerRecordSizes[battler]` vaut déjà `0`, l'entier `u16` passe à `0xFFFF` et écrit hors des bornes de `sBattleRecords[battler]`.
- **Absence de vérification de borne en écriture :** Dans `RecordedBattle_RecordAllBattlerData()` (`src/recorded_battle.c:275`), `sBattleRecords[battler][sBattlerSavedRecordSizes[battler]++]` n'effectue aucun contrôle `< BATTLER_RECORD_SIZE` (contrairement à `RecordedBattle_SetBattlerAction()`).

## 5. Oublis & parties incomplètes
- **Code mort :** `GetRecordedBattleMode()` (`src/recorded_battle.c:225-228`) est marquée `UNUSED` et n'est jamais appelée.

## 6. Code bizarre / à revoir
- **Placement mémoire incohérent :** `sRecordMixFriendLanguage` et `sApprenticeLanguage` (`src/recorded_battle.c:96-97`) sont déclarées sans `EWRAM_DATA`, contrairement à toutes les autres variables statiques du fichier (lignes 70-94).
- **Duplication de logique :** Dans `MoveRecordedBattleToSaveData()` (`src/recorded_battle.c:392-456`), le remplissage de `recordMixFriend*` et `apprentice*` est dupliqué trois fois (`gTrainerBattleOpponent_A`, `gTrainerBattleOpponent_B`, `gPartnerTrainerId`).
