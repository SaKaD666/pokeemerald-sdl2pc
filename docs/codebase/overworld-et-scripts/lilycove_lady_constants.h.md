# `lilycove_lady.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/lilycove_lady.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — aucun changement fonctionnel propre au fork n'est visible dans les cinq derniers commits portant sur ce fichier; l'historique vérifié ne contient que des changements de fusion/prét de nettoyage des espaces. Le fork conserve les constantes héritées de `pret`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header centralise les identifiants des trois dames de Lilycove, leurs états de progression, le seuil des récompenses cadeaux et les constantes de classement des auteurs du quiz et des concours. Les scripts et les sources C utilisent ces ordinals pour sélectionner les sous-machines et composer les réponses des scripts.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/lilycove_lady.c` inclut ce header pour initialiser les unions de sauvegarde et comparer les états. `data/scripts/lilycove_lady.inc` inclut aussi le header via `data/event_scripts.s` pour les branchements script. `src/tv.c` et `src/easy_chat.c` utilisent les valeurs de la même famille.
- **Structures & état global :** Aucune allocation ni variable globale n'est déclarée. Les identifiants correspondent au champ `id` des variantes de `LilycoveLady` dans `include/global.h:852-902`, les états correspondent aux champs `state` des structures Quiz/Favor et le seuil 5 est lu par les compteurs `numItemsGiven`, `numGoodPokeblocksGiven` et `numOtherPokeblocksGiven`.
- **Fonctions clés :** Le header ne déclare aucune fonction. Les consommateurs importants sont `InitLilycoveLady()`/`ResetLilycoveLadyForRecordMix()` pour l'identité, `GetFavorLadyState()`/`GetQuizLadyState()` pour les états, `GetContestLadyPokeblockState()` pour la qualité des Pokéblocks, et les scripts `case LILYCOVE_LADY_*`.
- **Interactions avec le reste du dépôt :** Les constantes sont reliées à `src/lilycove_lady.c`, à l'union de sauvegarde `include/global.h:895-902`, aux scripts `data/scripts/lilycove_lady.inc`, à `src/tv.c` pour le TV show du concours, à `src/easy_chat.c` pour les quiz et à `src/record_mixing.c` pour les resets après échange.

```mermaid
flowchart LR
    A[lilycove_lady constants] --> B[LilycoveLady id/state]
    A --> C[Branchements script lilycove]
    A --> D[Quiz: auteur/résultat]
    A --> E[Favor: seuil cadeaux]
    A --> F[Contest: qualité Pokéblocks]
    B --> G[include/global.h union LilycoveLady]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les ordinals sont petits, non structurés en pointeurs et sont utilisés comme valeurs entières cohérentes dans la sauvegarde, les scripts et les fonctions C.

## 5. Oublis & parties incomplètes
Rien à signaler. Les constantes sont toutes référencées dans au moins un chemin actif; aucune famille visible n'est déclarée sans consommateur.

## 6. Code bizarre / à revoir
- Faible — `QUIZ_AUTHOR_*` (0/1/2) et `QUIZ_AUTHOR_NAME_*` (0/1/2) sont des familles numériques redondantes dont les ordres divergent intentionnellement (`include/constants/lilycove_lady.h:15-22`). `src/lilycove_lady.c:381-386,395-415` convertit explicitement les identifiants de nom vers les auteurs, mais la nécessité de deux ensembles quasi identiques n'est pas auto-documentée hors du commentaire.
- Faible — `LILYCOVE_LADY_GIFT_THRESHOLD` vaut 5 et est partagé par les dons de la Favor Lady, les Pokéblocks normaux et bons de la Contest Lady (`src/lilycove_lady.c:251,270,622-623,730-753`). Il s'agit d'un seuil métier homogène dans le code actuel, mais il mélange trois règles potentiellement distinctes derrière un seul nom.
