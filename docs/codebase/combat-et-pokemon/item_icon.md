# `src/item_icon.c`

## 1. Carte d'identité
- **Fichiers :** `src/item_icon.c`, `include/item_icon.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — gardes contre les icônes/palettes NULL, agrandissement du buffer de décompression à `0x800`, puis prise en charge du patch runtime depuis la ROM originale sous SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module décompresse les graphismes 32×32 des objets, les transforme de l'organisation source en une feuille 4×4, charge la palette associée et crée les sprites d'icône standards ou personnalisés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les appels viennent des menus objets, shops, PC, Pyramid Bag, Storage System et field specials via `AddItemIconSprite()` ou `AddCustomItemIconSprite()`.
- **Structures & état global :** deux buffers EWRAM temporaires; `gItemIconTable[ITEMS_COUNT+1][2]` contient paires `{tuiles, palette}`; le patch SDL2 remplit cette table depuis une ROM GBA.
- **Fonctions clés :** allocation/libération des buffers temporaires; conversion 3×96 vers 3×128 lignes; création standard/personnalisée; normalisation de `ITEM_LIST_END` vers l'icône de retour et des IDs hors plage vers l'objet vide.
- **Interactions avec le reste du dépôt :** dépend de `malloc.c`, `decompress.c`, `sprite.c`, `graphics.c`, `platform/rom_graphics.c`; appelée par `item_menu_icons.c`, `shop.c`, `player_pc.c`, `battle_pyramid_bag.c`, `berry_crush.c`, `pokemon_storage_system.c`, `field_specials.c`.

```mermaid
flowchart LR
  Caller[Menu / Shop / PC] --> Add[AddItemIconSprite]
  Add --> Lookup[GetItemIconPicOrPalette]
  Lookup --> Table[gItemIconTable]
  Table --> Decompress[LZDecompressWram]
  Decompress --> Copy[CopyItemIconPicTo4x4Buffer]
  Copy --> Load[LoadSpriteSheet/Palette]
  Load --> Sprite[CreateSprite]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/platform/rom_graphics.c:80-88,302`: `PatchItemIconTable()` lit exactement `ITEM_ICON_COUNT=ITEMS_COUNT+1` offsets depuis la ROM originale; si la ROM source ne fournit pas cette plage étendue, les pointeurs modernes peuvent rester NULL ou être mal alignés.
- Moyenne — `src/item_icon.c:119-126,164-172`: après allocation du `spriteTemplate`, le code ne vérifie pas son pointeur avant `CpuCopy16`/`spriteTemplate->tileTag`; un échec mémoire peut produire un déréférencement nul.
- Faible — `src/item_icon.c:178-185`: `which` n'est pas borné à `0..1`; un appel externe avec une autre valeur lit hors de la ligne `gItemIconTable[itemId][which]`.

## 5. Oublis & parties incomplètes
- Faible — `src/data/item_icon_table.h:1`: les entrées modernes sont initialisées à `NULL`/`NULL` dans la table C; elles dépendent entièrement du patch ROM SDL2 pour retrouver les assets.
- Faible — les fonctions créent un sprite à `(0,0)` puis les appelants déplacent/configurent l'affichage; aucune validation centrale de `CreateSprite()` n'est effectuée ici.

## 6. Code bizarre / à revoir
- Faible — `src/item_icon.c:178-183`: `ITEM_LIST_END=0xFFFF` est transformé en `ITEMS_COUNT`, tandis que tout autre ID supérieur est ramené à `ITEM_NONE`, deux sentinelles avec des chemins graphiques différents.
- Faible — `src/item_icon.c:56-68,72-75`: les buffers sont alloués/libérés à chaque création de sprite; une succession d'icônes dépend d'allocation fragmentaire répétée et d'une reprise globale des pointeurs par les deux fonctions appelantes.
