# `rom_graphics.c`

## 1. Carte d'identité
- **Fichiers :** `src/platform/rom_graphics.c`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — ajouté par le fork (`45df1a384`, `956bc7127`, `f8e017be7`, `796d39d6d`, `901d60a36`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Patche au démarrage les tables de graphismes, palettes, icônes, layouts de cartes, wallpapers, Pokénav, sprites overworld et graphismes d'intro/effets de terrain pour qu'ils pointent directement vers les données de la ROM GBA chargée en mémoire (`Platform_GetRomData`), évitant d'embarquer ces assets dans le binaire natif.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `RomGraphics_Init()` (`src/platform/rom_graphics.c:278`) est appelé une fois au démarrage depuis [`sdl2.c`](sdl2.c.md) (`src/platform/sdl2.c:457`) après le chargement de la ROM `.gba`.
- **Structures & état global :**
  - `sRomData`, `sRomSize` (`src/platform/rom_graphics.c:23-24`) : pointeur et taille de la ROM chargée.
  - `sOverworldInfos[NUM_OBJ_EVENT_GFX]` (`src/platform/rom_graphics.c:97`) : copies modifiables des `ObjectEventGraphicsInfo` pour rediriger leurs frames.
  - `sMapLayouts[MAP_LAYOUT_COUNT]` et `sMapLayoutsPatched` (`src/platform/rom_graphics.c:98-99`) : copies des layouts de cartes avec pointeurs `border`/`map` patchés vers la ROM.
- **Fonctions clés :**
  - `RomPtr` / `RomReadU32` (`src/platform/rom_graphics.c:26-42`) : convertissent un pointeur GBA (`0x08xxxxxx`) en pointeur hôte et lisent un `u32` little-endian depuis la ROM avec vérification de bornes.
  - `PatchCompressedSheetTable`, `PatchCompressedPaletteTable`, `PatchIconTable`, `PatchItemIconTable` (`src/platform/rom_graphics.c:44-93`) : patchent les tables de sprites Pokémon, dresseurs, empreintes et icônes d'objets.
  - `PatchMapLayouts` / `RomGraphics_GetMapLayout` (`src/platform/rom_graphics.c:101-131`) : patchent les pointeurs `border` et `map` des layouts et exposent `RomGraphics_GetMapLayout(u16 mapLayoutId)`.
  - `PatchObjectEventGraphics` (`src/platform/rom_graphics.c:133-180`) : alloue dynamiquement (`malloc`) de nouveaux tableaux `SpriteFrameImage` pointant vers la ROM pour les sprites overworld.
  - `PatchWallpapers` / `PatchPokenav` (`src/platform/rom_graphics.c:189-276`) : patchent les fonds de boîtes PC et les ressources Pokénav.
  - `RomGraphics_Init` (`src/platform/rom_graphics.c:278-338`) : orchestre tous les patchs et appelle les `*_InitRomGraphics(rom)` des modules d'intro et d'effets de terrain.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`sdl2.c`](sdl2.c.md) (`src/platform/sdl2.c:457`).
  - `RomGraphics_GetMapLayout` est appelé par `src/overworld.c:662` et `src/battle_pyramid.c:1533, 1546`.

## 4. Défauts, bugs & risques techniques
- **Absence de vérification de taille ROM sur les offsets directs** (`src/platform/rom_graphics.c:244, 281, 323, 330-332`) : `RomGraphics_Init` ne vérifie que `sRomSize < 0x200`, puis `PatchPokenav` et le bloc final calculent directement `sRomData + offset` jusqu'à `0xDDE12C` sans vérifier `sRomSize` (lecture hors-limites sur ROM tronquée).
- **Offsets codés en dur pour `BPEE` (Emerald US)** (`src/platform/rom_graphics.c:211-242, 298-308, 323, 330-332`) : incompatible avec toute autre version/langue de ROM.
- **Underflow `u32` potentiel sur le header ROM** (`src/platform/rom_graphics.c:285-289`) : `RomReadU32(...) - 0x08000000` n'est pas gardé si la valeur lue est `< 0x08000000`.
- **Fuite mémoire et déclaration manuelle de `malloc`** (`src/platform/rom_graphics.c:12, 168`) : `malloc` est déclaré à la main sans `<stdlib.h>`, et les tableaux `newImages` alloués dans `PatchObjectEventGraphics` ne sont jamais libérés.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Redéclarations `extern` locales et structs dupliquées** (`src/platform/rom_graphics.c:14, 182-187, 257, 312-322`) : contourne les headers en dupliquant des définitions (`struct Wallpaper`, `struct CompressedSpriteSheetNoSize`) et en déclarant des `extern` locaux.
- **Appel redondant à `Platform_GetRomData(NULL)`** (`src/platform/rom_graphics.c:311`) alors que `sRomData` est déjà initialisé à la ligne 280.
- **Constantes magiques** (`src/platform/rom_graphics.c:16-18, 95`) : `MON_SPRITE_TABLE_COUNT` (412), `TRAINER_FRONT_COUNT` (93), `TRAINER_BACK_COUNT` (8), `MAP_LAYOUT_COUNT` (441) codés en dur.
