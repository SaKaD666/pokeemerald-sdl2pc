# `trade.c`

## 1. Carte d'identité
- **Fichiers :** `src/trade.c`, `include/trade.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — nouvelles couches GFX SDL2 pour l’écran/animation d’échange, migrations des buffers/tilemaps, contrôles de DMA modernes et exports vers le cadre large.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente les échanges en jeu et par lien: menu de sélection des Pokémon, échanges cable/wireless, animation d’échange, confirmation de fin, sauvegarde commune des parties, évolutions post-échange et retour aux écrans précédents. Il couvre aussi les échanges in-game et la compatibilité Union Room/RFU.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_StartCreateTradeMenu()` ouvre le menu link; `CB2_LinkTrade()` initialise puis anime la séquence link; `CB2_InitInGameTrade()` initialise l’échange scripté. À la fin, `CB2_SaveAndEndTrade()` synchronise la sauvegarde puis `CB2_FreeTradeAnim()` restitue les ressources/callback précédents.
- **Structures & état global :** `sTradeMenu` contient parties reçues, sprites, curseurs, confirmations, données link, rubans, queue d’actions et tilemap. `sTradeAnim` contient timers, états, sprites des Pokémon/cable/Poké Balls, offsets BG, espèces, mode link/cable et fenêtres wireless. Des buffers globaux conservent les mails, positions choisies et parties ennemies reçues.
- **Fonctions clés :** `BufferTradeParties()` transporte les Pokémon/mails/ribbons par blocs link; `RunTradeMenuCallback()` pilote le menu; `DrawSelectedMonScreen()` anime les fiches détail; `DoTradeAnim()` pilote les deux variantes cable/wireless; `HandleLinkDataSend/Receive()` coordonne les confirmations; `CB2_SaveAndEndTrade()` sauvegarde/synchronise les joueurs; `CB2_FreeTradeAnim()` libère les resources.
- **Interactions avec le reste du dépôt :** utilise le lien cable/RFU, les salles Union Room, `party_menu`, les pics Pokémon, l’évolution, les mails/ribbons, les sprites, fenêtres/BG, sauvegarde, Mystery Gift et les scripts cable club/trade center.

```mermaid
flowchart TD
  A[Trade menu/link] --> B[CB2_CreateTradeMenu]
  B --> C[Buffer parties/mails/ribbons]
  C --> D[Choose/confirm Pokemon]
  D --> E[CB2_LinkTrade]
  E --> F[Load pics + animation]
  F --> G[Exchange + evolution check]
  G --> H[CB2_SaveAndEndTrade]
  H --> I[Link sync + save]
  I --> J[CB2_FreeTradeAnim]
  J --> K[Return callback]
```

## 4. Défauts, bugs & risques techniques
- **Critique — `src/trade.c:458-461,2844,2862,3558,3606,3629-3630,3664-3665` — allocations/sprites trade :** `sTradeMenu`/`sTradeAnim` sont alloués puis immédiatement utilisés sans vérifier les pointeurs; plusieurs `CreateSprite()` sont stockés/utilisés dans `gSprites` sans garde `< MAX_SPRITES`.
- **Critique — `src/trade.c:3004-3006,3042,3946-3980,4475-4488` — buffers BG/tilemap :** les trois buffers sont alloués puis enregistrés par `SetBgTilemapBuffer()` sans vérifier `Alloc()`; les cleanup utilisent les pointeurs/handles sans invariant uniforme; une pénurie peut produire des accès NULL ou des libérations invalides.
- **Moyenne — `src/trade.c:834-847,2844,3558,3606` — curseurs/sprites du menu :** les créations sont nombreuses et les IDs sont utilisés immédiatement sans vérifier l’échec; le curseur et les sprites Pokémon/animation sont donc sensibles à l’épuisement du pool OAM.

## 5. Oublis & parties incomplètes
- `src/trade.c:63,387,2309` conserve `CB_READY_WAIT` commenté unused, un callback standby avec paramètre unused et une fonction de texte avec paramètre unused.
- `src/trade.c:182-240` contient de grands tableaux `filler`, `neverRead` et offsets historiques conservés sans lecture active; ils rendent l’empreinte EWRAM difficile à réduire.
- `src/trade.c:3439,3445,3479` documente explicitement plusieurs tables et bits indexés « unused » dans les machines à états graphique.

## 6. Code bizarre / à revoir
- **Faible — `src/trade.c:882-886` — `Trade_Memcpy` :** implémentation manuelle octet par octet alors que `memcpy` serait disponible; conservée probablement pour un besoin historique de portabilité/alignement, sans justification locale vérifiable.
- **Faible — `src/trade.c:194-207,220-240` — state structs :** les structures contiennent des sentinelles, filllers et champs neverRead, avec offsets GBA codés en commentaires/structure sans tailles expliquées pour la plateforme PC.
- **Faible — `src/trade.c:4888-4941` — double retour wireless/cable :** les chemins de fin testent successivement `gWirelessCommType`, `gMain.savedCallback == CB2_StartCreateTradeMenu` puis `gReceivedRemoteLinkPlayers` avant cleanup/callback, une logique de sortie dense dépendante de plusieurs états globaux.
