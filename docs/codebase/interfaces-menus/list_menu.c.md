# `list_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/list_menu.c`, `include/list_menu.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — coordonnées des flèches étendues à `u16`, remplacement des palettes OAM fixes par `SetSpritePaletteHandle`, et migration des curseurs/flèches vers les APIs graphiques modernes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente les listes génériques utilisées par les menus du sac, PC, boutiques, listes de soins, PokéNav et écrans de choix. Il conserve le scroll/curseur dans une Task, affiche les entrées dans une fenêtre, saute les headers, redessine ou déplace les lignes, crée les curseurs et flèches graphiques et retourne l’identifiant de l’élément choisi.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ListMenuInit` crée une Task contenant `struct ListMenu`, imprime les lignes visibles et initialise le curseur/callback. Les écrans appellent `ListMenu_ProcessInput` à chaque tick; `DestroyListMenuTask` sauvegarde éventuellement scroll/sélection puis retire la Task et son curseur objet.
- **Structures & état global :** `struct ListMenu` copie la configuration, `scrollOffset`, `selectedRow`, l’ID de Task objet et des champs historiques; il doit rester dans les données de Task. `gMultiuseListMenuTemplate` sert au menu Mystery Gift, `gListMenuOverride` contient les couleurs temporaires. Les structures locales pilotent les flèches de scroll et les curseurs outline/arrow.
- **Fonctions clés :** `ListMenuInitInternal` initialise l’état et imprime; `ListMenuUpdateSelectedRowIndexAndScrollOffset` calcule la nouvelle ligne/offset en évitant les headers; `ListMenuChangeSelection` applique redraw ou scroll; `ListMenu_ProcessInput` retourne A, B ou mouvement; `AddScrollIndicatorArrowPair` crée une paire de flèches animées; les fonctions `ListMenuAdd/Update/Remove*CursorObject` gèrent les curseurs OBJ modernes.
- **Interactions avec le reste du dépôt :** dépend de `menu.c`, `window.c`, `text.c`, `task.c`, `sprite.c`, `palette.c`, `decompress.c`, `malloc.c` et des données graphiques de scroll/cursor. Appelé massivement par `item_menu.c`, `player_pc.c`, `shop.c`, `decoration.c`, `secret_base.c`, `union_room.c`, `battle_pyramid_bag.c`, `party_menu.c` et les listes spécialisées.

```mermaid
flowchart TD
    A[ListMenuInit] --> B[CreateTask + copy template]
    B --> C[Print visible entries]
    C --> D[Draw cursor]
    D --> E[ListMenu_ProcessInput]
    E -->|A| F[items[scrollOffset+selectedRow].id]
    E -->|B| G[LIST_CANCEL]
    E -->|DPAD| H[ListMenuChangeSelection]
    H --> I[Update scroll/row]
    I --> J[Redraw or ScrollWindow]
```

## 4. Défauts, bugs & risques techniques
- **Sélection A sans borne finale.** `ListMenu_ProcessInput` calcule `scrollOffset + selectedRow` et indexe directement `template.items` lorsque A est pressé. `src/list_menu.c:392-402`, symbole `ListMenu_ProcessInput`. `ListMenuInitInternal` accepte des offsets/lignes externes sans normalisation complète locale, donc une initialisation invalide peut lire hors tableau.
- **Sous-capacité avec liste totale/modèle nul.** `ListMenuInitInternal` ne vérifie pas `totalItems=0` ni `items=NULL`; elle peut réduire `maxShowed=0` puis appeler le callback sur `items[scrollOffset+selectedRow]`. `src/list_menu.c:529-558`, symbole `ListMenuInitInternal`. La navigation fait aussi `totalItems - maxShowed` dans `ListMenuUpdateSelectedRowIndexAndScrollOffset`, ce qui peut souscrire si `totalItems < maxShowed`. `src/list_menu.c:694-756`.
- **Allocation outline sans vérification.** `ListMenuAddRedOutlineCursorObject` alloue `data->subspritesPtr` avec `Alloc` puis transmet le pointeur à `ListMenuSetUpRedOutlineCursorSpriteOamTable` et crée le sprite sans vérifier l’allocation ni le résultat sprite. `src/list_menu.c:1320-1350`, symbole `ListMenuAddRedOutlineCursorObject`.
- **Allocation/flèches/sprite sans contrôle d’échec.** `AddScrollIndicatorArrowPair` crée une Task et deux sprites; `ListMenuAddRedArrowCursorObject` crée aussi directement une Task/sprite puis déréférence `gSprites[data->spriteId]`. `src/list_menu.c:1084-1103,1388-1431`, symboles `AddScrollIndicatorArrowPair`/`ListMenuAddRedArrowCursorObject`. Les résultats inexistants ne sont pas transformés en `SPRITE_NONE` avant usage.
- **Setter/getter 64 bits incomplets.** Sous `VER_64BIT`, `ListMenuSetTemplateField` ne modifie pas les pointeurs callback et affiche seulement un printf à `src/list_menu.c:934-944`; `ListMenuGetTemplateField` est entièrement exclue à `src/list_menu.c:885-930`, tandis que son symbole reste déclaré dans `include/list_menu.h:135`. Les appels externes peuvent donc obtenir une API incohérente selon l’architecture.

## 5. Oublis & parties incomplètes
- `ListMenuInitInRect`, `ChangeListMenuPals`, `ChangeListMenuCoords`, `ListMenuTestInput`, `ListMenuOverrideSetColors`, `ListMenuGetTemplateField` et la Task de cursor outline sont marqués/ouvertement inutilisés. `src/list_menu.c:374-375,480-499,872-889,1222-1225`.
- `gListMenuOverride.field_2_2` est déclaré explicitement unused dans la structure commune. `src/list_menu.c:83-91`.
- Un cas de dessin `case 0` est rendu inaccessible dans `DoMysteryGiftListMenu` par le bloc `if (drawMode == 0)` précédent. `src/list_menu.c:323-342`, symbole `DoMysteryGiftListMenu`.

## 6. Code bizarre / à revoir
- `STATIC_ASSERT(sizeof(struct ListMenu) <= sizeof(((struct Task *)NULL)->data))` encode une contrainte historique de layout via un cast de pointeur Task. `src/list_menu.c:17-20`.
- Les offsets Mystery Gift utilisent un machine-state numérique 0/1/2 sans enum nommé, avec un `default` qui revient à l’initialisation. `src/list_menu.c:300-369`, symbole `DoMysteryGiftListMenu`.
- La red-outline cursor utilise des coordonnées OAM codées comme `x=136/rowWidth+128` et des sous-sprites dont les offsets négatifs sont encodés via unsigned+128. `src/list_menu.c:1227-1270`, symboles `ListMenuGetRedOutlineCursorSpriteCount`/`ListMenuSetUpRedOutlineCursorSpriteOamTable`.
