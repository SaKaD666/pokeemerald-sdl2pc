# `battle_tower.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_tower.c`, `include/battle_tower.h`, `include/constants/battle_tower.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Principalement ajouté/modifié lors des synchronisations pret et du port PC. `git log -p -n 5` montre surtout des changements upstream récents (notation pointeurs, renommage variables, COMMON_DATA), pas une adaptation SDL2 locale dédiée. Les données et les appels restent compatibles avec le moteur GBA porté.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente l’essentiel du Battle Frontier partagé : dispatch des scripts du Battle Tower, sélection des adversaires, remplissage des équipes normales/multi, partenaires, défis de tente, e-Reader, records, apprentis, interviews, streaks et conversions des records Ruby/Sapphire vers Emerald. C’est un point central appelé par les Tents, Battle Dome, Pike, Pyramid, Factory et les scripts de battle room.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CallBattleTowerFunc` est un special script dispatchant les opérations `BATTLE_TOWER_FUNC_*` vers `sBattleTowerFuncs`. `SetNextFacilityOpponent` choisit l’adversaire selon le facility et le mode. `DoSpecialTrainerBattle` configure `gBattleTypeFlags`, remplit les équipes et lance `Task_StartBattleAfterTransition`.
- **Structures & état global :** `gSaveBlock2Ptr->frontier` porte challenge, streaks, trainer IDs, partners, records et options; `gFacilityTrainers`/`gFacilityTrainerMons` désignent les tables actives; `gFrontierTempParty` conserve les monIds temporaires; `gTrainerBattleOpponent_A/B` portent les adversaires; `gEnemyParty`/`gPlayerParty` reçoivent les équipes générées.
- **Fonctions clés :** `CallBattleTowerFunc`/`sBattleTowerFuncs`; `SetNextFacilityOpponent` et `GetRandomScaledFrontierTrainerId`; `SetBattleFacilityTrainerGfxId` pour les objets trainer; `FillTrainerParty`, `FillTentTrainerParty_`, les fonctions Factory et Partner; `DoSpecialTrainerBattle`; validation/checksum des records; conversions Ruby/Emerald.
- **Interactions avec le reste du dépôt :** appelé depuis les scripts Battle Frontier, `battle_tent.c`, `battle_factory.c`, `battle_pike.c`, `battle_pyramid.c`, `battle_dome.c` et `battle_setup.c`; dépend des données dans `src/data/battle_frontier/`, `battle_frontier.h`, `apprentice.h`, `recorded_battle.h` et des structures globales du save.

```mermaid
flowchart TD
  Script[Scripts Battle Frontier] --> Special[CallBattleTowerFunc]
  Special --> Dispatch[sBattleTowerFuncs]
  Dispatch --> Opponent[SetNextFacilityOpponent]
  Opponent --> Tables[gFacilityTrainers / gFacilityTrainerMons]
  Dispatch --> Party[FillTrainerParty / FillTent / Factory]
  Party --> Enemy[gEnemyParty]
  Party --> Partner[gPlayerParty partner]
  DoSpecial[DoSpecialTrainerBattle] --> Battle[Task_StartBattleAfterTransition]
  Battle --> CB[CB2_InitBattle]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_tower.c:901-903` : `CallBattleTowerFunc` utilise `gSpecialVar_0x8004` directement comme index de `sBattleTowerFuncs` sans validation. Une ID invalide peut lire hors tableau puis appeler une adresse incorrecte.
- Moyenne — `src/battle_tower.c:1633-1668,1704-1751` : `FillTrainerParty` utilise `bfMonCount` comme dénominateur `Random() % bfMonCount` sans vérifier qu’une monSet contient au moins une entrée. Une table vide ou tronquée produit une division/modulo par zéro et peut aussi boucler indéfiniment lorsque toutes les contraintes rejettent les candidats.
- Critique — `src/battle_tower.c:3092-3093,3145-3146` : les conversions Ruby/Emerald contiennent explicitement des lectures hors de `sRubyFacilityClassToEmerald` sans `UBFIX`, avec une boucle bornée par `FACILITY_CLASSES_COUNT`. Hors `UBFIX`, ce chemin est du comportement indéfini C.
- Moyenne — `src/battle_tower.c:3504-3519` : `ValidateBattleTowerRecord` accepte un `recordId` u8 sans borne avant indexer `gSaveBlock2Ptr->frontier.towerRecords[recordId]`, bien que la fonction soit actuellement marquée unused.
- Moyenne — `src/battle_tower.c:2524-2539,2599-2614` : les chemins multi/link répètent des boucles de génération sans vérifier la taille des pools ni la capacité réelle des tables, avec dépendance directe à `gSaveBlock2Ptr->frontier.trainerIds`.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_tower.c:1132-1156` : `GetRandomScaledFrontierTrainerIdRange` est explicitement UNUSED et n’a aucun appelant actif identifié.
- Faible — `src/battle_tower.c:1758-1788` : `Unused_CreateApprenticeMons` est un ancien brouillon inutilisé, conservé à côté de `CreateApprenticeMon`.
- Faible — `src/battle_tower.c:2209-2217` : `BattleTowerNop1` et `BattleTowerNop2` sont des handlers no-op du dispatch script sans effet.
- Faible — `src/battle_tower.c:2827-2860` : `FillEReaderTrainerWithPlayerData` est explicitement UNUSED et conservée comme chemin historique.
- Faible — `src/battle_tower.c:3504-3524` : `ValidateBattleTowerRecord` est marquée unused par son en-tête.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_tower.c:1329-1341,1835-1842` : plusieurs chemins portent des comportements divergents sous `BUGFIX`, notamment checksum/IV Factory; les branches legacy peuvent conserver des valeurs venues du mauvais mode Battle Tower.
- Faible — `src/battle_tower.c:879` : `sUnused[]` est conservé sous le commentaire « Unknown, unused data » sans rôle ni provenance vérifiable.
- Faible — `src/battle_tower.c:1633-1751` : `FillTrainerParty` mélange trois boucles de validation, index, items, espèces et exact monId avec plusieurs variables temporaires et une recherche via `gTrainerBattleOpponent_A` au lieu de `trainerId` dans certains chemins, compliquant l’audit des équipes.
