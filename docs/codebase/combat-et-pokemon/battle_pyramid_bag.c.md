# `battle_pyramid_bag.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_pyramid_bag.c`, `include/battle_pyramid_bag.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — adaptation du menu au 16:9/large tilemap, palette/background allocés par le port; traitement principal conservé du moteur prét.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit le menu sac Battle Pyramid limité à dix emplacements, avec quantités, description, échange d’objets, lancement d’action field/battle/party/toss, stockage des objets tenus des Pokémon et retour vers les écrans battle/party/start menu.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `GoToBattlePyramidBagMenu`/`CB2_PyramidBagMenuFromStartMenu` ouvrent un callback de chargement progressif; `UpdatePyramidBagList` reconstruit la liste; les tâches gèrent input, contexte, toss, échange et fermeture.
- **Structures & état global :** `PyramidBagMenu` contient tuiles, sprites, fenêtres, curseurs, liste ListMenu et strings; `PyramidBagMenuState` conserve callback, location, scroll/cursor. Le stockage réel est `gSaveBlock2Ptr->frontier.pyramidBag.itemId/quantity` pour le mode lvl courant.
- **Fonctions clés :** `UpdatePyramidBagList` compact et compte les slots; `SetBagItemsListTemplate` construit les noms; `Task_HandlePyramidBagInput` traite sélection/cancel/swap; `OpenContextMenu` sélectionne les actions field/battle/toss; `PerformItemSwap` déplace deux slots; `TryStoreHeldItemsInPyramidBag` stocke les held items et rollback sur capacité insuffisante; `RemovePyramidBagItem`/`AddPyramidBagItem` manipulent le stockage via `item.c`.
- **Interactions avec le reste du dépôt :** appelée depuis [battle_pyramid.c](battle_pyramid.c.md), `party_menu.c`, `item_menu.c`, `item_use.c`, `item.c`, `start_menu.c` et les callbacks battle/party. Dépend de `list_menu.c`, `menu.c`, `menu_helpers.c`, `item.c`, `item_icon.c`, `bg.c`, `text_window.c` et du sac assets.

```mermaid
flowchart TD
  Open[Start/Party/Battle/Field] --> Go[GoToBattlePyramidBagMenu]
  Go --> Load[CB2_LoadPyramidBagMenu]
  Load --> List[UpdatePyramidBagList]
  List --> Input[Task_HandlePyramidBagInput]
  Input --> Context[OpenContextMenu]
  Context --> Use[Use field/battle]
  Context --> Give[Give to party]
  Context --> Toss[Choose/Toss quantity]
  Input --> Swap[PerformItemSwap]
  Swap --> Compact[Compact/UpdateList]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_pyramid_bag.c:1041-1044` : `IsValidMenuAction` utilise `actionTableId > menuActionsCount` au lieu de `>=`; elle autorise l’index égal à count, qui peut lire `menuActionIds[count]` hors du tableau contextuel.
- Moyenne — `src/item.c:736-806` : `AddPyramidBagItem` alloue deux tableaux sans vérifier NULL, puis copie 10 slots dans `newQuantities` u8. Une allocation échouée ou une quantité/count incohérente peut conduire à un dereference ou à un comportement incomplet.
- Faible — `src/battle_pyramid_bag.c:1374-1400` : `TryStoreHeldItemsInPyramidBag` réalloue des snapshots puis applique `AddBagItem` objet par objet; si un objet échoue, elle restaure les tableaux Bag mais aucune différenciation n’est faite pour vérifier avant l’opération que tous les held items peuvent tenir.
- Faible — `src/battle_pyramid_bag.c:707-737` : `MovePyramidBagItemSlotInList` utilise `s16 i` et `u8 from/to` sans validation. Un swap vers l’entrée Cancel peut produire un déplacement limité à l’index 10, hors du nombre réel d’items; le garde `tListPos == swapPos/-1` réduit mais ne borne pas directement la fonction.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_pyramid_bag.c:140-150,1041-1044` : `ACTION_DUMMY` reste une entrée sans callback et `sMenuActions`/grilles conservent des branches factices résiduelles.
- Faible — `src/battle_pyramid_bag.c:174,260,359,1442` : palette `COLORID_WHITE_BG`, template `MENU_WIN_2x3`, `OpenBattlePyramidBagInBattle` et `GetMenuActionWindowId` sont explicitement unused ou inutilisés dans les chemins actifs.
- Faible — `include/battle_pyramid_bag.h:43,50` : `unused1[4]` et `unused2[4]` sont conservés dans les structures menu sans rôle actif.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_pyramid_bag.c:740-781` : compactage du sac échange successivement les slots sans tables de buckets, en testant `i/j` jusqu’à remonter les ITEM_NONE/quantités zéro au bout du tableau.
- Faible — `src/battle_pyramid_bag.c:870-950` : les actions sont réparties entre menus 1x1/1x2/2x2 avec un `if menuActionsCount == 2*2` qui suppose que toute grille n’est pas 1x1/1x2; les conventions sont implicites.
