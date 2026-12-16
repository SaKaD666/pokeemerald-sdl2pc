# `pokenav_conditions.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_conditions.c`, `src/pokenav_conditions_gfx.c`, `include/pokenav.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration SDL2 des sprites/graphismes PokeNav, ajout de handles GFX dynamiques, offsets wide et adaptation des tileStarts.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ces fichiers fournissent la vue Condition Search/Party du PokeNav: affichage du graphe des cinq conditions, changement du Pokémon, noms/niveaux/genres/boîtes, portraits, marques et jetons Poké Ball. Ils gèrent aussi les transitions visuelles, la recherche depuis les boîtes et la sortie vers le PokeNav condition menu/search.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** initialisés par les callbacks PokeNav `PokenavCallback_Init_ConditionGraph_Party/Search` depuis les tables `pokenav.c`; la sous-structure graphique est créée puis les tâches loopées graphiques ouvrent/ferment les BG, fenêtres et sprites.
- **Structures & état global :** `Pokenav_ConditionMenu` contient le graphe, palettes/pics des trois Pokémon chargés, textes, marques, étincelles et machine callback. `Pokenav_ConditionMenuGfx` contient tilemaps, IDs sprites, task loopée, fenêtres, pics et menu markings. `PokenavMonList` stocke boxId/monId/data/cursor/count.
- **Fonctions clés :** `PokenavCallback_Init_ConditionGraph_*` initialise la liste; `HandleConditionMenuInput` pilote D-pad/A/B; `SwitchConditionSummaryIndex` change la sélection; `LoadConditionGraphMenuGfx` charge les données/pics en trois phases; `LoopedTask_OpenConditionGraphMenu` construit les couches graphiques; `CreateMonMarkingsOrPokeballIndicators` crée les indicateurs; `FreeConditionGraphMenuSubstruct1/2` nettoient les sous-structures.
- **Interactions avec le reste du dépôt :** PokeNav central, ConditionGraph specialized, storage system/party, markings, sprites/palettes, graphismes PokeNav condition et machine looped-task.

```mermaid
flowchart TD
  A[PokeNav condition callback] --> B[Alloc menu + mon list]
  B --> C[Open ConditionGfx looped task]
  C --> D[Load graph/name/pic]
  D --> E[Handle D-pad/A/B]
  E -->|Move| F[Load next mon/slide]
  E -->|A search| G[Markings menu]
  E -->|Exit| H[Free gfx substruct]
  H --> I[Free mon list/menu substruct]
```

## 4. Défauts, bugs & risques techniques
- **Critique — `src/pokenav_conditions_gfx.c:762` — `FreeConditionMenuGfx` :** en mode party, tous les `PARTY_SIZE + 1` slots sont détruits sans ignorer `SPRITE_NONE`; lors d’une création sprite échouée, l’ID vaut `0xFF` (`sprite.h:13-14`) et `gSprites[0xFF]` est hors du tableau réel.
- **Moyenne — `src/pokenav_conditions.c:462-463` — `InitPartyConditionListParameters` :** `AllocSubstruct(POKENAV_SUBSTRUCT_MON_LIST, ...)` peut retourner NULL, mais la fonction écrit directement `monListPtr->monData` sans vérification; comme les callbacks graphiques suivent, une pénurie heap peut déréférencer NULL.
- **Faible — `src/pokenav_conditions_gfx.c:695-737` — indicateurs party/search :** plusieurs sprite IDs sont contrôlés pour Poké Balls, mais le sprite markings est créé sans vérifier le résultat dans `CreateMonMarkingAllCombosSprite()` avant `menu->monMarksSprite`/palette.
- **Faible — `src/pokenav_conditions_gfx.c:822-835` — `CreateConditionMonPic` :** lors d’un échec, les assets sont libérés puis `monPicSpriteId` est fixé à NONE; le code a déjà chargé palette/sheet et poursuit éventuellement le même état sans revalidation globale.

## 5. Oublis & parties incomplètes
- `src/pokenav_conditions_gfx.c:26,554` conserve `sInitialLoadId` commenté Never read et `UnusedPrintNumberString` explicitement UNUSED.
- `src/pokenav_conditions_gfx.c:87-108` conserve deux fenêtres templates nommées unused mais elles sont néanmoins ajoutées/copiées/nettoyées en mode search.
- Les grands fillers `filler/filler2` dans `Pokenav_ConditionMenuGfx` restent des réservations historiques; `src/pokenav_conditions_gfx.c:142` réserve notamment une grande zone sans lecteur actif.

## 6. Code bizarre / à revoir
- **Faible — `src/pokenav_conditions_gfx.c:695-737` — IDs parties :** placeholders, cancel et Pokémon occupent une liste de sept IDs avec test uniforme mais cleanup inconsistant, ce qui a permis le bug SPRITE_NONE ci-dessus.
- **Faible — `src/pokenav_conditions.c:198-236` — indices circulaires :** navigation haut/bas utilise plusieurs indices `nextLoadIdUp/Down/loadId/toLoadId` avec une logique implicite entre trois slots; il faut vérifier chaque mise à jour pour éviter une désynchronisation pendant les transitions.
- **Faible — `src/pokenav_conditions_gfx.c:431-489` — double SDL2/GBA :** le pointeur pic utilise soit `GetSpriteTilePtrByTile`, soit `Gfx_GetObjTilesPtr`, séparant le stockage moderne et legacy par une branche backend.
