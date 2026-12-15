# `bios.c`

## 1. Carte d'identité
- **Fichiers :** `src/platform/bios.c`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — Ajouté par le fork (`pokeemerald-sdl2`), puis modifié pour invalider les caches BG/OAM (`InvalidateGraphicsWrite`), optimiser `CpuSet`/`CpuFastSet` avec `memcpy`, vérifier `src == NULL`, et supprimer `#ifdef PORTABLE` / `#ifdef PLATFORM_SDL2`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Réimplémente en C les appels système (SWI) du BIOS de la GBA utilisés par le moteur : copies/remplissages mémoire (`CpuSet`, `CpuFastSet`), décompressions (`LZ77UnCompVram`, `LZ77UnCompWram`, `RLUnCompWram`, `RLUnCompVram`), transformations affines (`BgAffineSet`, `ObjAffineSet`) et fonctions mathématiques (`ArcTan`, `ArcTan2`, `Sqrt`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé directement par le code du jeu en remplacement des appels BIOS GBA (`include/gba/syscall.h`).
- **Structures & état global :**
  - `sineTable[256]` (`const s16`) : table de sinus en virgule fixe 1.14 utilisée par `BgAffineSet` et `ObjAffineSet`.
  - Aucun état global mutable.
- **Fonctions clés :**
  - `InvalidateGraphicsWrite(dest, size)` (`src/platform/bios.c:5-10`) : notifie `InvalidateBgTilemapRamRange`, `InvalidateBgTilemapVramRange` et `InvalidateOamResourceHandles` après écriture.
  - `CpuSet()` / `CpuFastSet()` (`src/platform/bios.c:44-138`) : copie (`memcpy`) ou remplissage 16/32 bits (par blocs de 32 octets pour `CpuFastSet`).
  - `LZ77UnCompVram()` / `LZ77UnCompWram()` (`src/platform/bios.c:140-238`) : décompression LZ77 GBA.
  - `RLUnCompWram()` / `RLUnCompVram()` (`src/platform/bios.c:240-347`) : décompression Run-Length GBA.
  - `BgAffineSet()` / `ObjAffineSet()` (`src/platform/bios.c:384-441`) : calcul des matrices de transformation affine 2D.
  - `ArcTan()`, `ArcTan2()`, `Sqrt()` (`src/platform/bios.c:444-543`) : implémentations reprises de mGBA.
- **Interactions avec le reste du dépôt :**
  - Appelé par l'ensemble du moteur (`src/bg.c`, `src/sprite.c`, `src/decompress.c`, écrans de menus, combat, etc.).
  - Appelle `InvalidateBgTilemapRamRange()`, `InvalidateBgTilemapVramRange()` (`src/bg.c`) et `InvalidateOamResourceHandles()` (`src/sprite.c`).

## 4. Défauts, bugs & risques techniques
- **Avance de pointeur erronée de 16 octets au lieu de 4 dans `RLUnCompWram` et `RLUnCompVram` (`src/platform/bios.c:247, 294`) :** `src` est de type `const u32 *`. L'instruction `src += 4;` avance le pointeur de `4 * sizeof(u32)` = 16 octets au lieu de sauter les 4 octets d'en-tête, corrompant toute décompression RL.
- **Arithmétique sur `void *` dans `ObjAffineSet` (`src/platform/bios.c:433, 435, 437, 439`) :** `dest += offset;` utilise une extension GCC non standard en C.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Incohérence d'ordre d'invalidation (`src/platform/bios.c:202, 246` vs `179`) :** `LZ77UnCompWram` et `RLUnCompWram` appellent `InvalidateGraphicsWrite()` *avant* la boucle de décompression, alors que `LZ77UnCompVram` et `RLUnCompVram` l'appellent *après*.
