# `wav2agb/converter.cpp` / `converter.h`

## 1. Carte d'identité
- **Fichiers :** `tools/wav2agb/converter.cpp`, `tools/wav2agb/converter.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Ajouté (fork)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Cœur algorithmique de `wav2agb` : lit les échantillons depuis `wav_file`, applique les surcharges CLI (`loopStart`, `loopEnd`, `tuning`, `midiKey`, `sampleRate`), calcule le pitch GBA (`pitch * 1024.0`), encode l'audio en PCM 8 bits signé non compressé ou en DPCM 4 bits par blocs de 64 échantillons (`DPCM_BLK_SIZE = 0x40`) avec *lookahead*, et écrit la sortie en assembleur (`.s`) ou en binaire brut (`.bin`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Configuré via les setters (`set_dpcm_lookahead`, `set_wav_*`, `enable_dpcm_*`) puis exécuté par `convert()` depuis [`wav2agb.cpp`](wav2agb.cpp.md).
- **Structures & état global :** Variables statiques de surcharge (`wav_*_override`, `dpcm_verbose`, `dpcm_lookahead_fast`, `dpcm_include_padding`, `dpcm_enc_lookahead`), tables `dpcmLookupTable`, `dpcmIndexTable`, `dpcmFastLookupTable`.
- **Fonctions clés :**
  - `convert()` (`converter.cpp:354-466`) : orchestre l'en-tête 16 octets (flags, pitch, loopStart, loopEnd) et le flux de données en mode `binary` ou `assembly`.
  - `dpcm_lookahead()` (`converter.cpp:153-190`) : recherche récursive (profondeur `1..8`) de l'indice DPCM minimisant l'erreur quadratique.
  - `convert_dpcm_impl()` (`converter.cpp:214-287`) : encode par blocs de 64 échantillons (1 échantillon initial 8 bits + paires de nibbles 4 bits) et calcule le SNR en mode `--verbose`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`wav2agb.cpp`](wav2agb.cpp.md).
  - Lit les échantillons via `wav_file` (`tools/wav2agb/wav_file.cpp`).

## 4. Défauts, bugs & risques techniques
- **Troncature silencieuse dans `agb_out()` (`tools/wav2agb/converter.cpp:16-23`) :** Utilise un buffer fixe `char buf[256]` avec `vsnprintf` ; un nom de symbole `sym` très long (> ~230 caractères) serait tronqué silencieusement.

## 5. Oublis & parties incomplètes
- **`TODO` non implémentés (`tools/wav2agb/converter.cpp:65, 82, 173, 181, 235`) :** Application de *dither noise* lors de la quantification 8 bits et pondération de l'erreur quadratique dans `dpcm_lookahead()`.

## 6. Code bizarre / à revoir
- Rien à signaler.
