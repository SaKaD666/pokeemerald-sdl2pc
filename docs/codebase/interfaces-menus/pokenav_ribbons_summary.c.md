# `pokenav_ribbons_summary.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_ribbons_summary.c`, `include/pokenav.h`
- **Module :** `interfaces-menus`
- **Fichiers associés :** `include/pokenav.h`, `src/pokenav_ribbons_list.c`
- **Modifié dans le fork :** Oui — ajout/port PokeNav complet; seules les branches GBA inutiles ont été supprimées récemment, le reste reste une adaptation graphique/native du fork.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier affiche la fiche Ribbons d’un Pokémon choisi dans la liste PokeNav. Il affiche portrait, surnom/sexe/niveau, index dans la liste, nombre de Ribbons, grille des Rubans normaux/cadeaux et décrit le Ruban agrandi sélectionné.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `PokenavCallback_Init_RibbonsSummaryMenu()` est appelé au passage depuis la liste vers le résumé. `OpenRibbonsSummaryMenu()` alloue les ressources graphiques. Les actions sont traitées par `RibbonsSummaryHandleInput()` ou `HandleExpandedRibbonInput()` et créent des LoopedTasks pour changement mon, agrandissement, déplacement ou sortie.
- **Structures & état global :** `Pokenav_RibbonsSummaryList` conserve le pointeur vers la liste de Pokémon, la position curseur, compteurs normal/cadeau, tableaux des IDs Ribbon et callback. `Pokenav_RibbonsSummaryMenu` conserve fenêtres, sprite mon, sprite gros Ribbon, buffers BG et callback/task. Le tableau global `sRibbonData[]` mappe les flags Pokémon vers IDs Ribbons et normal/cadeau.
- **Fonctions clés :** `GetMonRibbons()` décode les flags Ribbon; `TrySelectRibbon*()` navigue en grille; `GetRibbonId()` traduit la position en ID; `UpdateAndZoomInSelectedRibbon()` anime le gros icône; `PrintRibbonNameAndDescription()` affiche texte normal ou sauvegarde gift; `DrawAllRibbonsSmall()` dessine la grille.
- **Interactions avec le reste du dépôt :** Consomme `PokenavMonList` construit par `pokenav_ribbons_list.c`, les données party/Box Pokémon, les flags/save gift, les tables descriptives Ribbon et les APIs Sprite/BG/Window/DMA. Fiches liées: [pokenav_ribbons_list.c](pokenav_ribbons_list.c.md).

```mermaid
flowchart TD
  A[Pokenav ribbon list] --> B[Selected PokenavMonListItem]
  B --> C[Party / Box Pokemon]
  C --> D[GetMonRibbons]
  D --> E[Normal + Gift grids]
  E --> F[Expanded cursor]
  F --> G[Name / description]
  E --> H[Switch Pokemon]
  H --> C
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokenav_ribbons_summary.c:967-969`, symbole `DrawRibbonsMonFrontPic`: `CreateMonPicSprite_HandleDeoxys()` peut retourner `0xFFFF`; le code déréférence directement `gSprites[spriteId]` sans vérification `MAX_SPRITES`.
- Moyenne — `src/pokenav_ribbons_summary.c:798-802,862-866,919-925`, symboles créations fenêtres: trois `AddWindow()` peuvent retourner `WINDOW_NONE`, mais les fonctions continuent à placer/remplir/imprimer sans contrôle uniforme.
- Faible — `src/pokenav_ribbons_summary.c:1223-1225`, symbole `CreateBigRibbonSprite`: `CreateSprite()` n’est pas vérifié avant l’affectation `&gSprites[spriteId]` du sprite de gros Ribbon.
- Faible — `src/pokenav_ribbons_summary.c:836-843`, symbole `PrintRibbonNameAndDescription`: l’index gift lu depuis `giftRibbons[]` n’est pas borné avant `ribbonId--` et l’utilisation de `gGiftRibbonDescriptionPointers[ribbonId]`.

## 5. Oublis & parties incomplètes
- `src/pokenav_ribbons_summary.c:44-54,103-105`, symboles structures: champs `unused1`, `unused2`, `unusedWindowId` et `unused` sont conservés sans lecture identifiée.
- `src/pokenav_ribbons_summary.c:539-557`, symbole `FreeRibbonsSummaryScreen2`: retrait de l’écran suppose toutes les fenêtres/sprites présents, même en sortie après une phase d’ouverture incomplète; les fenêtres sont retirées sans contrôles `WINDOW_NONE`.
- `src/pokenav_ribbons_summary.c:211-214`, symbole `FreeRibbonsSummaryScreen1`: libère seulement la liste résumé sans vérifier que son pointeur était initialisé.

## 6. Code bizarre / à revoir
- `src/pokenav_ribbons_summary.c:833-843`, symbole `PrintRibbonNameAndDescription`: la logique gift encode la position comme slot puis lit une seconde valeur stockée dans `giftRibbons[]`; le double niveau d’index demande une validation explicite des constantes `FIRST_GIFT_RIBBON`/`GIFT_RIBBONS_COUNT`.
- `src/pokenav_ribbons_summary.c:1032-1040`, symbole `sRibbonData.numRibbons`: champ `numRibbons` conservé mais décrit comme jamais lu, sauf vérification des données statiques.
