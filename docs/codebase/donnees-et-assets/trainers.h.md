# `trainers.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/trainers.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Non — aucune différence avec `origin/main` n'a été trouvée.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier contient la base de données centrale des entraîneurs: classe, musique d'approche, portrait, nom, objets portés, type de combat, scripts IA et équipe Pokémon. Il alimente les combats, les affrontements scripts, les rematches Pokénav et les partenaires du Battle Frontier.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus via `src/data.c`/les données centrales du jeu et exposé comme `gTrainers[]` dans `include/data.h:137`. Les entrées sont indexées par les constantes `TRAINER_*` provenant de `include/constants/opponents.h` et utilisées au déclenchement d'un combat.
- **Structures & état global :** `const struct Trainer gTrainers[]` possède 855 entrées désignées, exactement `TRAINERS_COUNT`. `struct Trainer` dans `include/data.h:80-...` relie classe, musique/genre, portrait, nom, objets, doubles, IA, taille d'équipe et union vers quatre représentations de parties.
- **Fonctions clés :** Les macros `NO_ITEM_DEFAULT_MOVES`, `NO_ITEM_CUSTOM_MOVES`, `ITEM_DEFAULT_MOVES` et `ITEM_CUSTOM_MOVES` dans `include/data.h:67-70` synchronisent `partyFlags`, `partySize` et le pointeur d'équipe. Le moteur lit ensuite `gTrainers[opponent].party` selon ces flags.
- **Interactions avec le reste du dépôt :** Consommé par `battle_main.c`, `battle_controller_opponent.c`, `battle_ai_script_commands.c`, `trainer_see.c`, `pokenav_match_call_list.c`, `frontier_util.c` et de nombreux scripts. Les équipes référencées sont définies dans les fichiers de parties séparés inclus par les tables de données.

```mermaid
flowchart LR
    A[TRAINER_* ID] --> B[gTrainers[ID]]
    B --> C[Classe / portrait / nom]
    B --> D[Musique / IA]
    B --> E[partyFlags / partySize]
    E --> F[Union équipe Pokémon]
    F --> G[Initialisation combat]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après vérification du contexte: les 855 entrées désignées sont uniques et leur nombre correspond exactement à `TRAINERS_COUNT=855` dans `include/constants/opponents.h:864`. Les entrées `TRAINER_NONE` et les placeholders Brendan/May sont présentes comme données réservées historiques.

## 5. Oublis & parties incomplètes
Rien à signaler. Les constantes de réserve Grunt unused et Brendan/May placeholders sont explicitement conservées comme entrées historiques; elles ne sont pas présentées comme parties actives.

## 6. Code bizarre / à revoir
Rien à signaler dans la structure globale. La quantité de macros répétées reflète les quatre variantes de parties (objets et/ou movesets personnalisés) et maintient la cohérence via les macros centralisées de `include/data.h:67-70`.