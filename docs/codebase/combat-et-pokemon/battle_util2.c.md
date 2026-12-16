# `battle_util2.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_util2.c`, `include/battle_util2.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui. Un commit récent supprime une affectation historique de `gBattleResources` devenue dépendante du matching ROM et remplace par une branche vide commentée lorsqu’une allocation existe déjà. Le reste reste proche du code pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les utilitaires battle auxiliaires moins centraux que `battle_util.c` : allocation/libération de tous les buffers battle, recalcul d’amitié après KO, réordonnancement des équipes en multi-battle et tentative de réveillé/dégel dans Battle Palace.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AllocateBattleResources` est appelée par `battle_main.c` à l’initialisation du battle; `FreeBattleResources` est appelée aux sorties multiples de battle; `AdjustFriendshipOnBattleFaint` vient de `battle_script_commands.c`; les swaps d’équipe viennent des scripts/controleurs multi; `BattlePalace_TryEscapeStatus` est appelée depuis le script Palace.
- **Structures & état global :** `gBattleStruct`, `gBattleResources` et ses sous-buffers, les buffers link 0x200/size constants, buffers animation, Trainer Hill struct, party battle orders, `gBattleMons`, `gPlayerParty`, `gSaveBlock1Ptr` pour le secret base.
- **Fonctions clés :** allocation/libération centralisées; ajustement friendship selon niveau adverse; `SwitchPartyOrderInGameMulti` synchronise l’ordre party/battle; `BattlePalace_TryEscapeStatus` avance un état 0/1/2 pour sommeil puis gel.
- **Interactions avec le reste du dépôt :** appelé depuis `battle_main.c` et `battle_script_commands.c`; dépend de `malloc.c`, `party_menu.c`, `trainer_hill.c`, `event_data.c`, `battle_controllers.c`, `battle_scripts.h` et des structures du save.

```mermaid
flowchart TD
  Main[Battle init] --> Allocate[AllocateBattleResources]
  Allocate --> Struct[gBattleStruct]
  Allocate --> Resources[gBattleResources subbuffers]
  Allocate --> Link[Link & animation buffers]
  Script[Battle scripts] --> Friend[AdjustFriendshipOnBattleFaint]
  Script --> Switch[SwitchPartyOrderInGameMulti]
  Script --> Palace[BattlePalace_TryEscapeStatus]
  Exit[Battle exit] --> Free[FreeBattleResources]
  Free --> Struct
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/battle_util2.c:17-20` : `AllocateBattleResources` vérifie seulement `gBattleResources != NULL` et ne nettoie, ne réutilise ni ne retourne. Si elle est rappelée sans libération préalable, la branche ne protège rien puis toutes les allocations écrasent les anciens pointeurs et causent fuite et fuite double lors du free.
- Haute — `src/battle_util2.c:21-44` : aucune des allocations de `gBattleStruct`, `gBattleResources`, sous-buffers ou buffers link/animation n’est vérifiée. `AllocZeroed(NULL?)` puis chaque sous-pointeur est dereferencé dans `gBattleResources->...`, une allocation faible peut produire crash/null dereference.
- Moyenne — `src/battle_util2.c:77-107` : `AdjustFriendshipOnBattleFaint` derefère `gBattleMons` et `gBattlerPartyIndexes` avec `battler/opposingBattlerId` sans borne. L’ID opposant peut aussi être absent dans certains modes avant que le niveau soit lu.
- Faible — `src/battle_util2.c:109-123` : `SwitchPartyOrderInGameMulti` copie `gBattlePartyCurrentOrder` puis appelle `SwitchPartyMonSlots` avec des IDs issus de battle party et un argument fourni, sans validation finale avant l’échange.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_util2.c:17-20` : présence d’une branche sans code utile avec commentaires « assert here / didn’t compile » au lieu d’une garde réelle ou assertion portable.
- Aucun autre stub, TODO ou fonction vide identifié.

## 6. Code bizarre / à revoir
- Faible — `src/battle_util2.c:126-215` : `BattlePalace_TryEscapeStatus` utilise `gBattleCommunication[MULTIUSE_STATE]` comme state machine globale modifiée directement, puis teste `effect` 2 pour émettre les données; les valeurs 0/1/2 sont implicites sans constantes nommées.
