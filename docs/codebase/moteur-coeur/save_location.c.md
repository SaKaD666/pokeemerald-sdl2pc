# `save_location.c`

## 1. Carte d'identité
- **Fichiers :** `src/save_location.c`, `include/save_location.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (synchronisation `pret` / nettoyage de commentaires ; aucune logique spécifique SDL2 ajoutée)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère les drapeaux de sauvegarde liés à la localisation du joueur (`gSaveBlock2Ptr->specialSaveWarpFlags`) ainsi que les drapeaux de liaison GameCube (`gSaveBlock2Ptr->gcnLinkFlags` pour Pokémon Colosseum/XD). Ces drapeaux permettent au jeu (ou à des outils/jeux externes sur GBA) de savoir si le joueur a sauvegardé dans un Centre Pokémon, dans le lobby de la Tour de Combat, après avoir battu la Ligue, ou s'il a débloqué le Pokédex.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `TrySetMapSaveWarpStatus()` est appelée depuis `src/overworld.c` (lignes 936 et 990) lors des transitions de carte / chargement de l'overworld pour mettre à jour les bits `POKECENTER_SAVEWARP`, `LOBBY_SAVEWARP` et `UNK_SPECIAL_SAVE_WARP_FLAG_3`.
  - `SetChampionSaveWarp()` est appelée via le script `special SetChampionSaveWarp` (`data/scripts/hall_of_fame.inc:2`, déclaré dans `data/specials.inc:360`).
  - `SetUnlockedPokedexFlags()` est appelée via le script `special SetUnlockedPokedexFlags` (`data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc:547`, déclaré dans `data/specials.inc:513`).
- **Structures & état global :**
  - Lit `gSaveBlock1Ptr->location.mapGroup` et `mapNum` pour identifier la carte courante (`(mapGroup << 8) + mapNum`).
  - Modifie `gSaveBlock2Ptr->specialSaveWarpFlags` (`u8` dans `include/global.h:553`) et `gSaveBlock2Ptr->gcnLinkFlags` (`u32` dans `include/global.h:586`).
  - Listes statiques de cartes terminées par `LIST_END` (`0xFFFF`) : `sSaveLocationPokeCenterList` (38 cartes de Centres Pokémon, Ligue et salles link), `sSaveLocationReloadLocList` (`MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY`), et `sEmptyMapList` (vide).
- **Fonctions clés :**
  - `TrySetMapSaveWarpStatus()` (`src/save_location.c:115`) : met à jour les trois bits de warp liés à la carte courante.
  - `SetUnlockedPokedexFlags()` (`src/save_location.c:125`) : active les bits `0, 1, 2, 3, 4, 5, 15` de `gcnLinkFlags`.
  - `SetChampionSaveWarp()` (`src/save_location.c:136`) : active `CHAMPION_SAVEWARP` (`1 << 7`).
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/overworld.c` et les scripts (`data/specials.inc`).
  - `specialSaveWarpFlags` est également manipulé par [`load_save.c`](load_save.c.md) (`CONTINUE_GAME_WARP`), `src/new_game.c:167`, `src/union_room.c:1272`, et exposé dans l'en-tête Game Freak (`src/rom_header_gf.c:144,160`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Déclaration manquante dans le header :** `SetUnlockedPokedexFlags()` (`src/save_location.c:125`) est définie comme fonction publique et référencée dans `data/specials.inc:513`, mais n'est pas déclarée dans `include/save_location.h` (seules `TrySetMapSaveWarpStatus` et `SetChampionSaveWarp` y figurent).
- **Fonctionnalité GBA/GCN inutilisée sur PC :** `gcnLinkFlags` (`src/save_location.c:125-134`) et l'exposition des offsets dans `src/rom_header_gf.c:144,160` servent à la connectivité GameCube (Pokémon Colosseum/XD) sur matériel GBA réel et n'ont pas d'effet actif dans le portage SDL2.

## 6. Code bizarre / à revoir
- **Code mort / vestigial :** `sEmptyMapList` (`src/save_location.c:80-83`), `IsCurMapInEmptyList()` (`src/save_location.c:85-88`), `TrySetUnknownWarpStatus()` (`src/save_location.c:107-113`) et `UNK_SPECIAL_SAVE_WARP_FLAG_3` (`include/save_location.h:8`) ne servent qu'à remettre systématiquement ce bit à zéro à chaque appel de `TrySetMapSaveWarpStatus()`.
- **Masque de bits éclaté :** `SetUnlockedPokedexFlags()` (`src/save_location.c:125-134`) effectue 7 opérations `|=` successives dans un ordre non séquentiel (`15, 0, 1, 2, 4, 5, 3`) au lieu d'un seul masque combiné.
