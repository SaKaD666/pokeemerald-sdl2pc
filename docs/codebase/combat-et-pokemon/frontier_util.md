# `src/frontier_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/frontier_util.c`, `include/frontier_util.h`, `include/constants/frontier_util.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Modifié — plusieurs bornes ont été ajoutées pour les parties Frontier et les parcours maps/battle ont été migrés dans le port natif. Les données et routines principales restent issues de l'écosystème pokemerald/pokemerald-expansion.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module centralise les routines utilitaires du Battle Frontier: états de challenge, sauvegarde/restauration des équipes, streaks, symboles, Battle Points, trainers, textes et Pokémon des Frontier Brains, résultats des installations, Hall of Fame, TV, enregistrement de battle et validation d'éligibilité.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CallFrontierUtilFunc()` est appelé par les scripts via les variables `gSpecialVar_0x8004..8006`; les autres getters sont appelés depuis battle, party_menu, recorded_battle, maps et routines de création de Pokémon.
- **Structures & état global :** `FrontierBrainMon` décrit espèces, objet, IV, nature, EV et moves des Brains; `sFrontierBrainsMons`, les tables d'apparition, trainer IDs, objets graphiques et textes sont statiques ROM. La sauvegarde Frontier est manipulée via `gSaveBlock2Ptr->frontier`, les parties via `gPlayerParty`/`gSaveBlock1Ptr`.
- **Fonctions clés :** dispatch `sFrontierUtilFuncs[]`, getters/setters de challenge, symboles/streaks, `CheckPartyIneligibility()`, `CreateFrontierBrainPokemon()`, `GetFronterBrainSymbol()`, affichage des résultats/ranking hall et sauvegarde/restauration Frontier.
- **Interactions avec le reste du dépôt :** appelé depuis les scripts, `battle_*`, `battle_records.c`, `recorded_battle.c`, `party_menu.c`, `overworld.c`, `start_menu.c`, `scrcmd.c`, `new_game.c` et les maps Frontier. Dépend fortement des constantes `battle_frontier.h`, `frontier_util.h`, données trainers, items, moves, event objects et sauvegarde.

```mermaid
flowchart LR
  Script[scripts / specials] --> Dispatch[CallFrontierUtilFunc]
  Dispatch --> Data[Get/Set FrontierData]
  Dispatch --> Party[Save/Validate Party]
  Dispatch --> Results[Facility Results]
  Dispatch --> Brain[Frontier Brain routines]
  Battle[battle facilities] --> Brain
  PartyMenu[party_menu] --> Eligibility[CheckPartyIneligibility]
  Eligibility --> Save[gSaveBlock2Ptr->frontier]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/frontier_util.c:787-790`: `CallFrontierUtilFunc()` utilise `gSpecialVar_0x8004` comme index direct de `sFrontierUtilFuncs[]` sans bornes ni garde `ARRAY_COUNT`; une valeur script corrompue peut appeler hors-table.
- Moyenne — `src/frontier_util.c:2401-2428`: `SaveGameFrontier()` alloue `sizeof(struct Pokemon) * PARTY_SIZE` sans vérifier `AllocZeroed()`; sur allocation nulle, le fichier continue avec des écritures/déréférences dans le buffer.
- Moyenne — `src/frontier_util.c:2468-2518`: les getters Frontier Brain utilisent `facility = VarGet(VAR_FRONTIER_FACILITY)` puis indexent `sFrontierBrainTrainerIds[]`/`sFrontierBrainsMons[][][]` sans confirmer que la facility est dans `NUM_FRONTIER_FACILITIES`.

## 5. Oublis & parties incomplètes
- Faible — `src/frontier_util.c:2387-2393`: la suppression des records du Hall conserve une branche UBFIX avec pointeur zéro/array local comme contournement historique de l'UB; ce mécanisme reste actif selon les macros.
- Faible — `src/frontier_util.c:679-681`: `gFrontierBannedSpecies[]` termine avec `0xFFFF`, mais les fonctions appelantes s'appuient sur cette sentinelle sans garder séparément sa longueur logique.

## 6. Code bizarre / à revoir
- Faible — `src/frontier_util.c:889-894`: `SetSelectedPartyOrder()` borne correctement la boucle mais mélange `ClearSelectedPartyOrder`, les flags sauvegardés et `ReducePlayerPartyToSelectedMons()` sans API plus haut niveau.
- Faible — `src/frontier_util.c:2387-2393`: `ClearRankingHallRecords()` introduit `ZERO=0`/`emptyId[]` selon UBFIX pour passer une ID à une API qui attend vraisemblablement un pointeur, documentant directement un ancien UB.
