# `shiny_palette_table.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/shiny_palette_table.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — un commit ajoute 639 palettes shiny modernes/formes (Gen 4–9), avec des placeholders `CircledQuestionMark` pour les formes non couvertes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit `gMonShinyPaletteTable[]`, le catalogue des palettes utilisées pour les formes chromatiques des Pokémon. Il fonctionne en parallèle de `palette_table.h` et fournit les données/palettes tags utilisés par les loaders lorsqu’une personnalité produit une forme shiny.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/data.c:304-321` définit `SPECIES_SHINY_PAL` puis inclut cette table. `GetMonSpritePalFromSpeciesAndPersonality()` choisit cette table si `GET_SHINY_VALUE(...) < SHINY_ODDS` dans `src/pokemon.c:7857-7866`; `GetMonSpritePalStruct*` retourne aussi son `CompressedSpritePalette` dans `src/pokemon.c:7869-7885`.
- **Structures & état global :** `SPECIES_SHINY_PAL(species,pal) = [SPECIES_##species] = {pal, SPECIES_##species + SPECIES_SHINY_TAG}` dans `src/data.c:304`. Le tag est décalé de `SPECIES_SHINY_TAG`, distinct du tag normal dans `palette_table.h`.
- **Fonctions clés :** aucune fonction n’est définie dans ce fichier. Les fonctions Pokémon effectuent le choix shiny/normal puis chargent `.data` ou retournent la structure complète. `PatchCompressedPaletteTable()` peut remplacer `.data` depuis une ROM source.
- **Interactions avec le reste du dépôt :** suit la même indexation que les feuilles/palettes normales; la table est patchée par `src/platform/rom_graphics.c:294` pour les 412 premières entrées. `src/event_object_movement.c:2237-2240` peut sélectionner une palette shiny pour les réflexions/field effects.

```mermaid
flowchart LR
  Species[SPECIES_*] --> Shiny[shiny_palette_table.h]
  Personality[OT/personality] --> Select[GetMonSpritePal*]
  Select -->|GET_SHINY_VALUE| Shiny
  Normal[palette_table.h] --> Select
  ROM[ROM native] --> Patch[RomGraphics_Init]
  Patch --> Shiny
```

## 4. Défauts, bugs & risques techniques
- Moyenne — 616 entrées modernes utilisent `gMonShinyPalette_CircledQuestionMark` au lieu d’une palette shiny vérifiée, et 440 entrées sont `NULL` dans `src/data/pokemon_graphics/shiny_palette_table.h:1-1698`. Les shiny modernes peuvent donc tomber sur une couleur placeholder ou sur aucune donnée locale.
- Moyenne — le patch SDL2 ne couvre que `MON_SPRITE_TABLE_COUNT=412` entrées dans `src/platform/rom_graphics.c:16,294`; les espèces modernes au-delà ne bénéficient pas explicitement de la palette shiny ROM native.
- Faible — les deux tables normale/shiny sont mises à jour indépendamment. Aucune vérification croisée n’empêche une palette locale réelle normale d’être associée à une palette shiny placeholder, ou inversement.

## 5. Oublis & parties incomplètes
- Critique vis-à-vis des assets — 639 palettes shiny modernes/formes sont présentes, mais les formes alternatives restent massivement sur `CircledQuestionMark` ou `NULL`.
- Les Unown étendus n’ont aucune palette shiny locale dédiée dans cette table.
- Aucun `_Static_assert` ne vérifie que les tags shiny correspondent exactement à `SPECIES_##species + SPECIES_SHINY_TAG` pour toutes les entrées.

## 6. Code bizarre / à revoir
- Faible — la table mélange 639 palettes nommées, 616 placeholders shiny question mark et 440 `NULL`, sans métadonnée indiquant le niveau de vérification.
- Faible — les entrées shiny suivent les index d’espèces mais ajoutent `SPECIES_SHINY_TAG` au tag; toute table mal alignée peut produire des collisions de tags ou une palette normale non shiny si un loader utilise le mauvais index.
