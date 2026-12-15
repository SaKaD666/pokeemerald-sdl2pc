# `build-linux.sh`

## 1. Carte d'identité
- **Fichiers :** `build-linux.sh`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajouté dans le fork pour orchestrer le build Linux 64/32 bits)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Script wrapper Bash qui vérifie la chaîne d'outils Linux (`gcc`, `g++`, `pkg-config`, `sdl2`, `libpng`, `vulkan`, etc.), calcule une empreinte de configuration (`.build-config`) pour invalider automatiquement le cache d'objets si les flags/outils/Makefiles changent, et lance `make linux` pour 64 bits (`Botis64`), 32 bits (`Botis32`) ou les deux (`BITS=all`).

## 3. Fonctionnement interne & contexte
- **Options CLI :** `--clean` (supprime le cache d'objets et l'exécutable avant de compiler), `--help`/`-h`, et variables d'environnement `BITS=64|32|all`, `JOBS`, `DINFO`, `PERF_LOG`, `LTO`, `EXECUTABLE_NAME`.
- **Vérifications préalables (`build-linux.sh:64-76, 100-115`) :**
  - Vérifie la présence de `make`, `gcc`, `g++`, `cpp`, `as`, `objcopy`, `pkg-config`, `sha256sum`, `zstd`.
  - En 32 bits (`BITS=32|all`), teste la compilation avec `gcc -m32` dans un dossier temporaire nettoyé via `trap cleanup EXIT`.
- **Gestion du cache (`cache_fingerprint`, `build-linux.sh:117-142`) :**
  - Calcule un SHA-256 combinant les variables de build, les versions des outils, `pkg-config` (`sdl2`, `libpng`, `vulkan`), `Makefile`, `*.mk`, `charmap.txt` et les sources de `tools/`.
  - Compare avec `$object_dir/.build-config` et purge `$object_dir` en cas de divergence (`build-linux.sh:170-179`).
- **Invocation Make (`build-linux.sh:181-185`) :**
  - Appelle `make -j"$JOBS" ... linux` et supprime l'exécutable en cas d'échec.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Désynchronisation du dossier de cache en mode `PERF_LOG=1` (`build-linux.sh:151-160`) :** `build-linux.sh` ne gère que `mode=release` ou `mode=debug` (`DINFO=1`), alors que [`Makefile`](Makefile.md) (`Makefile:234-235`) utilise `perf` lorsque `PERF_LOG=1`. Le fichier `.build-config` est donc écrit dans `release/` au lieu de `perf/`.
- **Code mort `librashader` (`build-linux.sh:8-9, 78-98, 182`) :** La fonction `ensure_librashader()` n'est jamais appelée et les variables `LIBRASHADER_SRC_DIR` / `LIBRASHADER_DIR` sont des résidus de `librashader`.
- **Référence obsolète (`build-linux.sh:74`) :** Mentionne `INSTALL_PC.md` au lieu de `INSTALL.md`.

## 6. Code bizarre / à revoir
- **Variable `O_LEVEL` dans l'empreinte (`build-linux.sh:122`) :** `cache_fingerprint` inclut `O_LEVEL=${O_LEVEL:-2}` alors que [`Makefile`](Makefile.md) (`Makefile:276, 304-307`) n'utilise pas `O_LEVEL`.
