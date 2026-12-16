# `pokenav_ribbons_list.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_ribbons_list.c`, `include/pokenav.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — ajouté/adapté au fork PokeNav; modifications récentes seulement pour supprimer les chemins GBA, sans branche SDL2 locale spécifique dans ce fichier.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit la liste des Pokémon du joueur ayant au moins un Ribbon, dans l’ordre décroissant du nombre de Rubans. Il combine équipe et Boîtes PC, fournit le texte surnom/sexe/niveau/comptage, pilote le curseur et les pages, puis ouvre la fiche résumé du Pokémon sélectionné.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `PokenavCallback_Init_MonRibbonList()` est lancé lors de l’ouverture du menu Ribbons depuis PokeNav. Une LoopedTask parcourt l’équipe puis les Boîtes. `PokenavCallback_Init_RibbonsMonListFromSummary()` réutilise la liste conservée lors du retour depuis le résumé.
- **Structures & état global :** `Pokenav_RibbonsMonList` contient callback, LoopedTask, index boîte/mon, flags et pointeur vers `PokenavMonList`. `Pokenav_RibbonsMonMenu` contient callback/LoapedTask, fenêtre, provenance résumé et buffer BG1. `PokenavMonList` contient compteur, curseur et tableau de toutes les positions possibles équipe/PC.
- **Fonctions clés :** `BuildPartyMonRibbonList()` ajoute les Pokémon Ribbon de l’équipe; `BuildBoxMonRibbonList()` parcourt les Boîtes par lots; `InsertMonListItem()` insère trié par nombre de Ribbons; `BufferRibbonMonInfoText()` affiche surnom, sexe, niveau et nombre; les LoopedTasks gèrent navigation, sortie et résumé.
- **Interactions avec le reste du dépôt :** Utilise `PokenavList`, `Pokemon`/`BoxPokemon`, stockage PC, la structure `PokenavMonList` et les callbacks PokeNav. Appelé via `pokenav.c`, avec la fiche graphique/sélection associée dans `pokenav_ribbons_summary.c`. Fiche liée: [pokenav_menu_handler_gfx.c](pokenav_menu_handler_gfx.c.md).

```mermaid
flowchart TD
  A[Menu PokeNav Ribbons] --> B[Alloc Ribbon list + mon list]
  B --> C[Build party entries]
  C --> D[Build box entries]
  D --> E[Sorted PokenavMonList]
  E --> F[PokenavList UI]
  F --> G[Move / page]
  F --> H[Open summary]
  F --> I[Exit]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokenav_ribbons_list.c:127-140`, symbole `PokenavCallback_Init_MonRibbonList`: si `AllocSubstruct(POKENAV_SUBSTRUCT_MON_LIST)` échoue, la sous-structure Ribbon déjà allouée n’est pas libérée avant le retour FALSE.
- Moyenne — `src/pokenav_ribbons_list.c:143-152`, symbole `PokenavCallback_Init_RibbonsMonListFromSummary`: `saveMonList` n’est pas réinitialisé; `FreeRibbonsMonList()` décide plus tard de conserver/libérer `POKENAV_SUBSTRUCT_MON_LIST` selon cette valeur non initialisée par cette fonction.
- Moyenne — `src/pokenav_ribbons_list.c:653-659`, symbole `AddRibbonsMonListWindow`: `AddWindow()` peut retourner `WINDOW_NONE`; le code appelle immédiatement `PutWindowTilemap()` et affiche les compteurs sans vérifier.

## 5. Oublis & parties incomplètes
- `src/pokenav_ribbons_list.c:230-233,345-366`, symboles `GetMonRibbonSelectedMonData`, `PlayerHasRibbonsMon`: fonctions marquées UNUSED conservées sans appel actif identifié.
- `src/pokenav_ribbons_list.c:161-166`, symbole `FreeRibbonsMonList`: la durée de vie de la sous-structure mon liste dépend entièrement du booléen `saveMonList` sans état de propriétaire typé.

## 6. Code bizarre / à revoir
- `src/pokenav_ribbons_list.c:245-267,269-315`, symboles `BuildPartyMonRibbonList`, `BuildBoxMonRibbonList`: les données sont construites par plusieurs callbacks LoopedTask avec compteurs génériques `boxId/monId/boxCount` sans structures typées.
- `src/pokenav_ribbons_list.c:317-342`, symbole `InsertMonListItem`: tri binaire inséré manuellement dans un tableau de taille maximale, avec aucune vérification locale `listCount < ARRAY_COUNT(monData)` avant l’écriture.
