# `include/gba/types.h`

## 1. Carte d'identité
- **Fichier :** `include/gba/types.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — passage aux types standard `<stdint.h>` (`uint8_t`…`int64_t`) pour la portabilité 32/64 bits, et ajout des typedefs `sf8`/`uf8`/`sf16`/`uf16`/`sf32`/`uf32` (commit `40d09fdcf`, tentative d'intégration `m4a`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header fondamental définissant les types entiers à taille fixe (`u8`…`u64`, `s8`…`s64`, variantes `volatile`), les flottants (`f32`, `f64`), les booléens (`bool8`, `bool16`, `bool32`), ainsi que les structures matérielles GBA de base (registres de contrôle de BG `BgCnt`, entrées de palette `PlttData`, attributs OAM `OamData`, matrices affines `BgAffineSrcData`/`BgAffineDstData`/`ObjAffineSrcData` et contrôle SIO `SioMultiCnt`) et les constantes/macros associées aux sprites OAM et au mode multijoueur.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur (aucun code exécutable), inclus quasi universellement via [`include/gba/gba.h`](gba.h.md) et `include/global.h`.
- **Structures & état global :**
  - Types scalaires : `u8`/`s8`, `u16`/`s16`, `u32`/`s32`, `u64`/`s64` (basés sur `<stdint.h>`), variantes `volatile` (`vu8`…`vs64`), `f32`/`f64`, `bool8`/`bool16`/`bool32` (et `vbool*`), ainsi que `sf8`/`uf8`/`sf16`/`uf16`/`sf32`/`uf32` (`int_fast*_t` / `uint_fast*_t`).
  - `struct BgCnt` / `vBgCnt` (`include/gba/types.h:41-52`) : champs de bits du registre `BGxCNT` (16 bits : priorité, base tuiles, `dsCharBaseBlock`, mosaïque, mode palette, base tilemap, overflow, taille).
  - `struct PlttData` (`include/gba/types.h:54-60`) : couleur RGB555 sur 16 bits (`r:5`, `g:5`, `b:5`, `unused_15:1`).
  - `struct OamData` (`include/gba/types.h:62-79`) : entrée OAM sur 8 octets (coordonnées `y`/`x`, mode affine/objet, mosaïque, bpp, forme, taille, `tileNum`, priorité, palette, `affineParam`).
  - `struct BgAffineSrcData`, `struct BgAffineDstData`, `struct ObjAffineSrcData` (`include/gba/types.h:127-153`) : paramètres d'entrée/sortie pour les calculs de transformations affines (utilisés par les syscalls `BgAffineSet` / `ObjAffineSet` dans [`src/platform/bios.c`](bios.c.md)).
  - `struct SioMultiCnt` (`include/gba/types.h:156-169`) : champs de bits du registre `SIOCNT` en mode multijoueur.
- **Macros clés :**
  - `SPRITE_SIZE_8x8` … `SPRITE_SIZE_32x64`, `SPRITE_SIZE(dim)`, `SPRITE_SHAPE(dim)` (`include/gba/types.h:109-125`) : encodage combiné taille/forme OAM.
  - `ST_OAM_*` (`include/gba/types.h:81-107`) et `ST_SIO_*` (`include/gba/types.h:171-177`) : constantes OAM et SIO.
- **Interactions avec le reste du dépôt :**
  - Inclus par [`include/gba/gba.h`](gba.h.md), [`include/gba/io_reg.h`](io_reg.h.md), [`src/platform/bios.c`](bios.c.md) et l'ensemble des modules du jeu.

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- *(Note de portabilité mineure)* : `struct BgCnt`, `struct PlttData`, `struct OamData` et `struct SioMultiCnt` (`include/gba/types.h:41-79, 156-169`) reposent sur des bitfields C dont l'ordre de packing dépend de l'endianness et du compilateur ; sur les cibles little-endian supportées (x86_64/ARM64 avec GCC/Clang), le layout correspond à celui de la GBA.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Typedefs inutilisés (`include/gba/types.h:34-39`) :** `sf8`, `uf8`, `sf16`, `uf16`, `sf32`, `uf32` ont été ajoutés par le fork dans le commit `40d09fdcf` (*« attempt to integrate m4a (does not link) »*) et ne sont utilisés nulle part dans le dépôt.
