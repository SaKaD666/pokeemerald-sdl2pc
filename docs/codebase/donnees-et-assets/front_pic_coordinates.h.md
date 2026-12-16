# `front_pic_coordinates.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/front_pic_coordinates.h`, `include/data.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — reformattage historique seulement; aucune coordonnée explicite n’a été ajoutée pour les 1255 espèces/formes modernes.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier décrit, pour chaque Pokémon historique, la zone visible réelle dans son cadre frontal 64×64 et son offset vertical depuis le bas du cadre. `gMonFrontPicCoords` alimente le placement des sprites, les limites utilisées par les animations de combat, les effets de mouvement et plusieurs écrans hors combat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/data.c:321` inclut la table. Elle est lue par `battle_anim_mons.c`, `battle_main.c`, `pokemon_jump.c` et `trade.c`, notamment lors du calcul des dimensions, des points haut/bas ou de `y_offset`.
- **Structures & état global :** `struct MonCoords` contient `u8 size` et `u8 y_offset` dans `include/data.h:24-33`. `MON_COORDS_SIZE(width,height)` encode largeur/hauteur arrondies en blocs de 8 bits; `GET_MON_COORDS_WIDTH/HEIGHT` les décodent.
- **Fonctions clés :** aucune fonction n’est définie dans ce fichier. Les consommateurs utilisent surtout `gMonFrontPicCoords[species]`, les attributs `BATTLER_COORD_ATTR_HEIGHT/WIDTH/LEFT/RIGHT/TOP/BOTTOM/RAW_BOTTOM` dans `src/battle_anim_mons.c:2259-2275`, ainsi que des lectures directes de `y_offset` dans les jeux de transition.
- **Interactions avec le reste du dépôt :** les constantes `SPECIES_*` indexent la table; elle complète les pixels et animations frontaux. Le sprite est créé dans des templates comme `sSpriteTemplates_MoveEffectMons` dans `battle_anim_mons.c:2126`; les échanges lisent directement `y_offset` dans `trade.c:3516-3516,3885-3885,4002-4002,4395-4395`.

```mermaid
flowchart LR
  Species[SPECIES_*] --> Coords[front_pic_coordinates.h]
  Coords --> Battle[battle_anim_mons.c]
  Coords --> Jump[pokemon_jump.c]
  Coords --> Trade[trade.c]
  Battle --> Placement[Position/dimensions sprite frontal]
```

## 4. Défauts, bugs & risques techniques
- Critique — seules 440 espèces/entrées sont explicitement coordonnées dans `src/data/pokemon_graphics/front_pic_coordinates.h:5-447`; les 1255 espèces modernes/formes (IDs 412–1666) n’ont aucune entrée dédiée et reçoivent les zéros implicites du tableau C.
- Critique — pour une espèce moderne, `coords->size = 0` fait renvoyer 0 par `GET_MON_COORDS_WIDTH/HEIGHT` dans `include/data.h:31-33`, puis `battle_anim_mons.c:2262-2275` calcule des positions limites à partir d’une largeur/hauteur nulle. `y_offset = 0` place aussi certaines transitions avec une base non calibrée.
- Moyenne — `gMonFrontPicCoords[species]` est lu directement dans `trade.c` et `pokemon_jump.c` sans garde locale pour les espèces hors couverture; les espèces modernes peuvent donc produire des offsets zéro au lieu d’un fallback dédié.

## 5. Oublis & parties incomplètes
- Critique — aucune coordonnée frontale n’est fournie pour Torterra, Sprigatito, Pecharunt ou les autres espèces modernes. La table s’arrête à Chimecho puis aux Unown historiques dans `src/data/pokemon_graphics/front_pic_coordinates.h:400-447`.
- Aucune vérification `_Static_assert` ne garantit la correspondance entre `NUM_SPECIES`, la taille maximale du tableau et le nombre d’entrées explicites.

## 6. Code bizarre / à revoir
- Faible — comme les autres tables Pokémon sparse, ce fichier dépend entièrement des initialisateurs désignés C; les trous modernes deviennent des `{0,0}` implicites sans commentaire ni marqueur de placeholder.
- Faible — `MON_COORDS_SIZE` encode largeur/hauteur dans un seul octet. Les coordonnées modernes auraient besoin d’une valeur validée, mais aucune table de génération ou d’inférence n’est présente pour éviter des données oubliées.
