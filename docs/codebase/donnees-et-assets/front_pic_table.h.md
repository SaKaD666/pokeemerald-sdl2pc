# `front_pic_table.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/front_pic_table.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — un commit du fork ajoute 639 sprites modernes/formes (Gen 4–9), puis conserve/fournit des fallbacks question mark pour beaucoup d’autres entrées modernes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit `gMonFrontPicTable[]`, le catalogue des feuilles `.4bpp.lz` utilisées pour les sprites Pokémon frontaux dans les battles, les contests, les échanges, le Pokenav et les autres écrans. Chaque entrée associe une constante `SPECIES_*` à un pointeur compressé, à `MON_PIC_SIZE` et à l’ID d’espèce.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/data.c:302-321` définit `SPECIES_SPRITE` puis inclut cette table. Les loaders passent `&gMonFrontPicTable[species]` à `LoadSpecialPokePic*` depuis `src/battle_anim_mons.c:2081-2091`, `src/trainer_pokemon_sprites.c:65-70`, `src/pokenav_conditions.c:534-538`, `src/trade.c:3876-3878` et les contests.
- **Structures & état global :** `struct CompressedSpriteSheet` est initialisé par `SPECIES_SPRITE(species,sprite) = [SPECIES_##species] = {sprite, MON_PIC_SIZE, SPECIES_##species}` dans `src/data.c:302`. `MON_PIC_SIZE` est la taille standard des feuilles frontales.
- **Fonctions clés :** aucune fonction n’est définie dans ce fichier. `SPECIES_SPRITE` construit uniquement les entrées du tableau; les fonctions `LoadSpecialPokePic*` décompresse la feuille, appliquent les transformations/hub et la palette.
- **Interactions avec le reste du dépôt :** les pointeurs sont produits dans `src/graphics.c`/les assets de `src/data/graphics/pokemon.h`; la table est patchée depuis la ROM pour les premières 412 espèces dans `src/platform/rom_graphics.c:16,291-295`. Les animations et coordonnées frontales sont auditées séparément dans `front_pic_anims.h` et `front_pic_coordinates.h`.

```mermaid
flowchart LR
  Species[SPECIES_*] --> Table[front_pic_table.h]
  Assets[gMonFrontPic_*] --> Table
  ROM[ROM header table] --> Patch[RomGraphics_Init]
  Patch --> Table
  Table --> Loaders[Battle/Contest/Trade/Pokenav]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — 616 entrées modernes utilisent `gMonFrontPic_CircledQuestionMark` au lieu d’un sprite propre à l’espèce, et 440 autres entrées historiques/modernes sont à `NULL` dans `src/data/pokemon_graphics/front_pic_table.h:1-1698`. Cela garantit seulement une représentation fallback ou l’absence de données locales, pas un sprite réel.
- Moyenne — `src/platform/rom_graphics.c:291-295` ne patch que `MON_SPRITE_TABLE_COUNT = 412` espèces depuis les offsets ROM. Les centaines d’entrées modernes ajoutées au-delà de 411 restent donc principalement dépendantes des pointeurs locaux ou du fallback question mark.
- Faible — les pointeurs réels, les placeholders question mark et les `NULL` sont mélangés sans métadonnée distinguant la provenance; un build peut sembler couvert alors que l’espèce affiche un symbole circulaire.

## 5. Oublis & parties incomplètes
- Critique vis-à-vis du contenu graphique — 1255 entrées modernes sont présentes, mais un grand nombre utilise le placeholder `CircledQuestionMark` et les sprites propres ne sont pas vérifiés forme par forme.
- Les Unown étendus jusqu’à `SPECIES_UNOWN_QMARK` restent principalement `NULL`, avec 440 pointeurs nuls au total selon cette table.
- Aucune vérification `_Static_assert` ne garantit que chaque espèce jusqu’à `NUM_SPECIES` possède un pointeur réel ou explicitement reconnu comme fallback.

## 6. Code bizarre / à revoir
- Faible — les `SPECIES_*` modernes sont mélangés entre pointeurs nommés, `CircledQuestionMark` et `NULL`, sans champ ou convention indiquant quelle catégorie a été vérifiée.
- Faible — `MON_SPRITE_TABLE_COUNT=412` dans `src/platform/rom_graphics.c:16` reste une limite historique GBA tandis que `NUM_SPECIES=1667`; le patch SDL2 ne couvre donc pas explicitement les nouvelles espèces.
