# `still_front_pic_table.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/still_front_pic_table.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — le fork rend les entrées explicites `const` en `NULL` dans le bloc initial; surtout, il charge dynamiquement cette table depuis la ROM GBA native.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier construit `gMonStillFrontPicTable[]`, une variante de catalogue frontal utilisée pour afficher des sprites statiques sans passer obligatoirement par la feuille animée normale. Dans le dépôt actuel, son unique usage confirmé est le mini-jeu Pokémon Jump dans `src/pokemon_jump.c:2733-2739`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/data.c:304-306` inclut la table. `RomGraphics_Init()` patche ses pointeurs depuis l’offset ROM `0x301418` dans `src/platform/rom_graphics.c:304`. Lors de Pokémon Jump, `CreatePokeJumpMonSprite()` passe l’entrée correspondante à `HandleLoadSpecialPokePic()` dans `src/pokemon_jump.c:2733-2739`.
- **Structures & état global :** c’est un tableau `struct CompressedSpriteSheet` construit par `SPECIES_SPRITE` dans `src/data.c:302`. Chaque entrée contient le pointeur de feuille, `MON_PIC_SIZE` et le tag d’espèce.
- **Fonctions clés :** aucune fonction n’est définie dans ce fichier. `PatchCompressedSheetTable()` lit une adresse ROM pour remplacer `.data`; `HandleLoadSpecialPokePic()` décompresse la feuille statique dans le buffer du sprite.
- **Interactions avec le reste du dépôt :** dépend du même système de sprites Pokémon que `front_pic_table.h`, mais reste indépendant du catalogue frontal animé. Les entrées historiques jusqu’à l’Unown sont toutes `NULL` localement et dépendent du patch ROM.

```mermaid
flowchart LR
  Species[SPECIES_*] --> Still[still_front_pic_table.h]
  ROM[ROM 0x301418] --> Patch[PatchCompressedSheetTable]
  Patch --> Still
  PokemonJump[pokemon_jump.c] --> Still
  Still --> Loader[HandleLoadSpecialPokePic]
```

## 4. Défauts, bugs & risques techniques
- Critique — la table contient seulement 440 entrées, toutes à `NULL` dans `src/data/pokemon_graphics/still_front_pic_table.h:1-446`. Elle ne couvre pas les espèces modernes supérieures à 411 dans `NUM_SPECIES=1667`.
- Critique — Pokémon Jump indexe directement `gMonStillFrontPicTable[monInfo->species]` dans `src/pokemon_jump.c:2735-2739`. Pour une espèce moderne 412–1666, il lit hors des 440 éléments du tableau; selon le contexte mémoire, cela peut lire une zone adjacente comme `CompressedSpriteSheet` ou produire un accès hors-bande.
- Moyenne — `RomGraphics_Init()` tente de patcher 412 entrées dans `src/platform/rom_graphics.c:16,304`, mais les 28 entrées entre les IDs historiques 412–439 ne sont pas explicitement distinguées des Unown externes; aucune vérification n’empêche le décalage des indices.
- Faible — sans ROM native disponible, toute entrée reste `.data = NULL`, donc le chargement spécial ne reçoit aucun sprite statique local.

## 5. Oublis & parties incomplètes
- Critique — aucune entrée `SPECIES_TURTWIG` à `SPECIES_CUSTOM_END` n’est déclarée dans cette table. Toute espèce moderne est absente du catalogue statique.
- Critique — aucune garde `species < ARRAY_COUNT(gMonStillFrontPicTable)` n’est visible dans `pokemon_jump.c` avant l’accès.
- Aucun fallback question mark ou sprite local n’est fourni; les 440 entrées sont intégralement `NULL`.

## 6. Code bizarre / à revoir
- Faible — ce fichier a été reformatté en ajoutant le mot `const`, mais son contenu reste un long catalogue entièrement nul. Le fichier donne l’impression d’une couverture 440 espèces alors que les données proviennent entièrement du patch ROM.
