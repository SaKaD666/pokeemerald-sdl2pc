# `pokedex_area_region_map.c`

## 1. Carte d'identité
- **Fichiers :** `include/pokedex_area_region_map.h`, `src/pokedex_area_region_map.c`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu pour le comportement; les derniers changements sont liés à l’outil INCGFX et à la notation moderne des pointeurs.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce pair charge les graphismes de la carte région utilisée par l’écran Pokédex des zones de rencontre, configure son BG et expose les fonctions de visibilité, défilement vertical et libération.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/pokedex_area_screen.c:611` appelle `LoadPokedexAreaMapGfx` lors de l’ouverture de l’écran; `TryShowPokedexAreaMap` attend que les buffers temporaires soient disponibles avant d’afficher le BG.
- **Structures & état global :** `PokedexAreaMapTemplate` décrit `bg`, `offset`, `mode` et un champ `unk` jamais lu: `include/pokedex_area_region_map.h:4-10`. `sPokedexAreaMapBgNum` conserve le numéro de BG dans EWRAM.
- **Fonctions clés :** `LoadPokedexAreaMapGfx` décompresse les graphics/tilemap standards 32×32, configure la palette 7, puis mémorise le BG. `TryShowPokedexAreaMap` joue le rôle de gate de décompression. `PokedexAreaMapChangeBgY` applique le décalage vertical en coordonnées BG.
- **Interactions avec le reste du dépôt :** appelé depuis `src/pokedex_area_screen.c:611-619,695` et libéré avec l’écran. Les assets proviennent de `graphics/pokedex/region_map*`.

```mermaid
flowchart LR
    A[Pokedex Area Screen] --> B[LoadPokedexAreaMapGfx]
    B --> C[BG3 graphics/tilemap]
    C --> D[TryShowPokedexAreaMap]
    D --> E[ShowBg]
    E --> F[Scroll/Free]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture du pair et vérification du seul appelant.

## 5. Oublis & parties incomplètes
- Le mode affine est explicitement inaccessible dans la configuration actuelle: seul `.mode=0` est fourni par `src/pokedex_area_screen.c:141-147`, tandis que la branche `mode != 0` documente elle-même son cas comme jamais atteint: `src/pokedex_area_region_map.c:31-38`.
- `PokedexAreaMapTemplate.unk` est explicitement non lu: `include/pokedex_area_region_map.h:9`.

## 6. Code bizarre / à revoir
- `SetBgAttribute(template->bg, BG_ATTR_TYPE, BG_TYPE_AFFINE)` est suivi d’un commentaire disant que `SetBgAttribute` ne permet pas de changer ce champ: `src/pokedex_area_region_map.c:35`.
- `Alloc(sizeof(sPokedexAreaMapBgNum))` alloue selon la taille du pointeur, pas selon `u8`; sur GBA cela alloue 4 octets et suffit au stockage, mais sur le port natif 64-bit cela alloue 8 octets pour une valeur `u8`: `src/pokedex_area_region_map.c:21-22,45`. Aucun débordement n’est démontré, mais le code exprime mal l’allocation. [À VÉRIFIER : taille Alloc native exacte et compteur d’allocations].
