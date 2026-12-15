# `build-switch.sh`

## 1. Carte d'identité
- **Fichiers :** `build-switch.sh`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajouté dans le fork pour la cross-compilation Nintendo Switch)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Script wrapper Bash qui télécharge automatiquement la chaîne devkitPro (`devkitA64`, `libnx`, `switch-sdl2`, etc.) dans `build/deps/switch`, extrait `libvulkan.a` depuis `deps/switch-vulkan/`, puis lance `make switch` pour produire `Botis.nro` (ou `Botis-perf.nro` avec `--perf`).

## 3. Fonctionnement interne & contexte
- **Options CLI :** `--clean`, `--deps-only`, `--perf`, `--lto`, `--help`/`-h`.
- **Dépendances Switch (`ensure_switch_deps`, `build-switch.sh:77-168`) :**
  - Si `.ready` ou un binaire/lib manque, télécharge `dkp-linux.db` et `dkp-libs.db` depuis `pkg.devkitpro.org`, résout les paquets via un script `python3` inline, vérifie le `sha256sum` et extrait les archives `.tar.zst` dans `build/deps/switch`.
- **Vulkan Switch (`ensure_switch_vulkan`, `build-switch.sh:67-75`) :**
  - Décompresse `deps/switch-vulkan/lib/libvulkan.a.zst` vers `build/deps/switch/vulkan/lib/libvulkan.a`.
- **Invocation Make (`build-switch.sh:203-209`) :**
  - Exporte `DEVKITPRO` et exécute `exec make switch -j"$JOBS" ...`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Nettoyage incomplet en mode `--perf` (`build-switch.sh:199-201`) :** `--clean` supprime `Botis64.elf`, `Botis.nacp` et `Botis.nro`, mais pas `Botis-perf64.elf` / `Botis-perf.nacp` / `Botis-perf.nro` lorsque `--perf` est actif.
- **Code mort `librashader` (`build-switch.sh:9-10, 170-189, 209`) :** `ensure_librashader_switch()` n'est jamais appelé et `LIBRASHADER_*` sont des résidus.
- **Option `--lto` non documentée (`build-switch.sh:28, 30-34`) :** `--lto` est accepté dans le `case` mais absent de l'aide `--help`.

## 6. Code bizarre / à revoir
Rien à signaler.
