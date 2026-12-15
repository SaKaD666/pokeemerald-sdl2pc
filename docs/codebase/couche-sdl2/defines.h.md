# `defines.h`

## 1. Carte d'identité
- **Fichier :** `include/gba/defines.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (nettoyage des chemins GBA natifs dans `a735b6e5`, extension widescreen `320x180`, doublement des capacités `PLTT`/`OAM` et `VRAM_SIZE = 0x30000`, puis suppression de `#define VRAM` sous `PLATFORM_SDL2` dans `9446b31c`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les constantes fondamentales, macros d'attributs mémoire et dimensions matérielles/virtuelles de la GBA adaptées au portage PC/SDL2. Il remplace les adresses matérielles fixes de la GBA (`0x05000000`, `0x06000000`, `0x07000000`, `0x03007FF0`) par des symboles `extern` ou des dimensions étendues propres au moteur SDL2.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus en premier par `include/gba/gba.h` (et donc par `include/global.h` dans tout le projet).
- **Structures & état global :**
  - **Qualificateurs neutralisés :** `IWRAM_DATA`, `EWRAM_DATA`, `COMMON_DATA` sont définis à vide (lignes 9-11), `UNUSED` et `ALIGNED(n)` utilisent `__attribute__`.
  - **Variables `extern` :** `SOUND_INFO_PTR`, `INTR_CHECK`, `INTR_VECTOR`, `PLTT[PLTT_SIZE]` (`0x800` octets, aligné sur 4), `OAM[OAM_SIZE]` (`0x7F8` octets pour `255` entrées, aligné sur 4).
  - **Extensions SDL2 :** `BG_PLTT_CAPACITY` et `OBJ_PLTT_CAPACITY` doublés (`2 * 0x200`), `OAM_ENTRY_COUNT = 255` (au lieu de 128), `VRAM_SIZE = 0x30000`, résolution logique étendue `DISPLAY_WIDTH = 320`, `DISPLAY_HEIGHT = 180` avec centrage GBA (`GBA_VIEW_X = 40`, `GBA_VIEW_Y = 10`).
- **Fonctions clés :** Aucune (macros et déclarations `extern` uniquement).
- **Interactions avec le reste du dépôt :**
  - **Inclus par :** [`gba.h`](gba.h.md) et indirectement tout le moteur.
  - **Définitions associées :** Les buffers `PLTT`, `OAM`, `INTR_CHECK`, `INTR_VECTOR`, `SOUND_INFO_PTR` sont définis dans [`system.c`](system.c.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **`include/gba/defines.h:45-68` (`BG_VRAM`, `OBJ_VRAM0`, `OBJ_VRAM_EXT`, `BG_VRAM_EXT`, `OBJ_VRAM1`) :** Ces macros continuent de référencer `VRAM` alors que `VRAM` n'est plus défini sous `PLATFORM_SDL2` depuis le commit `9446b31c` (`#ifndef PLATFORM_SDL2` lignes 40-43). Elles ne provoquent pas d'erreur tant qu'elles ne sont pas expansées, mais constituent du code mort sous SDL2.
- **`include/gba/defines.h` (permissions `100755`) :** Le fichier possède le bit exécutable inutilement.
