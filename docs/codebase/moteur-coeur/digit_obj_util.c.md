# `digit_obj_util.c` / `digit_obj_util.h`

## 1. Carte d'identité
- **Fichiers :** `src/digit_obj_util.c`, `include/digit_obj_util.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (intégration de la réservation OAM étendue SDL2 via `ReserveOamSlots`, `ReleaseOamSlots` et `SetReservedOamSlotHandles`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Utilitaire d'affichage de nombres entiers signés sous forme de sprites OAM (sans passer par une fenêtre de texte). Utilisé notamment dans les interfaces de jeu (compteurs, scores, mini-jeux) pour afficher des chiffres avec zéros en tête ou signe `-` devant/derrière.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `DigitObjUtil_Init(count)` (`src/digit_obj_util.c:71`) alloue le pool `sOamWork` pour `count` afficheurs.
  - `DigitObjUtil_CreatePrinter(id, num, template)` (`src/digit_obj_util.c:117`) réserve `oamCount + 1` slots OAM (entre 64 et 127 via `GetFirstOamId`, `src/digit_obj_util.c:411-420`), charge la SpriteSheet (compressée ou non) et la palette, puis affiche `num`.
  - `DigitObjUtil_PrintNumOn(id, num)` (`src/digit_obj_util.c:226`) met à jour les tuiles OAM selon `strConvMode` (0 : zéros en tête, 1 : signe devant, 2 : signe derrière).
  - `DigitObjUtil_DeletePrinter(id)` (`src/digit_obj_util.c:364`) et `DigitObjUtil_Free()` (`src/digit_obj_util.c:99`) libèrent les slots OAM, les tuiles/palettes non partagées et la mémoire.
- **Structures & état global :**
  - `sOamWork` (`src/digit_obj_util.c:45`) : pointeur `EWRAM_DATA` vers `struct DigitPrinterAlloc`.
  - `struct DigitPrinter` (`src/digit_obj_util.c:8-27`) : état d'un afficheur (OAM de départ, mode, position, tags, `pow10`, dernière valeur).
- **Interactions avec le reste du dépôt :** Appelle `ReserveOamSlots`, `ReleaseOamSlots`, `SetReservedOamSlotHandles` (système OAM/sprites), `Alloc`/`Free` (`malloc.c`), et manipule directement `gMain.oamBuffer`.

## 4. Défauts, bugs & risques techniques
- **Dangling pointer en cas d'échec d'allocation :** Dans `DigitObjUtil_Init` (`src/digit_obj_util.c:82-87`), si `sOamWork->array = Alloc(...)` échoue, `Free(sOamWork)` est appelé sans remettre `sOamWork` à `NULL`, laissant un pointeur pendant.
- **Absence de vérification de bornes sur `id` :** Contrairement à `DigitObjUtil_CreatePrinter` (`src/digit_obj_util.c:122`) et `DigitObjUtil_DeletePrinter` (`src/digit_obj_util.c:368`), `DigitObjUtil_PrintNumOn` (`src/digit_obj_util.c:230-233`) et `DigitObjUtil_HideOrShow` (`src/digit_obj_util.c:390-393`) ne vérifient pas `id >= sOamWork->count`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Dans `DrawNumObjsMinusInFront` (`src/digit_obj_util.c:285-287`), les variables locales `oamId`, `curDigit` et `firstDigit` sont déclarées `static` sans raison (elles sont réinitialisées à chaque appel).
