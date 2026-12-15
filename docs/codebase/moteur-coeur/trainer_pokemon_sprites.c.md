# `trainer_pokemon_sprites.c`

## 1. Carte d'identité
- **Fichiers :** `src/trainer_pokemon_sprites.c`, `include/trainer_pokemon_sprites.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (adaptation à l'extension SDL2 des handles de palette via `SetSpritePaletteHandle`/`GetSpritePaletteHandle`, nettoyage mémoire sur échec de `CreateSprite` ou de chargement de palette, et garde `spriteId >= MAX_SPRITES` dans `FreeAndDestroyPicSpriteInternal`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère la création, la décompression, l'assignation de palette et la destruction des sprites de Pokémon et de dresseurs affichés hors combat (Pokédex, carte de dresseur, écran de résumé, écrans de choix/aperçu), avec un pool statique de `PICS_COUNT` (8) slots `sSpritePics`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé à la demande par les écrans/menus UI (`CreateMonPicSprite_Affine`, `CreateMonPicSprite_HandleDeoxys`, `CreateTrainerPicSprite`, `CreateTrainerCardTrainerPicSprite`) et nettoyé via `FreeAndDestroyMonPicSprite` / `FreeAndDestroyTrainerPicSprite` ou `ResetAllPicSprites`.
- **Structures & état global :**
  - `sSpritePics[PICS_COUNT]` (`src/trainer_pokemon_sprites.c:28`, `EWRAM_DATA`) : tableau de 8 `struct PicData` (`frames`, `images`, `paletteTag`, `spriteId`, `active`).
  - `sCreatingSpriteTemplate` (`src/trainer_pokemon_sprites.c:27`, `EWRAM_DATA`) : template temporaire réutilisé lors de chaque création de sprite.
- **Fonctions clés :**
  - `CreatePicSprite` (`src/trainer_pokemon_sprites.c:154-224`) et `CreateMonPicSprite_Affine` (`src/trainer_pokemon_sprites.c:231-325`) : allouent `framePics` et `images`, décompressent le sprite (`DecompressPic`), chargent la palette (par tag ou slot), créent le sprite (`CreateSprite`) et enregistrent le slot dans `sSpritePics`.
  - `FreeAndDestroyPicSpriteInternal` (`src/trainer_pokemon_sprites.c:327-353`) : libère la palette (si `paletteTag != TAG_NONE`), détruit le sprite (`DestroySprite`), libère `framePics` et `images`, et réinitialise le slot.
  - `CreateTrainerCardSprite` (`src/trainer_pokemon_sprites.c:364-377`) : décompresse un sprite dans un buffer temporaire puis le blitte dans une `windowId` via `BlitBitmapRectToWindow`.
- **Interactions avec le reste du dépôt :** Dépend de `sprite.h` (`CreateSprite`, `DestroySprite`, `SetSpritePaletteHandle`, `GetSpritePaletteHandle`), `malloc.h` (`Alloc`/`Free`), `palette.h`, `decompress.h`, `window.h` (`BlitBitmapRectToWindow`).

## 4. Défauts, bugs & risques techniques
- **Fuite mémoire latente dans `CreateTrainerCardSprite` (`src/trainer_pokemon_sprites.c:368-376`) :** `framePics` n'est libéré (`Free(framePics)`) que si `DecompressPic_HandleDeoxys` réussit (retourne `0`). En cas d'échec, `framePics` n'est pas libéré (latent car `DecompressPic` retourne toujours `FALSE` actuellement).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Duplication de logique :** `CreatePicSprite` (`src/trainer_pokemon_sprites.c:154-224`) et `CreateMonPicSprite_Affine` (`src/trainer_pokemon_sprites.c:231-325`) dupliquent quasiment à l'identique l'allocation, la décompression, le chargement de palette et la gestion d'erreur.
- **Code mort / inutilisé :** `LoadMonPicInWindow` (`src/trainer_pokemon_sprites.c:394`), `CreateTrainerCardMonIconSprite` (`src/trainer_pokemon_sprites.c:400`, annotée `// Unused, FRLG only`) et `LoadTrainerPicInWindow` (`src/trainer_pokemon_sprites.c:415`).
