# `money.c`

## 1. Carte d'identité
- **Fichiers :** `src/money.c`, `include/money.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — plafond porté de 999999 à 999999999, affichage à neuf chiffres, boîte SDL2 à baseBlock dynamique avec cadre standard moderne.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier centralise l’argent sauvegardé (chiffrement de sauvegarde compris), les tests/additions/retraits, les prix affichés, la boîte d’argent du terrain/menu et le label graphique « ₽/Pokédollar » partagé par les shops et scripts.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `new_game.c` initialise, les shops/scripts/battle/scrcmd ajoutent ou retirent via `AddMoney/RemoveMoney`, les fonctions de print sont appelées à l’affichage des menus, et `scrcmd.c` ouvre/modifie/ferme une `DrawMoneyBox/HideMoneyBox` depuis le bytecode script.
- **Structures & état global :** `gSaveBlock1Ptr->money` est la valeur u32 XORée avec `gSaveBlock2Ptr->encryptionKey`. `sMoneyBoxWindowId` et `sMoneyLabelSpriteId` sont stockés en EWRAM. `MONEY_LABEL_TAG` identifie tiles/palette du label de shop.
- **Fonctions clés :** `GetMoney/SetMoney` masquent/démasquent l’XOR; `IsEnoughMoney`, `AddMoney`, `RemoveMoney` appliquent bornes et coût; `PrintMoneyAmount` construit une chaîne alignée; `DrawMoneyBox/HideMoneyBox` gèrent la fenêtre; `AddMoneyLabelObject/RemoveMoneyLabelObject` gèrent le sprite.
- **Interactions avec le reste du dépôt :** dépend de `save.c`, `menu.c`, `window.c`, `text.c`, `sprite.c`, `palette.c`, `graphics.c`, `trainer_card.c`, `shop.c`, `item_menu.c`, `scrcmd.c`, `battle_script_commands.c`, `overworld.c` et `new_game.c`.

```mermaid
flowchart TD
    A[Appelant] --> B{Opération}
    B -->|Lecture| C[GetMoney XOR clé]
    B -->|Ajout| D[AddMoney avec cap]
    B -->|Retrait| E[RemoveMoney clamp zéro]
    D --> F[SetMoney XOR clé]
    E --> F
    F --> G[PrintMoneyAmount]
    H[scrcmd draw] --> I[DrawMoneyBox]
    I --> J[Window + label Sprite]
```

## 4. Défauts, bugs & risques techniques
- **Overflow unsigned dans `AddMoney`.** `toSet + toAdd` est effectué en `u32`; si dépasse 0xFFFFFFFF, il wrappe avant la comparaison avec `MAX_MONEY`, puis une valeur peut devenir < l’ancien solde et être ramenée au max. `src/money.c:90-105`, symbole `AddMoney`. La garde existe mais l’addition elle-même est réalisée en unsigned avant test.
- **Taille d’affichage incohérente avec 9 chiffres.** `PrintMoneyAmount` convertit sur 9 caractères mais calcule `strLength = 6 - StringLength(gStringVar1)`, donc l’alignement/espacement suppose encore une largeur de 6. `src/money.c:138-153`, symbole `PrintMoneyAmount`. Avec un montant 999999999, `strLength` est négatif et le padding est supprimé/peut devenir cassé selon l’implémentation du while.
- **Fenêtre/lien à un seul ID.** `DrawMoneyBox` crée une fenêtre globale sans vérifier `AddWindow`/sans retirer une boîte précédente, et `HideMoneyBox` retire/supprime directement `sMoneyBoxWindowId`. `src/money.c:166-194`, symboles `DrawMoneyBox`, `HideMoneyBox`.
- **Sprite label sans vérification d’échec.** `AddMoneyLabelObject` charge une sheet/palette puis indexe directement `CreateSprite` sans vérifier `MAX_SPRITES`; `RemoveMoneyLabelObject` déréférence toujours `gSprites[sMoneyLabelSpriteId]`. `src/money.c:196-206`, symboles `AddMoneyLabelObject`, `RemoveMoneyLabelObject`.

## 5. Oublis & parties incomplètes
- Aucun TODO/FIXME explicite n’est présent.
- L’ancienne branche GBA reste uniquement dans `#else PLATFORM_SDL2` pour les bases fixes/cadres, sans unificiation avec `WINDOW_BASE_BLOCK_AUTO`. `src/money.c:166-184`.
- L’API expose `GetMoney/SetMoney` par pointeur sans fonction sûre de validation de pointeur nul; tous les appelants connus passent une adresse globale. `include/money.h:4-8`.

## 6. Code bizarre / à revoir
- `strLength = 6 - ...` est un reste direct du plafond historique à six chiffres malgré le fork à neuf chiffres. `src/money.c:140-151`.
- `MAX_MONEY` est une macro locale dupliquée par rapport aux limites sauvegarde/UI et au debug menu qui écrit littéralement `999999999`. `src/money.c:13`, `src/debug.c:321`.
- Le champ header `pallete` est mal orthographié et propagé par `PrintMoneyAmountInMoneyBoxWithBorder`; dette cosmétique sans impact runtime. `include/money.h:14`, `src/money.c:155`.
