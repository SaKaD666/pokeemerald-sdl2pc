# `back_pic_table.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/back_pic_table.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — les commits ajoutent 639 sprites dos modernes et 1255 entrées fallback, avec des pointeurs vers les assets Gen 4–9 lorsque disponibles.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit `gMonBackPicTable`, le catalogue des feuilles sprites dos compressées des Pokémon. Chaque entrée associe un `SPECIES_*` à un pointeur de données `.4bpp.lz`, à la taille standard `MON_PIC_SIZE` et au tag d'espèce.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** la table est lue pendant le chargement des Pokémon dos, notamment dans `src/trainer_pokemon_sprites.c`, `src/battle_anim_mons.c`, `src/battle_gfx_sfx_util.c`, les contests et les routines de décompression. Elle est aussi patchée dynamiquement par `src/platform/rom_graphics.c:292` à partir du header ROM.
- **Structures & état global :** `struct CompressedSpriteSheet` est construit avec la macro `SPECIES_SPRITE` dans `src/data.c:302`; le fichier contient 1695 entrées, dont 1256 avec pointeur nommé et 439 pointeurs `NULL`.
- **Fonctions clés :** aucune fonction n'est définie. `SPECIES_SPRITE(species, sprite)` initialise `{sprite, MON_PIC_SIZE, SPECIES_##species}`. Les loaders utilisent `LoadSpecialPokePic*` pour décompresser le sprite et appliquer les palettes.
- **Interactions avec le reste du dépôt :** dépend des constantes `SPECIES_*`, des symboles de `src/graphics.c` et du patch de la ROM SDL2; alimente les battles, contests, trainer sprites et décompressions.

```mermaid
flowchart LR
  Species[SPECIES_*] --> BackTable[src/data/pokemon_graphics/back_pic_table.h]
  Graphics[src/graphics.c] -->|gMonBackPic_*| BackTable
  BackTable --> Loaders[Battle/Contest/Trainer loaders]
  ROM[rom_header_gf + SDL2 patch] --> Loaders
```

## 4. Défauts, bugs & risques techniques
- Moyenne — 1255 entrées modernes sont ajoutées comme fallback, mais beaucoup utilisent `gMonBackPic_CircledQuestionMark` ou restent `NULL`; la présence d'une entrée ne garantit pas une ressource graphique propre à l'espèce.
- Moyenne — `src/platform/rom_graphics.c:292-305` patche la table depuis les offsets ROM natives. Cette opération peut remplacer les pointeurs compilés, ce qui masque les données locales dans certains builds; il faut vérifier les tailles réelles de chaque table patchée.
- Faible — 439 entrées historiques ont encore `NULL` et dépendent du chargement/patch ou des assets ROM, pas d'un pointeur SDL2 local vérifié.

## 5. Oublis & parties incomplètes
- Certaines formes modernes sont explicitement reliées à `gMonBackPic_CircledQuestionMark`, donc leur sprite n'est pas le sprite réel de la forme.
- La table contient 1695 entrées, incluant les IDs Unown étendus; elle dépasse légèrement l'espace `NUM_SPECIES=1667` pour couvrir les IDs de lettres historiques.

## 6. Code bizarre / à revoir
- Faible — les pointeurs modernes sont mélangés avec les 439 `NULL` historiques et les sprites `CircledQuestionMark`, sans champ indiquant explicitement si l'entrée est réelle, fallback ou patchée depuis la ROM.
