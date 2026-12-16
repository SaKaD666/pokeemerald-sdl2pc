# `party_menu.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/party_menu.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Non identifié — fichier de constantes pret en grande partie historique; les ajouts visibles concernent surtout `PARTY_NOTHING_CHOSEN` et la documentation des états Spin Trade/parties multiples.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header fournit les constantes symboliques utilisées par le menu de la partie: afflictions, mouvements de tutor, layouts, types de menu, actions, messages, descriptions de boîtes et fenêtres de sélection. Il sert de contrat partagé entre `src/party_menu.c`, les écrans appelants et les données de tutor.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros sont résolues à la compilation; elles sélectionnent les états et messages dans `InitPartyMenu`, les callbacks de `src/party_menu.c`, les appels externes au Party Menu et les tables de données.
- **Structures & état global :** aucune structure ni donnée runtime n'est déclarée ici. Le fichier définit surtout des identifiants entiers; les états stockés vivants sont dans `struct PartyMenu`/`PartyMenuInternal` déjà audités avec `src/party_menu.c`.
- **Fonctions clés / constantes structurantes :**
  - `PARTY_NOTHING_CHOSEN` et `KEEP_PARTY_LAYOUT` : sentinelles `0xFF`.
  - `AILMENT_*` : états de statut affichés dans le menu.
  - `TUTOR_MOVE_*` / `TUTOR_MOVE_COUNT` : index de 30 mouvements tutor, confirmé par `gTutorMoves[TUTOR_MOVE_COUNT]` dans `src/data/pokemon/tutor_learnsets.h`.
  - `PARTY_LAYOUT_*` : single/double/multi/showcase, avec la sentinelle conserver layout.
  - `PARTY_MENU_TYPE_*` : contexte d'ouverture du menu Party.
  - `PARTY_ACTION_*` : action métier associée à une sélection.
  - `PARTY_MSG_*` / `PARTYBOX_DESC_*` : identifiants des messages bas de menu et de description Pokémon.
  - `SELECTWINDOW_*` : catégories de fenêtre de sélection.
- **Interactions avec le reste du dépôt :** consommé par `src/party_menu.c`, `src/data/party_menu.h`, `src/field_specials.c`, `src/union_room.c`, `src/pokemon_summary_screen.c`, les tutor learnsets et plusieurs modules utilisant `InitPartyMenu`.

```mermaid
flowchart LR
    A[Constantes party_menu] --> B[Type et layout menu]
    A --> C[Action choisie]
    A --> D[Message ou description]
    B --> E[src/party_menu.c]
    C --> E
    D --> E
    A --> F[Tutor Moves / learnsets]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après vérification des sentinelles, des layouts, du dispatch des types/actions/messages et du tableau tutor de 30 entrées.

## 5. Oublis & parties incomplètes
- **Faible — `include/constants/party_menu.h:64,74,82,105` — constantes historiques :** `PARTY_MENU_TYPE_SPIN_TRADE`, `PARTY_ACTION_GIVE_PC_ITEM`, `PARTY_ACTION_REUSABLE_ITEM` et `PARTY_MSG_UNUSED` sont explicitement inutilisés ou explicitement liés à du code incomplet. Leur présence est documentée et aucun consommateur actif trouvé hors des branches déjà identifiées dans l'audit de `src/party_menu.c:2159,3684,4491,5582`.

## 6. Code bizarre / à revoir
- **Faible — `include/constants/party_menu.h:4,52,112` — sentinelles multiples :** `PARTY_NOTHING_CHOSEN`, `KEEP_PARTY_LAYOUT` utilisent `0xFF`, tandis que `PARTY_MSG_NONE` utilise `127`; ce sont des conventions distinctes selon le champ consommé, mais aucune entité enum ne les protège contre des écarts futurs.
