# `constants/global.h`

## 1. Carte d'identité
- **Fichier :** `include/constants/global.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (extension des poches du sac `BAG_*_COUNT` et suppression de `BAG_POWERUP_COUNT`, ajout des options `OPTIONS_TEXT_SPEED_INSTANT`, `OPTIONS_BAR_SPEED_*`, `OPTIONS_UNITS_*`, ajout des constantes `SEASON_*`, et `OBJECT_EVENTS_COUNT` fixé à `64`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header central définissant les constantes fondamentales du moteur et des sauvegardes : identifiants de version et de langue, tailles d'équipes, capacités des structures `SaveBlock1`/`SaveBlock2` (objets, sac, bases secrètes, rematches), longueurs maximales des chaînes de texte, options du menu, directions, connexions de cartes et saisons.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement via `include/global.h` et par les scripts/données qui ont besoin des constantes de base.
- **Structures & état global :** Aucune structure ni variable ; uniquement des macros `#define`.
- **Constantes clés :**
  - **Versions & langues** (`include/constants/global.h:8-30`) : `GAME_VERSION` (`VERSION_EMERALD`) et `GAME_LANGUAGE` (`LANGUAGE_ENGLISH`).
  - **Équipes** (`include/constants/global.h:33-41`) : `PARTY_SIZE` (`6`), `FRONTIER_PARTY_SIZE` (`3`), `FRONTIER_DOUBLES_PARTY_SIZE` (`4`), `FRONTIER_MULTI_PARTY_SIZE` (`2`).
  - **Capacités SaveBlock** (`include/constants/global.h:44-72`) :
    - `OBJECT_EVENTS_COUNT` fixé à `64` (le chemin GBA `16` a été supprimé dans le fork).
    - `SECRET_BASES_COUNT` réduit à `10` sous `VER_64BIT` (contre `20` en 32 bits) pour contenir la taille de `SaveBlock1`.
    - Poches du sac étendues dans le fork : `BAG_ITEMS_COUNT` (`80`), `BAG_POKEBALLS_COUNT` (`30`), `BAG_BERRIES_COUNT` (`60`), `BAG_MEDICINE_COUNT` (`50`), `BAG_BATTLEITEMS_COUNT` (`60`), `BAG_KEYITEMS_COUNT` (`30`), `BAG_TMHM_COUNT` (`64`).
  - **Options** (`include/constants/global.h:129-149`) : ajout dans le fork de `OPTIONS_TEXT_SPEED_INSTANT` (`3`), `OPTIONS_BAR_SPEED_*` (`0..2`) et `OPTIONS_UNITS_IMPERIAL`/`OPTIONS_UNITS_METRIC` (`0`/`1`).
  - **Saisons** (`include/constants/global.h:170-173`) : `SEASON_SPRING` (`0`) à `SEASON_WINTER` (`3`), ajoutées par le fork.
- **Interactions avec le reste du dépôt :** Utilisé dans tout le moteur (`SaveBlock1`, `SaveBlock2`, `item.c`, `options_menu.c`, `overworld.c`, `pokemon.c`, etc.).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
