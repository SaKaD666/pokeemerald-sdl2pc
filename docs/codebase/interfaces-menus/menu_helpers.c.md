# `menu_helpers.c`

## 1. Carte d'identité
- **Fichiers :** `src/menu_helpers.c`, `include/menu_helpers.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — suppression du remplissage direct de la VRAM GBA remplacé par `Gfx_ClearLegacyVram();` puis `Bg_ResetDynamicResources(); Gfx_ResetLayers()` dans `ResetVramOamAndBgCntRegs`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les primitives communes aux écrans de menu: reset GPU/BG, continuation de texte dans une Task, écrans Yes/No pilotés par callbacks, modification cyclique d’une quantité au D-pad, détection Link/LR, calcul de pagination et de curseurs, et gestion des sprites de séparation utilisés pour l’échange dans les listes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les écrans de sac, PC, décoration, shop, party, Pokébloc, Battle Pyramid et autres menus appellent directement les helpers. Les messages et Yes/No remplacent la fonction d’une Task existante; `Task_ContinueTaskAfterMessagePrints` attend la fin du printer puis appelle `sMessageNextTask`, tandis que `Task_CallYesOrNoCallback` traduit le choix du menu en callback Yes/No.
- **Structures & état global :** `sYesNo` conserve les deux callbacks Yes/No en EWRAM; `sMessageWindowId` conserve la fenêtre; `sMessageNextTask` conserve la continuation du message. Les sprites swap partagent un template/tilesheet/palette statiques avec tag `TAG_SWAP_LINE` et sont identifiés par les tableaux d’ID passés par l’appelant.
- **Fonctions clés :** `ResetVramOamAndBgCntRegs` remet les couches et ressources modernes; `DisplayMessageAndContinueTask` dessine une boîte puis reprend une task après impression; `CreateYesNoMenuWithCallbacks` compose le menu; `AdjustQuantityAccordingToDPadInput` gère les valeurs 1–`max`; `SetCursorWithinListBounds`/`SetCursorScrollWithinListBounds` maintiennent les offsets; `Create/Destroy/UpdateSwapLineSprites` créent et déplacent les flèches/lignes.
- **Interactions avec le reste du dépôt :** dépend de `menu.c`, `window.c`, `text.c`, `task.c`, `bg.c`, `gpu_regs.c`, `platform/gfx.h`, `link.c`, `overworld.c`, `mail.c`, `sprite.c` et des graphiques swap. Ses appelants principaux sont `item_menu.c`, `item_menu_icons.c`, `player_pc.c`, `party_menu.c`, `shop.c`, `decoration.c`, `secret_base.c`, `battle_pyramid_bag.c`, `pokeblock.c` et `roulette.c`.

```mermaid
flowchart TD
    A[Écran demande Yes/No] --> B[CreateYesNoMenuWithCallbacks]
    B --> C[Crée fenêtre/menu]
    C --> D[Remplace Task par Task_CallYesOrNoCallback]
    D --> E[Menu_ProcessInputNoWrapClearOnChoose]
    E -->|0| F[yesFunc]
    E -->|1 ou B| G[noFunc]
    H[Écran affiche message] --> I[Task_ContinueTaskAfterMessagePrints]
    I --> J[sMessageNextTask]
```

## 4. Défauts, bugs & risques techniques
- **Création de sprite sans contrôle d’échec.** `CreateSwapLineSprites` utilise directement `CreateSprite` puis déréférence `gSprites[spriteIds[i]]`, `gSprites` et la fonction reçoit même `count` sans vérifier le nombre de slots libres. `src/menu_helpers.c:400-411`, symbole `CreateSwapLineSprites`. Une création échouée retourne généralement `SPRITE_NONE` et peut rendre les opérations suivantes invalides.
- **Sous-flux possible dans les bornes de liste.** `SetCursorWithinListBounds` calcule `totalItems - maxShownItems` dès qu’un offset est non nul et que `scrollOffset + maxShownItems > totalItems`, sans garantir `totalItems >= maxShownItems`. `src/menu_helpers.c:344-355`, symbole `SetCursorWithinListBounds`. Le résultat peut devenir un `u16` wrapé.
- **Quantité maximale nulle ou quantité initiale hors bornes.** `AdjustQuantityAccordingToDPadInput` suppose `quantity` dans `[1,max]` mais ne le valide pas. Avec `max=0`, les chemins haut/bas peuvent conserver 0 ou 1 de façon incohérente et la valeur initiale peut rester hors plage. `src/menu_helpers.c:181-240`, symbole `AdjustQuantityAccordingToDPadInput`.
- **Callbacks statiques sans garde.** `DoYesNoFuncWithChoice` copie une table dans `sYesNo` et `Task_CallYesOrNoCallback` appelle directement `yesFunc`/`noFunc`; une table ou un appelant sans callbacks initialise/partage des pointeurs nuls. `src/menu_helpers.c:151-177,162-177`, symboles `DoYesNoFuncWithChoice`, `Task_CallYesOrNoCallback`.

## 5. Oublis & parties incomplètes
- Les trois paramètres `unused1`, `unused2`, `unused3` de `CreateYesNoMenuWithCallbacks` sont conservés sans effet réel dans l’API. `include/menu_helpers.h:24`, `src/menu_helpers.c:157-160`, symbole `CreateYesNoMenuWithCallbacks`.
- `IsHoldingItemAllowed` traite seulement l’Enigma Berry, sans garde locale sur les autres restrictions mail/objets; ce comportement est ailleurs réparti dans les appels. `src/menu_helpers.c:268-279`, symbole `IsHoldingItemAllowed`.
- Aucun TODO/FIXME explicite n’est présent dans le fichier.

## 6. Code bizarre / à revoir
- `SWAP_LINE_HAS_MARGIN` réutilise le bit 7 d’un `u8 count` comme drapeau pour une marge visuelle, puis masque ce bit avec `count &= ~SWAP_LINE_HAS_MARGIN`. `include/menu_helpers.h:8`, `src/menu_helpers.c:428-445`, symbole `UpdateSwapLineSpritesPos`.
- Pagination: `SetItemListPerPageCount` ajoute toujours l’entrée Cancel puis utilise cette valeur comme total de menu. `src/menu_helpers.c:323-342`, symbole `SetItemListPerPageCount`.
- Les helpers Link utilisent deux mécanismes distincts (`IsOverworldLinkActive`, `gReceivedRemoteLinkPlayers`, queues recv) sans protocole central. `src/menu_helpers.c:299-320`, symboles `MenuHelpers_IsLinkActive`, `MenuHelpers_ShouldWaitForLinkRecv`.
