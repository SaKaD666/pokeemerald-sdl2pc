# `build-windows.sh`

## 1. Carte d'identité
- **Fichiers :** `build-windows.sh`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajouté dans le fork pour orchestrer la cross-compilation Windows MinGW 64/32 bits)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Script wrapper Bash qui vérifie la chaîne de cross-compilation MinGW (`x86_64-w64-mingw32-*` / `i686-w64-mingw32-*`), la présence des SDK SDL2 et Vulkan Windows dans `build/deps/`, calcule une empreinte de configuration (`.build-config`) et lance `make winwsl` pour produire `Botis64.exe` et/ou `Botis32.exe`.

## 3. Fonctionnement interne & contexte
- **Options CLI :** `--clean`, `--help`/`-h`, et variables d'environnement `BITS=64|32|all`, `JOBS`, `DINFO`, `LTO`, `SDL2_DIR`, `VULKAN_DIR`.
- **Vérifications préalables (`check_tools`, `check_windows_deps`, `build-windows.sh:58-87, 111-118`) :**
  - Vérifie `make`, `sha256sum`, `zstd` et les binaires MinGW (`gcc`, `g++`, `cpp`, `as`, `objcopy`, `windres`).
  - Vérifie `libSDL2.a` et `libvulkan-1.dll.a` dans `SDL2_DIR` et `VULKAN_DIR`.
- **Gestion du cache (`cache_fingerprint`, `build-windows.sh:120-154`) :**
  - Calcule un SHA-256 combinant les flags, versions MinGW, bibliothèques/headers SDL2 & Vulkan, `Makefile`, `*.mk`, `charmap.txt` et `tools/`.
  - Purge `$object_dir` si `.build-config` diverge (`build-windows.sh:181-190`).
- **Invocation Make (`build-windows.sh:192-196`) :**
  - Appelle `make -j"$JOBS" ... winwsl` et supprime l'exécutable en cas d'échec.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Code mort `librashader` (`build-windows.sh:10-11, 89-109, 193`) :** La fonction `ensure_librashader()` n'est jamais appelée et les variables `LIBRASHADER_SRC_DIR` / `LIBRASHADER_DIR` sont des résidus de `librashader`.
- **Référence obsolète (`build-windows.sh:84`) :** Mentionne `INSTALL_PC.md` au lieu de `INSTALL.md`.

## 6. Code bizarre / à revoir
- **Variable `O_LEVEL` dans l'empreinte (`build-windows.sh:132`) :** `cache_fingerprint` inclut `O_LEVEL=${O_LEVEL:-2}` alors que [`Makefile`](Makefile.md) (`Makefile:276, 304-307`) n'utilise pas `O_LEVEL`.
