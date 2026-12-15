# `overworld.c`

## 1. Carte d'identité
- **Fichiers :** `src/overworld.c`, `include/overworld.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — intégration des layouts lus depuis la ROM, gestion des tilemaps larges et transitions des cartes connectées, et synchronisation des ressources BG avec le rendu SDL2/Vulkan (`src/overworld.c:310, 655-665, 2247`; API déclarées dans `include/overworld.h`). Le différentiel avec l'ancêtre commun `13f37cf9` confirme des changements importants dans les deux fichiers.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce module orchestre l'état de la carte courante et les transitions entre écrans et cartes : démarrage/chargement d'une partie, retour au terrain, warps, callbacks du champ, boucle de frame de l'overworld et préparation des ressources de carte. Il relie les systèmes de carte, scripts, tâches, objets, météo, audio et rendu. Dans le port PC, il sélectionne également les données de layout issues de la ROM et notifie la couche graphique des changements de ressources.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `CB2_NewGame`, `CB2_ContinueSavedGame` et `CB2_WhiteOut` lancent les chemins de chargement (`src/overworld.c:1679, 1872, 1695`). `CB2_LoadMap2` et les variantes local/link exécutent le chargement par étapes; à la fin, les callbacks `CB1_Overworld` et `CB2_Overworld` prennent le relais (`src/overworld.c:1591-1631, 1723, 2011, 2079`). La seconde boucle exécute notamment scripts, tâches, sprites, caméra, météo et animations.
- Les warps passent par `SetWarpDestination`, `WarpIntoMap` et `CB2_LoadMap` (`src/overworld.c:756, 763, 1713`); les scripts, effets de terrain et transitions de combat les déclenchent. `CB2_ReturnToField` réinstalle le terrain après un écran externe (`src/overworld.c:1654, 1792`).
- **Structures & état global :** `include/overworld.h` expose les destinations de warp, callbacks de champ, buffers BG et API de chargement. `src/overworld.c` possède `gLastUsedWarp`, `gLinkPlayerObjectEvents`, les callbacks `gFieldCallback`/`gFieldCallback2`, les buffers de tilemap et l'état de l'avatar (`src/overworld.c:187-205`). Les templates d'objets de cartes connectées sont conservés dans une liste allouée dynamiquement puis appliqués au chargement; les chemins de reset les nettoient (`src/overworld.c:480-577`, `src/new_game.c:155`, `src/save.c:868`). Les buffers BG sont alloués/libérés par `InitOverworldBgs` et `CleanupOverworldWindowsAndTilemaps` (`src/overworld.c:1551, 1562`).
- **Fonctions clés :** `LoadMapFromWarp` et `LoadMapFromCameraTransition` construisent l'état de carte après un warp; `LoadMapInStepsLocal`/`LoadMapInStepsLink` organisent le travail différé; `CB1_Overworld` traite l'entrée et `CB2_Overworld` la simulation du terrain; `UpdateAmbientCry` temporise les cris d'ambiance; `SetWarpDestination` prépare la destination consommée par le chargeur.
- **Interactions avec le reste du dépôt :** `src/fieldmap.c` fournit les layouts et transitions de caméra; `src/field_tasks.c` appelle `UpdateAmbientCry`; `src/scrcmd.c` et `src/field_effect.c` utilisent l'API de warp. `src/bg.c` et `src/field_camera.c` gèrent respectivement les couches BG et la caméra. Côté fork, `RomGraphics_GetMapLayout` vient de `src/platform/rom_graphics.c` (voir [sa fiche](../couche-sdl2/rom_graphics.c.md)) et `Bg_ResetDynamicResources`/`Gfx_ResetLayers` resynchronisent les ressources graphiques lors des changements de carte.

## 4. Défauts, bugs & risques techniques

- **Faible — `LoadMapFromCameraTransition`** (`src/overworld.c:965`) : la condition `regionMapSectionId != MAPSEC_BATTLE_FRONTIER || regionMapSectionId != sLastMapSectionId` est toujours vraie, car une même valeur ne peut égaler simultanément ces deux constantes distinctes. `ShowMapNamePopup()` est donc toujours appelé par ce chemin. Défaut hérité de `pret`; confirmer si le popup est souhaité pour toutes les transitions dans ce fork.
- **Faible — `UpdateAmbientCry`** (`src/overworld.c:1436`) : la boucle parcourt `gPlayerParty[i]`, mais vérifie `GetMonAbility(&gPlayerParty[0])`. Swarm n'est détectée que sur le premier Pokémon, même si un membre ultérieur de l'équipe possède cette capacité. Défaut hérité de `pret`.

## 5. Oublis & parties incomplètes

Rien à signaler après vérification des stubs et fonctions de ce fichier; les callbacks de champ et le chemin de chargement local/link sont implémentés. Les limites des fonctions de communication sans fil résident dans d'autres modules et ne sont pas attribuées ici.

## 6. Code bizarre / à revoir

- **Faible — `SetUnusedCallback`** (`src/overworld.c:1647`) stocke un callback dans un état indiqué comme inutilisé; aucun consommateur de cet état n'a été identifié.
- **Faible — `SetCameraToTrackGuestPlayer_2`** (`src/overworld.c:2411`) duplique le comportement de `SetCameraToTrackGuestPlayer`; vérifier si cette variante reste nécessaire.
