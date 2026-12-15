# `include/gba/macro.h`

## 1. Carte d'identité
- **Fichier :** `include/gba/macro.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — redirection de `DmaFill16`/`DmaFill32` et `DmaCopy16`/`DmaCopy32` vers `CpuFill*`/`CpuCopy*`, déclaration de `extern void DmaSet(int dmaNum, const void * src, volatile void * dest, u32 control)`, et suppression de `DmaSetUnchecked` (commit `a735b6e58`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit les macros de transfert mémoire et de contrôle matériel héritées du SDK GBA : `CpuFill16`/`32`, `CpuCopy8`/`16`/`32`, `CpuFastFill*`/`CpuFastCopy`, `DmaFill*`/`DmaClear*`/`DmaCopy*` (et variantes `Large` / `Defvars`), `DmaStop` et `IntrEnable`. Sur le portage PC, les transferts `Cpu*` et `DmaCopy*`/`DmaFill*` passent par [`src/platform/bios.c`](bios.c.md) (`CpuSet` / `CpuFastSet`), tandis que `DmaSet` est implémenté dans [`src/platform/dma.c`](dma.c.md).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header de macros inclus via [`include/gba/gba.h`](gba.h.md) dans tout le moteur.
- **Macros clés :**
  - `CpuFill16` / `CpuFill32` (`include/gba/macro.h:23-24`) et `CpuCopy8` / `CpuCopy16` / `CpuCopy32` (`include/gba/macro.h:40-42`) : appellent `CpuSet` (avec `_Static_assert(_Alignof(...) >= (bit / 8))` si `MODERN` est défini).
  - `CpuFastFill` / `CpuFastFill16` / `CpuFastFill8` / `CpuFastCopy` (`include/gba/macro.h:44-56`) : appellent `CpuFastSet`.
  - `DmaFill16`/`32` (`include/gba/macro.h:95-96`) et `DmaCopy16`/`32` (`include/gba/macro.h:143-144`) : redirigés vers `CpuFill*` et `CpuCopy*`.
  - `DmaClear16`/`32`, `DmaCopyLarge16`/`32`, `DmaFillLarge16`/`32`, `DmaClearLarge16`/`32`, `Dma*Defvars` (`include/gba/macro.h:121-225`) : construits au-dessus de `DmaFill*` / `DmaCopy*`.
  - `DmaStop(dmaNum)` (`include/gba/macro.h:227-233`) : modifie directement les registres `REG_ADDR_DMA##dmaNum`.
  - `IntrEnable(flags)` (`include/gba/macro.h:235-243`) : sauvegarde `REG_IME`, désactive les interruptions, active `flags` dans `REG_IE`, puis restaure `REG_IME`.
- **Interactions avec le reste du dépôt :**
  - Appelle `CpuSet` / `CpuFastSet` ([`src/platform/bios.c`](bios.c.md)) et déclare `DmaSet` ([`src/platform/dma.c`](dma.c.md)).
  - Utilise `REG_IME`, `REG_IE` et `REG_ADDR_DMA*` définis dans [`include/gba/io_reg.h`](io_reg.h.md).

## 4. Défauts, bugs & risques techniques
- **Référence à `DmaSetUnchecked` supprimé (`include/gba/macro.h:60-72`) :** Le commit `a735b6e58` a supprimé la macro `DmaSetUnchecked`, mais les branches `#if MODERN && !defined PORTABLE` et `#elif !defined PORTABLE` continuent de l'appeler (`DmaSetUnchecked(dmaNum, src, dest, control)`), ce qui casserait la compilation si `PORTABLE` n'était pas défini.
- **Arithmétique sur `void *` (`include/gba/macro.h:159-160, 176`) :** `DmaCopyLarge` et `DmaFillLarge` font `_src += (block); _dest += (block);` sur des pointeurs `const void *` / `void *` (extension GNU C, non conforme ISO C strict).

## 5. Oublis & parties incomplètes
- **`DmaStop` écrit directement dans `REG_ADDR_DMA*` (`include/gba/macro.h:227-233`) :** Contrairement à `DmaSet` qui passe par [`src/platform/dma.c`](dma.c.md), `DmaStop` manipule directement `dmaRegs[5]` en mémoire I/O simulée.

## 6. Code bizarre / à revoir
- **Macros DMA mortes (`include/gba/macro.h:74-93, 124-141`) :** `DMA_FILL_UNCHECKED`, `DMA_FILL`, `DMA_COPY_UNCHECKED` et `DMA_COPY` ne sont plus appelées par `DmaFill*` / `DmaCopy*` depuis leur redirection vers `CpuFill*` / `CpuCopy*`.
