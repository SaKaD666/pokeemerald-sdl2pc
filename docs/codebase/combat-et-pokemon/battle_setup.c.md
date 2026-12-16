# `battle_setup.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_setup.c`, `include/battle_setup.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adaptation SDL2 avec `platform/framedraw.h`, palettes/OAM étendues, premier combat et starter migrés, configuration de trainers sur cartes/local IDs explicites et chargement portable des paramètres pointer 32/64 bits.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Prépare les combats avant que `battle_main.c` les initialise. Le fichier couvre les rencontres sauvages, roamer, Safari, Pike/Pyramid, Lati/legendaries, tutoriel Wally, starters, combats trainer simples/doubles/rematches, approches trainer, Battle Frontier/Hill et les scripts de retour après combat. Il configure `gBattleTypeFlags`, les participants, les callbacks de fin, les transitions, la musique et les environnements.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** appelé depuis `wild_encounter.c`, `scrcmd.c`, les scripts événement et les modules Frontier. Les fonctions de démarrage verrouillent le terrain, installe `gMain.savedCallback`, choisissent une transition et créent `Task_BattleStart`; le task appelle `CB2_InitBattle` une fois prêt.
- **Structures & état global :** `gTrainerBattleOpponent_A/B`, `gPartnerTrainerId`, `gBattleTypeFlags`, les modes de battle trainer, les pointeurs de dialogues/défaites, scripts post-combat, maps/local IDs des approchants et compteurs rematch dans `sTrainerScriptMaps`, `sTrainerScriptLocalIds`, `gSaveBlock1Ptr->trainerRematches`.
- **Fonctions clés :** `BattleSetup_StartWildBattle`, `StartRoamerBattle`, `BattleSetup_StartScriptedWildBattle`, `StartLegendaryBattle`, `StartRegiBattle` initialisent les modes sauvages/spéciaux; `BattleSetup_GetEnvironmentId` déduit l'arrière-plan du métatile/carte/météo; `BattleSetup_ConfigureTrainerBattle*` désérialise les paramètres script; `BattleSetup_StartTrainerBattle` remplit les équipes/cadres et lance le task; `BattleSetup_GetTrainerPostBattleScript` choisit le script de retour; les fonctions rematch gèrent Match Call et probabilités.
- **Interactions avec le reste du dépôt :** appelle `battle_main.c`, `battle_transition.c`, `wild_encounter.c`, `scrcmd.c`, `trainer_hill.c`, `battle_tower.c`, `battle_pike.c`, `battle_pyramid.c`, `event_data.c`, `pokemon.c` et les données trainer. `battle_main.c:690` lit directement `BattleSetup_GetEnvironmentId`.

```mermaid
flowchart TD
    Wild[wild_encounter] --> SetupWild[BattleSetup_StartWildBattle]
    Script[scrcmd trainer] --> Configure[ConfigureTrainerBattle]
    Configure --> StartTrainer[BattleSetup_StartTrainerBattle]
    SetupWild --> Task[Task_BattleStart]
    StartTrainer --> Task
    Task --> Init[CB2_InitBattle]
    Init --> End[callback CB2_End*]
    End --> Field[retour champ / scripts post-battle]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_setup.c:803-858,704-738` : `GetTrainerBattleTransition` et `GetSumOfEnemyPartyLevel` utilisent `gTrainerBattleOpponent_A` directement comme index de `gTrainers` sans validation contre `TRAINERS_COUNT`; un ID script ou rematch hors-table peut lire une entrée invalide.
- Moyenne — `src/battle_setup.c:1079-1125` : `TrainerBattleLoadArgs` interprète les champs pointeur selon `VER_64BIT`/32 bits via `SetU64`/`SetU32`, puis écrit dans des pointeurs réels au moyen de casts. Cette logique de désérialisation dépend du layout exact des scripts générés et ne vérifie ni taille disponible ni alignement; une ROM/script malformé peut produire un pointeur invalide.
- Moyenne — `src/battle_setup.c:862-886` : `GetSpecialBattleTransition` lit `gSaveBlock2Ptr->frontier.trainerIds[curChallengeBattleNum * 2 + 0/1]` sans borne sur `curChallengeBattleNum`; une valeur finale ou corrompue peut dépasser `trainerIds`.
- Moyenne — `src/battle_setup.c:1640-1660,1780-1800,1870-1880` : `UpdateRematchIfDefeated`, `CountBattledRematchTeams` et les helpers rematch indexent `gRematchTable`/`trainerRematches` sans borne visible pour tous les arguments publics.
- Faible — `src/battle_setup.c:1145-1245` : `BattleSetup_ConfigureTrainerBattle` encode la carte courante sur 16 bits `(group << 8) | mapNum`, tandis que `BattleSetup_ConfigureTrainerBattleInMap` accepte explicitement cette convention. Les maps hors plage octet ou les changements de table peuvent écraser les bits de map/group.
- Faible — `src/battle_setup.c:1714-1751` : `GetRematchTrainerIdFromTable` retourne `FALSE`/0 si `trainerId` ou table est inconnue, au lieu d'un sentinel explicitement distinct; l'appelant peut convertir un rematch inconnu en `TRAINER_NONE` ou un identifiant valide 0 selon les données.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_setup.c:1315-1318` : `SetBattledTrainerFlag` est conservée avec `UNUSED`; seul `SetBattledTrainersFlags` est active pour régler les flags finaux.
- Rien de plus à signaler dans les chemins vérifiés; les nombreuses branches spéciales couvrent Pike, Pyramid, Hill, Wally, rematches et legendaries explicitement.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_setup.c:111-194` : cinq grandes tables `sOrdinaryBattleParams`, `sContinueScriptBattleParams`, `sDoubleBattleParams`, etc. décrivent des layouts scripts avec pointeurs/clear/load mélangés dans une enum; une modification d'ordre peut déplacer silencieusement tous les champs trainer.
- Faible — `src/battle_setup.c:643-702` : `BattleSetup_GetEnvironmentId` combine métatile, map type, météo et avatar surfant pour choisir un arrière-plan. L'ordre des conditions rend les overrides (Route113, sandstorm) difficiles à auditer; une métatile eau peut être masquée par un type de carte.
- Faible — `src/battle_setup.c:1335-1430` : `BattleSetup_StartTrainerBattle` mélange setup de type, frontière, équipes, approches, tâches et scripts dans une grande fonction; sa maintenabilité dépend fortement des tables trainer et des flags mutuellement exclusifs.
