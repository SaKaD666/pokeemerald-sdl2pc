# `sprite.c` / `sprite.h`

## 1. Carte d'identité
- **Fichiers :** `src/sprite.c`, `include/sprite.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (portage `PLATFORM_SDL2` avec allocation dynamique `PpuTilePool`/`GfxHandle`, handles parallèles `gOamResourceHandles` / `gPublishedOamMatrices`, extension à 64 matrices OAM et >16 palettes OBJ, slots OAM réservés)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gère l'ensemble du cycle de vie des sprites (`gSprites[MAX_SPRITES + 1]`), leurs animations par frames (`AnimCmd`), leurs animations affines (`AffineAnimCmd` et `gOamMatrices`), le tri par priorité/ordonnancement Y, la construction du buffer OAM (`gMain.oamBuffer`), le chargement des feuilles de tuiles (`SpriteSheet`) et palettes (`SpritePalette`), ainsi que la file de copies différées (`sSpriteCopyRequests`).

Dans le fork SDL2, ce fichier joue également le rôle de pont entre la logique OAM GBA et le backend Vulkan (`src/platform/vulkan_video.c`) en maintenant des handles de ressources parallèles (`GfxHandle` sur `GFX_ARENA_SCENE`, index de palette étendu, index de matrice jusqu'à 64) qui contournent les limites de bits de `struct OamData`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Initialisation via `ResetSpriteData()` (réinitialise les sprites, les slots réservés, les matrices, les plages de tuiles, `sReservedObjSheet`, et le pool OBJ `PpuTilePool_GetObj()`).
  - À chaque frame (depuis les `Callback2` des écrans/overworld/combat) : `AnimateSprites()` exécute les callbacks de chaque sprite actif puis `AnimateSprite()`, et `BuildOamBuffer()` met à jour les coordonnées (`UpdateOamCoords`), trie par priorité (`BuildSpritePriorities`, `SortSprites`) et remplit `gMain.oamBuffer` + `sOamBufferResourceHandles` + `sOamBufferMatrices`.
  - En VBlank : `LoadOam()` copie `gMain.oamBuffer` vers `OAM` et publie `gOamResourceHandles` et `gPublishedOamMatrices`; `ProcessSpriteCopyRequests()` exécute les copies en attente via `CpuCopy16`.
- **Structures & état global :**
  - `gSprites[MAX_SPRITES + 1]` (`EWRAM_DATA`, `MAX_SPRITES = 255`) : tableau principal des sprites (le dernier élément sert de sentinelle).
  - `sSpriteResourceHandles[MAX_SPRITES + 1]` et `sOamBufferResourceHandles[OAM_ENTRY_COUNT]` / `gOamResourceHandles[OAM_ENTRY_COUNT]` : stockent les handles étendus (`tile`, `tileBase`, `tileBank`, `palette`, `matrix`, `sheet`, `localTile`, `sheetTileCount`).
  - `gOamMatrices[OAM_MATRIX_COUNT]` et `gPublishedOamMatrices[OAM_MATRIX_COUNT]` (`OAM_MATRIX_COUNT = 64`), gérés par bitmaps `u64` (`sOamMatrixAllocBitmap`, `sReservedOamMatrices`).
  - `sSpriteTileRangeTags[MAX_SPRITES]`, `sSpriteTileRanges[MAX_SPRITES][2]`, `sSpriteTileRangeSheets[MAX_SPRITES]` : table des `SpriteSheet` chargées par tag.
  - `sReservedObjSheet` / `sReservedObjSheetTiles` : `GfxHandle` alloué dynamiquement pour les tuiles réservées (`< gReservedSpriteTileCount`).
- **Fonctions clés :**
  - `CreateSprite()`, `CreateSpriteAtEnd()`, `CreateInvisibleSprite()`, `CreateSpriteAndAnimate()`, `DestroySprite()`, `DestroySpriteAndFreeResources()`.
  - `LoadSpriteSheet()`, `FreeSpriteTilesByTag()`, `GetSpriteTileStartByTag()`, `LoadSpritePalette()`, `FreeSpritePaletteByTag()`.
  - `SetSpriteSheetTileOffset()`, `OffsetSpriteTile()`, `GetSpriteTileVram()`, `FindSpriteSheetByTile()`, `GetSpriteTilePtrByTile()`.
  - `ReserveOamSlots()`, `ReleaseOamSlots()`, `SetReservedOamSlotSheet()`, `LoadReservedOamSlot()`.
- **Interactions avec le reste du dépôt :**
  - Dépend de [`main.c`](main.c.md) (`gMain.oamBuffer`, `gMain.oamLoadDisabled`), [`dma3_manager.c`](dma3_manager.c.md) (`CancelPendingDma3Writes`), `palette.c` (`LoadPalette`), `platform/gfx.h` (`Gfx_CreateTileSheet`, `Gfx_DestroyTileSheet`, `Gfx_GetSheetPtr`), `platform/ppu_alloc.h` (`PpuAlloc_*`) et `platform/ppu_tilepool.h` (`PpuTilePool_GetObj`).
  - Consommé par `src/platform/vulkan_video.c` (`gOamResourceHandles`, `gPublishedOamMatrices`) et par tous les modules d'écrans, overworld et combat.

## 4. Défauts, bugs & risques techniques
- **Compilation sans `PLATFORM_SDL2` cassée :** `src/sprite.c:631-639` (`ResetSpriteData`) manipule `sReservedObjSheet`, `sReservedObjSheetTiles`, `CancelObjCopiesInRange` et `Gfx_DestroyTileSheet` sans garde `#ifdef PLATFORM_SDL2`, alors que ces symboles sont définis sous `#ifdef PLATFORM_SDL2` (`src/sprite.c:428-454`). Même problème pour `SetReservedOamSlotSheet` (`src/sprite.c:386-400`) qui utilise `GfxHandle` et `Gfx_GetSheetPtr` sans `#ifdef PLATFORM_SDL2` (alors que sa déclaration dans `include/sprite.h:385-389` est bien protégée).
- **Use-after-free potentiel sur `sprite->template` :** `src/sprite.c:1328-1349` (`FreeSpriteTiles`, `FreeSpritePalette`, cf. commentaire `include/sprite.h:199-202`) déréférencent `sprite->template` qui pointe souvent vers une `struct SpriteTemplate` temporaire sur la pile déjà détruite. Le garde `#ifdef UBFIX` ne teste que `!= NULL`.
- **Accès hors bornes dans `SortSprites` sans `UBFIX` :** `src/sprite.c:769-777` accède à `sSpriteOrder[j - 1]` avec `j == 0` si `UBFIX` n'est pas défini.
- **Désynchronisation d'offsets en cas de dépassement :** Dans `SetSpriteSheetTileOffset` (`src/sprite.c:1954-1980`) et `OffsetSpriteTile` (`src/sprite.c:2000-2016`), `handles->tile` et `sprite->oam.tileNum` sont modifiés même lorsque la vérification SDL2 détecte un dépassement de `sheetTileCount` et invalide `handles->sheet`.

## 5. Oublis & parties incomplètes
- **`CancelObjCopiesToTileRange` neutralisé en SDL2 :** `src/sprite.c:593-598` est un no-op sous `#ifdef PLATFORM_SDL2`. Lors de `AllocSpriteTiles(0, ...)` (`src/sprite.c:1163`), cet appel ne fait rien ; l'annulation des copies repose uniquement sur `CancelObjCopiesInRange` appelé lors de la destruction individuelle des `GfxHandle`.

## 6. Code bizarre / à revoir
- **Données mortes :** `sUnknownData` (`src/sprite.c:131-139`) est un tableau statique inutilisé conservé de `pret`.
- **Tables dupliquées :** `sOamDimensions32` (`src/sprite.c:224-247`) et `sOamDimensions` (`src/sprite.c:249-272`) dupliquent exactement les mêmes dimensions OAM en `s32` et `s8`.
- **Double suivi d'allocation de tuiles :** `DestroySprite` (`src/sprite.c:1035-1036`) et `FreeSpriteTilesByTag` (`src/sprite.c:2284-2288`) continuent de mettre à jour `sSpriteTileAllocBitmap` sous `PLATFORM_SDL2` alors que l'allocation passe exclusivement par `PpuAlloc_*` (`PpuTilePool_GetObj()`).
