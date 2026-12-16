# `pokenav_list.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_list.c`, `include/pokenav.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — buffer BG doublé en SDL2, largeur 64 colonnes en écran élargi, remplissage des marges latérales du tilemap et positionnement des flèches adapté au mode 16:9.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit la liste générique du PokéNav utilisée par les résultats de Conditions, les Rubans et Match Call. Il initialise une fenêtre/BG, imprime un nombre limité d’éléments, anime les flèches et le défilement, calcule les indices visibles/sélectionnés et fournit des variantes permettant d’afficher temporairement une « check page » Match Call.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CreatePokenavList()` alloue `POKENAV_SUBSTRUCT_LIST`, initialise la fenêtre et démarre `LoopedTask_CreatePokenavList` par états. Les écrans appelants détruisent la sous-structure avec `DestroyPokenavList()` lors de leur sortie.
- **Structures & état global :** `PokenavList` contient état de fenêtre, pointeurs vers la liste, dimensions, décalage BG, identifiant de tâche d’impression/défilement, callbacks `bufferItemFunc`/`iconDrawFunc`, buffer texte 64 octets, buffer tilemap élargi SDL2 et trois pointeurs sprite. `PokenavListWindowState` conserve index haut, longueur, nombre visible/hors écran et curseur relatif.
- **Fonctions clés :** `InitPokenavListWindowState()` initialise curseur/top selon `startIndex/count/maxShowed`; `MoveCursorUp/Down()` et `PageUp/Down()` modifient la sélection ou déplacent la fenêtre; `MoveListWindow()` imprime les nouvelles lignes puis anime le BG; `PokenavList_GetSelectedIndex()` combine top et offset; les tâches de check page effacent/réaffichent les lignes Match Call.
- **Interactions avec le reste du dépôt :** partiellement appelé par `pokenav_conditions_search_results.c`, `pokenav_ribbons_list.c` et `pokenav_match_call_gfx.c`; reçoit `PokenavListTemplate` depuis `include/pokenav.h` et manipule windows/BG, DMA, strings et sprites généraux.

```mermaid
flowchart TD
  A[CreatePokenavList] --> B[Alloc POKENAV_SUBSTRUCT_LIST]
  B --> C[InitPokenavListWindowState]
  C --> D[CopyPokenavListMenuTemplate]
  D --> E[LoopedTask_CreatePokenavList]
  E --> F[Init BG + Window]
  F --> G[Print visible items]
  G --> H[Create arrow sprites]
  H --> I{Cursor/Page input}
  I --> J[MoveListWindow]
  J --> K[Print items + Animate BG]
  I --> L[Check page erase/reshape]
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `CreateListArrowSprites()` utilise directement les ID retournés par `CreateSprite()` pour trois flèches puis les stocke dans `gSprites` sans vérifier `SPRITE_NONE`/`< MAX_SPRITES` dans `src/pokenav_list.c:846-882`. Un échec de sprite peut provoquer un accès hors tableau lors de l’initialisation ou du cleanup.
- **Moyenne — confirmé:** `CreatePokenavList()` alloue la sous-structure puis retourne FALSE si `AddWindow()` échoue dans `src/pokenav_list.c:98-106,959-973`, sans libérer `POKENAV_SUBSTRUCT_LIST`. L’appelant peut alors retourner FALSE avec une sous-structure résiduelle.
- **Faible — confirmé:** `DestroyPokenavList()` appelle `DestroyListArrows()` avant toute vérification que les trois pointeurs de sprites ont été créés dans `src/pokenav_list.c:117-122,884-889`. Après échec partiel de `CreateListArrowSprites()`, le cleanup peut détruire des pointeurs/sprites invalides.
- **Faible — confirmé:** `MoveListWindow()` peut produire un décalage négatif proche du début ou positif proche de la fin, puis met à jour `windowTopIndex`; les tests sont censés borner `delta`, mais aucune garde finale ne vérifie `windowTopIndex + entriesOnscreen <= listLength` dans `src/pokenav_list.c:275-292`.

## 5. Oublis & parties incomplètes
- `sMoveWindowDownIndex` est déclaré `EWRAM_DATA` puis assigné dans `MoveListWindow()` mais jamais lu utilement dans `src/pokenav_list.c:67,279`; il est explicitement sans effet fonctionnel.
- Aucun garde local dans `PokenavList_DrawCurrentItemIcon()` ne vérifie que `iconDrawFunc` est non NULL avant l’appel dans `src/pokenav_list.c:487-492`; tous les appelants connus doivent donc garantir ce callback.
- `DestroyPokenavList()` suppose que la fenêtre créée existe; `CopyPokenavListMenuTemplate()` peut conserver `WINDOW_NONE` seulement sur un chemin échoué, ce qui est ensuite mixé avec l’allocation résiduelle ci-dessus.

## 6. Code bizarre / à revoir
- Plusieurs fonctions utilisent des pointeurs `void *` puis incrémentent par une taille en octets; `PrintListItems()` réalise `listPtr + topIndex * itemSize` dans `src/pokenav_list.c:161-170`, une extension GCC pratique mais dépendante des règles arithmétiques du compilateur projet.
- Les commentaires `// pointlessly`/`// Pointless` signalent `sMoveWindowDownIndex` et `SetListMarginTile()` comme code conservé sans rôle actif dans `src/pokenav_list.c:67,705-733`.
- Le type `u32` est utilisé pour `moveListWindowLoopedTaskId` et `loopedTaskId`, cohérent avec les autres composants PokéNav mais distinct des types de pointeur/fonction fortement typés du dépôt.
