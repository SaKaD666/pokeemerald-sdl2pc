# `map_name_popup.c`

## 1. Carte d'identité
- **Fichiers :** `include/map_name_popup.h`, `src/map_name_popup.c`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui/Non/Inconnu — la plage historique visible contient surtout des mises à jour de fusion pret/Porymap; aucun changement fork spécifique récent n'est identifié dans `git log -n 5`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier affiche la bannière temporaire contenant le nom de la zone à l'entrée d'une carte. Il choisit aussi un cadre graphique selon la section de carte ou le thème sous-marin, avec des variantes pour les étages de la Battle Pyramid.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ShowMapNamePopup` est appelée par les transitions de carte dans `src/overworld.c:965-968,1865-1869,2130-2132`, par le spécial script `ShowMapNamePopup` et depuis les scripts de Battle Pyramid. `HideMapNamePopUpWindow` est appelée lors de déplacements, menus, bases secrètes et debugging pour couper immédiatement la bannière.
- **Structures & état global :** `sPopupTaskId` est stocké en EWRAM. La tâche expose un état, un timer visible, un décalage Y, un drapeau de popup entrant et un timer d'impression. Les assets sont six thèmes de texture/contour/palette; `sMapSectionToThemeId` mappe les sections de région aux thèmes.
- **Fonctions clés :** `ShowMapNamePopup` crée ou reprend la tâche; `Task_MapNamePopUpWindow` pilote impression, entrée, attente, sortie, remplacement et nettoyage; `ShowMapNamePopUpWindow` récupère le nom du header ou l'étage de Pyramid et affiche une fenêtre centrée; `LoadMapNamePopUpWindowBg` charge cadres, palettes, correction des sections Kanto et bitmap du thème; `HideMapNamePopUpWindow` nettoie la tâche, le BG0VOFS et la fenêtre.
- **Interactions avec le reste du dépôt :** S'appuie sur `task.c`, `bg.c`, `window.c`, `menu.c`, `region_map.c`, `overworld.c`, `battle_pyramid.c`, `international_string_util.h`, les layouts/maps et les assets `graphics/map_popup`.

```mermaid
stateDiagram-v2
    [*] --> Print
    Print --> SlideIn: délai >30
    SlideIn --> Wait: y=0
    Wait --> SlideOut: délai >120
    SlideOut --> Print: popup entrant
    SlideOut --> Erase: hors écran
    Erase --> End
    End --> [*]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- `sPopupTaskId` est initialisé à `0` dans `src/map_name_popup.c:37`, mais `HideMapNamePopUpWindow` détruit cet ID seulement si `FuncIsActiveTask(Task_MapNamePopUpWindow)` est vrai dans `src/map_name_popup.c:319-332`. Les appels normaux passent par `sPopupTaskId` créé réellement par `CreateTask`, donc le chemin actif est cohérent.

## 5. Oublis & parties incomplètes
- `STATE_UNUSED` est déclaré dans `src/map_name_popup.c:211-219` mais n'a aucune branche dans la tâche `Task_MapNamePopUpWindow` (`src/map_name_popup.c:254-316`). C'est un état résiduel, pas un comportement incomplet actif.
- `StartMenu_ShowMapNamePopup` est marquée `UNUSED` dans `src/map_name_popup.c:204-209` et aucun appel externe n'est visible pour cette fonction wrapper.
- Le paramètre `unused` de `DrawMapNamePopUpFrame` dans `src/map_name_popup.c:382-404` n'est pas utilisé; il vient probablement de la signature historique de callback de fenêtre.

## 6. Code bizarre / à revoir
- `STATE_PRINT` est placé après `STATE_END` dans l'enum `src/map_name_popup.c:211-219`, puis commenté comme étant « For some reason the first state is numerically last »; cela force l'initialisation à `STATE_PRINT` sans enum naturel mais reproduit le moteur historique.
- `DrawMapNamePopUpFrame` reçoit un paramètre `unused` sans l'utiliser (`src/map_name_popup.c:382-404`), tandis que `CallWindowFunction` impose probablement cette signature.
- Les délais `30`, `120` et la vitesse `2` sont des constantes codées dans `src/map_name_popup.c:220-229,257-316` sans nommage au-delà des macros principales, mais ce sont des timings visuels centraux.
