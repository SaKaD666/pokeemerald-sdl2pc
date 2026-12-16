# `union_room.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/union_room.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ajout de `TYPE_FAIRY` à la liste des types recherchés pour le tableau d'échanges; plusieurs autres textes ont seulement reçu des corrections upstream.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les textes, templates de fenêtres, templates de menus de liste, mappings d'activités et tableaux acceptés utilisés par Union Room. Il couvre aussi l'écran de recherche, les invitations, les réactions de chat, les conditions d'échange et le trading board par type.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/union_room.c:284`, puis ses tableaux sont lus par les machines d'état Union Room et RFU sans-fil.
- **Structures & état global :** Contient de nombreux tableaux `const` alignés sur 4 octets pour les chaînes, avec les structures `WindowTemplate`, `ListMenuItem` et `ListMenuTemplate`. Les mappings `sAcceptedActivityIds[]`, `sLinkGroupToURoomActivity[]` et `sLinkGroupToActivityAndCapacity[]` traduisent les groupes Link vers les activités Union Room.
- **Fonctions clés :** Les tableaux sont principalement des ressources passives; les fonctions de `union_room.c` construisent les listes, affichent les placeholders, valident les activités et sélectionnent les messages. `sTradingBoardTypes` fournit les types demandables par le trading board.
- **Interactions avec le reste du dépôt :** Dépend de `include/constants/pokemon.h`, `include/constants/union_room.h`, `RFU_STATUS_*`, `ACTIVITY_*`, `LINK_GROUP_*`, `gTypeNames` et des templates de menu. Consommé largement par `src/union_room.c`.

```mermaid
flowchart LR
    A[Union Room state] --> B[Window/List templates]
    B --> C[Trading board / group list]
    D[LINK_GROUP_*] --> E[sLinkGroup mappings]
    E --> F[ACTIVITY_* / RFU]
    G[TYPE_*] --> H[sTradingBoardTypes]
    H --> C
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique ajouté par l'ajout Fairy. Vérification C: `sTradingBoardTypes[NUMBER_OF_MON_TYPES]` contient aussi l'entrée `EXIT` explicitement à l'indice 19, ce qui agrandit automatiquement le tableau au maximum de ses initialiseurs désignés; `NUMBER_OF_MON_TYPES` vaut 19 pour les 19 types, et le gestionnaire compare bien `NUMBER_OF_MON_TYPES` pour traiter Exit dans `src/union_room.c:3114-3118`.

## 5. Oublis & parties incomplètes
Plusieurs chaînes, templates et tableaux sont explicitement marqués `Unused`; ils sont conservés pour correspondance historique et ne constituent pas des omissions actives confirmées. Le changement Fairy est ajouté uniquement à la liste des types, sans vérification d'une règle séparée de type dans les données antérieures.

## 6. Code bizarre / à revoir
- `sCantTransmitToTrainerTexts` utilise des indices `UR_TRADE_PLAYER_NOT_READY - 1` et `UR_TRADE_PARTNER_NOT_READY - 1`, une convention de table décalée mais cohérente avec les tests existants dans `union_room.c`.
- Plusieurs tableaux contiennent des lignes `LINK_GROUP_UNK_*` ou `sJPLinkGroupActionTexts`; il s'agit de compatibilité historique/RFU et non d'une liste à supprimer sans recoupage complet.