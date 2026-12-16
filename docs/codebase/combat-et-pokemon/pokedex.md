# `pokedex.c`

## 1. Carte d'identité
- **Fichiers :** `include/pokedex.h`, `src/pokedex.c`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — le fork étend les compteurs/espèces, ajoute des écrans SDL2 et corrige récemment l’ordre alphabétique pour parcourir `gPokedexOrder_Alphabetical` au lieu de `NUM_SPECIES - 1`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair implémente l’écran Pokédex, les modes Hoenn/National, les tris, la recherche, les comptes vu/capturé, les vues info/cri/taille/zone et les flags vus/capturés sauvegardés. Il fournit aussi les getters utilisés par le combat, l’élevage, le marché d’évènements, les objets et les interfaces TV.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_OpenPokedex` initialise `PokedexView`, ouvre la task principale et crée la liste: `src/pokedex.c:1684-1735`. `CreatePokedexList` construit les listes numérique/alphabet/poids/hauteur selon le mode actif: `src/pokedex.c:2404-2544`.
- **Structures & état global :** `PokedexView` contient la liste nationale, compteurs, mode, ordre, sprites et écrans secondaires. `PokedexListItem` conserve numéro dex + états seen/owned. La sauvegarde utilise `gSaveBlock2Ptr->pokedex` et trois miroirs seen/owned/seen1/seen2.
- **Fonctions clés :** `ResetPokedex` remet les flags et modes; `GetSetPokedexFlag` lit/modifie les bits vus/capturés avec validation croisée des trois copies seen; `GetNationalPokedexCount`/`GetHoennPokedexCount` calculent les compteurs; `CreatePokedexList` applique les ordres; `CB2_OpenPokedex` lance l’UI.
- **Interactions avec le reste du dépôt :** appelle les écrans zone/cri/taille, les tables de noms/ordres Pokédex et les conversions National/Hoenn dans `pokemon.c`. Beaucoup d’autres modules utilisent `GetSetPokedexFlag` et les compteurs.
- **Historique du fork :** `956bc7127` corrige une boucle alphabétique pour utiliser `ARRAY_COUNT(gPokedexOrder_Alphabetical)`; `11e750942` garde les footprints/cris modernes hors des crashes par défaut.

```mermaid
flowchart LR
    A[CB2_OpenPokedex] --> B[PokedexView]
    B --> C[CreatePokedexList]
    C --> D[Flags seen/caught]
    D --> E[Main / Info / Area / Cry / Size]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — confirmé:** `GetSetPokedexFlag` décrémente `nationalDexNo` puis indexe `seen[]`/`owned[]` sans vérifier que l’ID est compris dans 1–`NATIONAL_DEX_COUNT`: `src/pokedex.c:4798-4853`. Un zéro produit `nationalDexNo--` sous forme 65535 en `u16`, puis des index hors bornes; un ID supérieur à `NATIONAL_DEX_COUNT` peut aussi dépasser les tableaux. `SpeciesToNationalPokedexNum` retourne 0 pour une espèce absente/non mappée: `src/pokemon.c:6991-7001`, donc cette API peut recevoir 0 depuis plusieurs modules.
- **Moyenne — confirmé:** `CB2_OpenPokedex` alloue `sPokedexView` via `AllocZeroed()` puis appelle immédiatement `ResetPokedexView()` et déréfence ses champs sans contrôler le retour: `src/pokedex.c:1708-1718`. Les allocations SDL canoniques doivent donc être examinées avec la même politique que les échecs heap du reste du moteur.

## 5. Oublis & parties incomplètes
- Plusieurs fonctions UI restent explicitement inutilisées/legacy: `gUnusedPokedexU8` est écrit sans lecture à `src/pokedex.c:132-134,1602`; plusieurs routines RS/drawing sont marquées UNUSED à `src/pokedex.c:5024-5188`.
- Le fichier conserve des modes/structures historiques à côté des extensions modernes; les lignes 1480–1510 utilisent une liste de types étendue qui doit être maintenue avec `NUMBER_OF_MON_TYPES`.

## 6. Code bizarre / à revoir
- `vars[3]` sert à cacher trois variables temporaires avec des macros de nom dans `CreatePokedexList`: `src/pokedex.c:2404-2410`. Pratique historique peu lisible mais fonctionnelle.
