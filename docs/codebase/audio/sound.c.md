# `sound.c`

## 1. Carte d'identité
- **Fichiers :** `include/sound.h`, `src/sound.c`
- **Module :** `audio`
- **Modifié dans le fork :** Oui. Ajout d’un timeout de fondu BGM pour éviter les softlocks, routing des cris vers agbplay depuis les tables ROM, garde des espèces hors plage et variantes de test lorsque agbplay n’est pas initialisé.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit la façade audio de haut niveau utilisée par l’overworld, les combats, les écrans et les scripts. Il gère l’état de la musique de map, les fanfares, les effets sonores, les modes de cry Pokémon, le ducking du BGM et l’interface de compatibilité entre les appels historiques M4A et le moteur agbplay SDL2.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `InitMapMusic()` initialise l’état global; `MapMusicMain()` est appelé périodiquement pour faire avancer les transitions de map music. Les fonctions de fanfare, BGM, SE et cry sont appelées depuis les écrans, combats, scripts et effets.
- **Structures & état global :** `sCurrentMapMusic`, `sNextMapMusic`, `sMapMusicState` et `sMapMusicFadeInSpeed` pilotent les transitions de map. `sFanfares[]` associe les 18 fanfare IDs aux chansons M4A et durées. `gMPlay_PokemonCry`, `gPokemonCryBGMDuckingCounter` et `gDisableMusic` sont les états externes de cry/ducking.
- **Fonctions clés :** `MapMusicMain()` avance la machine d’état du BGM; `PlayFanfareByFanfareNum()` démarre une fanfare et `WaitFanfare()` restaure le BGM; `PlayCryInternal()` calcule les paramètres du cry puis délègue à agbplay; `IsCryPlaying()`/`StopCry()` observent ou arrêtent les cris; `PlayBGM()`/`PlaySE*()` délèguent aux lecteurs M4A correspondants.
- **Interactions avec le reste du dépôt :** [m4a.c](./m4a.c.md) réalise le contrôle des lecteurs. [music_player.c](./music_player.c.md) fournit le rendu audio. `include/constants/sound.h` fournit les modes/volumes; `constants/songs.h` fournit les identifiants MIDI; `deps/agbplay/src/agbplay/agbplay_c.cpp` reçoit les commandes de cry/BGM.

## 4. Défauts, bugs & risques techniques
- **Moyenne — `StopCry` peut déréférencer un pointeur NULL :** `src/sound.c:520-524` appelle `m4aMPlayStop(gMPlay_PokemonCry)` sans vérifier `gMPlay_PokemonCry`. Lorsque aucun cry n’a créé de lecteur historique, le pointeur est initialisé à `NULL` (`src/sound.c:18`); `m4aMPlayStop()` derefère finalement `mplayInfo->ident` (`src/m4a.c:642-660`). Ce chemin peut crasher en mode fallback non agbplay.
- **Faible — accessibilité de la limite de fanfare :** `src/sound.c:196-203` indexe directement `sFanfares[fanfareNum]` sans borne. Les appels actuels utilisent des constantes valides, mais la fonction est publique via `include/sound.h:16` et peut recevoir une valeur extérieure dépassant ARRAY_COUNT.

## 5. Oublis & parties incomplètes
- La correction `species >= 412` (`src/sound.c:467-468`) est un garde fork pour les espèces post-Emerald non présentes dans la table de cry; les cas 388-411 peuvent être bloqués par la deuxième garde `species < 388` en mode agbplay. Le comportement est volontairement conservateur mais doit être traité comme une incompletude de support.

## 6. Code bizarre / à revoir
- `MapMusicMain()` ajoute un timeout de 60 frames (`src/sound.c:65-82`) sur les trois états de fondu. C’est un contournement fork documenté pour les softlocks de warp, mais il stoppe directement le BGM sans confirmer que l’opération externe a terminé.
- Le fichier conserve des chemins agbplay et des chemins M4A historiques en parallèle (`src/sound.c:311-317`, `src/sound.c:526-559`). Ils sont nécessaires au fallback, mais rendent les états locaux et externes susceptibles de diverger.
