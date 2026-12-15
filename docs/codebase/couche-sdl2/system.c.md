# `system.c`

## 1. Carte d'identité
- **Fichiers :** `src/platform/system.c`, `include/platform/system.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — Ajouté par le fork (`pokeemerald-sdl2`), puis modifié pour utiliser `PORTABLE_FLASH_SIZE` pour `FLASH_BASE`, définir `ENTER_VBLANK()` avec `DISPLAY_HEIGHT`, supprimer `#ifdef PORTABLE` et conditionner `VRAM_` à `#ifndef PLATFORM_SDL2` (migration vers `gfxAtlas`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les tampons mémoire matériels émulés de la GBA (`REG_BASE`, `PLTT`, `OAM`, `FLASH_BASE`, registres d'interruption et `SOUND_INFO_PTR`) ainsi que les deux points d'entrée de synchronisation appelés par la boucle principale SDL2 : `RunDMAsAndVBlank()` (simulation des DMA et de l'interruption VBlank) et `AudioUpdate()` (mise à jour du moteur audio `m4a`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `ENTER_VBLANK()` (`include/platform/system.h:6`) est appelé avant chaque tick de simulation dans `src/platform/sdl2.c:572, 1186` et dans `src/main.c:146` pour positionner `REG_VCOUNT = DISPLAY_HEIGHT` (`160`).
  - `RunDMAsAndVBlank()` (`src/platform/system.c:19-28`) est appelé après `MainLoop()` dans `src/platform/sdl2.c:583` ainsi que dans `src/bg.c:1596`.
  - `AudioUpdate()` (`src/platform/system.c:30-37`) est appelé à chaque frame dans `src/platform/sdl2.c:616, 627`.
- **Structures & état global :**
  - `INTR_CHECK` (`u16`), `INTR_VECTOR` (`void *`) : variables d'état d'interruption GBA.
  - `REG_BASE[0x400]` : registres I/O GBA émulés (aligné sur 4 octets).
  - `PLTT[PLTT_SIZE]` : mémoire palette émulée (alignée sur 4 octets).
  - `VRAM_[VRAM_SIZE]` : désactivé sous `PLATFORM_SDL2` (`#ifndef PLATFORM_SDL2`), la VRAM ayant été migrée vers `gfxAtlas` (`src/platform/gfx.c`).
  - `OAM[OAM_SIZE]` : mémoire OAM émulée (alignée sur 4 octets).
  - `FLASH_BASE[PORTABLE_FLASH_SIZE]` : mémoire Flash émulée pour la sauvegarde (`botis.sav`), alignée sur 4 octets.
  - `SOUND_INFO_PTR` (`struct SoundInfo *`) : pointeur vers l'état du moteur audio `m4a`.
- **Fonctions clés :**
  - `RunDMAsAndVBlank()` : lève le bit VBlank dans `REG_DISPSTAT`, exécute `RunDMAs(DMA_HBLANK)`, appelle `gIntrTable[4]()` (`VBlankIntr`) si `DISPSTAT_VBLANK_INTR` est actif, puis abaisse le bit VBlank.
  - `AudioUpdate()` : si `gSoundInit != FALSE`, appelle `m4aSoundMain()` puis `m4aSoundVSync()`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`sdl2.c`](sdl2.c.md) (`main`, boucle principale), `src/main.c` (`ENTER_VBLANK`), `src/bg.c` (`RunDMAsAndVBlank`).
  - Appelle `RunDMAs()` (`src/platform/dma.c`), `gIntrTable[4]()` (`VBlankIntr` dans `src/main.c`), `m4aSoundMain()` et `m4aSoundVSync()` (`src/m4a.c`).

## 4. Défauts, bugs & risques techniques
- **Mauvais type de DMA déclenché dans `RunDMAsAndVBlank` (`src/platform/system.c:23`, `RunDMAsAndVBlank`) :** La fonction appelle `RunDMAs(DMA_HBLANK)` au lieu de `RunDMAs(DMA_VBLANK)`. Les transferts DMA programmés pour le VBlank ne sont donc pas exécutés ici.
- **Déclaration `extern` incohérente pour `gIntrTable` (`src/platform/system.c:17`) :** Déclaré `extern void (*const gIntrTable[])(void);` alors que `src/main.c:80` définit `IntrFunc gIntrTable[INTR_COUNT];` (non `const`).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Constante d'interruption utilisée sur `REG_DISPSTAT` (`src/platform/system.c:21, 27`, `RunDMAsAndVBlank`) :** `INTR_FLAG_VBLANK` (`0x0001`, masque de registre `IE`/`IF`) est utilisé à la place de `DISPSTAT_VBLANK` (`0x0001`). Les deux valent `1`, donc le comportement est identique, mais la sémantique est incorrecte.
