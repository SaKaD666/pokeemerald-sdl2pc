# `item_icon_table.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/item_icon_table.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ajoutée comme table RAM mutable initialisée à `NULL`; le fork charge ensuite les pointeurs depuis la ROM native via `PatchItemIconTable`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier définit `gItemIconTable`, la table bidimensionnelle reliant chaque objet, plus l'icône spéciale de retour au champ, à deux pointeurs : les données graphiques de l'icône et sa palette. Il alimente les sprites d'icônes affichés dans les sacs, magasins, stockage PC et interfaces de combat liées aux objets.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/item_icon.c:14` inclut ce header dans la compilation de `item_icon.c`. Au démarrage SDL2, `src/platform/sdl2.c:457` appelle `RomGraphics_Init()`, qui appelle `PatchItemIconTable` à `src/platform/rom_graphics.c:302`.
- **Structures & état global :** `gItemIconTable[ITEMS_COUNT + 1][2]` est globale. Sa première dimension couvre les IDs 0 à `ITEMS_COUNT` inclus; sa seconde contient l'icône index 0 et la palette index 1. Toutes les entrées sont initialisées à `{NULL, NULL}` dans `src/data/item_icon_table.h:1-406`.
- **Fonctions clés :** `PatchItemIconTable` lit huit octets par objet à l'offset ROM `0x614410`, traduit les pointeurs GBA en adresses natives avec `RomPtr`, puis remplit les deux colonnes uniquement si la valeur ROM est non nulle: `src/platform/rom_graphics.c:80-92`. `GetItemIconPicOrPalette` normalise `ITEM_LIST_END` vers `ITEMS_COUNT`, remplace les IDs hors plage par zéro et sélectionne la colonne demandée: `src/item_icon.c:178-185`.
- **Interactions avec le reste du dépôt :** `ITEMS_COUNT` vaut 503 dans `include/constants/items.h:547`; `ITEM_LIST_END` est aussi une constante du même catalogue. Les appelants utilisent les résultats dans `src/item_icon.c:99-100,145-146` pour créer les sprites, et dans le stockage Pokémon via `src/pokemon_storage_system.c:9300-9308`.

```mermaid
flowchart LR
    A[ROM GBA] -->|table à 0x614410| B[RomGraphics_Init]
    B --> C[PatchItemIconTable]
    C --> D[gItemIconTable]
    D --> E[GetItemIconPicOrPalette]
    E --> F[AddItemIconSprite / stockage PC]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- Dépendance de portage à surveiller, sans bug démontré: `src/platform/rom_graphics.c:302` utilise un offset ROM BPEE fixe pour remplir toute la table. Un autre jeu ROM ou un offset incorrect laisse les entrées à `NULL`, mais les fonctions de sprites détectent déjà l'absence de données et rejettent la création: `src/item_icon.c:102-105,148-151`.

## 5. Oublis & parties incomplètes
- Rien à signaler dans la table elle-même. Toutes les entrées sont explicitement initialisées et les valeurs absentes sont attendues avant le patch ou pour les objets sans ressource dans la ROM native.

## 6. Code bizarre / à revoir
- La table est entièrement écrite comme une suite de `{NULL, NULL}` avec de nombreux identifiants objets historiques; cette apparence représente le stockage patchable du fork, pas des icônes de compilation absentes: `src/data/item_icon_table.h:1-406`, `src/platform/rom_graphics.c:80-92`.
