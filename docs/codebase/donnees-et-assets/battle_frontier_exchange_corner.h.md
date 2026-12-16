# `src/data/battle_frontier/battle_frontier_exchange_corner.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_frontier/battle_frontier_exchange_corner.h`, consommé depuis `src/field_specials.c`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ce fichier est une donnée Battle Frontier modifiée historiquement avec le fork; les changements récents visibles portent surtout sur son renommage/son intégration au code de boutique.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce bloc fournit les quatre catalogues de marchandises du Battle Frontier Exchange Service Corner: décorations de première gamme, décorations rares, vitamines et objets tenus. Il fournit aussi les textes de description associés. Les catalogues sont terminés par `ITEM_LIST_END` (`0xFFFF`) pour représenter l’option Exit.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** le bloc est inclus directement dans `FillFrontierExchangeCornerWindowAndItemIcon()` ([src/field_specials.c:2981](/home/sakad/Botis/pokeemerald-sdl2pc/src/field_specials.c:2981)). Les tableaux sont donc locaux au domaine de cette fonction lors de la compilation et sont consultés à chaque changement de sélection du menu déroulant.
- **Structures & état global :** quatre tableaux `u16` pour les IDs de décoration/objet, quatre tableaux de pointeurs `const u8 *` pour les descriptions. Aucun état global n’est déclaré dans ce fichier.
- **Fonctions clés :** aucune fonction; les données sont consommées par `FillFrontierExchangeCornerWindowAndItemIcon()`, qui affiche la description et charge l’icône correspondante.
- **Interactions avec le reste du dépôt :** les IDs décorations viennent de `DECOR_*`, les objets de `ITEM_*`, et les textes sont définis dans `data/maps/BattleFrontier_ExchangeServiceCorner/scripts.inc` puis exposés via `include/strings.h`. Le menu lui-même est configuré dans `src/field_specials.c` ([src/field_specials.c:2292](/home/sakad/Botis/pokeemerald-sdl2pc/src/field_specials.c:2292), [src/field_specials.c:2422](/home/sakad/Botis/pokeemerald-sdl2pc/src/field_specials.c:2422)).

```mermaid
flowchart LR
    S[Script Exchange Service Corner] --> M[Menu scrollable field_specials.c]
    H[src/data/battle_frontier/battle_frontier_exchange_corner.h] --> F[Fill...WindowAndItemIcon]
    M --> F
    F --> D[Descriptions texte]
    F --> I[Décorations ou objets]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié. Les quatre tableaux de prix/options du menu contiennent exactement les mêmes nombres d’entrées que leurs tableaux d’items plus l’option Exit; les limites sont imposées par `tNumItems` dans `src/field_specials.c:2292-2332`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Lorsque l’entrée Exit est sélectionnée, les tableaux décorations passent `ITEM_LIST_END` à `ShowFrontierExchangeCornerItemIcon()` au lieu de charger directement une décoration ([src/field_specials.c:2992](/home/sakad/Botis/pokeemerald-sdl2pc/src/field_specials.c:2992), [src/field_specials.c:3005](/home/sakad/Botis/pokeemerald-sdl2pc/src/field_specials.c:3005)). `AddItemIconSprite()` retourne normalement `MAX_SPRITES` si `0xFFFF` n’a aucune ressource, ce qui est le comportement attendu pour ne pas afficher d’icône; cette indirection reste moins explicite qu’une garde directe mais n’a pas produit de crash confirmé ([src/item_icon.c:86](/home/sakad/Botis/pokeemerald-sdl2pc/src/item_icon.c:86)).
