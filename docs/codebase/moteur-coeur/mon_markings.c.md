# `mon_markings.c`

## 1. Carte d'identité
- **Fichiers :** `src/mon_markings.c`, `include/mon_markings.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (commit `201675586` : durcissement de `FreeMonMarkingsMenu`, `HandleMonMarkingsMenuInput`, `CreateMonMarkingsMenuSprites` et `CreateMarkingComboSprite` contre les échecs d'allocation de sprites/palettes ; `fed3b0c81` : migration `INCBIN` -> `INCGFX`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère le menu interactif de marquage des Pokémon (cercle, carré, triangle, cœur) utilisé dans le PC (`pokemon_storage_system.c`) et le Pokénav (`pokenav_conditions_gfx.c`), ainsi que la création des sprites d'affichage des combinaisons de marquages dans les écrans de résumé et le PC.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Initialisé via `InitMonMarkingsMenu(&menu)` et `BufferMonMarkingsMenuTiles()`.
  - Ouvert avec `OpenMonMarkingsMenu(markings, x, y)`, piloté chaque frame par `HandleMonMarkingsMenuInput()`, puis libéré par `FreeMonMarkingsMenu()`.
- **Structures & état global :**
  - `static EWRAM_DATA struct MonMarkingsMenu *sMenu = NULL;` (`src/mon_markings.c:288`).
  - `struct MonMarkingsMenu` (`include/mon_markings.h:6-24`) : stocke les tags de tuiles/palettes, l'état des 4 marquages (`markings`, `markingsArray`), la position du curseur (`cursorPos`), les pointeurs vers les sprites du menu et le buffer `windowSpriteTiles[0x1000]` (`ALIGNED(2)`).
- **Fonctions clés :**
  - `BufferMonMarkingsMenuTiles` (`src/mon_markings.c:342-346`) : construit la fenêtre du menu 9-slice en `windowSpriteTiles` à partir du thème de fenêtre actif (`GetWindowFrameTilesPal`).
  - `CreateMonMarkingsMenuSprites` (`src/mon_markings.c:448-555`) : charge les sprite sheets/palettes et crée les sprites de fenêtre, des 4 marquages, du texte OK/Annuler et du curseur.
  - `HandleMonMarkingsMenuInput` (`src/mon_markings.c:393-443`) : gère `DPAD_UP`/`DOWN`, `A_BUTTON` (bascule le marquage ou valide/annule) et `B_BUTTON`.
  - `CreateMonMarkingAllCombosSprite` / `CreateMonMarkingComboSprite` / `UpdateMonMarkingTiles` (`src/mon_markings.c:579-635`) : affichent les icônes de marquage (16 combinaisons préchargées ou 1 seule mise à jour via `RequestDma3Copy`).
- **Interactions avec le reste du dépôt :** `src/pokemon_storage_system.c`, `src/pokenav_conditions.c`, `src/pokenav_conditions_gfx.c`, `src/sprite.c`, `src/text_window.c`, `src/dma3_manager.c`.

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- *(Mineur)* `src/mon_markings.c:634` : `UpdateMonMarkingTiles(u8 markings, void *dest)` indexe `&sMonMarkings_Gfx[markings * 0x80]` sans masquer `markings & 0xF`.

## 5. Oublis & parties incomplètes
- **Champs inutilisés dans `struct MonMarkingsMenu` (`include/mon_markings.h:13-14, 22`) :** `cursorBaseY`, `spriteSheetLoadRequired` et `unused[0x80]` ne sont jamais utilisés dans `src/mon_markings.c`.

## 6. Code bizarre / à revoir
- **Callback redondant (`src/mon_markings.c:557-559`) :** `SpriteCB_Dummy` fait doublon avec `SpriteCallbackDummy` (pourtant utilisé à la ligne 524).
- **Incohérence de forme OAM (`src/mon_markings.c:529-534`) :** `textSprite->oam` est configuré en `SPRITE_SHAPE(32x32)` / `SPRITE_SIZE(32x32)` mais `CalcCenterToCornerVec` est appelé avec `SPRITE_SHAPE(32x16)` / `SPRITE_SIZE(32x16)`.
