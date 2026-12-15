# `sound_mixer.h`

## 1. Carte d'identité
- **Fichiers :** `include/sound_mixer.h`
- **Module :** `audio`
- **Modifié dans le fork :** Oui. Le header a été sorti de son ancien enveloppement `#ifdef PORTABLE` et sert maintenant à décrire la vue native du mixer utilisée par `m4aSoundVSync`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header décrit les structures compatibles MP2K du mixer et l’état global du mélangeur audio. Il fournit l’adresse logique `SOUND_MIXER_INFO_PTR`, les seize canaux d’échantillon et le tampon de sortie flottant utilisé comme pont vers agbplay/SDL2.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Aucun constructeur ne manipule ces objets directement dans le chemin actif; `src/music_player.c` caste `SOUND_INFO_PTR` vers `SoundMixerState` puis lit `samplesPerFrame` et `dmaCounter`.
- **Structures & état global :** `MixerSource` représente une source PCM/CGB avec unions de compatibilité. `SoundMixerState` contient verrouillage, DMA, fréquence, callbacks historiques, les douze sources `chans` et `outBuffer[MIXED_AUDIO_BUFFER_SIZE*2]`.
- **Fonctions clés :** `SOUND_MIXER_INFO_PTR` mappe l’état sur `SOUND_INFO_PTR`. `MixerRamFunc` décrit l’ancien callback de traitement RAM conservé pour compatibilité; `MAX_SAMPLE_CHANNELS` fixe douze voix et `MIXED_AUDIO_BUFFER_SIZE` décrit 4907 positions mixtes.
- **Interactions avec le reste du dépôt :** [music_player.c](./music_player.c.md) est le seul consommateur direct confirmé. [m4a.c](./m4a.c.md) initialise `SOUND_INFO_PTR` via `SoundInfo`; `include/gba/m4a_internal.h` fournit les types historiques de piste/canal auxquels `MixerSource.track` pointe.

## 4. Défauts, bugs & risques techniques
- **Faible — dépendance circulaire et absence de garde sur `music_player.h` :** `include/sound_mixer.h:3-4` inclut `music_player.h`, tandis que `include/music_player.h:4-5` inclut `sound_mixer.h`; `music_player.h` n’a aucun include guard. Le garde de `sound_mixer.h` casse seulement une direction de la récursion. Ceci compile dans les unités actuelles, mais rend l’ordre d’inclusion fragile et pourrait produire des redéfinitions dans un nouvel include direct.
- **Faible — `outBuffer` reste lié à 64 bits :** `include/sound_mixer.h:106-107` déclare un énorme tampon float dans une vue historique basée sur `s8 outBuffer` commentée. Le code actif ne traite pas ce tableau (`src/music_player.c:20-30`) mais toute réactivation du mixer pourrait dépendre de l’alignement/du layout 64 bits.

## 5. Oublis & parties incomplètes
- Plusieurs champs/callbacks sont hérités du mixer GBA mais sans implémentation active dans `src/music_player.c`: `cgbMixerFunc`, `mp2kEventFuncTable`, `cgbChans`, `chans` et `outBuffer`.

## 6. Code bizarre / à revoir
- `MIXER_LOCKED` et `MIXER_UNLOCKED` sont dupliqués sémantiquement avec `PLAYER_LOCKED/PLAYER_UNLOCKED` (`include/sound_mixer.h:6-7`, `include/music_player.h:7-8`), avec un garde circulaire entre les deux headers.
- Les unions `ct/fw` et les champs `padding*` utilisent explicitement des vues GBA puis PC dans la même structure (`include/sound_mixer.h:12-75`), héritage historique qui complique l’audit du layout.
