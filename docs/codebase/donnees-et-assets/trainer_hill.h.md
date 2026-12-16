# `src/data/battle_frontier/trainer_hill.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_frontier/trainer_hill.h`, `include/trainer_hill.h`, `include/constants/trainer_hill.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — le fichier est suivi comme modification du fork et conserve les données maintenues pour le port; les changements récents vérifiés concernent surtout les ressources binaires des maps (`INCBIN`) plutôt qu’une nouvelle logique SDL2 dans ce header.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient toutes les configurations statiques des défis Trainer Hill: une variante JP inutilisée, puis Normal, Variety, Unique et Expert. Chaque défi fournit un entête `TrainerHillChallenge`, puis quatre étages `TrainerHillFloor` sauf pour le mode JP qui déclare deux étages; chaque étage contient deux dresseurs, leurs équipes, leur discours Easy Chat, les indices de dresseur et les données binaires de metatiles/collisions.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/trainer_hill.c:80`; `SetUpDataStruct` lit le tableau `sChallengeData` dans `src/trainer_hill.c:203-209`, puis copie l’entête de challenge immédiatement suivi de ses étages dans `sHillData` (`src/trainer_hill.c:347-360`). Le placement des données est donc strictement consécutif.
- **Structures & état global :** `TrainerHillChallenge` porte le nombre de dresseurs/étages et un checksum; `TrainerHillFloor` porte deux IDs de dresseur, deux `TrainerHillTrainer`, puis `TrainerHillFloorMap`; `TrainerHillFloorMap` encode les metatiles, collisions colonnes-majoritaires, coordonnées, directions et portées des dresseurs (`include/trainer_hill.h:18-32`).
- **Fonctions clés :** aucune fonction locale. Les données sont consommées par `SetUpDataStruct`, `CopyTrainerHillTrainerText`, `FillHillTrainerParty`, `GetTrainerHillOpponentClass`, `GenerateTrainerHillFloorLayout` et les chemins de récompenses dans `src/trainer_hill.c`.
- **Interactions avec le reste du dépôt :** dépend des constantes `NUM_TRAINER_HILL_*`, `HILL_*`, des espèces/objets/attaques, des messages Easy Chat, de `struct BattleTowerPokemon` et des binaires `graphics/trainer_hill/maps_*/*.bin`. Ces binaires sont chargés via `INCBIN_U8`/`INCBIN_U16` dans ce fichier.
- Les trois macros de 4 bits imposent une plage nominale 0–15 aux coordonnées, directions et portées et doivent rester cohérentes avec les champs u8 de `TrainerHillFloorMap`.

```mermaid
flowchart LR
    Save[Mode sauvé] --> Challenge[sChallengeData]
    Challenge --> Copy[SetUpDataStruct copie challenge + floors]
    Copy --> Floor[Étages / dresseurs / équipes]
    Floor --> Layout[Grille et objets Trainer Hill]
    Floor --> Battle[Équipes et textes de combat]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique confirmé après vérification des entêtes, des 16 étages JP/actifs, des quatre modes réguliers et des fichiers binaires référencés. Le risque structural déjà documenté côté code vient de la dépendance à la disposition contiguë `challenge.floors[0]` dans `src/trainer_hill.c:347-360`, mais ce header respecte actuellement l’ordre attendu.

## 5. Oublis & parties incomplètes
- Faible — `src/data/battle_frontier/trainer_hill.h:12-354`, symboles `sChallenge_JPDefault`, `sFloors_JPDefault`: deux étages japonais sont explicitement inutilisés par les entêtes normales et conservés uniquement pour compatibilité JP/E-Reader; ils ne sont pas référencés par `sChallengeData` (`src/trainer_hill.c:203-209`).

## 6. Code bizarre / à revoir
- Faible — `src/data/battle_frontier/trainer_hill.h:3432-3433`, symbole `sFloors_Unique` étage 3: les IDs sont déclarés dans l’ordre inverse `trainerNum1 = 56`, `trainerNum2 = 55`, contrairement à toutes les autres séquences de floors qui progressent par ordre croissant. L’historique confirme que cette donnée existe depuis l’origine du fichier, sans preuve locale qu’il s’agisse d’une erreur ou d’un ordre voulu.
