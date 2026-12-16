# `pokenav_conditions_search_results.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_conditions_search_results.c`, `include/pokenav.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation SDL2/16:9 des buffers BG, des indices de tilemap et des régions de remplissage étendues autour du cadre de résultats.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente l’écran de résultats de la recherche par condition du PokéNav. Il construit une liste triée des Pokémon de l’équipe et du PC selon Cool, Beauté, Douceur, Intelligence ou Robustesse, affiche surnom/niveau/sexe/rang, gère curseur/pages, puis ouvre le graphe de condition du Pokémon sélectionné ou revient au menu de recherche.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `PokenavCallback_Init_ConditionSearch()` est appelé pour créer le premier écran de résultats et lance une tâche bouclée à quatre phases. `PokenavCallback_Init_ReturnToMonSearchList()` réutilise `POKENAV_SUBSTRUCT_MON_LIST` au retour du graphe. Les deux états sont câblés dans `PokenavCallbacks` de `src/pokenav.c:137-159`.
- **Structures & état global :** `Pokenav_SearchResults` conserve le callback, la tâche courante, les identifiants box/mon, la condition triée, l’état de retour depuis le graphe et le pointeur vers `PokenavMonList`. `Pokenav_SearchResultsGfx` possède les BG, la fenêtre, l’état graphe et le buffer SDL2/GBA. `PokenavMonList` stocke au plus tous les slots PC plus l’équipe dans `monData[]`.
- **Fonctions clés :** `BuildPartyMonSearchResults()` collecte l’équipe; `InitBoxMonSearchResults()`/`BuildBoxMonSearchResults()` parcourent les boîtes; `InsertMonListItem()` insère par ordre décroissant de condition; `ConvertConditionsToListRanks()` transforme les valeurs en rangs concurrents; `LoopedTask_OpenConditionSearchResults()` configure les graphismes; `BufferSearchMonListItem()` compose les lignes visibles.
- **Interactions avec le reste du dépôt :** reçoit `GetSelectedConditionSearch()` depuis `src/pokenav.c`, utilise les données Pokémon/boîtes et le système de listes partagé `PokenavList_*`, puis délègue l’ouverture du graphe à `pokenav_conditions.c`. La sous-structure monétaire est libérée selon `saveResultsList` pour conserver la liste à travers le graphe.

```mermaid
flowchart TD
  A[PokenavCallback_Init_ConditionSearch] --> B[Allocation sous-structures]
  B --> C[BuildPartyMonSearchResults]
  C --> D[BuildBoxMonSearchResults]
  D --> E[ConvertConditionsToListRanks]
  E --> F[OpenConditionSearchResults]
  F --> G[CreateSearchResultsList]
  G --> H[PokenavList + BufferSearchMonListItem]
  H --> I{A / B / D-pad}
  I -->|A| J[GraphConditionSearch]
  I -->|B| K[ConditionSearchMenu]
  J --> L[PokenavCallback_Init_ReturnToMonSearchList]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — confirmé:** `PokenavCallback_Init_ConditionSearch()` vérifie les deux allocations de sous-structures dans `src/pokenav_conditions_search_results.c:132-140`, mais la première sous-structure allouée n’est pas nettoyée si l’allocation de `POKENAV_SUBSTRUCT_MON_LIST` échoue. Un chemin de mémoire faible peut retourner FALSE avec une sous-structure résiduelle.
- **Faible — confirmé:** `ConvertConditionsToListRanks()` lit `monData[0].data` avant de vérifier `listCount` dans `src/pokenav_conditions_search_results.c:342-347`. Si aucun Pokémon éligible n’est trouvé, il lit hors de la liste logique dans une entrée non initialisée et affiche ensuite un état incohérent.
- **Faible — confirmé:** `BuildPartyMonSearchResults()` retourne immédiatement dès le premier slot d’équipe sans `MON_DATA_SANITY_HAS_SPECIES` dans `src/pokenav_conditions_search_results.c:273-289`. Dans une équipe non contiguë ou corrompue, les slots valides suivants sont ignorés.

## 5. Oublis & parties incomplètes
- Le retour depuis la sous-structure graphique ne vérifie pas explicitement la validité de `gfx->winid` après `AddWindow()` dans `src/pokenav_conditions_search_results.c:665-670`; la valeur peut être `WINDOW_NONE` et être passée aux fonctions fenêtre suivantes.
- Aucun garde local ne borne `idx` dans `CreateSearchResultsLoopedTask()` avant indexation de `sSearchResultLoopTaskFuncs[idx]` dans `src/pokenav_conditions_search_results.c:417-422`.

## 6. Code bizarre / à revoir
- Le membre `fill1[4]` de `Pokenav_SearchResults` reste sans rôle nommé dans `src/pokenav_conditions_search_results.c:25-36`; il apparaît comme padding dont la provenance GBA/portage n’est pas documentée localement.
- Le champ `saveResultsList` est initialisé implicitement à zéro au démarrage du premier écran via l’allocateur, mais cette dépendance reste masquée dans `PokenavCallback_Init_ConditionSearch()` à `src/pokenav_conditions_search_results.c:132-146`; une initialisation explicite améliorerait la lisibilité.
- Les adaptations SDL2 utilisent des buffers doubles et des remplissages fixes (`0x1E`, 30 colonnes) dans `src/pokenav_conditions_search_results.c:38-43,87-108,455-461`; ces constantes sont propres au portage mais aucune constante nommée ne documente leur logique 16:9.
