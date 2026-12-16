# `tv.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/tv.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Modifié — aucune modification propre au fork n'est visible dans les cinq derniers commits; le fork conserve les familles `pret` et leurs ordinals historiques.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header catalogue les types de PokeNews, les familles et ordinals des émissions TV, les slots de sauvegarde, les états des machines d'émission et les bitflags d'interactions dans les bases secrètes. Il sert de contrat numérique partagé entre les scripts, `src/tv.c`, les structures de sauvegarde et les émissions de base secrète/concours.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/tv.c` utilise les ordinals pour classifier les émissions via `GetTVGroupByShowId()`, remplir les tables de shows, exécuter les machines à états et enregistrer les événements. Les scripts utilisent les constantes pour déclencher ou tester des émissions. Les bases secrètes mettent les flags low/high en deux `u16` selon `NUM_SECRET_BASE_FLAGS`.
- **Structures & état global :** Aucun état global déclaré ici. Les émissions sont stockées dans `TVShow tvShows[TV_SHOWS_COUNT]` dans la sauvegarde; `TV_SHOWS_COUNT` vaut `NUM_NORMAL_TVSHOW_SLOTS + 20 = 25`. Les états sont des ordinals lus par les machines d'affichage et les flags sont des bits 0–15 répartis sur deux variables.
- **Fonctions clés :** Le header ne déclare aucune fonction. Les consommateurs clés sont `GetTVGroupByShowId()`, `GetRandomActiveShowIdx()`, `ClearTVShowData()`, les dispatchs d'émission de `src/tv.c` et les tables texte associées aux états Secret Base/Contest/Cuties/Trend/Smart Shopper.
- **Interactions avec le reste du dépôt :** `src/tv.c` est le consommateur principal. `include/global.tv.h` décrit les unions des émissions, `src/secret_base.c` produit les événements de visite, `src/lilycove_lady.c` fournit les émissions de concours, `src/tv.c` et les scripts consomment les PokeNews/TV shows, et `include/constants/vars.h` fournit les variables low/high de base secrète.

```mermaid
flowchart LR
    A[TV constants] --> B[TV show kind 0..41]
    B --> C[GetTVGroupByShowId]
    C --> D[Normal / Record Mix / Outbreak]
    A --> E[State ordinals]
    E --> F[TV show state machine]
    A --> G[Secret base bitflags]
    G --> H[sTVSecretBaseSecrets state table]
```

## 4. Défauts, bugs & risques techniques
- Le header réserve `SECRET_BASE_UNUSED_FLAG` au bit 15 haut mais `src/tv.c:758` inclut explicitement `SBSECRETS_NUM_STATES` comme valeur de table correspondant à ce flag, avec la note que son usage ferait déborder `sTVSecretBaseSecretsTextGroup` (`include/constants/tv.h:176`, `src/tv.c:650,758`). Le flag est donc conservé sans chemin sûr d'affichage actif.
- La liste TV conserve `TVSHOW_DUMMY = 4` et plusieurs hooks sont explicitement neutralisés dans `src/tv.c:1090,2907,3667,4085,4212`; il s'agit d'un slot historique/ordinals préservés, pas d'une absence de routage des émissions normales.

## 5. Oublis & parties incomplètes
- Faible — `SECRET_BASE_UNUSED_FLAG` est le seul flag base secrète sans état local valide dédié; il est néanmoins compté dans `NUM_SECRET_BASE_FLAGS = 32` (`include/constants/tv.h:139-176`).
- Faible — plusieurs `*_STATE_UNUSED_*` sont conservés dans les familles Secret Base, Contest/Cuties, notamment les états Bravo Tower unused; ils sont prévus pour préserver les ordinals des machines TV.

## 6. Code bizarre / à revoir
- Faible — le header mélange PokeNews, familles de TV, slots, états de plusieurs émissions, flags de base secrète et flags de concours dans un seul fichier (`include/constants/tv.h:1-296`). Les familles sont liées mais les ordinals et les constantes métier n'ont pas de namespace C.
- Faible — les plages TV arbitrées 1–20, 21–40 et 41–60 sont principalement des gaps pour les futures émissions (`include/constants/tv.h:22-69`). Cette répartition facilite le mélange Record Mix, mais les tailles et comptes sont dupliqués manuellement.
