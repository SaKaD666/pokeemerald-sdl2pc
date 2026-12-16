# `item_use.c`

## 1. Carte d'identité
- **Fichiers :** `src/item_use.c`, `include/item_use.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — correction spécifique Corde Sortie/Dig: suppression de la consommation avant confirmation de `StartEscapeRopeFieldEffect`, utilisation du reset natif `Overworld_ResetStateAfterDigEscRope`, renommage/privatisation de la task et export supprimé du header. Initialisation stylistique `Mail` modernisée.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient les callbacks qui exécutent l’effet d’un objet hors combat ou en combat. Il gère vélo, canne à pêche, Itemfinder, cases/Berry powder, baies, TM/HM, répulsif, Corde Sortie, objets soins/stats/EV, Poké Balls, Rappel/Fluffy Tail et cas particuliers Enigma. Il relie les menus Sac/Partie aux scripts, déplacements, Pokémon, combat et sauvegarde.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les fonctions `ItemUseOutOfBattle_*` et `ItemUseInBattle_*` sont récupérées via les tables d’objets puis appelées par `item_menu.c`, `party_menu.c` ou les contrôleurs battle avec `gSpecialVar_ItemId`/l’ID courant. Les objets menant à un autre écran utilisent `SetUpItemUseCallback`, puis ferment le Sac via `Task_FadeAndCloseBagMenu` ou la pyramide via `CloseBattlePyramidBag`; les actions champ peuvent passer par `SetUpItemUseOnFieldCallback` puis `sItemUseOnFieldCB` après fondu.
- **Structures & état global :** `sItemUseOnFieldCB` est un callback champ statique en EWRAM. `gItemUseCB` reçoit les callbacks de traitement Pokémon. `gSpecialVar_ItemId` identifie l’objet, `gTasks[taskId].data[3]` signifie utilisation d’un objet clé enregistré, `data[4]` porte le type Berry Enigma. Les tableaux `sItemUseCallbacks` et `sUseTMHMYesNoFuncTable` branchent transition écran et confirmation TM/HM.
- **Fonctions clés :** `SetUpItemUseCallback/SetUpItemUseOnFieldCallback` orchestrent les transitions; `ItemfinderCheckForHiddenItems`/`CheckForHiddenItemsInMapConnection` cherchent les objets cachés; `RemoveUsedItem` retire un objet, construit le texte « utilisé » et met à jour la poche ou la liste Pyramid; `ItemUseOutOfBattle_TMHM` confirme puis installe `ItemUseCB_TMHM`; les fonctions Berry, Escape Rope, Bike et Rod verrouillent/déverrouillent correctement l’avatar selon les chemins.
- **Interactions avec le reste du dépôt :** appelé par `item_menu.c`, `party_menu.c`, `battle_controller_player.c`, `battle_pyramid_bag.c`; dépend de `item.c`, `pokemon.c`, `party_menu.c`, `battle_main.c`, `bike.c`, `field_*`, `overworld.c`, `script.c`, `berry.c`, `coins.c`, `berry_powder.c`, `pokeblock.c`, `mail.c` et les callbacks de sauvegarde.

```mermaid
stateDiagram-v2
    [*] --> SelectItem
    SelectItem --> ImmediateEffect: Cas Caisse/Berry powder/CannotUse
    SelectItem --> PartyMenu: Médicaments/TM/HM/EV/RareCandy
    SelectItem --> FieldTransition: Vélo/Canne/Itemfinder/Berry/Wailmer
    SelectItem --> BattleEffect: Potion/Poké Ball/Fluffy Tail/Stat
    PartyMenu --> ApplyPokemonEffect
    ApplyPokemonEffect --> RemoveOneItem
    FieldTransition --> FieldCallback
    FieldCallback --> ScriptOrMovement
    BattleEffect --> RemoveOneItem
    RemoveOneItem --> RefreshBagOrPyramid
    ImmediateEffect --> CloseItemMessage
    RefreshBagOrPyramid --> FadeClose
```

## 4. Défauts, bugs & risques techniques
- **Index callback hors tables validé seulement par commentaire.** `SetUpItemUseCallback` soustrait 1 au type puis indexe `sItemUseCallbacks[type]` à `src/item_use.c:101-113`, sans garde locale. Le commentaire indique explicitement un risque UB pour les types `ITEM_USE_MAIL`/`ITEM_USE_BAG_MENU`, mais les objets mal construits peuvent atteindre ce chemin avec un index hors tableau.
- **Absence de garde sur le callback champ enregistré.** `SetUpItemUseOnFieldCallback` appelle `sItemUseOnFieldCB(taskId)` pour un objet enregistré à `src/item_use.c:118-124`, mais ce pointeur global peut rester NULL si l’objet enregistré ne dispose pas d’un callback champ valide. Les appels enregistrés sont limités à certains key items, mais aucun test uniforme ne protège le pointeur.
- **Directions Itemfinder potentiellement hors table.** `Task_UseItemfinder` transforme `playerDirToItem` en index `sClockwiseDirections[playerDirToItem - 1]` à `src/item_use.c:282-287`, après `GetDirectionToHiddenItem`. `GetDirectionToHiddenItem` ne devrait retourner que quatre directions, mais aucun garde ne confirme que le résultat est dans `DIR_NORTH..DIR_WEST` avant soustraction/indexation.
- **Dernier type Enigma Berry mal initialisé en cas de branche par défaut.** `ItemUseOutOfBattle_EnigmaBerry` affecte `tEnigmaBerryType = ITEM_USE_BAG_MENU` pour les effets inconnus à `src/item_use.c:1080-1083`, puis `SetUpItemUseCallback` récupère `ITEM_USE_BAG_MENU - 1` sans entrée dans `sItemUseCallbacks` et peut donc indexer hors la table/retourner un callback invalide. Ce cas est précisément couvert par le commentaire de risque à `src/item_use.c:80-82`.

## 5. Oublis & parties incomplètes
- **Sacred Ash explicitement inutilisé en combat.** `ItemUseInBattle_SacredAsh` est déclarée comme « Unused. Sacred Ash cannot be used in battle » mais conserve une implémentation complète à `src/item_use.c:1024-1029`.
- **Export de task de Corde Sortie retiré.** La task `Task_UseDigEscapeRopeOnField` qui était publique n’est plus dans le header; le fork la remplace par une task privée à `src/item_use.c:896-907` et `include/item_use.h`. Cette suppression est cohérente avec le changement, mais confirme qu’aucun appel externe ne doit subsister.
- **Fonction en combat sans contexte explicite.** `ItemUseOutOfBattle_EnigmaBerry` conserve un grand switch de type d’effet, mais certains cas tombent sur `ITEM_USE_BAG_MENU` via une valeur sans callback de transition dédiée à `src/item_use.c:1069-1084`.

## 6. Code bizarre / à revoir
- **Table de callbacks implicitement indexée par enum.** `sItemUseCallbacks` utilise les enum `ITEM_USE_* - 1` comme indices à `src/item_use.c:82-88`, tandis que `ITEM_USE_MAIL/BAG_MENU` sont absents. L’alignement dépend donc directement des valeurs constantes, sans tableau sparse/commentaire invariant central.
- **Double dépôt de callbacks champ.** `sItemUseOnFieldCB` est une variable globale statique modifiée avant chaque callback champ à `src/item_use.c:76,118-124,200-202` et au fil des fonctions vélo/objet/Berry. Cela masque l’ownership du callback et peut réutiliser une ancienne fonction si un chemin l’omet.
- **Champs Task génériques.** Les tâches utilisent `data[3]` pour l’enregistrement, `data[4]` pour le type Enigma et `data[8]` pour les délais de répulsif/flûte à `src/item_use.c:67-69,879-894,980-986,1069-1084`; les macros locales réduisent l’indirection, mais aucun type/état dédié ne rend les invariants explicites.
