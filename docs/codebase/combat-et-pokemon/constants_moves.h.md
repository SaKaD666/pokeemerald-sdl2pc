# `moves.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/moves.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — extension importante ajoutant les attaques modernes 355–847 et portant `MOVES_COUNT` de 355 à 848.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header est le catalogue central des identifiants numériques des attaques. Il définit `MOVE_NONE`, toutes les attaques des valeurs 1 à 847, `MOVES_COUNT=848` et la sentinelle `MOVE_UNAVAILABLE=0xFFFF`. Ces identifiants servent aux Pokémon, learnsets, CT/CS, scripts, combats, IA, affichage des noms et tables de données.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros sont des offsets de tables compilés directement dans les données et sauvegardées comme `u16` dans les emplacements de moves. Elles sont résolues par les tableaux `gBattleMoves`, `gMoveNames`, les learnsets et les scripts à chaque accès.
- **Structures & état global :** `MOVE_NONE=0` signifie aucune attaque; les IDs réels vont de 1 à 847; `MOVES_COUNT=848` est la première valeur hors table. `MOVE_UNAVAILABLE=0xFFFF` est un état de battle distinct de `MOVE_NONE`.
- **Fonctions clés :** aucune fonction n'est déclarée dans le header. Les consommateurs vérifient généralement `move == MOVE_NONE`, `move >= MOVES_COUNT` ou comparent `MOVE_UNAVAILABLE`; `gBattleMoves[move]` fournit les propriétés de combat et `gMoveNames[move]` fournit l'étiquette texte.
- **Interactions avec le reste du dépôt :** `src/data/battle_moves.h` et `src/data/text/move_names.h` possèdent chacune une entrée indexée pour les 848 moves; `include/data.h:140` expose `gMoveNames[MOVES_COUNT]`; `src/pokemon.c`, `src/battle_main.c`, `src/battle_util.c` et l'IA utilisent directement les IDs comme index.

```mermaid
flowchart LR
  MovesHeader[include/constants/moves.h] --> BattleTable[src/data/battle_moves.h]
  MovesHeader --> MoveNames[src/data/text/move_names.h]
  MovesHeader --> PokemonData[Learnsets / species]
  BattleTable --> BattleEngine[src/battle_main.c]
  BattleTable --> AI[IA de combat]
  MoveNames --> Menus[Menus / messages]
```

## 4. Défauts, bugs & risques techniques
- Faible — toute insertion d'une nouvelle attaque au milieu de la séquence décale tous les IDs suivants et toutes les données/sauvegardes qui les utilisent. Le catalogue est entièrement append-only mais ne contient aucune garde compile-time reliant `MOVES_COUNT` aux tailles de `gBattleMoves` et `gMoveNames`.
- Faible — `MOVE_UNAVAILABLE` vaut `0xFFFF`, donc les fonctions qui ne vérifient pas explicitement cette sentinelle avant l'indexation peuvent produire une valeur hors-table. Les consommateurs concernés utilisent en partie des bornes `move < MOVES_COUNT`, mais cette protection n'est pas centralisée dans une macro ou enum.

## 5. Oublis & parties incomplètes
- Dans les données modernes ajoutées au-delà de 354, plusieurs noms d'affichage sont tronqués à environ 12 caractères dans `src/data/text/move_names.h:358-850`, par exemple `Tera Starsto`, `Mighty Cleav` et `Malignant Ch`. Il faut les vérifier contre `MOVE_NAME_LENGTH` avant de considérer l'affichage complet.
- Plusieurs attaques modernes disposent d'une entrée `gBattleMoves[]` mais la portée réelle des champs `effect`, `category`, `target`, `priority` et `flags` reste à vérifier attaque par attaque; le header lui-même ne documente pas ces implémentations.

## 6. Code bizarre / à revoir
- Faible — les moves 355–847 sont des IDs numériques appendés après les 354 moves Emerald originaux, sans séparation de générations ni validation centrale des plages modernes.
- Faible — la convention historique mélange des moves officiels, des moves spéciaux de fork et des noms tronqués dans une seule suite numérique. Une insertion future peut donc casser silencieusement l'alignement avec les tables de battle, noms, learnsets et sauvegardes.
