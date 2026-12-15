# `roamer.c`

## 1. Carte d'identité
- **Fichiers :** `src/roamer.c`, `include/roamer.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — le statut du Pokémon errant utilise désormais une variable locale `u32` sous `BUGFIX` avant `SetMonData`, évitant une écriture potentiellement trop petite dans le champ u8 vers l'API u32.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier maintient Latias ou Latios errant en Hoenn: espèce, statistiques, PV, statut, position courante et historique des cartes du joueur. Il décide des déplacements entre ensembles de routes, tente les rencontres sauvages dans les cartes où il est présent et synchronise l'état du Pokémon avec la sauvegarde après combat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `InitRoamer` est appelé pour initialiser le choix Latias/Latios. À chaque chargement ou changement de carte, `overworld.c` appelle `UpdateLocationHistoryForRoamer` puis `RoamerMove` ou `RoamerMoveToOtherLocationSet`. `wild_encounter.c` appelle `TryStartRoamerEncounter`; `battle_main.c` met à jour les PV/statut à la fin du combat.
- **Structures & état global :** `ROAMER` pointe vers `gSaveBlock1Ptr->roamer` (`struct Roamer`). `sRoamerLocation[2]` conserve groupe/numéro, avec le groupe fixé à 0 par `ROAMER_MAP_GROUP`; `sLocationHistory[3][2]` garde les cartes récentes du joueur. La table `sRoamerLocations` décrit 20 ensembles de routes.
- **Fonctions clés :** `InitRoamer` crée Latias/Latios niveau 40; `RoamerMove` choisit localement avec 1/16 chance de changer d'ensemble; `RoamerMoveToOtherLocationSet` choisit un nouvel ensemble; `TryStartRoamerEncounter` teste 1 chance sur 4 sur la carte courante; `UpdateRoamerHPStatus` sauvegarde PV/statut puis déplace; `GetRoamerLocation` fournit la position à la Pokédex.
- **Interactions avec le reste du dépôt :** Dépend d'`event_data.c`, `pokemon.c`, `random.c`, `overworld.c`, `wild_encounter.c`, `battle_main.c` et `pokedex_area_screen.c`. La structure est définie dans `include/global.h:662-675`.

```mermaid
flowchart LR
  A[New game / InitRoamer] --> B[ROAMER actif + position]
  C[Changement de carte] --> D[Historique joueur]
  D --> E[RoamerMove / déplacement de set]
  E --> F[Position dans sRoamerLocation]
  G[Rencontre sauvage] --> H[TryStartRoamerEncounter]
  H -->|25%| I[CreateRoamerMonInstance]
  J[Fin combat] --> K[UpdateRoamerHPStatus]
```

## 4. Défauts, bugs & risques techniques
- **Risque moyen — boucles avec softlock potentiel :** `RoamerMoveToOtherLocationSet` boucle jusqu'à trouver un premier groupe différent dans `src/roamer.c:127-145`, tandis que `RoamerMove` boucle jusqu'à trouver une carte valide dans `src/roamer.c:149-183`. Les commentaires documentent explicitement les cas de table pouvant transformer ces boucles en softlocks si les ensembles sont modifiés.
- **Risque faible — statut BUGFIX désactivé par défaut :** sans `BUGFIX`, `CreateRoamerMonInstance` passe directement `&ROAMER->status` à `SetMonData(MON_DATA_STATUS)` dans `src/roamer.c:193-210`; ce pointeur u8 est lu par une API attendue u32, avec ajout historique de cool/beauty/cute comme octets adjacents. Le fork conserve le correctif derrière une macro désactivée par défaut.

## 5. Oublis & parties incomplètes
- `ROAMER_MAP_GROUP` est fixé à 0 malgré un champ de groupe conservé dans `sRoamerLocation` et `struct Roamer` dans `src/roamer.c:10-19`; aucune autre région/multiplication de groupes n'est prise en charge.

## 6. Code bizarre / à revoir
- Les boucles infinies `while (1)` sont contrôlées uniquement par les propriétés de la table `sRoamerLocations`, sans garde de nombre d'essais ni reconstruction possible en cas de donnée corrompue: `src/roamer.c:127-145,149-183`.
- Le correctif historique repose sur `#ifdef BUGFIX` dans `src/roamer.c:193-210`, alors que `include/config.h:48` laisse la macro commentée par défaut.
