# `m4a.c`

## 1. Carte d'identité
- **Fichiers :** `include/m4a.h`, `src/m4a.c`
- **Module :** `audio`
- **Modifié dans le fork :** Oui. Le sequencer MP2K natif est remplacé par des appels vers `agbplay`; les chemins CGB sont neutralisés ou conservés comme compatibilité GBA, et `m4aSoundMain()` devient un stub côté C.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier constitue l’adaptation du moteur M4A/MP2K attendu par le reste du jeu. Il expose les commandes de démarrage, arrêt, reprise et fondu des musiques ainsi que le contrôle des pistes, du tempo, du volume, du panoramique et des effets LFO. Dans le portage SDL2, le rendu sonore réel est effectué par la dépendance `agbplay`; `m4a.c` synchronise les structures M4A du jeu avec cet moteur externe.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `m4aSoundInit()` est appelé depuis `src/main.c`; `m4aSoundVSync()` est rendu via `src/music_player.c` depuis `platform/system.c`. Les fonctions `m4aSongNum*` et `m4aMPlay*` sont appelées par les écrans, scripts, combats et la couche son générale.
- **Structures & état global :** `gSoundInfo`, les quatre lecteurs principaux (`gMPlayInfo_BGM`, `SE1`, `SE2`, `SE3`), leurs pistes et `gMPlayTable` définissent l’état compatible M4A. Les structures Pokémon Cry sont maintenues séparément dans `gPokemonCryMusicPlayers` et `gPokemonCryTracks`.
- **Fonctions clés :** `m4aSoundInit()` initialise les structures compatibles et ouvre les joueurs; `m4aSongNumStart()`, `m4aSongNumStartOrChange()` et `m4aSongNumStop()` délèguent à `agbplay`; `m4aMPlayAllStop/Continue/Fade*` synchronisent les lectures externes puis mettent à jour les structures locales; `SetPokemonCry*` construit/configure le modèle de cri; `MPlayOpen()`/`MPlayStart()` reproduisent l’enregistrement des joueurs et pistes pour le jeu.
- **Interactions avec le reste du dépôt :** `src/m4a_tables.c` fournit les tables de joueurs. `src/sound.c` et `src/music_player.c` réalisent les appels de haut niveau et le mélange. Les définitions internes viennent de `include/gba/m4a_internal.h`; l’implémentation externe vient de `deps/agbplay/src/agbplay/agbplay_c.cpp`.

## 4. Défauts, bugs & risques techniques
- **Faible — `AgbplayPlayerIdx` et pointeurs inconnus :** `src/m4a.c:5-14` retourne `-1` pour un `MusicPlayerInfo` absent de `gMPlayTable`. Les fonctions appelantes transmettent ensuite cet indice à `agbplay_*`, dont plusieurs fonctions vérifient `player_idx >= 0` (`deps/agbplay/src/agbplay/agbplay_c.cpp:198-230`). Les Pokémon Cry utilisent toutefois des lecteurs hors table, mais les appels concernés passent surtout des lecteurs standards. Le risque est limité par les garde-fous externes, mais la conversion implicite reste fragile.
- **Faible — lecture CGB laissée partiellement en place :** `src/m4a.c:244-267` initialise encore des registres SOUNDCNT/NRx et `src/m4a.c:901-1208` contient une implémentation CgbSound complète alors que `MPlayExtender` neutralise explicitement les canaux. Cela augmente la dette technique mais ne doit pas être considéré comme un bug actif tant que `CgbSound` reste remplacée par des stubs.

## 5. Oublis & parties incomplètes
- `m4aSoundMain()` ne fait rien (`src/m4a.c:125-128`). Le traitement audio est désormais dans `m4aSoundVSync()` de `src/music_player.c`, donc c’est une séparation volontaire du fork; elle reste un stub API pour compatibilité.
- Plusieurs anciennes fonctions CGB ne sont plus utilisées : la boucle `for(u8 i...)` ne contient que `// cgb_audio removed` (`src/m4a.c:264-266`), `CgbOscOff` écrit encore les registres GBA (`src/m4a.c:832-852`) et `CgbSound` est conservée comme code historique neutralisé.
- Fonctions M4A toujours présentes comme compatibilité mais marquées `UNUSED` : `m4aSongNumStartOrContinue` et `m4aSongNumContinue` (`src/m4a.c:140-153`).

## 6. Code bizarre / à revoir
- `AgbplayPlayerIdx` retourne seulement le premier match linéaire dans `gMPlayTable` (`src/m4a.c:5-14`) sans valider `-1` avant appel; ajouter une garde rendrait le contrat plus explicite.
- Le morceau conserve une grande quantité de code MP2K/CGB historique malgré la délégation à agbplay (`src/m4a.c:244-1208`, `src/m4a.c:1419-1636`). Il s’agit principalement de compatibilité et ne doit pas être supprimé sans auditer les structures utilisées par les cries et les scripts.
