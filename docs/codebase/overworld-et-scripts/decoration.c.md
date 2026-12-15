# `decoration.c`

## 1. Carte d'identité
- **Fichiers :** `src/decoration.c`, `include/decoration.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — les fenêtres décorations utilisent `WINDOW_BASE_BLOCK_AUTO` et `DrawStdWindowFrame` sous `PLATFORM_SDL2` (`src/decoration.c:264-303,550-566`); migration des graphiques vers `INCGFX`; `ELEVATION_INVALID` remplace `-1/0xFFFF` pour les élévations décoratives.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module implémente le PC décorations des bases secrètes et de la chambre du joueur. Il gère catégories/inventaire, placement et retrait des objets, rendu des icônes et métatuiles, restrictions de surface/mur/élévation, échanges Trader et réarrangement des décorations présentes sur la carte.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `DoSecretBaseDecorationMenu` est créé depuis `secret_base.c`; `DoPlayerRoomDecorationMenu` depuis `player_pc.c`; `ShowDecorationCategoriesWindow` depuis le Trader. `decoration_inventory.c` initialise les inventaires via `InitDecorationContextItems`. `secret_base.c` et les fonctions script réaffichent les décorations sauvegardées avec `ShowDecorationOnMap`.
- **Structures & état global :** `gCurDecorationItems`, `gCurDecorationIndex`, `sDecorationContext`, les tampons d'indices de la base/chambre, les positions et les données graphiques sont conservés en EWRAM. `gDecorations[]` contient permission, forme, catégorie, prix, description et métatuiles; `gDecorationInventories[]` contient les objets possédés par catégorie.
- **Fonctions clés :** `DoSecretBaseDecorationMenu`/`DoPlayerRoomDecorationMenu` sont les points d'entrée des menus. `InitDecorationContextItems` branche le contexte sur base ou chambre. Les handlers catégories/items placent/toss/retournent les objets. `CanPlaceDecoration` vérifie sol, murs, interactions objet, position initiale du joueur et permission. `PlaceDecoration` écrit les métatuiles et met à jour le contexte sauvegardé. `AttemptMarkDecorUnderCursorForRemoval` identifie les décorations sous le curseur, puis `Task_PutAwayDecoration` restaure les métatuiles originales. `AddDecorationIconObject` crée les sprites d'icône selon la table graphique ou l'objet décoratif.
- **Interactions avec le reste du dépôt :** `secret_base.c`, `decoration_inventory.c`, `player_pc.c`, `trader.c`, `shop.c`, `field_specials.c`, `fieldmap.c`, `field_camera.c`, `event_object_movement.c`, `menu.c`, `list_menu.c` et les données `data/decoration/*`. [`field_player_avatar.c`](./field_player_avatar.c.md) fournit l'avatar tandis que `secret_base.c` fournit la carte/base active.

```mermaid
flowchart TD
    A[Secret base or player room PC] --> B[Decoration context init]
    B --> C[Category menu]
    C --> D[Owned decoration list]
    D --> E{Place, put away or toss}
    E -- Place --> F[Validate shape and tile permissions]
    F -- valid --> G[Write metatiles and save context]
    F -- invalid --> H[Display cannot place]
    E -- Put away --> I[Find decor under cursor]
    I --> J[Restore original metatiles]
    E -- Toss --> K[Remove from inventory]
```

## 4. Défauts, bugs & risques techniques
- **Faible — index public décorations non borné dans `ShowDecorationOnMap`** (`src/decoration.c:1265-1299`) : cette fonction reçoit un `u16 decoration` mais ne vérifie pas `decoration < NUM_DECORATIONS` avant les dispatchs `gDecorations[decoration]`. Les appelants connus viennent de sauvegardes/cartes valides, mais une corruption de sauvegarde ou données de carte invalides peut provoquer une lecture hors table dans `ShowDecorationOnMap_`.
- **Faible — positions compactées sur 4 bits** (`src/decoration.c:1713-1714`, `src/decoration.c:2512-2513`) : les coordonnées décoratives sont encodées sur un octet comme `(x << 4) | y`, donc l'emplacement d'origine est limité à 0–15 sur chaque axe. Cette convention correspond aux bases secrètes normales, mais une base ou une carte étendue dépassant cette plage serait tronquée silencieusement lors du placement/réaffichage.

## 5. Oublis & parties incomplets
- Les formes `DECORSHAPE_3x1` et `DECORSHAPE_1x3` sont commentées comme inutilisées dans `include/decoration.h:18,25`, et leurs branches existent néanmoins dans le placement/réarrangement. Elles ne constituent pas un chemin incomplet confirmé.
- Rien d'autre à signaler : les menus, placements, retraits et icônes sont reliés à des appelants actifs.

## 6. Code bizarre / à revoir
- **Faible — sous-système très grand et beaucoup d'états statiques** (`src/decoration.c:107-127`) : le fichier combine menus, sprites, carte, sauvegarde et réarrangement dans près de 2 700 lignes avec de nombreux buffers EWRAM; une refonte modulaire serait possible, mais elle n'est pas nécessaire pour l'exécution actuelle.
- **Faible — changements SDL2 locaux** (`src/decoration.c:264-303,550-566`) : les fenêtres utilisent deux stratégies de base selon `PLATFORM_SDL2`, renforçant la divergence port/GBA et nécessitant un test visuel sur les deux build modes.
