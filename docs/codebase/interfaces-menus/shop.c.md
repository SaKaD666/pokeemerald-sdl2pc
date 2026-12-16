# `shop.c`

## 1. Carte d'identité
- **Fichiers :** `include/shop.h`, `src/shop.c`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation native 16:9 du menu achat, corrections de baseBlocks et nouveaux redraw/map tilemaps
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair implémente les Pokémarts ordinaires et les boutiques de décoration. Il construit les menus BUY/SELL/QUIT, affiche les stocks, quantités, prix et description, confirme les achats, ajoute objets/décorations au sac/inventaire, retire les pièces et retourne au script ou à l’écran vente.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CreatePokemartMenu()`/`CreateDecorationShop1Menu()`/`CreateDecorationShop2Menu()` configurent `sMartInfo`, les articles et le callback script. `CreateShopMenu()` crée la fenêtre Buy/Sell/Quit. BUY bascule vers `CB2_InitBuyMenu()` après un fade.
- **Structures & état global :** `sMartInfo` conserve callback, actions, liste, nombre, fenêtre et type mart. `sShopData` contient tilemaps, coût total, pagination, quantité max, tâches de flèches et sprites icône. `gMartPurchaseHistory` sert au Smart Shopper TV.
- **Fonctions clés :** `SetShopItemsForSale()` compte jusqu’au sentinelle; `BuyMenuBuildListMenuTemplate()` construit liste/noms; `Task_BuyMenu()` sélectionne achat; `Task_BuyHowManyDialogueHandleInput()` ajuste quantité; `BuyMenuTryMakePurchase()` ajoute l’objet/décoration; `BuyMenuSubtractMoney()` retire les pièces; `ExitBuyMenu()` libère et retourne au champ.
- **Interactions avec le reste du dépôt :** utilise sac, inventaire décorations, argent, TV Smart Shopper, menus/listes/fenêtres, icônes objets/décorations, map/metatiles, weather/object events et scripts.

```mermaid
flowchart TD
  A[CreatePokemartMenu/Decoration] --> B[CreateShopMenu]
  B --> C[Task_ShopMenu]
  C -->|Buy| D[Fade + CB2_InitBuyMenu]
  D --> E[Task_BuyMenu]
  E --> F{Enough money}
  F -->|Non| G[Message puis liste]
  F -->|Oui| H[Choose quantity]
  H --> I[BuyMenuTryMakePurchase]
  I --> J[AddBagItem/DecorationAdd]
  J --> K[BuyMenuSubtractMoney]
  K --> L[Return item list]
  C -->|Sell| M[CB2_GoToSellMenu]
  C -->|Quit| N[Unlock + callback script]
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `CB2_InitBuyMenu()` alloue `sShopData` puis déréfence plusieurs champs immédiatement sans vérifier `AllocZeroed()`: `src/shop.c:600-619`. Une pénurie heap provoque un crash.
- **Critique — confirmé:** `BuyMenuBuildListMenuTemplate()` alloue `sListMenuItems` et `sItemNames` puis déréférence les pointeurs sans vérifier leur retour: `src/shop.c:656-677`. Les deux allocations peuvent échouer indépendamment et provoquer une écriture hors/NULL.
- **Faible — confirmé:** `CreateShopMenu()` appelle `AddWindow()` sans vérifier `WINDOW_NONE` avant `SetStandardWindowBorderStyle()`/`PrintMenuTable()`: `src/shop.c:365-393`. Une panne de fenêtre peut indexer hors `gWindows`.
- **Faible — confirmé:** `SetShopItemsForSale()` compte en lisant jusqu’au premier zéro sans borne ni vérification du pointeur `items`: `src/shop.c:400-412`. Un appel non terminé par un sentinelle peut lire hors la liste appelante.

## 5. Oublis & parties incomplètes
- `BuyMenuTryMakePurchase()` ajoute l’objet au sac avant le retrait des pièces; si `RemoveMoney()` échoue, l’objet reste malgré aucun comportement de rollback direct vérifiable dans cette fonction.
- `Task_BuyHowManyDialogueInit()` calcule `GetMoney()/sShopData->totalCost` sans garde locale que `totalCost != 0`: `src/shop.c:1110-1120`. Un prix décor/objet à zéro produirait une division par zéro si un tel article invalide atteint ce chemin.

## 6. Code bizarre / à revoir
- `ClearStdWindowAndFrameToTransparent(..., 2)` dans `Task_HandleShopMenuQuit()` contient une valeur littérale commentée comme incorrecte pour ne pas copier dans VRAM: `src/shop.c:435-442`.
