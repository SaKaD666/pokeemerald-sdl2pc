# `union_room.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/union_room.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — historique pret nettoie deux anciens IDs Wonder Card/News en les dupliquant puis les renommant dans l'espace actif 21/22; ajoute aussi les limites de niveau/classes. Aucun changement SDL2 spécifique n'est identifié.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les limites et identifiants de la Union Room: leaders visibles, spawn joueurs, activités, réponses accept/refuse, groupes Link, types de trade, readiness et slots d'interaction. Il sert de catalogue partagé aux listes, callbacks, capacités et écrans RFU.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les constantes sont consommées à l'initialisation des listes, lors des demandes d'activité, des transitions RFU et des retours readiness. `src/union_room.c`, `src/data/union_room.h` et les écrans Link utilisent les valeurs comme IDs dans des tableaux de taille 22–30.
- **Structures & état global :** aucune variable; les données runtime sont dans les structures Union Room/RFU. `IN_UNION_ROOM` est un masque `1<<6` combiné aux activités pour les messages; `LINK_GROUP_*` et `NUM_LINK_GROUP_TYPES` décrivent les types de groupe Link.
- **Fonctions clés / constantes structurantes :**
  - `MAX_UNION_ROOM_LEADERS=8`, `UNION_ROOM_MAX_LEVEL=30`, `NUM_UNION_ROOM_CLASSES=8` : bornes de listes/classes/niveaux.
  - `ACTIVITY_*` : activités 0–29, avec les duplications 6/7 conservées uniquement comme anciens IDs Wonder Card/News.
  - `ACTIVITY_ACCEPT/DECLINE` : réponses joueur 17/18.
  - `IN_UNION_ROOM` : masque combinable aux activités.
  - `LINK_GROUP_*` / `NUM_LINK_GROUP_TYPES=22` : groupes Link et sentinelles unknown.
  - `UR_TRADE_*`, `UR_TRADE_READY/*` : types de trade et état readiness.
  - `UR_INTERACT_*` : positions joueurs 1–8, attendant 9, unused 10 et menu 11.
- **Interactions avec le reste du dépôt :** largement consommée par `src/union_room.c`, `src/data/union_room.h`, `src/trade.c`, `src/wireless_communication_status_screen.c`, `src/union_room_battle.c`, `src/union_room_player_avatar.c` et la couche RFU.

```mermaid
flowchart LR
    A[Union Room activity] --> B[ACTIVITY_*]
    B --> C[LINK_GROUP_*]
    C --> D[Capacity / accepted IDs]
    A --> E[IN_UNION_ROOM]
    E --> F[Message declined/awaiting]
    G[UR_INTERACT_*] --> H[Leader/player slots]
```

## 4. Défauts, bugs & risques techniques
- **Faible — `include/constants/union_room.h:26-27,54` — trous/dupliqués :** `ACTIVITY_WONDER_CARD_DUP/NEWS_DUP` et `ACTIVITY_29` sont des IDs sémantiquement incomplets mais restent actifs dans des tableaux; une renumérotation peut casser les données sauvegardées/paquets RFU.
- **Faible — `include/constants/union_room.h:69,72,99` — sentinelles nommées `_UNK/_UNUSED` :** plusieurs entrées sont conservées sans implémentation locale connue, mais peuvent être référencées comme index valides par les tables et augmenter la difficulté d'audit des branches.

## 5. Oublis & parties incomplètes
- **Faible — `include/constants/union_room.h:69,72,99` — placeholders actifs :** `LINK_GROUP_UNK_11`, `LINK_GROUP_UNK_14` et `UR_INTERACT_UNUSED` sont conservés dans des tableaux comme groupes/slots neutres sans capacité ni activité identifiée.

## 6. Code bizarre / à revoir
- **Faible — `include/constants/union_room.h:17-54` — activité dupliquée :** les IDs 6/7 historiques ont été conservés comme `_DUP` tandis que les Wonder Card/News actifs occupent 21/22; cet espace laisse deux familles d'activités sans unification.
