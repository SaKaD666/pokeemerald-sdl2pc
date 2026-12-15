# `include/gba/m4a_internal.h`

## 1. Carte d'identité
- **Fichier :** `include/gba/m4a_internal.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — adaptation au portage PC/SDL2 (`sampleTyping` en `float`, `PCM_DMA_BUF_SIZE = 4907`, `pcmBuffer` en `float`, `hasBeenRanOnce` dans `MusicPlayerInfo`, padding `VER_64BIT` dans `PokemonCrySong`, déclarations `MP2K_*`, et nettoyage `#ifdef PORTABLE` au commit `a735b6e58`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Définit l'ensemble des structures internes, constantes et prototypes du moteur audio `m4a` (MKS4AGB / MP2K) : canaux DirectSound (`SoundChannel`), canaux CGB (`CgbChannel`), état global du mixer (`SoundInfo`), lecteurs de musique (`MusicPlayerInfo`, `MusicPlayerTrack`, `MusicPlayer`), chansons (`SongHeader`, `PokemonCrySong`), tables de fréquences/enveloppes et gestionnaires d'événements MIDI (`MP2K_event_*`, `ply_*`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header inclus par le moteur audio (`src/m4a.c`, `src/sound.c`) et la couche audio SDL2.
- **Structures & état global :**
  - `struct SoundInfo` (`include/gba/m4a_internal.h:187-223`) : état central du mixer (`ident`, `pcmDmaCounter`, `reverb`, `maxChans`, `masterVolume`, `chans[12]`, `pcmBuffer[PCM_DMA_BUF_SIZE * 2]` en `float`).
  - `struct SoundChannel` (`include/gba/m4a_internal.h:134-168`) et `struct CgbChannel` (`include/gba/m4a_internal.h:91-130`) : état des 12 canaux PCM et des 4 canaux CGB.
  - `struct MusicPlayerInfo` (`include/gba/m4a_internal.h:332-356`) et `struct MusicPlayerTrack` (`include/gba/m4a_internal.h:277-318`) : état de lecture des pistes, tempo, fade, et `hasBeenRanOnce` (ajouté pour corriger les blocages des cris Pokémon en vitesse accélérée, commit `41010a766`).
  - `struct PokemonCrySong` (`include/gba/m4a_internal.h:235-268`) : structure binaire synthétisant le flux d'un cri Pokémon, avec padding `#ifdef VER_64BIT` pour aligner `uintptr_t gotoTarget`.
- **Interactions avec le reste du dépôt :**
  - Inclut `global.h`, `music_player.h` et [`include/gba/gba.h`](gba.h.md).
  - Déclare les tables et fonctions implémentées dans `src/m4a.c` et `src/m4a_tables.c`.

## 4. Défauts, bugs & risques techniques
- **Champ `ident` non `volatile` (`include/gba/m4a_internal.h:189-193`) :** `SoundInfo.ident` sert de verrou logique lors des opérations sensibles ; le commentaire signale explicitement qu'il devrait être `volatile` pour éviter des *race conditions* (d'autant plus pertinent sur PC avec un thread audio SDL2 séparé).
- **Dépendance à `VER_64BIT` dans `PokemonCrySong` (`include/gba/m4a_internal.h:246-250`) :** Le padding `u8 gap2[4]` est conditionné par `#ifdef VER_64BIT` pour maintenir l'alignement de `uintptr_t gotoTarget` dans un flux d'octets interprété séquentiellement.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Coexistence de deux jeux de types (`include/gba/m4a_internal.h:420-423, 467-489`) :** `TrackStop`, `MP2KClearChain` et les `MP2K_event_*` utilisent `struct MP2KPlayerState *` / `struct MP2KTrack *` / `struct MixerSource *` (de `music_player.h`), tandis que `ply_memacc`, `ply_xcmd`, `ply_note` et `ply_x*` utilisent encore `struct MusicPlayerInfo *` / `struct MusicPlayerTrack *`.
