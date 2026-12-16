# `mystery_gift_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_gift_menu.c`, `include/mystery_gift_menu.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Ajouté (fork)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier porte tout le menu Wonder Card/News et l’E-Reader associé. Il initialise les BG/fenêtres, affiche les choix, ouvre les communications Wireless/Friend, pilote les VM client/server, confirme les remplacements/toss, sauvegarde les cadeaux et revient au titre.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_InitMysteryGift` exécute un setup gMain.state puis crée `Task_MysteryGift`. Depuis `main_menu.c`, ce callback est choisi pour le menu Mystery Gift. La Task pilote une longue machine `MG_STATE_*`; `MG_STATE_EXIT` ferme Link, libère le message et planifie un cleanup global vers le titre.
- **Structures & état global :** `MysteryGiftTaskData` contient état principal, texte, isWonderNews, sourceIsFriend, var multipurpose, msgId et `clientMsg`. Plusieurs champs `unused1..5` sont conservés. Les quatres BG sont initialisés, les fenêtres header/message/unk sont statiques, les menus sont fournis par des templates ListMenu.
- **Fonctions clés :** setup BG/window, `PrintMysteryGiftOrEReaderHeader`, boîte/message/YesNo, choix Receive/Send/Toss, cycle Link client, cycle Link server, chargement/exit/sauvegarde Card/News, cleanup et affichage des résultats.
- **Interactions avec le reste du dépôt :** dépend de `mystery_gift.c`, `mystery_gift_view.c`, `mystery_gift_client.c`, `mystery_gift_server.c`, `wonder_news.c`, `list_menu.c`, `menu.c`, `link.c`, `link_rfu.c`, `ereader_screen.c`, `union_room.c`, `save.c`, `main_menu.c`, `title_screen.c`.

```mermaid
stateDiagram-v2
    [*] --> MainMenu
    MainMenu --> DontHaveGift: aucun Card/News
    DontHaveGift --> SourcePrompt
    SourcePrompt --> ClientLinkStart
    ClientLinkStart --> ClientRun
    ClientRun --> ClientYesNo
    ClientRun --> ClientMessage
    ClientRun --> ClientAskToss
    ClientRun --> ClientLinkEnd
    ClientLinkEnd --> Result
    Result --> SaveGift
    SaveGift --> LoadGift
    LoadGift --> GiftInput
    GiftInput --> GiftSelect
    GiftSelect --> Receive
    GiftSelect --> Send
    GiftSelect --> Toss
    Send --> ServerLink
    ServerLink --> ServerResult
    MainMenu --> Exit
```

## 4. Défauts, bugs & risques techniques
- **Allocation message client sans contrôle.** `CreateMysteryGiftTask` alloue `clientMsg` avec `AllocZeroed(CLIENT_MAX_MSG_SIZE)` sans vérifier le pointeur; les branches copy/result déréférencent ensuite ce pointeur. `src/mystery_gift_menu.c:1122-1137,1279-1382,1620-1624`, symboles `CreateMysteryGiftTask`, `Task_MysteryGift`.
- **Setup BG sans garde d’allocation.** Les quatre tilemap buffers sont alloués successivement puis `SetBgTilemapBuffer` est appelé sans vérifier les pointeurs. `src/mystery_gift_menu.c:407-410`, symbole `HandleMysteryGiftOrEReaderSetup`. Le cleanup fera aussi `UnsetBgTilemapBuffer/Free` en supposant les mêmes allocations.
- **Sorties Link sans timeout.** Les états client/server attendent indéfiniment `gReceivedRemoteLinkPlayers`, les callbacks de fermeture ou les états server/client. `src/mystery_gift_menu.c:1252-1264,1364-1377,1518-1595`, symboles `MG_STATE_CLIENT_LINK_WAIT`, `MG_STATE_*LINK_END`, `MG_STATE_SERVER_LINK_WAIT`.
- **Double fermeture/annulation possible.** Plusieurs branches passent à `MG_STATE_CLIENT_COMMUNICATING` ou `SOURCE_PROMPT` après des annulations Link sans fermer explicitement le lien puis démarrer/reprendre la VM. `src/mystery_gift_menu.c:1252-1264,1295-1360`, symboles de la machine Link.
- **Champs multipurpose sans bornes.** `data->var` est réutilisé comme windowId, timer, multipurpose client paramètre et index de result; un changement d’état peut conserver une valeur incompatible. `src/mystery_gift_menu.c:55-64,1122-1137,1272-1382`, structure `MysteryGiftTaskData`.

## 5. Oublis & parties incomplètes
- `MG_STATE_UNUSED` est conservé dans l’enum mais aucune case ne lui est associée dans `Task_MysteryGift`. `src/mystery_gift_menu.c:1101,1120`.
- `unused1`, `unused2`, `unused3`, `unused4`, `unused5` sont initialisés et jamais lus. `src/mystery_gift_menu.c:55-63,1128-1135`.
- `HideDownArrowAndWaitButton` est déclarée UNUSED sans appel actif. `src/mystery_gift_menu.c:611-626`.
- `WIN_UNK` est explicitement commentée comme sans rendu apparent mais reste initialisée et allouée. `src/mystery_gift_menu.c:32-36,96-103`.

## 6. Code bizarre / à revoir
- La machine contient plus de 35 états numériques pour un mélange de prompts, save, list menu, Link client/server et écran Card/News. `src/mystery_gift_menu.c:1080-1120`.
- `HandleMysteryGiftOrEReaderSetup` utilise exactement quatre états gMain puis revient par callback différent; l’état global n’est pas localisé. `src/mystery_gift_menu.c:383-470`.
- Les positions wide-field restent codées avec une largeur 38/30/29/14 dans des templates fixes; les changements écran doivent les synchroniser manuellement. `src/mystery_gift_menu.c:84-149`.
