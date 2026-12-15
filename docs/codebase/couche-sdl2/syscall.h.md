# `include/gba/syscall.h`

## 1. Carte d'identité
- **Fichier :** `include/gba/syscall.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — ajout de `volatile` sur `dest` dans `CpuSet(const void *src, volatile void *dest, u32 control)` (commit `e86026137`) et garde `#if MODERN && !defined PORTABLE` pour les `_Static_assert` d'alignement.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Déclare les appels système (SWI) du BIOS GBA utilisés par le moteur : réinitialisation (`SoftReset`, `RegisterRamReset`), attente VBlank (`VBlankIntrWait`), mathématiques (`Sqrt`, `ArcTan2`, `Div`), transferts mémoire (`CpuSet`, `CpuFastSet`), transformations affines (`BgAffineSet`, `ObjAffineSet`), décompression (`LZ77UnCompWram`/`Vram`, `RLUnCompWram`/`Vram`) et `MultiBoot`. Sur PC, ces fonctions sont implémentées (ou stubbées) dans [`src/platform/bios.c`](bios.c.md).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header de déclarations inclus via [`include/gba/gba.h`](gba.h.md) dans tout le moteur.
- **Constantes & macros clés :**
  - `RESET_EWRAM` … `RESET_ALL` (`include/gba/syscall.h:4-12`) : masques de réinitialisation pour `SoftReset` / `RegisterRamReset`.
  - `CPU_SET_SRC_FIXED`, `CPU_SET_16BIT`, `CPU_SET_32BIT` (`include/gba/syscall.h:24-26`) et `CPU_FAST_SET_SRC_FIXED` (`include/gba/syscall.h:42`) : flags de contrôle pour `CpuSet` / `CpuFastSet`.
  - Macros `CpuSet` / `CpuFastSet` avec `_Static_assert(_Alignof(...))` (`include/gba/syscall.h:30-40, 46-54`) : actives uniquement si `MODERN && !defined PORTABLE` (désactivées sur le portage PC).
- **Interactions avec le reste du dépôt :**
  - Implémenté par [`src/platform/bios.c`](bios.c.md) (voir cette fiche pour le détail des stubs et comportements PC).
  - Utilisé par [`include/gba/macro.h`](macro.h.md) (`CpuFill*`, `CpuCopy*`, `DmaCopy*`, `DmaFill*`) et l'ensemble du moteur.

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Rien à signaler (les stubs d'implémentation éventuels sont documentés dans [`src/platform/bios.c`](bios.c.md)).

## 6. Code bizarre / à revoir
- Rien à signaler.
