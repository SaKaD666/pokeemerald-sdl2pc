# `berry_crush.c`

## 1. Carte d'identité
- **Fichiers :** `src/berry_crush.c`, `include/berry_crush.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation du viewport 16:9, migration des buffers de tilemap texte hors du décompression buffer global et ajout du texte speed instant.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente Berry Crush en mode RFU/Link: accueil Berry, synchronisation des joueurs, chute des baies/lid, countdown, inputs A synchronisés, animation du broyeur, score/ranking, poudre obtenue et communication play-again.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `StartBerryCrush(exitCallback)` vérifie la Link, valide playerCount/multiplayerId puis alloue `sGame`. Une task principale exécute les commandes `CMD_*`; les états locaux/Link échangent des `BerryCrushGame_LocalState/LinkState` via les buffers Link. Le cleanup est fait par `QuitBerryCrush`.
- **Structures & état global :** `sGame` contient callback, localId, playerCount, task, timer, profondeur, sparkles, scores/players, buffers send/recv et buffer graphiques. `BerryCrushGame_Player` garde la baie, timings, streak, pressions A et flags par joueur. `BerryCrushGame_Gfx` garde sprites core/impact/sparkle/timer et tilemaps BG.
- **Fonctions clés :** `StartBerryCrush/QuitBerryCrush`, `ResetGame`, `MainTask/MainCB`, dispatch `sBerryCrushGameCommands`; Link `ProcessLinkCommands/CommunicatePlayAgain`; rendu `ShowGameDisplay/CreateGameSprites/UpdateSprite`; résultats `Cmd_TabulateResults/Cmd_ShowResults`; bag/baie `ChooseBerry/GetBerryFromBag`.
- **Interactions avec le reste du dépôt :** utilise `link.c`, `link_rfu.c`, `berry.c`, `berry_powder.c`, `item_menu.c`, `item_icon.c`, `sprite.c`, `task.c`, `bg.c`, `window.c`, `minigame_countdown.c`, `digit_obj_util.c`, `save.c`, `overworld.c` et les scripts qui démarrent le minigame.

```mermaid
stateDiagram-v2
    [*] --> Init
    Init --> PickBerry
    PickBerry --> WaitBerries
    WaitBerries --> DropBerries
    DropBerries --> DropLid
    DropLid --> Countdown
    Countdown --> Playing
    Playing --> TimesUp
    TimesUp --> Results
    Results --> AskPlayAgain
    AskPlayAgain --> CommResponses
    CommResponses --> Playing: Yes
    CommResponses --> CloseLink: No
    CloseLink --> Quit
```

## 4. Défauts, bugs & risques techniques
- **Créations de sprites sans contrôle d’échec.** `CreateGameSprites` prend directement les IDs de core, impact, sparkle et timer puis déréférence `gSprites[spriteId]` à `src/berry_crush.c:1969-2036`; `CreateSprite` peut retourner `MAX_SPRITES` et aucun chemin ne vérifie ces valeurs.
- **Résultats/tabulation indexent les joueurs sans garde séparée.** Les loops utilisent `game->playerCount` sur des arrays `MAX_RFU_PLAYERS` et des arrays Link `recvCmd[7]` à `src/berry_crush.c:186-320,3339-3343`. `StartBerryCrush` vérifie uniquement `playerCount >=2` et `multiplayerId`, mais pas `playerCount <= MAX_RFU_PLAYERS` localement.
- **Somme résultats Play-again dépend d’un buffer partagé.** `Cmd_CommunicatePlayAgainResponses` lit `gBlockRecvBuffer[i][0]` dans `recvCmd[0]` sans convertir/bornes explicites à `src/berry_crush.c:3339-3343`; une réponse Link inattendue peut modifier le test de répétition.
- **Champ `noRoomForPowder` jamais utilisé.** `ResetGame` remet `noRoomForPowder=FALSE`, mais aucune branche active ne semble lire ni mettre ce champ à `src/berry_crush.c:290-320,3451-3489`.

## 5. Oublis & parties incomplètes
- `STATE_10` et `STATE_14` sont explicitement marqués UNUSED à `src/berry_crush.c:109-130`.
- Plusieurs champs `unused`/`noRoomForPowder` sont conservés sans lecture active à `src/berry_crush.c:275-320,3451-3489`.
- `BerryCrush_InitVBlankCB` est marqué UNUSED à `src/berry_crush.c:1068-1071`.

## 6. Code bizarre / à revoir
- Le protocole utilise des structs Link double (`LocalState/LinkState`) avec casting du receive buffer et des champs bit-packed, dont plusieurs commentaires reconnaissent une complexité inutile à `src/berry_crush.c:164-184,201-220`.
- Les states sont une commande/table mixée (machine `CMD_*` et états `STATE_*`) avec callbacks synchronisés par scheduled/afterPalette commands à `src/berry_crush.c:45-130,930-945`.
