# `coins.c`

## 1. Carte d'identité
- **Fichiers :** `src/coins.c`, `include/coins.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — branche SDL2 pour `WINDOW_BASE_BLOCK_AUTO` et utilisation de `DrawStdWindowFrame`/cadre standard; le fork conserve le chemin GBA avec `0x141` et branche selon `PLATFORM_SDL2`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module centralise le stockage obfusqué des jetons et l'affichage d'une petite fenêtre de pièces utilisée par les scripts, la roulette et les machines à sous. Il fournit les opérations de lecture, écriture, ajout, retrait et affichage avec une limite métier de 9999 jetons.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ShowCoinsWindow` est appelé depuis `ScrCmd_showcoinsbox` (`src/scrcmd.c:1833`) et `PlayRoulette` (`src/roulette.c:3504`). Les scripts mettent à jour ou cachent la fenêtre via `PrintCoinsString`/`HideCoinsWindow`. `GetCoins`, `AddCoins` et `RemoveCoins` sont utilisés par les scripts, les jeux de hasard, `item_use.c` et `new_game.c`.
- **Structures & état global :** le seul état local est `sCoinsWindowId`, stocké en EWRAM. Les jetons sont stockés dans `gSaveBlock1Ptr->coins` avec XOR par `gSaveBlock2Ptr->encryptionKey`. Les constantes métier sont `MAX_COINS = 9999` et `MAX_COIN_DIGITS = 4` dans `include/constants/coins.h`.
- **Fonctions clés :**
  - `PrintCoinsString` : convertit un montant en chaîne droite-alignée dans la fenêtre courante.
  - `ShowCoinsWindow` : crée une fenêtre 8×2, remplit son fond, dessine le cadre standard et imprime le montant.
  - `HideCoinsWindow` : efface le cadre puis retire la fenêtre.
  - `GetCoins` / `SetCoins` : lecture/écriture obfusquée du champ de sauvegarde.
  - `AddCoins` : refuse si déjà au maximum, sinon plafonne le nouveau montant à 9999.
  - `RemoveCoins` : soustrait uniquement si le solde est suffisant.
- **Interactions avec le reste du dépôt :** appelé depuis `src/scrcmd.c`, `src/roulette.c`, `src/slot_machine.c`, `src/item_use.c` et `src/new_game.c`; dépend de `window.c`, `text.c`, `menu.c`, `string_util.c`, `international_string_util.c` et du format de sauvegarde global.

```mermaid
flowchart LR
    A[Script ou jeu de hasard] --> B[GetCoins]
    B --> C[ShowCoinsWindow]
    C --> D[PrintCoinsString]
    A --> E[AddCoins / RemoveCoins]
    E --> F[SetCoins]
    F --> G[gSaveBlock1Ptr.coins XOR key]
```

## 4. Défauts, bugs & risques techniques
- **Faible — `src/coins.c:50-52` — `SetCoins` :** cette API publique écrit directement n'importe quel `u16` obfusqué sans imposer `MAX_COINS`; à la différence de `AddCoins`, elle peut donc restaurer un solde supérieur à 9999 si elle reçoit une valeur externe/corrompue. `PrintCoinsString` ne garantit alors pas la limite d'affichage à quatre chiffres.
- **Faible — `src/coins.c:58-71` — `AddCoins` :** le commentaire annonce une détection de débordement, mais `ownedCoins + toAdd` est évalué en entier sans effet de wrap grâce aux valeurs `u16` sur les plateformes prises en charge; le plafond est ensuite appliqué par `ownedCoins > MAX_COINS`, ce qui masque cette dette mais ne correspond pas exactement au commentaire.

## 5. Oublis & parties incomplètes
- **Faible — `src/coins.c:24-37` — `ShowCoinsWindow` :** aucun contrôle du résultat de `AddWindow` n'est effectué avant `FillWindowPixelBuffer`, `PutWindowTilemap` et `PrintCoinsString`; la saturation de fenêtres/allocation SDL2 pourrait laisser `sCoinsWindowId` invalide.
- **Rien à signaler.**

## 6. Code bizarre / à revoir
- **Faible — `src/coins.c:24-34` — branche `PLATFORM_SDL2` :** la fenêtre utilise une base allouée automatiquement côté SDL2, tandis que GBA conserve `0x141`, avec un appel standardisé `DrawStdWindowFrame`; les deux chemins restent justifiés mais dépendent d'un branchement de plateforme au lieu d'une abstraction window commune.
