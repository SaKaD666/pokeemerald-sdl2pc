# `graphics.c`

## 1. Carte d'identité
- **Fichiers :** `src/graphics.c`, `include/graphics.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajout de `gCategoryIcons_Gfx` pour les icônes Physique/Spécial/Statut, ajout des sprites/icônes/palettes Gen 4-9 pour 639 espèces aux lignes 1601–4795, et nettoyage d'assets inutilisés lors du chargement depuis la ROM)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Registre central des ressources graphiques du jeu (tilesets, palettes, tilemaps, sprites d'interfaces, animations de combat, icônes et sprites Pokémon). Chaque symbole déclaré dans `include/graphics.h` (`extern const ...`) et défini dans `src/graphics.c` embarque directement les données binaires converties par `gbagfx` via les macros `INCGFX_U8` / `INCGFX_U16` / `INCGFX_U32`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Aucun code exécutable ni fonction. Les tableaux `const` sont compilés dans la section `.rodata` du binaire (ou inclus via `#include "data/graphics/..."`) et référencés à la demande par les moteurs de rendu, les écrans de menus, l'overworld et le système de combat.
- **Structures & état global :**
  - `include/graphics.h` (8 271 lignes) : uniquement des déclarations `extern const u8/u16/u32 ...[]`.
  - `src/graphics.c` (4 795 lignes) : définitions `const` utilisant `INCGFX_U8`, `INCGFX_U16`, `INCGFX_U32`, ainsi que des `#include` vers `data/graphics/*.h` (`pokeballs.h`, `pokemon.h`, `trainers.h`, `battle_environment.h`, `intro_scene.h`, `berries.h`, `rayquaza_scene.h`, `items.h`, `decorations.h`, `mail.h`, `slot_machine.h`, `berry_fix.h`).
- **Interactions avec le reste du dépôt :** Utilisé transversalement par presque tous les modules (`combat-et-pokemon`, `interfaces-menus`, `overworld-et-scripts`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Données inutilisées conservées :** Présence de plusieurs tableaux marqués `unused` ou `sUnused*` (`src/graphics.c:13-15` `gUnusedGfx_OldCharmap` / `gUnusedTimemap_OldCharmap` / `gUnusedPal_OldCharmap`, `src/graphics.c:973` `sUnused0`, `src/graphics.c:1328` `gBerryBlenderBetaArrow_Gfx`, `src/graphics.c:1594-1598` `sUnused1`, `sUnused2`, `sUnused3`).

## 6. Code bizarre / à revoir
- **Padding ROM d'origine `pret` inutile sur PC (`src/graphics.c:1592-1599`) :** `static const u8 sEmpty3[0x54BAC] = {0};` (~347 Ko de zéros), `sEmpty4[0x1145]`, `sEmpty5[0x3242]`, `sEmpty6[0x13]`, ainsi que `sEmpty0[0x120]`, `sEmpty1[0x200]`, `sEmpty2[0x2C0]` (`src/graphics.c:1331-1336`) et `sEmptyPal[16]` (`src/graphics.c:1519`). Ces tableaux servaient à reproduire l'alignement binaire exact de la ROM GBA d'origine et gonflent inutilement `.rodata` sur le portage SDL2.
- **Mélange de conventions de nommage :** Les ajouts Gen 4-9 du fork (`src/graphics.c:1601-4795`) utilisent des noms d'espèces en MAJUSCULES (`gMonFrontPic_TURTWIG`), contrairement au CamelCase historique (`gMonStillFrontPic_CircledQuestionMark`).
