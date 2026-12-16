# `include/constants/battle_move_effects.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_move_effects.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — le fork reprend l’espace historique de pret, avec la normalisation `EFFECT_SOLAR_BEAM` (anciennement `EFFECT_SOLARBEAM`) et la sentinelle `NUM_BATTLE_MOVE_EFFECTS=214` ajoutée ultérieurement.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les identifiants numériques attribués à l’effet logique de chaque attaque. Ces identifiants sélectionnent un script de combat, des branches IA et des statistiques Battle TV via `gBattleMoves[].effect`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** macros compile-time lues lors du chargement des tables d’attaques, puis utilisées à chaque résolution d’une action de combat, dans les scripts IA et dans les agrégations TV.
- **Structures & état global :** aucune structure ou stockage n’est déclaré ici. `NUM_BATTLE_MOVE_EFFECTS` vaut 214 et couvre les valeurs continues 0–213; les nombres sont des IDs explicites, pas des ordres de chaîne calculés.
- **Fonctions clés :** aucune fonction. Les constantes alimentent notamment `.effect` dans [`src/data/battle_moves.h`](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_moves.h), puis `gBattleScriptsForMoveEffects[]` dans [`src/battle_util.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_util.c:285) et [`src/battle_script_commands.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_script_commands.c:4486).
- **Interactions avec le reste du dépôt :** inclus directement par `battle_main.c`, `battle_util.c`, `battle_tv.c`, `pokemon.c`, les modules IA et plusieurs tables de données. Les macros doivent rester alignées avec `gBattleScriptsForMoveEffects[]`, `sPoints_MoveEffect[]` et les `.effect` de `gBattleMoves`.

```mermaid
flowchart LR
  A[include/constants/battle_move_effects.h] --> B[src/data/battle_moves.h]
  B --> C[gBattleMoves[].effect]
  C --> D[gBattleScriptsForMoveEffects[]]
  C --> E[IA / battle_util]
  C --> F[Battle TV]
```

## 4. Défauts, bugs & risques techniques
- Faible — `include/constants/battle_move_effects.h:5-213,219` — les 214 valeurs sont historiques, continues et affectées manuellement. Une insertion dans l’espace 0–213 décale tous les effets suivants; les seules défenses sont des contrôles de type de données, sans garde compile-time reliant les tables dérivées à `NUM_BATTLE_MOVE_EFFECTS`.
- Faible — `include/constants/battle_move_effects.h:96,110,131,163` — les familles `EFFECT_UNUSED_*` restent dans l’espace actif de l’enum. Elles peuvent être utilisées accidentellement comme valeurs de dispatch tant qu’une entrée de table correspondante existe implicitement.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_move_effects.h:21-22,96,110,141,163` — plusieurs constantes sont marquées `unused` ou portent des noms de réserves historiques (`EFFECT_UNUSED_*`). Elles n’ont pas de chemin actif vérifié dans les tables examinées et conservent des trous nominaux de compatibility de prét.
- Rien à signaler pour les autres réserves documentées: les commentaires explicites et `NUM_BATTLE_MOVE_EFFECTS` sont cohérents avec les valeurs 0–213.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_move_effects.h:5-213` — les noms nouveaux-gen sont mélangés avec des noms/slots historiques Gen II–III (`EFFECT_UNUSED_60`, `EFFECT_UNUSED_83`, commentaires `thaw`, `incomplete fake out`) sans enum par génération ou couche de compatibilité explicite.
- Faible — `include/constants/battle_move_effects.h:219` — `NUM_BATTLE_MOVE_EFFECTS` est une sentinelle après le dernier ID, donc une insertion de constante avant la sentinelle exige une mise à jour globale même si les valeurs sont numérotées au niveau compile.
