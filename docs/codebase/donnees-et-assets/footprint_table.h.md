# `footprint_table.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/footprint_table.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — le fork étend la table par 1255 entrées désignées à `NULL` pour couvrir les espèces modernes/formes jusqu’à `SPECIES_EGG`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
`gMonFootprintTable` associe chaque espèce à un graphique 1 bpp 16×16 représentant son empreinte Pokédex. Le fichier agit comme catalogue natif initialisé à `NULL`; `src/pokedex.c` convertit ensuite un numéro national en ID d’espèce et retourne silencieusement si aucun pointeur n’est disponible.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `gMonFootprintTable` est inclus depuis `src/pokedex.c:1080` et consommé par `DrawFootprint()` dans `src/pokedex.c:5122-5156`, appelée lors du rendu de la fiche Pokédex. Avant le rendu, `PatchIconTable()` peut remplacer les pointeurs `NULL` depuis une ROM source dans `src/platform/rom_graphics.c:68-77,303-305`.
- **Structures & état global :** le tableau est un catalogue `const u8 *gMonFootprintTable[]` sans taille explicite. Il est indexé directement par l’ID d’espèce retourné par `NationalPokedexNumToSpecies()` dans `src/pokemon.c:6955-6969`. Les graphiques sont attendus sur 4 tiles de 1 bpp: `NUM_FOOTPRINT_TILES = 4` et `TILE_SIZE_1BPP` dans `src/pokedex.c:5116-5125`.
- **Fonctions clés :** aucune fonction n’est définie dans ce header. `DrawFootprint()` lit le pointeur, abandonne sur `NULL`, transforme chaque octet 1 bpp en octets 4 bpp, puis copie l’empreinte dans la fenêtre Pokédex. `PatchIconTable()` lit `NUM_SPECIES` entrées depuis l’offset ROM `0x56E694` et remplace seulement les pointeurs dont l’adresse ROM est valide.
- **Interactions avec le reste du dépôt :** les constantes `SPECIES_*` servent d’index; `NationalPokedexNumToSpecies()` fournit l’index depuis un numéro national; `rom_graphics.c` fournit les pointeurs réels natifs/ROM. `gMonFootprint_QuestionMark` existe dans `src/graphics.c:938` mais aucune référence locale de ce fichier vers ce symbole n’a été trouvée.

```mermaid
flowchart LR
  National[Numéro national] --> Convert[NationalPokedexNumToSpecies]
  Convert --> Table[footprint_table.h]
  Rom[ROM 0x56E694] --> Patch[PatchIconTable]
  Patch --> Table
  Table --> Draw[DrawFootprint]
  Draw --> Window[Fenêtre Pokédex]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — toutes les 1668 entrées visibles jusqu’à `SPECIES_EGG` valent `NULL` dans `src/data/pokemon_graphics/footprint_table.h:1-1671`; elles dépendent entièrement de `PatchIconTable()` pour recevoir des données. Le portage sans chargement ROM ou avec une ROM ne contenant pas les espèces modernes affichera une empreinte absente plutôt qu’une empreinte fallback, mais `DrawFootprint()` gère explicitement ce cas avec un retour à `src/pokedex.c:5125-5127`.
- Moyenne — aucune donnée 16×16 moderne explicite n’est fournie: 1255 espèces/formes ajoutées par le fork restent à `NULL` dans `src/data/pokemon_graphics/footprint_table.h:412-1670`. Cela ne garantit pas que `RomPtr()` puisse fournir une empreinte pour ces IDs, puisqu’ils dépassent les ressources historiques de la base GBA.
- Faible — le tableau n’a ni taille globale explicite ni `_Static_assert`; la déclaration dépend du plus grand initialisateur désigné, actuellement `SPECIES_EGG` à `include/constants/species.h:1674-1676`, ce qui complique la détection automatique d’une entrée manquante.

## 5. Oublis & parties incomplètes
- Critique vis-à-vis du contenu graphique — le fork fournit 1255 fallbacks `NULL` explicites, mais aucun graphique distinct moderne n’est défini dans ce fichier. Toute empreinte réelle doit provenir du patch ROM ou être ajoutée ultérieurement.
- `gMonFootprint_QuestionMark` est défini dans `src/graphics.c:938` comme emblématique symboles mais n’est pas affecté à `gMonFootprintTable`; aucune règle locale de fallback question-mark n’est donc active dans `DrawFootprint()`.

## 6. Code bizarre / à revoir
- Faible — le fichier répète 1668 initialisateurs `= NULL`, dont 1255 ont été ajoutés par le fork. Cela rend la taille réelle visible mais masque dans le code que toutes les données sont implicitement absentes hors patch ROM.
- Faible — `PatchIconTable()` dans `src/platform/rom_graphics.c:68-77` parcourt `NUM_SPECIES` et peut écraser les entrées historiques uniquement si `RomReadU32()` produit un pointeur non nul; aucune validation n’est faite sur la taille, l’alignement ou les `TILE_SIZE_1BPP` des pointeurs patchés.
