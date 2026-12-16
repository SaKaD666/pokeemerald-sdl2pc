# `pokedex_area_screen.c`

## 1. Carte d'identité
- **Fichiers :** `include/pokedex_area_screen.h`, `src/pokedex_area_screen.c`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptations SDL2/native pour carte étendue, effets de glow, repositionnement des sprites et nouveaux temporaires de tilemap
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair affiche la carte des zones où une espèce du Pokédex peut être rencontrée. Il cherche les rencontres terrestres, aquatiques, pêche et roches, traite les cas spéciaux (Feebas, roamer, Wynaut, grottes et points d’intérêt), dessine des halos sur les zones Hoenn et crée des marqueurs circulaires pour les zones de donjon/spéciales.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `Task_LoadAreaScreen()` dans `src/pokedex.c:3971-3979` appelle `ShowPokedexAreaScreen(NationalPokedexNumToSpecies(...), ...)`. La fonction crée une task principale `Task_ShowPokedexAreaScreen`, puis transmet les changements d’écran via `screenSwitchState`.
- **Structures & état global :** `sPokedexAreaScreen` est un gros objet EWRAM contenant l’espèce, jusqu’à 64 zones terrestres, 32 zones spéciales, deux tilemaps/glows, timers, état de fondu, pointeurs vers sprites et une copie locale de `struct RegionMap`.
- **Fonctions clés :**
  - `ShowPokedexAreaScreen()` : alloue l’état, initialise l’espèce et crée la task.
  - `FindMapsWithMon()` : distingue le roamer, les espèces cachées et les rencontres normales/spéciales.
  - `BuildAreaGlowTilemap()` : transforme les sections de région trouvées en tilemap 32×20 avec bords et coins.
  - `CreateAreaMarkerSprites()` / `CreateAreaUnknownSprites()` : affichent les marqueurs spéciaux ou les trois sprites « Zone inconnue ».
  - `Task_HandlePokedexAreaScreenInput()` : gère B/droite, le fondu, la libération des sprites, la task et l’état partagé.
- **Interactions avec le reste du dépôt :** utilise `gWildMonHeaders`, les tables `gRegionMapEntries`, `gSaveBlock1Ptr->roamer`, les drapeaux/landmarks, `pokedex_area_region_map.c` et `region_map.c`. Les assets graphiques proviennent de `graphics/pokedex/area_*` et de la région map.

```mermaid
flowchart TD
  A[Task_LoadAreaScreen] --> B[ShowPokedexAreaScreen]
  B --> C[Alloc + Task_ShowPokedexAreaScreen]
  C --> D[FindMapsWithMon]
  D --> E[BuildAreaGlowTilemap]
  C --> F[LoadPokedexAreaMapGfx]
  C --> G[Create markers/unknown sprites]
  G --> H[Task_HandlePokedexAreaScreenInput]
  H -->|B| I[screenSwitchState=1]
  H -->|Droite| J[screenSwitchState=2]
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `ShowPokedexAreaScreen()` alloue `sPokedexAreaScreen` avec `AllocZeroed()` puis déréfence immédiatement ses champs sans vérifier le pointeur : `src/pokedex_area_screen.c:581-588`. Tout échec heap provoque un déréférencement NULL avant la création de la task.
- **Moyenne — confirmé dans la configuration courante:** `MapHasSpecies()` appelle `MonListHasSpecies(info->fishingMonsInfo, species, NUM_LAND_MONS_ENCOUNTER_SLOTS)` lorsque `BUGFIX` n’est pas défini : `src/pokedex_area_screen.c:394-399`. Les emplacements pêche sont au nombre de 10 (`include/constants/wild_encounter.h:61`), tandis que le chemin actif demande 12; il lit donc potentiellement deux entrées hors du tableau pêche. La branche `BUGFIX` utilise déjà la constante correcte.
- **Faible — confirmé:** `PokedexAreaMapChangeBgY()` cache le niveau de BG uniquement via l’allocataire dans `pokedex_area_region_map.c`; l’allocation stocke un pointeur `u8` avec `Alloc(sizeof(sPokedexAreaMapBgNum))` au lieu de `Alloc(sizeof(u8))` : `src/pokedex_area_region_map.c:17-22`. Cela ne démontre pas un débordement, mais exprime mal la taille sur architectures 64 bits.

## 5. Oublis & parties incomplètes
- Aucun chemin d’allocation/échec uniforme n’est fourni pour `sPokedexAreaScreen`, les sprites ou les buffers EWRAM; la fin normalise bien les ressources mais ignore les échecs partiels de création.
- `callback`, `prev`, `next` et `state` dans la structure anonyme sont commentés non utilisés : `src/pokedex_area_screen.c:62-66`.

## 6. Code bizarre / à revoir
- Les commentaires `BUGFIX` décrivent explicitement une lecture hors bornes dans `MapHasSpecies()` : `src/pokedex_area_screen.c:394-399`. Il est inhabituel de conserver un code connu incorrect actif tant que `BUGFIX` reste non défini.
