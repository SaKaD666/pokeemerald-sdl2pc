# `player_pc.c`

## 1. Carte d'identité
- **Fichiers :** `src/player_pc.c`, `include/player_pc.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation du PC objets en largeur 16:9, positionnement list/message/icône/titre/quantity/yes-no wide, puis migration des fenêtres vers `WINDOW_BASE_BLOCK_AUTO` et les frames SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente les menus du PC joueur: choix principal, stockage objets, boîte aux lettres et décoration. Il gère la liste PC des objets, withdraw/deposit/toss/swap, la pagination, les confirmations et les messages, ainsi que la lecture/déplacement/donation des lettres.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `BedroomPC`/`PlayerPC` affichent le menu principal via `DisplayItemMessageOnField`, puis `InitPlayerPCMenu` crée le menu et routent les choix. ItemStorage passe par la task de dépôt/sac ou initialise sa liste interne; Mailbox compacts/count puis utilise les helpers MailboxMenu. Les retours au champ réinitialisent les listes après lecture/dépôt.
- **Structures & état global :** `gPlayerPCItemPageInfo` porte curseur, décalage, pageItems, count et task de scroll. `sItemStorageMenu` contient items/noms, IDs fenêtres, swap position, sprite icône et lignes de swap. `sTopMenuOptionOrder` distingue PC chambre/PC normal. Les données réelles restent dans `gSaveBlock1Ptr->pcItems[]` et `mail[]`.
- **Fonctions clés :** `InitPlayerPCMenu`/`PlayerPCProcessMenuInput`; `ItemStorage_*` pour withdraw/deposit/toss/swap/quantité/compact; `Mailbox_*` pour count/compact/list/read/move/give/cancel; `ItemStorage_Init/Free` et `MailboxMenu_Alloc/Free` pour les ressources.
- **Interactions avec le reste du dépôt :** utilise `item.c`, `item_menu.c`, `list_menu.c`, `menu_specialized.c`, `mail.c`, `party_menu.c`, `decoration.c`, `window.c`, `bg.c`, `sprite.c`, `script.c`, `overworld.c` et les callbacks champ/save.

```mermaid
flowchart TD
    A[BedroomPC/PlayerPC] --> B[Menu principal]
    B --> C[Item Storage]
    B --> D[Mailbox]
    B --> E[Decoration]
    C --> F[Withdraw]
    C --> G[Deposit via bag]
    C --> H[Toss/swap]
    D --> I[Read]
    D --> J[Move to bag]
    D --> K[Give mail to mon]
    F --> L[Save PC/compact]
    H --> L
    I --> M[Callbacks retour champ]
```

## 4. Défauts, bugs & risques techniques
- **Allocation ItemStorage sans garde.** `ItemStorage_Init` appelle `AllocZeroed` puis déréférence `sItemStorageMenu->windowIds` à `src/player_pc.c:981-987`; aucun test de pointeur. Une échec mémoire entraîne un crash dans toutes les opérations Withdraw/Toss.
- **Indices Mailbox dérivés sans borne locale forte.** Les chemins lecture/don utilisent `itemsAbove + PARTY_SIZE + cursorPos` pour indexer `gSaveBlock1Ptr->mail[]` à `src/player_pc.c:775-776,834,894-895`. Le count et compact garantissent normalement la plage, mais aucune vérification locale n’empêche un curseur/décalage obsolète après une mutation/erreur allocation.
- **Indices Item PC dérivés après mise à jour de liste.** Withdraw/toss/description utilisent `itemsAbove + cursorPos` ou `cursorPos` directement sur `pcItems[]` à `src/player_pc.c:1470-1509,1590-1615`. Comme pour Mailbox, la cohérence dépend entièrement des helpers de pagination/compact; les retours asynchrones ne revalident pas localement les bornes.
- **Swap GBA hardcodes les positions Cancel.** `ItemStorage_FinishItemSwap` corrige `cursorPos` avec `toSwapPos < newPos` puis traite `newPos - 1` comme exclusion spéciale à `src/player_pc.c:1395-1405`. Le calcul dépend de l’item Cancel et peut être fragilisé si la liste/pagination change.

## 5. Oublis & parties incomplètes
- Rien à signaler dans les flux principaux ItemStorage/Mailbox/Decoration; les chemins ont des retours et frees associés.

## 6. Code bizarre / à revoir
- Les mêmes offsets wide vs GBA sont dupliqués dans les templates, `ItemStorage_UpdateSwapLinePos`, scroll arrows, icône et quantity à `src/player_pc.c:251-382,1005-1065,1180-1190,1386-1400`.
- `gPlayerPCItemPageInfo` est une structure globale partagée entre Mailbox et ItemStorage; les champs `itemsAbove/cursorPos/count/pageItems` sont réinitialisés séparément selon chaque sous-menu à `src/player_pc.c:182,505-508,623-630,981-987`.
