# `trade.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/trade.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Non identifié — ancien header pret; la dernière modification substantive ajoute `CANT_TRADE_PARTNER_EGG_YET` et retire les anciennes constantes internes de l'écran échange qui ne sont plus utilisées.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header centralise les identifiants des deux côtés d'un échange, les quatre trades en jeu, les résultats des validations de Pokémon, les états de préparation Link, les messages Union Room et les résultats d'inscription au trading board.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les constantes sont résolues à la compilation et consommées par `src/trade.c`, `src/link.c`, `src/party_menu.c`, `src/union_room.c`, les données écran et les scripts.
- **Structures & état global :** aucune donnée runtime ici. Les valeurs représentent des positions (`TRADE_PLAYER/PARTNER`), des résultats et des indices de messages; les données vivantes sont dans `sTradeMenu`, `gSelectedTradeMonPositions` et les structures Link/Union Room.
- **Fonctions clés / constantes structurantes :**
  - `TRADE_PLAYER/PARTNER` : axes 0/1 des parties, compteurs et sprites.
  - `INGAME_TRADE_*` : indices des quatre trades scripts.
  - `CAN_TRADE_MON` et `CANT_TRADE_*` : dispatch de validation du Pokémon sélectionné.
  - `PLAYER_MON_INVALID/BOTH_MONS_VALID/PARTNER_MON_INVALID` : résultats de cohérence avant échange.
  - `TRADE_*_READY` : état de progression des deux joueurs Link.
  - `UR_TRADE_MSG_*` : indices de neuf messages Union Room, 0 étant l'absence d'erreur.
  - `CAN/CANT_REGISTER_*` : validation du tableau Union Room.
- **Interactions avec le reste du dépôt :** lié à `src/trade.c`, `src/union_room.c`, `src/link.c`, `src/party_menu.c`, `src/data/trade.h` et `src/data/party_menu.h`; certaines valeurs proviennent des structures Link compatibilité de jeu.

```mermaid
flowchart LR
    A[PARTY_SELECTION] --> B[CanTradeSelectedMon]
    B --> C{CANT/CAN}
    C --> D[Party Menu message]
    E[Link readiness] --> F[GetGameProgressForLinkTrade]
    F --> G[Trade setup state]
    H[Union Room] --> I[CanRegister / message ID]
```

## 4. Défauts, bugs & risques techniques
- **Faible — `include/constants/trade.h:32-41` — `UR_TRADE_MSG_*` / indexage :** les valeurs 1–9 sont utilisées comme indices dans `sUnionRoomTradeMessages`, puis le code fait `stringId - 1`; une modification d'une valeur ou l'ajout d'un trou crée facilement une table/texte décalé.
- **Faible — `include/constants/trade.h:14-19` — familles de retours :** plusieurs fonctions utilisent des valeurs différentes pour des motifs similaires; `CanTradeSelectedMon` retourne `CANT_TRADE_PARTNER_EGG_YET`, tandis que `CanRegisterMonForTradingBoard` utilise une autre famille `CAN/CANT_REGISTER_*`.

## 5. Oublis & parties incomplètes
- **Faible — `include/constants/trade.h:64-68` — Spin Trade :** `CANT_TRADE_*` reste utilisé par la branche Spin Trade, mais cette partie est documentée comme non complètement implémentée dans `src/party_menu.c:3683-3684` et `src/trade.c:2610`.
- **Rien à signaler.**

## 6. Code bizarre / à revoir
- **Faible — `include/constants/trade.h:27-29` — retour booléen déguisé :** `TRADE_*READY` est commenté comme résultat de `GetGameProgressForLinkTrade`, mais la fonction conserve aussi un mode RSE/FRLG via son code appelant, et 0/1/2 deviennent trois états sans enum.
