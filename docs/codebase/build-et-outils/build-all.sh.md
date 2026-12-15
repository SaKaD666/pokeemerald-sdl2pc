# `build-all.sh`

## 1. Carte d'identité
- **Fichiers :** `build-all.sh`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajouté dans le fork pour compiler toutes les cibles PC + Switch en une passe)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Script wrapper Bash qui vérifie toutes les chaînes d'outils (Linux 64/32 bits, MinGW 64/32 bits), télécharge les SDK MinGW SDL2 et Vulkan dans `build/deps/`, puis compile séquentiellement `Botis64`, `Botis64.exe`, `Botis32`, `Botis32.exe` et `Botis.nro` (via [`build-switch.sh`](build-switch.sh.md)).

## 3. Fonctionnement interne & contexte
- **Vérifications & téléchargements (`build-all.sh:58-219`) :**
  - Vérifie les outils natifs et MinGW, `pkg-config` (`sdl2`, `libpng`, `vulkan`) et un test d'édition de liens 32 bits (`check_linux32_link_dependencies`).
  - `ensure_mingw_sdl2` télécharge `SDL2-devel-2.0.16-mingw.tar.gz` depuis `archive.org`.
  - `ensure_mingw_vulkan` télécharge les paquets MSYS2 Vulkan avec vérification `sha256sum`.
- **Compilation (`build_one`, `build-all.sh:316-373`) :**
  - Gère le cache `.build-config` par cible (`cache_fingerprint`, `build-all.sh:264-314`).
  - Lance `make` pour `linux 64`, `winwsl 64`, `linux 32`, `winwsl 32`, puis délègue à `build-switch.sh`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Code mort `librashader` (`build-all.sh:10-11, 221-247, 353`) :** `ensure_librashader()` n'est jamais appelé et `LIBRASHADER_*` sont des résidus.
- **Références obsolètes (`build-all.sh:72, 171, 193`) :** Mentionne `INSTALL_PC.md` au lieu de `INSTALL.md`.

## 6. Code bizarre / à revoir
- **Variable `O_LEVEL` dans l'empreinte (`build-all.sh:287`) :** `cache_fingerprint` inclut `O_LEVEL=${O_LEVEL:-2}` alors que [`Makefile`](Makefile.md) l'ignore.
