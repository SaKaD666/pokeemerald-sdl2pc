# `Makefile`

## 1. Carte d'identité
- **Fichiers :** `Makefile`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (portage SDL2/Vulkan/agbplay, cibles `linux` / `winwsl` / `switch`, compilation 64 bits par défaut, suppression des données MIDI/sound_data embarquées, passage à `gnu11`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Point d'entrée central du système de build de `pokeemerald-sdl2pc` (exécutable `Botis`, ou `Botis-perf` avec `PERF_LOG=1`). Il orchestre la compilation des outils natifs (`make_tools.mk`), la génération des assets/cartes/JSON (`generated`), la compilation des shaders Vulkan embarqués, le prétraitement et la compilation des sources C/ASM du jeu, et l'édition de liens finale avec SDL2, Vulkan et `libagbplay.a` pour Linux, Windows (MinGW) et Nintendo Switch (devkitA64/libnx).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Cible par défaut : `.DEFAULT_GOAL := linux` (`Makefile:20`), `all` étant un alias de `linux` (`Makefile:402`).
  - Cibles principales : `linux` (`Botis64`), `winwsl` (`Botis64.exe` via `x86_64-w64-mingw32-`), `switch` (`Botis.nro` via `aarch64-none-elf-`, `nacptool`, `elf2nro`).
  - Dès le parsing du `Makefile` (si `SETUP_PREREQS=1`), exécute `$(MAKE) -f make_tools.mk` puis `$(MAKE) generated` via `$(shell ...)` (`Makefile:355-367`).
- **Variables & configuration :**
  - `PORTABLE := 1` et `MODERN := 1` forcés (`Makefile:1-3, 41-43`).
  - `IS64BIT ?= 1` (`-D VER_64BIT`, `Makefile:82-87`).
  - `DINFO=1` active `-g -O0 -DBOTIS_DEBUG_TOOLS=1`; sinon `-O3` (avec `-flto=auto` si `LTO=1`, `Makefile:298-311`).
  - `OBJ_DIR` isolé par plateforme/variante : `build/pc64/LINUX/vulkan/release` (ou `debug`/`perf`), `build/switch64/...` (`Makefile:231-249`).
- **Chaîne de compilation & règles :**
  - C (`$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.c`, `Makefile:474-483`) : `$(CPP)` → `$(PREPROC)` → `$(CC1)` → ajout `.text\n\t.align\t2, 0` → `$(AS)`.
  - Dépendances `.d` générées par `$(SCANINC)` (`Makefile:485-522`).
  - Shaders Vulkan compilés via `glslangValidator -V` et convertis en headers C via `xxd -i` (`embedded_gba_compute.h`, `embedded_lcd_perfect.h`, `Makefile:530-540`).
  - Icône Win32 embarquée via `xxd -i` (`embedded_icon.h`, `Makefile:524-526`).
- **Interactions avec le reste du dépôt :**
  - Inclut `make_tools.mk` (`Makefile:316`), `graphics_file_rules.mk`, `map_data_rules.mk`, `json_data_rules.mk` et `audio_rules.mk` (`Makefile:440-443`).
  - Lie `deps/agbplay/build-$(AGBPLAY_ARCH)/src/agbplay/libagbplay.a` (`Makefile:192`).

```mermaid
flowchart LR
    M["Makefile (parsing)"] --> MT["make -f make_tools.mk"]
    M --> MG["make generated"]
    MG --> INC["*_rules.mk + scaninc (.d)"]
    INC --> CC["CPP -> preproc -> cc1 -> as (.o)"]
    SH["glslangValidator + xxd"] --> CC
    CC --> LD["gcc + SDL2 + Vulkan + libagbplay.a"]
    LD --> BIN["Botis64 / Botis64.exe / Botis.nro"]
```

## 4. Défauts, bugs & risques techniques
- **Masquage d'erreurs de types 64 bits (`Makefile:295`) :** `override CFLAGS` inclut `-Wno-error=incompatible-pointer-types -Wno-error=int-conversion`. En mode 64 bits (`IS64BIT=1`), cela masque des troncatures potentielles de pointeurs 64 bits en `int` 32 bits et des conversions incompatibles.
- **Création systématique des dossiers d'objets (`Makefile:399`) :** `$(shell mkdir -p $(SUBDIRS))` s'exécute même lors d'un `make clean` ou `make tidy`.

## 5. Oublis & parties incomplètes
- **Résidus `librashader` (`Makefile:148-183`) :** Les variables `LIBRASHADER_DIR`, `LIBRASHADER_ARCH`, `LIBRASHADER_LFLAGS`, `LIBRASHADER_LIB` et `LIBRASHADER_LINK_FLAGS` (vide) sont toujours définies alors que le commentaire `Makefile:183` indique `# librashader replaced by native lcd_perfect Vulkan pipeline`.
- **Dépendance manquante sur `generated` (`Makefile:445-447`) :** `# NOTE: Tools must have been built prior (FIXME)` — la cible `generated` ne déclare pas les outils comme prérequis.

## 6. Code bizarre / à revoir
- **Appels récursifs à `$(MAKE)` dans `$(shell ...)` (`Makefile:355-367`) :** `make_tools.mk` et `generated` sont exécutés pendant la phase d'évaluation du `Makefile` plutôt que via des dépendances de cibles Make.
- **Variable morte `O_LEVEL` (`Makefile:276`) :** `O_LEVEL ?= 2` est défini mais jamais utilisé (écrasé par `-O0` ou `-O3` à `Makefile:304-307`).
- **Pipeline `cc1` manuel avec substitution bash (`Makefile:294, 477`) :** Appel direct à `cc1` suivi de `cat - <(echo -e ".text\n\t.align\t2, 0") | $(AS)` au lieu de laisser le driver `gcc` gérer l'assemblage.
