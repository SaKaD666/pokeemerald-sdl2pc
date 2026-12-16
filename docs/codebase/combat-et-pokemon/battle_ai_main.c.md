# `battle_ai_main.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_ai_main.c`, `include/battle_ai_main.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout entièrement fork récent: implémentation moderne de score de coups, structures étendues `AiLogicData` et accès aux simulations/données IA.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit une sélection moderne simple des attaques adverses selon les dégâts estimés, le KO potentiel, les soins faibles en HP et le score météo. Il expose aussi `AiLogicData` comme état partagé aux modules utilitaires, aux outils distill/student et aux extensions IA du fork.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AI_ChooseBestMove(attacker, defender)` parcourt les quatre attaques du battler attaquant et retourne l’index du meilleur coup. Cette fonction est publique, mais aucun appel actif n’a été trouvé dans les sources `.c/.h` du dépôt. `AI_ScoreMoveModern` peut être appelée uniquement depuis cette fonction.
- **Structures & état global :** `gAiLogicData` est globalement alloué dans `battle_ai_util.c:13` comme `sAiLogicData`. `AiLogicData` contient capacités, objets, effets tenus, moves prévus, pourcentages HP, vitesses, switch, slot à changer, limitations de move et dégâts simulés 4×4×4. L’état réel de combat reste dans `gBattleMons`, `gSideStatuses`, `gBattlerPositions` et `gBattleMoves`.
- **Fonctions clés :** `AI_ScoreMoveModern` donne 100 points de base, pénalise `MOVE_NONE`, ajoute 30 si KO, jusqu’à 20 points proportionnels aux dégâts/HP, ou délègue météo/soins aux règles modernes. `AI_ChooseBestMove` ignore MOVE_NONE/PP nul et conserve le premier move en cas d’absence de meilleur résultat.
- **Interactions avec le reste du dépôt :** utilise `CalculateBaseDamage` dans `pokemon.c`, `CalcWeatherScore` dans `battle_ai_field_statuses.c`, `gAiLogicData` dans `battle_ai_util.c` et le tableau étendu dans `battle_ai_distill_student.c`. Aucun contrôleur actuel ne l’appelle directement: les contrôleurs IA continuent de passer par l’ancien moteur `BattleAI_ChooseMoveOrAction`.

```mermaid
flowchart LR
  Call[Appel potentiel AI_ChooseBestMove] --> Loop[4 slots moves]
  Loop --> Score[AI_ScoreMoveModern]
  Score --> Damage[CalculateBaseDamage]
  Score --> Weather[CalcWeatherScore]
  Score --> Result[Index meilleur slot]
  Distill[battle_ai_distill_student.c] --> Logic[gAiLogicData]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_ai_main.c:41-64` : `AI_ChooseBestMove` est isolée de l’ancien moteur IA du dépôt; aucune référence appelante n’a été trouvée. Elle ne remplace donc pas réellement les choix IA actifs et constitue actuellement du code fork inerte.
- Moyenne — `src/battle_ai_main.c:22,32` : `move` vient de `gBattleMons[battlerAtk].moves[i]` sans borne avant `gBattleMoves[move]`. Un move corrompu peut dépasser la table `gBattleMoves`.
- Moyenne — `src/battle_ai_main.c:22,41-48` : `battlerAtk` et `battlerDef` ne sont pas bornés avant indexation de `gBattleMons`, `gSideStatuses`/`gBattlerPositions` et des tableaux IA.
- Faible — `src/battle_ai_main.c:41-64` : si tous les coups sont MOVE_NONE ou PP nul, `bestMoveIdx` reste 0. La fonction retourne donc un index légitime numériquement mais potentiellement inutilisable comme choix réel.

## 5. Oublis & parties incomplètes
- `AI_ChooseBestMove` n’a aucun appelant actif identifié, malgré son ajout à `battle_ai_main.h:30`.
- Les nouveaux champs `shouldSwitch`, `mostSuitableMonId`, `moveLimitations` et `simulatedDmg` sont surtout utilisés par les modules distill/student ajoutés; ils ne sont pas initialisés par ce fichier lui-même.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_ai_main.c:12-38` : implémentation moderne minimaliste très différente de l’ancien moteur scripté `BattleAI_ChooseMoveOrAction`, avec règles codées en dur au lieu d’un score issu des scripts AI.
- Faible — `include/battle_ai_main.h:6-26` : structure `AiLogicData` agrège des données runtime, une décision switch et une grille 4×4×4 de dégâts; la propriété/initialisation des champs n’est pas documentée localement.
