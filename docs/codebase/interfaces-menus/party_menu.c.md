# `party_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/party_menu.c`, `include/party_menu.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation 320x180/16:9, offset centrage GBA, correction warnings O3/LTO, ajout du follower; suppression ultérieure des chemins GBA dans l’historique récent.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente le menu Party central pour le champ, les objets, les usages en combat, les échanges, les concours, les méthodes, les garderies, les tuteurs, les évolutions et les menus Battle Frontier/Pyramid. Il rend les six slots, les sprites et informations Pokémon, les actions contextuelles, les confirmations, les swaps, les barres HP et les sous-flux d’objets/apprentissage.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `InitPartyMenu` alloue l’état interne puis initialise BG, sprites, windows et boxes. Une task principale reçoit le menu Type/layout/action/message et la machine `Task_HandleChooseMonInput`/les callbacks sélectionnent les actions. `Task_ClosePartyMenu` fade puis appelle l’exit callback après cleanup.
- **Structures & état global :** `gPartyMenu` expose menuType, layout, slotId/slotId2, action, item et données temporaires. `sPartyMenuInternal` conserve callbacks, actions, windows, palette buffer et tableaux temporaires. `sPartyMenuBoxes[PARTY_SIZE]` associe fenêtres et sprites à chaque slot. Plusieurs buffers EWRAM sont utilisés pour le sliding swap et les ordres bataille.
- **Fonctions clés :** `InitPartyMenu/ShowPartyMenu/ExitPartyMenu`; `RenderPartyMenuBox`; `HandleChooseMonInput`/`UpdateCurrentPartySelection`; dispatch `sCursorOptions`; swaps via `SwitchPartyMon`; callbacks objets `ItemUseCB_*`; apprentissage/déplacement/évolution; gestion held items/trade/daycare/minigames.
- **Interactions avec le reste du dépôt :** dépend fortement de `pokemon.c`, `pokemon_summary_screen.c`, `item.c`/`item_use.c`, `battle_*`, `trade.c`, `union_room.c`, `contest.c`, `evolution_scene.c`, `window.c`, `sprite.c`, `bg.c`, `menu.c`, `task.c`, `pokemon_icon.c`, `overworld.c` et `script.c`.

```mermaid
flowchart TD
    A[Caller InitPartyMenu] --> B[Allocate internal/boxes/BG]
    B --> C[Render 6 slots]
    C --> D[Handle selection]
    D --> E[Context action window]
    E --> F[Summary/Switch/Item/Moves/Trade]
    D --> G[Confirm/Cancel]
    F --> H[Close/fade]
    G --> H
    H --> I[Free windows/sprites/buffers]
    I --> J[Exit callback]
```

## 4. Défauts, bugs & risques techniques
- **Allocations Pokémon/tilemap sans contrôle.** `SwapPartyPokemon`, `SwitchSelectedMons`, `SwitchPartyMon`, `UpdatePartyToBattleOrder/FieldOrder` allouent des buffers puis déréférencent/imutilisent immédiatement sans vérifier NULL à `src/party_menu.c:1241-1250,2889-2895,3058-3068,6136-6153`. Une pression mémoire peut écrire via un pointeur nul.
- **Box allocation sans contrôle.** `InitPartyMenuBoxes` alloue `sPartyMenuBoxes` puis initialise immédiatement `PARTY_SIZE` éléments sans vérifier le pointeur à `src/party_menu.c:829-845`. Une échec d’allocation contamine tous les `RenderPartyMenuBox` suivants.
- **Slot selection reste indirectement dépendante de l’état parties.** `InitPartyMenu` teste uniquement que `slotId` reste sous `PARTY_SIZE` ou que l’espèce existe à `src/party_menu.c:526-529`; d’autres branches et boutons peuvent assigner `PARTY_SIZE/PARTY_SIZE+1` comme sentinelles sans borne uniforme autour de tous les usages `gPlayerParty[slot]`.
- **Créations de sprites et buffers de swap.** Les fonctions de création utilisent directement les IDs retournés et les deux allocations de tilemap peuvent être NULL à `src/party_menu.c:2889-2895,3058-3068`; une saturation sprite ou mémoire peut poursuivre les offsets/sliding avec des pointeurs invalides.

## 5. Oublis & parties incomplètes
- Spin Trade est explicitement non implémenté et normalement inaccessible; la branche Cancel utilise un texte alternatif seulement dans ce mode à `src/party_menu.c:2158-2167,3683-3685`.
- `PARTY_PAL_UNUSED`, `SpriteCB_BounceConfirmCancelButton`, plusieurs fonctions Switch/Choose debug sont conservées marquées UNUSED ou non appelées à `src/party_menu.c:160,4215-4218,6158-6160,6260-6261`.
- Deux branches `gPartyMenu.data[1] == 2` sont commentées comme never occurs dans les flux move-learning à `src/party_menu.c:4864-4868,4988-4992`.

## 6. Code bizarre / à revoir
- `PartyMenuInternal.data[16]` sert à de nombreux usages incompatibles (compteurs, move slots, window IDs, stats): les champs sont commentés comme multipurpose à `include/party_menu.h:8-18` et à `src/party_menu.c:196-211`.
- Les layouts mélange des tableaux fixes, sentinelles `PARTY_SIZE/PARTY_SIZE+1`, indices colonne gauche/droite et offset 16:9; les branches de navigation sont nombreuses et réutilisent `lastSelectedSlot`.
