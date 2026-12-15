# `io_reg.h`

## 1. Carte d'identité
- **Fichier :** `include/gba/io_reg.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (suppression du `#ifndef PORTABLE` autour de `REG_BASE = 0x4000000` dans le commit `a735b6e5`, laissant uniquement `extern unsigned char REG_BASE[];`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Déclare le tableau virtuel `REG_BASE[]` et définit l'ensemble des offsets (`REG_OFFSET_*`), adresses (`REG_ADDR_*`), accesseurs (`REG_*`, `vu8`/`vu16`/`vu32`) et masques de bits des registres d'entrées/sorties matériels de la GBA (vidéo PPU, audio, DMA, timers, SIO, keypad, interruptions `IE`/`IF`/`IME`, `WAITCNT`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par [`gba.h`](gba.h.md) dans tout le moteur. Les lectures/écritures sur `REG_*` accèdent en réalité au buffer RAM `REG_BASE[0x400]` défini dans [`system.c`](system.c.md) (aligné sur 4 octets).
- **Structures & état global :**
  - `extern unsigned char REG_BASE[];` (`include/gba/io_reg.h:4`).
  - Offsets et adresses de tous les registres GBA (`DISPCNT` à `WAITCNT`, lignes 8–778).
- **Fonctions clés :** Aucune (macros uniquement).
- **Interactions avec le reste du dépôt :**
  - **Inclus par :** [`gba.h`](gba.h.md) et indirectement tout le moteur.
  - **Définition associée :** `unsigned char REG_BASE[0x400]` dans [`system.c`](system.c.md) (et redéclaration `extern` dans `src/agb_flash_mx.c:5`).
  - **Consommateurs SDL2 :** [`sdl2.c`](sdl2.c.md), [`gfx.c`](gfx.c.md), [`dma.c`](dma.c.md), [`gba_render.comp`](gba_render.comp.md), etc. lisent les registres stockés dans `REG_BASE` pour piloter le rendu, le son et les entrées.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler (de nombreux registres GBA définis ici — comme `WAITCNT`, `SOUNDBIAS`, `SIOCNT` ou certains bits de `DISPSTAT` — sont ignorés par la couche SDL2, ce qui est normal pour un portage PC).

## 6. Code bizarre / à revoir
- **`include/gba/io_reg.h` (permissions `100755`) :** Le fichier possède le bit exécutable inutilement.
