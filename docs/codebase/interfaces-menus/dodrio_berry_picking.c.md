# `dodrio_berry_picking.c`

## 1. Carte d'identité
- **Fichiers :** `src/dodrio_berry_picking.c`, `include/dodrio_berry_picking.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration du minigame vers les APIs graphiques SDL2 étendues; sortie asynchrone via `CB2_ExitDodrioGame`, contrôle DMA au cleanup, vue GBA wide-screen, reset des ressources dynamiques BG/Gfx et restauration du framerame.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module implémente le Berry Picking multijoueur avec Dodrio. Il gère l'introduction, le compte à rebours, la chute des baies, les trois têtes de chaque Dodrio, les scores/erreurs, les résultats Link, le replay et les records locaux.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** lancé depuis `union_room.c:1740` via `StartDodrioBerryPicking(partyId, exitCallback)`. `StartDodrioBerryPicking` exige des joueurs Link distants, alloue `sGame`, initialise les joueurs/Dodrio et active `CB2_DodrioGame`. `IsDodrioInParty` expose une vérification script, `ShowDodrioBerryPickingRecords` affiche les records.
- **Structures & état global :** `sGame` contient l'état global du match, les joueurs, communications, partitions, score, timer, baies et callback de sortie. `sGfx` contient les trois tilemap buffers, l'état de chargement et les fenêtres. Des pointeurs allocatés reprennent les IDs sprite Dodrio, status, baies/icônes et nuages.
- **Fonctions clés :**
  - `StartDodrioBerryPicking` / `InitDodrioGame` : vérifie Link, allocation, initialisation et lancement du task principal.
  - `Task_StartDodrioGame`, les fonctions Leader/Member : machine à états du match selon le rôle RFU.
  - `UpdateFallingBerries` / `UpdateBerrySprites` : états des baies tombantes, ramassées, mangées ou écrasées.
  - `Create/FreeDodrioSprites`, status, berries, clouds : chargement palettes/tuiles et lifecycle sprite.
  - `InitResults`, `DoResults`, `AskPlayAgain`, `EndLink` : écran de résultats, replay et nettoyage Link.
  - `CB2_ExitDodrioGame` : attend les copies DMA, détruit tasks, débande BG, restitue la vue GBA et rappelle le callback externe.
- **Interactions avec le reste du dépôt :** lancé depuis `src/union_room.c`; dépend de RFU Link, tâches, sprites, BG/window/palette, degrades, économie baies/items, sauvegarde records et les données graphiques du dossier Berry Picking.

```mermaid
flowchart LR
    A[Union Room] --> B[StartDodrioBerryPicking]
    B --> C[Init match and Link]
    C --> D[Intro/Countdown]
    D --> E[Leader or Member gameplay]
    E --> F[Update berries and Dodrio]
    F --> G[Results/Play again]
    G --> H[End Link/Exit callback]
```

## 4. Défauts, bugs & risques techniques
- **Élevée — `src/dodrio_berry_picking.c:1992-1995` — parcours mangé de baie :** sans `UBFIX`, `playerIdMissed` peut valoir `PLAYER_NONE` (`0xFF`) puis être utilisé pour indexer `sGame->players[playerIdMissed].comm.missedBerry`; c'est hors bornes.
- **Moyenne — `src/dodrio_berry_picking.c:666-689` — `StartDodrioBerryPicking` :** ne vérifie pas seulement l'existence de `gReceivedRemoteLinkPlayers`; l'allocation est vérifiée mais `partyId` n'est pas borné avant `InitMonInfo(&gPlayerParty[partyId])`.
- **Moyenne — `src/dodrio_berry_picking.c:3845-3874,4029-4053,4171-4229,4319-4343` :** plusieurs buffers graphiques sont alloués puis décompressés sans vérifier le pointeur avant `LZ77UnCompWram`; puis les structures/IDs sprites sont alloués sans vérification uniforme. Une saturation peut produire décompression déréférencée ou ID sprite invalide.

## 5. Oublis & parties incomplètes
- **Faible — `src/dodrio_berry_picking.c:3986-3988` — `FreeDodrioSprites` :** les pointeurs ID Dodrio ne sont libérés que sous `BUGFIX`; hors ce mode, le commentaire confirme explicitement « Memory should be freed here but is not. »
- **Faible — `src/dodrio_berry_picking.c:4286-4290` — sprite nuage :** le champ `data[10]` est utilisé comme état gelé sans `UBFIX`, avec un commentaire confirmant qu'il écrase les champs subpriority/sous-sprites hors correctif.

## 6. Code bizarre / à revoir
- **Faible — `src/dodrio_berry_picking.c:79-180` — machine d'état miniature :** de nombreux enums, macros `data[]` et fonctions Leader/Member dupliquent plusieurs machines sans modèle de state centralisé.
- **Faible — `src/dodrio_berry_picking.c:1315-1330` — sortie :** la sortie attend un DMA à chaque frame, puis détruit et libère plusieurs structures; le cycle est maintenant robuste mais fortement couplé au callback extérieur.
