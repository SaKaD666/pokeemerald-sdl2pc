# `music_player.c`

## 1. Carte d'identité
- **Fichiers :** `include/music_player.h`, `src/music_player.c`
- **Module :** `audio`
- **Modifié dans le fork :** Oui, modification majeure. L’ancien sequencer MP2K (~808 lignes) a été retiré; le fichier fournit désormais un pont minimal vers agbplay, des stubs de compatibilité M4A et l’envoi du tampon mixé vers SDL2.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce pair fait la jonction entre l’API M4A du moteur de jeu et le moteur agbplay/SDL2. À chaque mise à jour audio, il demande à agbplay un tampon stéréo flottant puis le transmet à `SDL_QueueAudio` via `Platform_QueueAudio`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `m4aSoundVSync()` est appelée depuis `src/platform/system.c::AudioUpdate()` une fois que `gSoundInit` est vrai. `Platform_QueueAudio()` est implémentée dans `src/platform/sdl2.c`.
- **Structures & état global :** `include/sound_mixer.h` définit `SoundMixerState`; `SOUND_MIXER_INFO_PTR` traite `SOUND_INFO_PTR` comme cette structure. `include/music_player.h` conserve aussi les définitions de compatibilité `MP2KTrack`, `MP2KPlayerState` et instruments pour les conversions de types utilisées par `m4a.c`.
- **Fonctions clés :** `m4aSoundVSync()` lit `samplesPerFrame`, appelle `agbplay_process()` et met `dmaCounter` à jour. `TrackStop()`, `MP2KPlayerMain()`, `MP2KClearChain()`, `SoundMainBTM()` et `MPlayJumpTableCopy()` sont des adaptations/stubs conservées pour satisfaire les symboles historiques.
- **Interactions avec le reste du dépôt :** [m4a.c](./m4a.c.md) référence `TrackStop`, `MP2KPlayerMain` et `MPlayJumpTableCopy`. `deps/agbplay/src/agbplay/agbplay_c.cpp` fournit `agbplay_process()` et les commandes de lecture. `src/platform/sdl2.c` implante la sortie SDL.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- `TrackStop`, `MP2KPlayerMain`, `MP2KClearChain` et `SoundMainBTM` sont des no-op ou copies minimales (`src/music_player.c:10-18`). Ils remplacent explicitement l’ancien sequencer retiré; ce code est incomplet uniquement du point de vue MP2K historique, pas du chemin agbplay actif.
- `MPlayJumpTableCopy()` copie encore la table historique (`src/music_player.c:11-14`), bien que plusieurs fonctions liées soient neutralisées.

## 6. Code bizarre / à revoir
- Réécriture brutale de 808 lignes vers 33 lignes (`src/music_player.c:1-33`) au profit d’un pont unique. La base est conservée dans `include/music_player.h`, dont les structures MP2K dupliquent en partie celles de `include/gba/m4a_internal.h`.
- `agbplayBuf` est statique dans `m4aSoundVSync()`; un seul appel nominal de lecture existe, mais cela empêche toute réentrée concurrente et mérite une validation si le callback SDL devient multithreadé.
