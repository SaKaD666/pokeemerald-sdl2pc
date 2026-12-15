# `wav2agb.cpp`

## 1. Carte d'identité
- **Fichier :** `tools/wav2agb/wav2agb.cpp`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Ajouté (fork) — outil d'ipatix intégré au dépôt
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Point d'entrée CLI de `wav2agb`, l'outil de conversion des fichiers audio `.wav` en fichiers assembleur (`.s`) ou binaires (`.bin`) compatibles avec le moteur sonore GBA (avec support optionnel de la compression DPCM et du chunk personnalisé `agbl`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Compilé via `make_tools.mk` (`TOOL_NAMES`) et référencé dans `Makefile:319` (`WAV2AGB`).
- **Structures & état global :** Variables statiques de configuration (`arg_compress`, `arg_output_type`, `arg_sym`, `arg_input_file`, `arg_output_file`, `arg_set_agbl`, `arg_agbl_value`).
- **Fonctions clés :**
  - `main(int argc, char *argv[])` (`wav2agb.cpp:114-247`) : parse les options CLI, résout le nom de fichier de sortie et le symbole assembleur par défaut, puis appelle soit `write_wav_with_agbl_chunk()` (`--set-agbl`), soit `convert()`.
  - `fix_str(std::string& str)` (`wav2agb.cpp:46-57`) : remplace les caractères non alphanumériques (et un chiffre en position 0) par `_` pour produire un identifiant de symbole valide.
  - `filename_without_ext()` / `filename_without_dir()` (`wav2agb.cpp:67-102`) : manipulation de chemins.
- **Interactions avec le reste du dépôt :**
  - Appelle `converter.h` (`tools/wav2agb/converter.cpp`) et `wav_file.h` (`tools/wav2agb/wav_file.cpp`).

## 4. Défauts, bugs & risques techniques
- **Assertion fragile dans `filename_without_ext()` (`tools/wav2agb/wav2agb.cpp:79`) :** `assert(file_ext_dot_pos != last_path_seperator)` échoue (abort en debug) si le chemin commence par un point sans `/` (ex. `.wav` ou `.`, où `file_ext_dot_pos == 0` et `last_path_seperator == 0`).

## 5. Oublis & parties incomplètes
- **Incohérence d'option CLI (`tools/wav2agb/wav2agb.cpp:21, 128`) :** `usage()` documente `--fast-compress`, mais `main()` parse `--compress-fast`.

## 6. Code bizarre / à revoir
- **Options inconnues traitées comme noms de fichiers (`tools/wav2agb/wav2agb.cpp:175-193`) :** Tout argument non reconnu (même commençant par `-`, ex. `--help` ou `-h`) est interprété comme `arg_input_file` ou `arg_output_file` au lieu de signaler une option invalide.
