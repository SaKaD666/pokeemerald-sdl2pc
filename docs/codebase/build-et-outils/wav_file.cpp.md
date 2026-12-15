# `wav_file.cpp` / `wav_file.h`

## 1. Carte d'identité
- **Fichiers :** `tools/wav2agb/wav_file.cpp`, `tools/wav2agb/wav_file.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Ajouté (fork)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Parseur et lecteur de fichiers audio `.wav` (RIFF/WAVE) pour `wav2agb`. Il extrait les métadonnées (`fmt `, `smpl`, et les chunks personnalisés `agbp` / `agbl`), décode les échantillons PCM/float (`u8`, `s16`, `s24`, `s32`, `f32`, `f64`) en `double` normalisés `[-1.0, 1.0]` par blocs de 2048 échantillons, et permet la réécriture d'un `.wav` avec un chunk `agbl`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Instancié dans [`wav2agb.cpp`](wav2agb.cpp.md) (`--set-agbl`) et [`wav2agb_converter.cpp`](wav2agb_converter.cpp.md) (`convert()`).
- **Structures & état global :**
  - `struct WavChunk` (`wav_file.h:12-15`) : `{ id, data }`.
  - `class wav_file` (`wav_file.h:21-51`) : flux `ifs`, cache `loadBuffer` (2048 échantillons), métadonnées (`sampleRate`, `numSamples`, `loopStart`, `loopEnd`, `loopEnabled`, `tuning`, `midiKey`, `agbPitch`, `agbLoopEnd`).
- **Fonctions clés :**
  - `wav_file::wav_file(const std::string& path)` (`wav_file.cpp:82-209`) : valide l'en-tête RIFF/WAVE et parcourt tous les chunks.
  - `wav_file::readData(size_t location, double *data, size_t len)` (`wav_file.cpp:216-306`) : lit et normalise les échantillons à la demande avec cache par bloc.
  - `write_wav_with_agbl_chunk()` (`wav_file.cpp:310-374`) : insère ou met à jour le chunk `agbl` et réécrit le fichier `.wav`.
- **Interactions avec le reste du dépôt :**
  - Utilisé par [`wav2agb.cpp`](wav2agb.cpp.md) et [`wav2agb_converter.cpp`](wav2agb_converter.cpp.md).

## 4. Défauts, bugs & risques techniques
- **Décalage signé dans `readData()` (`tools/wav2agb/wav_file.cpp:264, 277`) :** `ld[... + 3] << 24` décale un `uint8_t` promu en `int` signé de 24 bits, ce qui est un comportement indéfini en C++ lorsque l'octet vaut `>= 0x80`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Double chargement du chunk `data` (`tools/wav2agb/wav_file.cpp:119-123`) :** Le constructeur charge l'intégralité de chaque chunk (y compris `data`) en mémoire dans `this->chunks` alors que `readData()` relit ensuite `data` depuis le disque.
- **Membre inutilisé (`tools/wav2agb/wav_file.h:34`) :** `loadBufferBlock` est déclaré mais jamais utilisé.
