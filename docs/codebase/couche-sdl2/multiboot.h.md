# `multiboot.h`

## 1. Carte d'identité
- **Fichiers :** `include/gba/multiboot.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — `//u8 padding;` commenté dans `struct MultiBootParam` (commit `66d1c9bc`) et changement de mode fichier (`100755`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header GBA d'origine `pret` définissant la structure `struct MultiBootParam` et les constantes d'erreur/protocole pour le transfert MultiBoot via câble Link GBA.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement via [`include/gba/gba.h`](gba.h.md) (`gba.h:7`).
- **Structures & état global :**
  - `struct MultiBootParam` (`multiboot.h:9-30`) : paramètres de session MultiBoot (pointeurs `boot_srcp`, `boot_endp`, `masterp`, tableaux `system_work`, `client_data`, compteurs et flags).
  - Constantes `MULTIBOOT_NCHILD` (`3`), `MULTIBOOT_HEADER_SIZE` (`0xc0`), `MULTIBOOT_SEND_SIZE_MIN` (`0x100`), `MULTIBOOT_SEND_SIZE_MAX` (`0x40000`), codes `MULTIBOOT_ERROR_*`, `MULTIBOOT_SERVER_TYPE_*`, `MULTIBOOT_HANDSHAKE_TIMEOUT` (`400`).
- **Interactions avec le reste du dépôt :**
  - Inclus par [`gba.h`](gba.h.md).

## 4. Défauts, bugs & risques techniques
- **Offsets GBA obsolètes sur PC 64 bits (`multiboot.h:21-24`) :** Les commentaires d'offset (`// 20`, `// 24`) supposent des pointeurs 32 bits (4 octets) comme sur GBA ; sur PC 64 bits, les pointeurs `boot_srcp`, `boot_endp`, `masterp` et `reserved2` font 8 octets. Sans impact pratique car le protocole MultiBoot GBA n'est pas utilisé sur PC.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `multiboot.h:13` : `//u8 padding; // 15` commenté (le compilateur insère de toute façon 1 octet de padding avant `u16 handshake_timeout`).
