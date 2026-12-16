# `item_menu_icons.c`

## 1. Carte d'identité
- **Fichiers :** `src/item_menu_icons.c`, `include/item_menu_icons.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation des positions du sac, icône objet, balle rotative et marge de poche au layout native 320×180; remplacement du `gDecompressionBuffer` partagé par `sBerryPicBuf` plus un buffer temporaire heap; extension des frames aux poches Médecine, Objets de combat et 7/8 poches.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les sprites graphiques du menu Sac : sac visuel, changement animé de poche, balle rotative, icônes objet/TM/Baie, ligne d’échange, image agrandie de baie et cercles de saveur. Il est partagé par le sac principal, l’écran des baies et le Berry Blender.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `item_menu.c` crée le sac, l’icône courante et la ligne d’échange après initialisation des BG/fenêtres. Les callbacks d’animation secouent le sac ou terminent la rotation. `berry_tag_screen.c` demande les images agrandies via `CreateBerryTagSprite`/`CreateBerryFlavorCircleSprite`; `berry_blender.c` demande une baie tournante via `CreateSpinningBerrySprite`.
- **Structures & état global :** les templates Sprites décrivent le sac 64×64, la balle 16×16, les images baie 64×64 et le cercle baie. `gBagMenu->spriteIds[ITEMMENUSPRITE_*]` est le tableau central reliant le sac, balle, icône normale/alternative et ligne d’échange. `sBerryPicBuf[0x800]` est un buffer graphique baie statique rempli depuis une table `sBerryPicTable[berryId].tiles/pal`.
- **Fonctions clés :** `AddBagVisualSprite`/`SetBagVisualPocketId` sélectionnent l’animation de poche; `ShakeBagSprite` anime le sac; `AddSwitchPocketRotatingBallSprite` crée la balle rotative; `AddBagItemIconSprite`/`RemoveBagItemIconSprite` alternent les deux slots d’icône via les tags objet; `CreateItemMenuSwapLine` gère le marqueur d’échange; `LoadBerryGfx` décompresse 0x1000 octets dans un buffer temporaire puis arrange 6×6 lignes dans `sBerryPicBuf`.
- **Interactions avec le reste du dépôt :** appelé directement par `item_menu.c`, `berry_tag_screen.c`, `berry_blender.c`, dépend de `item_icon.c`, `sprite.c`, `palette.c`, `menu_helpers.c`, `decompress.c`, `malloc.c`, `item.c`, `berry.c`, des assets `graphics/bag/` et des données Baie.

```mermaid
flowchart LR
    ItemMenu[item_menu.c] --> BagVisual[AddBagVisualSprite / SetBagVisualPocketId]
    ItemMenu --> Ball[AddSwitchPocketRotatingBallSprite]
    ItemMenu --> Icon[AddBagItemIconSprite]
    ItemMenu --> Swap[CreateItemMenuSwapLine]
    BerryTag[berry_tag_screen.c] --> BerryTagSprite[CreateBerryTagSprite]
    BerryTag --> Flavor[CreateBerryFlavorCircleSprite]
    Blender[berry_blender.c] --> Spinning[CreateSpinningBerrySprite]
    BagVisual --> SpritePool[gSprites + spriteIds]
    Icon --> ItemIcon[item_icon.c]
    BerryTagSprite --> BerryGfx[LoadBerryGfx]
    Spinning --> BerryGfx
```

## 4. Défauts, bugs & risques techniques
- **Création du sprite principal sans contrôle d’échec.** `AddBagVisualSprite` prend le retour de `CreateSprite` puis `SetBagVisualPocketId` déréférence immédiatement `gSprites[...]` à `src/item_menu_icons.c:460-469`. `CreateSprite` peut retourner `MAX_SPRITES`; sans vérification, un pool saturé peut produire une écriture hors structure.
- **Balle rotative déréférencée avant vérification.** `AddSwitchPocketRotatingBallSprite` stocke le résultat de `CreateSprite` puis écrit `gSprites[*spriteId].data[0]` à `src/item_menu_icons.c:520-526`, sans tester `MAX_SPRITES`.
- **ICônes baies/cercle déréférencés sans vérification uniforme.** `CreateSpinningBerrySprite` peut retourner `MAX_SPRITES` puis l’appel à `StartSpriteAffineAnim(&gSprites[spriteId])` à `src/item_menu_icons.c:675-685` déréférence l’ID invalide. Les sprites baie/cercle sont aussi indexés/détruits par leurs appelants sans validation uniforme avant usage.
- **Allocation temporaire baie partiellement non vérifiée.** `LoadBerryGfx` alloue 0x1000 octets puis ne vérifie pas le succès avant décompression dans `tmp` à `src/item_menu_icons.c:641-661`; contrairement à `ArrangeBerryGfx`, l’échec garde toutefois un contenu statique potentiellement obsolète/initialement nul.
- **Accès table baie sans borne locale.** `LoadBerryGfx` utilise directement `sBerryPicTable[berryId]` à `src/item_menu_icons.c:641-658` et `CreateBerryTagSprite`/`CreateSpinningBerrySprite` ne reçoivent aucune validation locale de `berryId`. Une valeur externe hors de la table doit être bloquée avant cet accès.

## 5. Oublis & parties incomplètes
- **Branche Enigma vide.** `LoadBerryGfx` contient une branche `if (berryId == ... && IsEnigmaBerryValid())` sans corps à `src/item_menu_icons.c:645-648`, commentée « unknown empty if statement »; elle ne montre aucun comportement établi pour une Baie Enigma invalide/valide.
- **Ressource Cherry inutilisée conservée.** `sCherryUnused` et `sCherryUnused_Pal` sont déclarées à `src/item_menu_icons.c:41-42` sans référence publique ni localisation active dans le fichier; leur rôle est hérité mais aucune utilisation n’a été trouvée.

## 6. Code bizarre / à revoir
- **BUGFIX actif selon split historique.** `RemoveBagItemIconSprite` utilise deux chemins différents selon `BUGFIX` à `src/item_menu_icons.c:578-588`; le chemin bug peut laisser l’ancien sprite visible une frame et dépend d’un mode de compilation pour changer le comportement de l’icône.
- **Buffer baie séparé de sa structure.** Le tableau statique `sBerryPicBuf` est partagé par toutes les images baie à `src/item_menu_icons.c:1,294-296,641-659`; les créations concurrentes ou les changements rapides peuvent écraser son contenu sans ownership par sprite clair.
- **IDs calculés à partir de tags littéraux.** `RemoveBagSprite` compose les tags à partir de `id + TAG_BAG_GFX` à `src/item_menu_icons.c:433-443`, tandis que les icônes utilisent `id + TAG_ITEM_ICON` à `src/item_menu_icons.c:558-570`; les valeurs sont cohérentes avec les enum du sac, mais ajoutent une dépendance implicite entre indices `ITEMMENUSPRITE_*` et tags graphiques.
