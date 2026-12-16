# `pokeblock.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokeblock.c`, `include/pokeblock.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation du viewport GBA/16:9, migration des frames/window du menu Pokébloc vers l’API graphique native et suppression des garde-fous GBA historiques.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère la boîte Pokéblocs: ouverture selon champ/combat/feed/lady, liste et pagination, informations des cinq saveurs/feel, actions utiliser/jeter/donner, échange des entrées et cleanup. Il expose aussi les fonctions de stockage, recherche d’emplacement libre, gain par nature et nom/flavor favori utilisées par Berry Blender, Safari, combat et Lilycove Lady.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `OpenPokeblockCase` alloue l’état puis appelle `CB2_InitPokeblockMenu`; celle-ci initialise BG, fenêtres, sprites, palette, liste et task. `Task_HandlePokeblockMenuInput` pilote liste/actions/swaps/toss puis `Task_FreeDataAndExitPokeblockCase` détruit les ressources et appelle le callback sauvé.
- **Structures & état global :** `sPokeblockMenu` contient tilemap, callback, actions, caseId, compteurs, items, listes noms, sprite case, lignes swap, scroll arrow et état swapping. `sSavedPokeblockData` conserve callback, ligne et offset. Les 40 Pokéblocs sont dans `gSaveBlock1Ptr->pokeblocks[]`.
- **Fonctions clés :** stockage `AddPokeblock/TryClearPokeblock/ClearPokeblocks/GetFirstFreePokeblockSlot`; gain `PokeblockGetGain`, flavor/feel/noms; UI `SetMenuItemsCountAndMaxShowed`, `UpdatePokeblockList`, `LimitMenuScrollAndRow`, `Task_HandlePokeblockMenuInput`, `UpdatePokeblockSwapMenu`; fermeture `Task_FreeDataAndExitPokeblockCase`.
- **Interactions avec le reste du dépôt :** appelé par `item_use.c`, battle Safari, Lilycove Lady, Berry Blender et le flux field; dépend de `use_pokeblock.c`, `pokeblock_feed.c`, `list_menu.c`, `menu.c`, `task.c`, `sprite.c`, `window.c`, `bg.c`, `safari_zone.c`, `lilycove_lady.c` et `berry_blender.c`.

```mermaid
flowchart TD
    A[OpenPokeblockCase] --> B[Allocate menu state]
    B --> C[Init BG/windows/sprites]
    C --> D[ListPokeblocks]
    D --> E[Select Pokeblock]
    E --> F[Action window]
    F --> G[Use field/battle/feeder/lady]
    F --> H[Toss/confirm]
    D --> I[Swap mode]
    G --> J[Callback/exit]
    H --> J
    I --> D
    J --> K[Free state/resources]
```

## 4. Défauts, bugs & risques techniques
- **Allocation principale sans garde.** `OpenPokeblockCase` alloue `sPokeblockMenu` puis initialise/déréférence immédiatement sans vérifier NULL à `src/pokeblock.c:447-475`. Une pression mémoire passe directement à une NULL dereference.
- **Swap alloue sans garde.** `SwapPokeblockMenuItems` alloue `struct Pokeblock` puis copie `pokeblocks[id1]/[id2]` sans test à `src/pokeblock.c:838-866` (approximate actual lines); échec mémoire ou indice invalide peut produire une déréférence nulle/hors table.
- **Supression par ID sans borne.** `TryClearPokeblock(u8 pkblId)` indexe `gSaveBlock1Ptr->pokeblocks[pkblId]` sans vérifier `pkblId < POKEBLOCKS_COUNT` à `src/pokeblock.c:1376-1389`. Les appelants passent souvent des IDs de liste, mais la fonction publique reste non sécurisée.
- **Noms et nature sans bornes.** `PokeblockCopyName` utilise directement `gPokeblockNames[color]` à `src/pokeblock.c:1416-1420`; `PokeblockGetGain` utilise `FLAVOR_COUNT * nature + flavor` sans borne sur `nature` à `src/pokeblock.c:1409-1414`. Une donnée corrompue peut lire hors des tables.

## 5. Oublis & parties incomplètes
- `PokeblockMenuStruct.unused[8]` est conservé sans usage identifié à `src/pokeblock.c:63-80`.
- Les branches de menu battle/feeder/lady conservent des cas contextuels mais les utilisations principales sont réparties dans plusieurs fichiers; aucune implémentation active supplémentaire n’est incomplète dans le fichier.

## 6. Code bizarre / à revoir
- L’état de scroll/ligne est global séparé de la task menu (`sSavedPokeblockData`) et réutilisé lors des retours champs à `src/pokeblock.c:82-97,1197-1200`.
- Les coordonnées 16:9, offsets de lignes, largeurs windows et tile positions sont codés en littéraux sans layout central à `src/pokeblock.c:300-445,980-1030`.
