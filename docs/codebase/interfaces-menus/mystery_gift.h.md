# `mystery_gift.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/mystery_gift.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Non — ajout historique précédent au portage, puis correction du nom `GET_CARD_BATTLES_LOST` et ajout des constantes de récompense Wonder News. Aucun changement SDL2 propre identifié.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier rassemble les constantes métier du système Mystery Gift/Wonder Card/Wonder News. Il définit les indices de statistiques, les types de cartes, les politiques d’envoi, les récompenses, les limites de stats, les identifiants de tampons et le décalage des flags événementiels.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les valeurs sont utilisées à la compilation dans `src/mystery_gift.c`, `src/mystery_gift_view.c`, `src/mystery_gift_server.c`, `src/wonder_news.c`, les scripts cadeaux, `field_specials.c`, le commerce et les combats.
- **Structures & état global :** le header ne déclare aucune variable. Il décrit des conventions de données structurées dans `struct WonderCard`, `struct WonderNews`, `struct WonderCardMetadata` et `struct WonderNewsMetadata` de `include/global.h`.
- **Fonctions clés / constantes structurantes :**
  - `GET_*` : indices de requête des statistiques depuis les scripts de cartes.
  - `CARD_STAT_*` : indices internes des cinq compteurs Battle Card.
  - `CARD_TYPE_*` : gift, stamp card, link-stat card et sentinelle de comptage.
  - `SEND_TYPE_*` : autorisations d’envoi disallowed/allowed/always.
  - `HAS_*_CARD` : résultats de comparaison des cartes.
  - `STAMP_SPECIES` / `STAMP_ID` : axes du tableau bidimensionnel des tampons.
  - `MAX_WONDER_CARD_STAT`, `WONDER_CARD_FLAG_OFFSET`, `NUM_WONDER_BGS` : bornes et conversion d’identifiants.
  - `NEWS_REWARD_*` : états/résultats de récompense Wonder News.
- **Interactions avec le reste du dépôt :** fortement liée à `src/mystery_gift.c` pour la validation et les stats, `src/mystery_gift_view.c` pour l’affichage, `src/wonder_news.c` pour les récompenses, `src/mystery_gift_scripts.c` pour les branchements serveur et `include/global.h` pour les structures sauvegardées.

```mermaid
flowchart LR
    A[Constantes Mystery Gift] --> B[Validation Card/News]
    A --> C[Affichage Wonder Card]
    A --> D[Statistiques Battle Card]
    A --> E[Récompenses Wonder News]
    B --> F[Structures sauvegardées global.h]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après vérification des consommateurs; `CARD_TYPE_COUNT` correspond à trois types valides 0–2, `SEND_TYPE` est validé dans `ValidateWonderCard`, `MAX_WONDER_CARD_STAT` est appliqué aux statistiques et les bornes Wonder Card sont contrôlées dans `src/mystery_gift.c:168-180`.

## 5. Oublis & parties incomplètes
- Rien à signaler. Les récompenses Wonder News 0–6 sont toutes consommées explicitement ou conservées comme états neutres dans `src/wonder_news.c:78-98`.

## 6. Code bizarre / à revoir
- **Faible — `include/constants/mystery_gift.h:10-14` — séparation des identifiants :** `GET_*` et `CARD_STAT_*` sont deux familles de valeurs distinctes mais alignées avec la même fonction de dispatch; elles restent cohérentes mais pourraient être regroupées par enum pour éviter les écarts futurs.
