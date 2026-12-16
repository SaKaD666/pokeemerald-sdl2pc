# `easy_chat.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/easy_chat.h` (header de constantes)
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Non — le fichier fournit les catégories, les 1008+ constantes de mots et les macros de packing héritées du dépôt pret; aucune modification SDL2 propre n'est visible dans les trois derniers commits ciblés.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier définit le catalogue symbolique des mots Easy Chat utilisés par les profils, combats, courrier, interviews, musique bardique, tendances Dewford et autres interfaces. Il encode chaque mot sur 16 bits sous forme `(groupe << EC_MASK_BITS) | index` et fournit les sentinelles, limites et macros de décodage.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros sont résolues à la compilation lorsqu'elles sont utilisées par les données Easy Chat, scripts, menus, TV, concours, courrier et Hall of Fame. `EC_GROUP(word)`/`EC_INDEX(word)` sont utilisés par `src/easy_chat.c` pour valider les mots avant indexation.
- **Structures & état global :** aucun état runtime; les constantes décrivent `EASY_CHAT_TYPE_*`, les personnes du système, 22 groupes Easy Chat, les mots individuels, les phrases Berry Master, les groupes alphabétiques, les limites de mots et les masques 16 bits.
- **Fonctions clés :**
  - `EC_WORD(group,index)`, `EC_GROUP(word)`, `EC_INDEX(word)` : pack/unpack du groupe et de l’index dans 16 bits.
  - `EC_POKEMON(mon)`, `EC_POKEMON_NATIONAL(mon)` : construction des mots espèces en groupe Johto ou national.
  - `EC_MOVE(move)` / `EC_MOVE2(move)` : construction des mots MOVE_1/MOVE_2.
  - `EC_EMPTY_WORD` : sentinelle `0xFFFF` pour un emplacement non rempli.
- **Interactions avec le reste du dépôt :** consommé massivement par `src/easy_chat.c`, `src/data/easy_chat/easy_chat_groups.h`, TV, courrier, `mauville_old_man.c`, `dewford_trend.c`, `bard_music.c`, `union_room.c` et les scripts/contenus. Les définitions Pokémon, espèces et mouvements proviennent des headers de constantes associés.

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture intégrale et vérification des 22 groupes, du packing 16 bits et des chemins de validation dans `src/easy_chat.c:5211-5255`.
- Vérification automatisée des macros nominales `EC_WORD_*` présentes dans ce fichier : aucun doublon `(groupe,index)` parmi les 1008 macros de forme symbolique vérifiées.

## 5. Oublis & parties incomplètes
- Rien à signaler. Toutes les sections visibles couvrent les groupes déclarés 0–21; `EC_EMPTY_WORD`, les masques, les limites alphabétiques et les spécialités Berry sont définis.

## 6. Code bizarre / à revoir
- **Faible — `include/constants/easy_chat.h:1108-1117` — comment/schéma de packing :** le commentaire explique que changer `EC_MASK_BITS` décale les mots déjà sauvegardés et peut casser les sauvegardes existantes. C'est une contrainte documentaire importante, mais volontairement liée au format 16 bits historique et non à un défaut de l'implémentation actuelle.
