# `item_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/item_menu.c`, `include/item_menu.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — ajout d’un septième système de poche moderne avec 7/8 poches selon le fork, extension des capacités à 999 objets, adaptation du layout à 320×180, redimensionnement du tilemap/du bandeau de poche et corrections du point indicateur et du passage sous l’indice de poche.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente le menu Sac complet : chargement graphique, affichage des poches et objets, navigation dans les listes, échange des objets, menus contextuels, utilisation/toss/vente/dépôt, échange avec les autres sous-écrans et tutoriel Wally. Il sert aussi de passerelle entre le champ, les combats, les boutiques, les scripts Berry et les écrans PC/partie.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `GoToBagMenu` alloue `gBagMenu`, mémorise `gBagPosition.location/pocket/exitCallback`, puis installe `CB2_Bag`. `SetupBagMenu` initialise les BG, graphismes, fenêtres, listes et tâches sur 21 états principaux; `CB2_BagMenuRun` exécute les tâches/sprites/palettes et `Task_CloseBagMenu` restaure l’écran appelant ou le nouvel écran via `newScreenCallback`.
- **Structures & état global :** `gBagMenu` contient la tilemap de menu, IDs sprites/fenêtres, fichier de swap, pointeur des actions contextuelles, compteurs par poche, état graphique et masque de poche. `gBagPosition` conserve la localisation, poche courante, positions curseur/scroll et callback de sortie. Les deux listes utilisent `EWRAM_DATA` (`sListBuffer1/sListBuffer2`) et les pochettes viennent de `gBagPockets` dans la sauvegarde. `sTempWallyBag` sauvegarde temporairement médecine/boules, poche et positions pour le tutoriel.
- **Fonctions clés :** `SetupBagMenu`/`LoadBagMenu_Graphics`/`LoadBagMenuTextWindows` initialisent l’écran; `UpdatePocketItemList` trie/compacte les poches et construit leurs compteurs; `LoadBagItemListBuffers` alimente `ListMenu`; `Task_BagMenu_HandleInput` gère navigation/poche/objet; `OpenContextMenu` choisit les actions selon emplacement/poche; `StartItemSwap`/`DoItemSwap` déplacent les emplacements; `Task_RemoveItemFromBag`, `SellItem` et `TryDepositItem` appliquent les modifications réelles.
- **Interactions avec le reste du dépôt :** appelé depuis `start_menu.c`, `battle_controller_player.c`, `party_menu.c`, `player_pc.c`, `shop.c`, `berry.c`, `berry_blender.c`, `berry_crush.c`, scripts Wally/Lilycove/Apprentice. Dépend de `item.c`, `item_use.c`, `item_menu_icons.c`, `list_menu.c`, `menu.c`, `window.c`, `task.c`, `sprite.c`, `bg.c`, `palette.c`, `save.c`, `party_menu.c`, `shop.c`, `battle_pyramid_bag.c` et des écrans Berry/PC.

```mermaid
stateDiagram-v2
    [*] --> GoToBagMenu
    GoToBagMenu --> SetupBagMenu
    SetupBagMenu --> BagNavigation
    BagNavigation --> PocketSwitch: Gauche/Droite
    BagNavigation --> ItemSwap: SELECT
    BagNavigation --> ContextMenu: A
    PocketSwitch --> BagNavigation
    ItemSwap --> BagNavigation
    ContextMenu --> UseTossSellDeposit
    ContextMenu --> BagNavigation: Cancel
    UseTossSellDeposit --> BagNavigation
    BagNavigation --> FadeClose
    FadeClose --> CallerCallback
    FadeClose --> NewScreen
```

## 4. Défauts, bugs & risques techniques
- **Liste du sac allouée sans vérification.** `AllocateBagItemListBuffers` affecte `sListBuffer1` et `sListBuffer2` depuis `Alloc` sans vérifier les retours à `src/item_menu.c:962-965`. `SetupBagMenu` avance ensuite à `LoadBagItemListBuffers` à `src/item_menu.c:747-751`, puis les pointeurs sont déréférencés. Une allocation fragmentée/échouée peut provoquer un crash natif ou un comportement indéfini.
- **Buffer temporaire Wally alloué sans garde.** `PrepareBagForWallyTutorial` alloue `sTempWallyBag` puis copie immédiatement les poches et métadonnées à `src/item_menu.c:2434-2447`. Aucun test `NULL` n’empêche les accès après échec d’allocation.
- **Retour d’allocation principal déjà protégé.** `GoToBagMenu` vérifie le retour de `gBagMenu` à `src/item_menu.c:626-650`, ce qui fournit un fallback absent dans plusieurs autres allocations secondaires. Ce risque est confirmé mais reste dépendant de la disponibilité mémoire du runtime.

## 5. Oublis & parties incomplètes
- **Fenêtre de message du Sac potentiellement dupliquée.** `WIN_MESSAGE` est commentée « Identical to ITEMWIN_MESSAGE. Unused? » à `src/item_menu.c:104-105`; cette fenêtre du template principal n’est pas clairement reliée à un chemin actif.
- Rien d’autre de bloquant identifiant un stub ou TODO dans le fichier.

## 6. Code bizarre / à revoir
- **Duplicate code statique mort.** Dans `OpenContextMenu`, le cas `BATTLEITEMS_POCKET` contient un premier bloc d’affectation puis un second bloc identique juste après le `break` à `src/item_menu.c:1772-1777`; le second n’est jamais atteint et devrait être supprimé ou remplacé par une branche valide.
- **Indexation large non centralisée.** `MAX_POCKET_ITEMS` combine littéralement sept maxima de poches avec `+1` à `src/item_menu.c:48-55`, puis `LoadBagItemListBuffers` parcourt les slots sans garde sur les deux buffers. Une modification future du nombre de poches/capacité peut requérir une mise à jour synchronisée du calcul, du tableau de sauvegarde et du buffer.
- **Champ état avec réserves inutilisées.** `sTempWallyBag` contient `unused` à `src/item_menu.c:122`, tandis que `BagMenu` contient plusieurs `unused1/unused2/unused3` dans `include/item_menu.h:100-111`; ces champs hérités du layout GBA compliquent les tests de taille/alignement mais n’ont pas été démontrés comme utilisés par SDL2.
