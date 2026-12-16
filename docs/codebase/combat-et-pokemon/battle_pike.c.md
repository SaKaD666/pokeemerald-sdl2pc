# `battle_pike.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_pike.c`, `include/battle_pike.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — principalement aucune modification fonctionnelle identifiable dans les derniers commits vérifiés; le fichier reste largement issu du code `pret`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente la logique spéciale de la Battle Pike: choix des types de salles, hints de la NPC, objet-events, doubles/single/hard battles, salles status/heal/NPC/wild, sauvegarde/pause, objets tenus, soins avant Pike Queen et génération des Pokémon sauvages/entraîneurs.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts Battle Pike appellent `CallBattlePikeFunction` via le système `special`; l’ID est lu dans `gSpecialVar_0x8004` et dispatché dans `sBattlePikeFunctions`. Les rencontres sauvages utilisent `TryGenerateBattlePikeWildMon`, appelée depuis `wild_encounter.c`.
- **Structures & état global :** variables IWRAM `sRoomType`, `sStatusMon`, `sStatusFlags`, `sInWildMonRoom`, `sNpcId`; données sauvages `PikeWildMon`, objets NPC `PikeRoomNPC`, listes hints, trainerIds/save frontier, party Pokémon, variables special/global battle.
- **Fonctions clés :** `SetRoomType`/`GetNextRoomType` choisissent une salle; `SetupRoomObjectEvents` prépare les objets/NPC/trainers; `TryInflictRandomStatus` inflige statut et soins; `PrepareOneTrainer`/`PrepareTwoTrainers` sélectionnent les trainers; `SetHintedRoom` produit le hint et la salle réelle; `TryGenerateBattlePikeWildMon` transforme les wild mons Pike; `SaveMonHeldItems`/`RestoreMonHeldItems` restaurent la party battle; `InBattlePike` détecte les maps Pike.
- **Interactions avec le reste du dépôt :** appelée depuis les scripts `data/scripts/battle_pike.inc`, les macros battle Pike, `wild_encounter.c`, `battle_setup.c`, `field_poison.c`, `party_menu.c`, `item_menu.c`, `start_menu.c` et les utilitaires Frontier. Dépend de `frontier_util.c`, `battle_setup.c`, `battle_tower.c`, `save.c`, `wild_encounter.c`, `event_data.c`, `party_menu.c` et des constants Battle Pike.

```mermaid
flowchart TD
  Script[script Battle Pike] --> Call[CallBattlePikeFunction]
  Call --> Room[SetRoomType/GetNextRoomType]
  Room --> Hint[SetHintedRoom]
  Room --> Objects[SetupRoomObjectEvents]
  Objects --> Trainer[PrepareOne/TwoTrainer]
  Objects --> NPC[GetNPCRoomGraphicsId]
  Room --> Status[TryInflictRandomStatus]
  Wild[wild_encounter.c] --> Generate[TryGenerateBattlePikeWildMon]
  Generate --> Enemy[EnemyParty gEnemyParty0]
  Save[Save/restore] --> Held[Selected party held items]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/battle_pike.h:37-66`, `src/battle_pike.c:542-545` : `CallBattlePikeFunction` indexe directement `sBattlePikeFunctions[gSpecialVar_0x8004]` sans vérifier la plage 0–28.
- Critique — `src/battle_pike.c:1438-1457` : `PrepareTwoTrainers` écrit le deuxième dresseur dans `trainerIds[curChallengeBattleNum - 2]`. Au premier combat double, si `curChallengeBattleNum` vaut 1, l’expression vaut `-1`; le tableau est ensuite indexé avec cet entier signé, donc hors limites.
- Moyenne — `src/battle_pike.c:1078-1091,1354-1369` : `GetNextRoomType` et `SetHintedRoom` allouent `roomCandidates` puis peuvent accéder au tableau sans vérifier `AllocZeroed` ni gérer `numRoomCandidates == 0`.
- Moyenne — `src/battle_pike.c:618-713` : `GetBattlePikeData` et `SetBattlePikeData` n’ont aucun case default pour les clés `8005`; une clé inconnue laisse le résultat ou la sauvegarde inchangés silencieusement.
- Moyenne — `src/battle_pike.c:871-957` : `TryInflictRandomStatus` peut être bloqué par les immunités de tous les Pokémon encore en vie, puis dépend entièrement du tirage suivant d’un autre statut avant de choisir une cible.
- Moyenne — `src/battle_pike.c:1538-1541,1594-1610` : `pikeHintedRoomIndex` et `gSpecialVar_0x8007` servent directement d’indices dans la table 6×3 et `selectedPartyMons[i] - 1` sans validation locale.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_pike.c:717-725` : `PikeDummy1` et `PikeDummy2` sont des handlers actifs du dispatch mais ne contiennent aucune instruction.
- Faible — `src/battle_pike.c:1100-1103` : `GetInWildMonRoom` est conservée avec `UNUSED` et aucun appel actif n’a été identifié.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_pike.c:1411-1457` : `PrepareTwoTrainers` utilise des boucles `do/while` sans borne sur le nombre de tentatives et des indices historiques différents pour les deux trainers; une pool insuffisante peut rendre la terminaison dépendante d’un arrangement de données.
- Moyenne — `src/battle_pike.c:1016-1091,1334-1373` : la génération de salles utilise des tableaux booléens, allocations temporaires, hints et remplacements vers NPC; une petite machine à candidats serait plus sûre et lisible.
