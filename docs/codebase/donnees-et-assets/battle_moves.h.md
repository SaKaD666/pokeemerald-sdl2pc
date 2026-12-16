# `src/data/battle_moves.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_moves.h`, `include/constants/moves.h`, `include/pokemon.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — étendu à `MOVES_COUNT = 848` par le commit `f5a0d3625`; ajoute aussi les catégories Physical/Special (`0fd827f98`) pour un total de 848 entrées constantes.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier définit la table centrale `gBattleMoves[MOVES_COUNT]` utilisée pour lire l’effet, la puissance, le type, la précision, les PP, l’effet secondaire, la cible, la priorité, les flags et la catégorie de chaque attaque. Cette table est lue pendant les scripts de combat, les décisions IA, l’affichage, les échanges, les objets et les calculs de dégâts.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** constante compilée globale; ses entrées sont indexées par les IDs définis dans `include/constants/moves.h:3-854`.
- **Structures & état global :** `struct BattleMove` est défini dans `include/pokemon.h:334-345` avec 10 champs. `gBattleMoves` est déclaré externe dans `include/pokemon.h:387` et dimensionné dans ce fichier avec `MOVES_COUNT`.
- **Fonctions clés :** aucune fonction locale. Les consommateurs utilisent directement les champs via `gBattleMoves[move]`, notamment les scripts de combat, le calcul physique/spécial, l’IA, Battle TV, les messages et les écrans Pokémon.
- **Interactions avec le reste du dépôt :** liens majeurs avec `src/battle_script_commands.c`, `src/battle_util.c`, `src/pokemon.c`, `src/battle_ai_main.c`, `src/battle_ai_distill.c`, `src/battle_tv.c`, `src/data/contest_moves.h`, les noms et descriptions dans `src/data/text/`.

```mermaid
flowchart LR
    IDs[include/constants/moves.h] --> Table[src/data/battle_moves.h]
    Table --> Battle[Scripts/handlers combat]
    Table --> Damage[Calcul damages/catégories]
    Table --> AI[Décisions IA]
    Table --> UI[Descriptions/messages/UI]
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/data/battle_moves.h:4617-11026`, symbole `gBattleMoves`: la plage ajoutée au fork contient 492 entrées modernes, dont l’ensemble vérifié reprend `.effect = EFFECT_HIT` et `.flags = 0`. Parmi elles, des attaques à effet réel sont silencieusement réduites à des coups simples: `MOVE_DRACO_METEOR:5644-5655` ne porte aucun effet de baisse de Spéciale, `MOVE_CLOSE_COMBAT:4812-4823` aucune baisse des défenses, `MOVE_VICTORY_DANCE:9947-9958` aucune hausse des stats, `MOVE_SHED_TAIL:10480-10491` aucun remplacement ni garde, `MOVE_ROOST:4617-4628` aucun soin/type volant temporaire. Il n’existe pas de gate ni de fallback spécifique pour ces effets dans les données.
- Critique — `include/constants/moves.h:854`, symbole `MOVES_COUNT`: les 848 IDs sont présents mais plusieurs nouveaux moves ont des valeurs de données internes manifestement incomplètes, si bien que l’allocation globale peut être valide sans que le moteur implémente les effets nominalement attendus.

## 5. Oublis & parties incomplètes
- Faible — `src/data/battle_moves.h:4617-11026`: 131 entrées modernes ajoutées sont catégorisées `CATEGORY_STATUS` mais utilisent toutes `EFFECT_HIT`; les effets de statut attendus ne sont pas représentés dans `BattleMove.effect`, par exemple `MOVE_VICTORY_DANCE`.
- Faible — `src/data/battle_moves.h:4617-11026`: les flags gameplay (`FLAG_MAKES_CONTACT`, `FLAG_PROTECT_AFFECTED`, `FLAG_SNATCH_AFFECTED`, etc.) sont à zéro pour l’ensemble des attaques modernes; les interactions contact, Protection, Snatch, Miroir, items et immunités peuvent être perdues.

## 6. Code bizarre / à revoir
- Faible — `src/data/battle_moves.h:4617-11026`: toute la zone moderne présente un style uniforme compact mais sans commentaires distinguant les mouvements vérifiés des placeholders; une table de 492 entrées est ainsi publiée comme complète alors que chaque entrée reprend principalement `EFFECT_HIT`/`flags = 0`.
- Faible — `src/data/battle_moves.h:4812-4823` puis 9947-9958: des attaques avec puissance ou effets spécifiques connus sont toutes transportées avec les mêmes valeurs génériques `.effect = EFFECT_HIT`, `.secondaryEffectChance = 0`, `.priority = 0`, ce qui masque les comportements manquants.
