# `palette_table.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/palette_table.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — un commit ajoute 639 palettes modernes/formes (Gen 4–9), avec des placeholders `CircledQuestionMark` pour plusieurs formes non encore couvertes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit `gMonPaletteTable[]`, le catalogue des palettes normales compressées utilisées pour colorer les sprites de Pokémon. Il est consulté par les loaders battle, Pokenav, field effects et routines Pokémon lors de la sélection des couleurs normales selon l’espèce et la personnalité.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/data.c:303-321` définit `SPECIES_PAL` puis inclut cette table. `GetMonSpritePalFromSpeciesAndPersonality()` choisit normale ou shiny dans `src/pokemon.c:7857-7866`; `GetMonSpritePalStruct*` retourne la structure correspondante dans `src/pokemon.c:7869-7885`.
- **Structures & état global :** `SPECIES_PAL(species,pal) = [SPECIES_##species] = {pal, SPECIES_##species}` dans `src/data.c:303`. Chaque entrée est un `CompressedSpritePalette` contenant les données `.pal.lz` et le tag de palette.
- **Fonctions clés :** aucune fonction n’est définie dans ce fichier. Les fonctions Pokémon retournent `gMonPaletteTable[species].data` ou le pointeur complet `&gMonPaletteTable[species]`; `PatchCompressedPaletteTable()` peut remplacer `.data` depuis une ROM source.
- **Interactions avec le reste du dépôt :** les palettes sont utilisées avec `gMonFrontPicTable`, `gMonBackPicTable` et les palettes shiny. `src/platform/rom_graphics.c:293-294` patch les tables normale/shiny pour les premières 412 espèces. `src/event_object_movement.c:2237-2240` et `src/field_effect.c:933-934` utilisent aussi les structures.

```mermaid
flowchart LR
  Species[SPECIES_*] --> Normal[palette_table.h]
  Personality[OT/personality] --> Select[GetMonSpritePal*]
  Normal --> Select
  Shiny[shiny_palette_table.h] --> Select
  ROM[ROM native] --> Patch[RomGraphics_Init]
  Patch --> Normal
  Select --> Loader[Battle/Pokenav/Field]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — 616 entrées utilisent `gMonPalette_CircledQuestionMark` au lieu d’une palette vérifiée pour l’espèce, et 440 entrées sont `NULL` dans `src/data/pokemon_graphics/palette_table.h:1-1698`. Les sprites modernes peuvent donc être coloriés avec une palette incorrecte ou ne pas recevoir de données locales.
- Moyenne — `src/platform/rom_graphics.c:293-294` patch seulement `MON_SPRITE_TABLE_COUNT=412` entrées. Les espèces modernes/formes dépassant cet index restent dépendantes du catalogue local; aucune validation n’indique si la palette correspond à la feuille frontale.
- Faible — `GetMonSpritePalStructFromOtIdPersonality()` indexe directement `species` dans `src/pokemon.c:7880-7885` sans garde locale spécifique à la table; les IDs hors table supérieure peuvent dépasser la largeur réelle de certaines ROM/builds.

## 5. Oublis & parties incomplètes
- Critique vis-à-vis des assets — les palettes propres pour 639 espèces modernes/formes sont présentes, mais un grand nombre de formes alternatives reste sur `CircledQuestionMark` ou `NULL`.
- Aucune vérification croisée n’assure que chaque entrée frontale non `NULL` possède une palette normale correspondant à la même forme/variante.
- Les formes/IDs des Unown étendus restent sans palette locale dédiée.

## 6. Code bizarre / à revoir
- Faible — la table mélange 639 palettes nommées, 616 placeholders question mark et 440 `NULL`; aucune métadonnée n’indique explicitement le niveau de couverture.
- Faible — les palettes historiques sont souvent `NULL` et patchées depuis la ROM native, rendant un build sans ROM externalisée différent d’un build avec ROM malgré les mêmes symboles locaux.
