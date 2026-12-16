# `trainer_hill.c`

## 1. Carte d'identité
- **Fichiers :** `src/trainer_hill.c`, `include/trainer_hill.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration `INCBIN` vers `INCGFX` et remplacement de la génération du layout GBA par `InitMapGrid`/`MapGridSetMetatileEntryAt` pour SDL2/PC. Les autres routines viennent principalement du code upstream.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente le Trainer Hill: choix des défis, chargement des quatre étages, construction dynamique des metatiles et trainers, équipes d'ennemis, timer, récompenses, records, flags de victoire et paramètres E-Reader/JP conservés. Il sert aussi de pont entre scripts, objets d'événement, combats Frontière et grille native SDL2.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts appellent `CallTrainerHillFunction()` avec `gSpecialVar_0x8004`; `fieldmap.c` appelle `GenerateTrainerHillFloorLayout()` au chargement de carte; `battle_util2.c` et `battle_setup.c` initialisent les équipes; les scripts démarrent/terminent les défis via les fonctions dispatchées.
- **Structures & état global :** `sHillData` contient le challenge, les quatre étages et `floorId`; `sFloorTrainers` conserve noms/classes du floor courant pour les contrôleurs de combat. La sauvegarde porte timer, meilleur temps, mode, flags de perte/prix et records `trainerHillTimes[]`.
- **Fonctions clés :** `SetUpDataStruct` copie le challenge statique dans EWRAM; `CallTrainerHillFunction` dispatch les scripts; `GenerateTrainerHillFloorLayout` crée la grille native; `CreateNPCTrainerHillParty` construit les équipes avec les Pokémon Tour; `SetHillTrainerFlag/GetHillTrainerFlag` suivent les combats; `CheckFinalTime`/`GetPrizeItemId` mettent à jour records et récompenses.
- **Interactions avec le reste du dépôt :** appelé depuis `fieldmap.c`, `battle_setup.c`, `battle_util2.c`, `overworld.c`, `field_control_avatar.c` et les scripts `data/scripts/trainer_hill.inc`. Dépend de `battle_tower.c`, `pokemon.c`, `ereader_helpers.c`, `fieldmap.c`, `map_grid.c`, `save.c` et des données `src/data/battle_frontier/trainer_hill.h`.

```mermaid
flowchart TD
    Script[Script Trainer Hill] --> Dispatch[CallTrainerHillFunction]
    Dispatch --> State[Timer / records / mode / prix]
    FieldMap[fieldmap.c] --> Layout[GenerateTrainerHillFloorLayout]
    Layout --> Grid[InitMapGrid / MapGridSetMetatileEntryAt]
    Battle[battle_setup.c] --> Struct[InitTrainerHillBattleStruct]
    Struct --> Party[FillHillTrainerParty]
    Party --> TowerMon[CreateBattleTowerMon]
    Battle --> Flags[SetHillTrainerFlag]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/trainer_hill.c:273-277`, symbole `CallTrainerHillFunction`: `gSpecialVar_0x8004` est utilisé comme index direct de `sHillFunctions[]` sans borne ni vérification de pointeur. Une valeur script invalide peut lire hors table ou appeler une entrée nulle.
- Moyenne — `src/trainer_hill.c:350-360`, symbole `SetUpDataStruct`: `gSaveBlock1Ptr->trainerHill.mode` est utilisé comme index de `sChallengeData[]` sans borne. Une sauvegarde corrompue ou altérée peut produire un pointeur invalide puis la copie `CpuCopy32` copie un gros bloc hors données.
- Moyenne — `src/trainer_hill.c:685-726`, symbole `GenerateTrainerHillFloorLayout`: `InitMapGrid` n'est pas vérifié pour une allocation native; en cas d'échec il libère `sHillData` puis retourne, mais aucun état d'erreur ne remonte au chargement de la carte.
- Moyenne — `src/trainer_hill.c:771-810`, symbole `GetMapDataForFloor` / `GenerateTrainerHillFloorLayout`: `floorId` vient de `GetFloorId()` et peut dépasser les bornes des étages si une carte Layout Trainer Hill non attendue est chargée avec des identifiants hors séquence.

## 5. Oublis & parties incomplètes
- Faible — `src/trainer_hill.c:166-168,213-218,383-388,1012-1015`, symboles `sFloorStrings`, `TrainerHillDummy`, `OnTrainerHillRoof`, `GetTrainerHillAIFlags`: tables/fonctions explicitement unused ou no-op conservées pour compatibilité Frontière/E-Reader.
- Faible — `src/trainer_hill.c:548-552,915-917,959-960`, symboles E-Reader: le mode E-Reader retourne toujours faux et les fonctions palette/validation sont explicitement neutralisées ou limitées aux chemins historiques.

## 6. Code bizarre / à revoir
- `src/trainer_hill.c:350-360`, symbole `SetUpDataStruct`: copie mémoire du challenge fondée sur l'hypothèse que `challenge.floors[0]` est immédiatement suivi des quatre étages, puis copie aussi les structures statiques dans une struct flexible; dépendance fragile à l'alignement/disposition.
- `src/trainer_hill.c:383-388`, symbole `TrainerHillDummy`: deux routines dummies vides portent des commentaires historiques sans retirer les appels ou les données associées.
- `src/trainer_hill.c:203-210`, symbole `sChallengeData`: le tableau source est indexé par un champ de sauvegarde dans des fonctions centrales sans garde centrale locale.
