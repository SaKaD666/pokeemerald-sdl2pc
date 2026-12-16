# `pokenav_menu_handler.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_menu_handler.c`, `include/pokenav.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — ajout/maintien du port PokeNav; pas de branche SDL2 locale spécifique, mais le dispatch est intégré aux callbacks PokeNav du fork.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier pilote l’arbre logique du menu principal PokeNav : ouverture sur Map/Match Call/Ribbons, sous-menu Condition, recherche Condition, tutoriel de Match Call imposé par le scénario, barre d’aide et routage vers les écrans spécialisés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Chaque initialisation Pokenav table est enregistrée dans `PokenavMenuCallbacks[]` de `src/pokenav.c`. `PokenavCallback_Init_*()` alloue `Pokenav_Menu`; `GetMenuHandlerCallback()` appelle le callback d’état courant à chaque frame logique. `FreeMenuHandlerSubstruct1()` libère la structure.
- **Structures & état global :** `Pokenav_Menu` contient type de menu, position curseur, ID menu courant, barre d’aide, ID menu de transition et pointeur callback. `sLastCursorPositions[]` fixe les limites par mode et `sMenuItems[][]` mappe positions curseurs vers items globaux.
- **Fonctions clés :** `SetMenuInputHandler()` choisit l’handler selon mode/tutoriel; `UpdateMenuCursorPos()` gère wrap haut/bas; `HandleMainMenuInput*()` imposent ou autorisent les sélections; `SetMenuIdAndCB()` prépare l’ouverture d’un sous-écran; `ReturnToMainMenu/Condition()` restaure l’arbre.
- **Interactions avec le reste du dépôt :** Appelé par `src/pokenav.c`; ouvre les callbacks vers région, Match Call, ribbons ou Condition. Lit les flags Match Call/ribbons, le niveau zoom map, le mode PokeNav et les préférences de recherche. Fiche liée: [pokenav_match_call_list.c](pokenav_match_call_list.c.md).

```mermaid
flowchart TD
  A[Pokenav menu callback] --> B[Pokenav_Menu]
  B --> C[Normal / Tutorial handler]
  C --> D[Update cursor]
  C --> E[A button]
  E --> F[Map]
  E --> G[Condition]
  E --> H[Match Call]
  E --> I[Ribbons]
  G --> J[Condition Search]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokenav_menu_handler.c:128-136`, symbole `PokenavCallback_Init_MainMenuCursorOnRibbons`: contrairement aux autres initialiseurs, `helpBarIndex` n’est pas initialisé. Comme `AllocSubstruct()` alloue une zone non initialisée via `Alloc()`, la première valeur lue par `GetHelpBarTextId()` dépend du contenu précédent du tas et peut être hors `HELPBAR_*`.
- Faible — `src/pokenav_menu_handler.c:416-438`, symbole `ReturnToMainMenu`: restaure toujours `menu->callback = HandleMainMenuInput` et ne réapplique pas `GetMainMenuInputHandler()`. Après certains retours en mode tutoriel `FORCE_CALL_READY/FORCE_CALL_EXIT`, un handler normal pourrait réautoriser des sélections normalement bloquées.

## 5. Oublis & parties incomplètes
- `src/pokenav_menu_handler.c:168-175`, symbole `SetMenuInputHandler`: aucun `default` ne protège une `menuType` inconnue. Toute corruption ou ajout oublié dans `POKENAV_MENU_TYPE_COUNT` laisse `callback` NULL.
- `src/pokenav_menu_handler.c:326-344`, symbole `HandleCantOpenRibbonsInput`: état non principal conservé pour remplacer le message Ribbon; aucune validation locale du winner restant.

## 6. Code bizarre / à revoir
- `src/pokenav_menu_handler.c:269-284`, symbole `HandleMainMenuInputEndTutorial`: sortie tutorielle utilise littéralement `return -1`, distinct des constantes enum mais couvert par `POKENAV_MENU_FUNC_EXIT`; c’est intentionnel mais peu lisible.
- `src/pokenav_menu_handler.c:465-483`, symbole `UpdateMenuCursorPos`: curseur signé `s16` décrémenté puis comparé à zéro, dépendant du wrap exact avec la table menu courante.
