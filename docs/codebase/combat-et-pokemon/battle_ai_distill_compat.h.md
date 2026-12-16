# `battle_ai_distill_compat.h`

## 1. Carte d'identité
- **Fichiers :** `include/battle_ai_distill_compat.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui (nouveau header ajouté par le commit `7d281be18ef72f9529c142ed22229877abe2eb0e` pour porter le student de distillation)
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Header de compatibilité exclusif au portage du student IA. Il traduit des symboles/API provenant vraisemblablement d'un autre fork dans les noms et structures présents dans pokeemerald-sdl2, tout en fournissant des valeurs factices ou neutres pour environnements/flags/effects absents. Il est inclus par `src/battle_ai_distill_student.c` pour compiler son moteur de recherche sans modifier directement les headers historiques.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus au préprocesseur par `src/battle_ai_distill_student.c:27`. Toutes les macros sont donc actives pendant la compilation de ce fichier uniquement, sauf effets de collision avec les headers inclus avant lui.
- **Structures & état global :** Définit les vues locales `CompatAiBattleData` et `CompatAiThinking`, auxquelles sont reliées `gAiBattleData` et `gAiThinkingStruct` via des pointeurs de tables statiques locales (`include/battle_ai_distill_compat.h:48-63`). Fournit aussi `CompatAbilityInfo`, `CompatPartyState`, `CompatTypeEff()` et `AI_CalcDamage()`.
- **Fonctions clés :** `CompatTypeEff()` reproduit une lecture locale de `gTypeEffectiveness`; `AI_CalcDamage()` encapsule `CalculateBaseDamage()` puis fixe l'effectiveness à 4096; les macros de move/terrain/hazard/item neutralisent les champs modernes absents. `GetConfig()` renvoie toujours 1.
- **Interactions avec le reste du dépôt :** Uniquement associé vérifié à `src/battle_ai_distill_student.c`. Dépend de `battle.h`, `pokemon.h`, `gBattleMons`, `gBattleMoves`, `gBattleStruct`, `gSideStatuses`, `gBattleResults`, `gDisableStructs`, `gTypeEffectiveness` et des constantes effect/held-effect locales.

```mermaid
flowchart LR
  A[student.c] --> B[battle_ai_distill_compat.h]
  B --> C[Macronames et globals compat]
  B --> D[CompatTypeEff / AI_CalcDamage]
  C --> E[Recherche student locale]
  D --> E
  E --> F[Décision student potentielle]
```

## 4. Défauts, bugs & risques techniques
- **Données de battle locales déconnectées du moteur réel :** `gAiBattleData` et `gAiThinkingStruct` sont remplacés par des structures statiques locales (`include/battle_ai_distill_compat.h:48-63`) au lieu des globals battle officiels. `SET_SCORE()` ne fait rien (`include/battle_ai_distill_compat.h:38-39`) et `chosenMoveIndex/chosenTarget/finalScore` ne sont donc pas le stockage utilisé par le reste du combat. Ces valeurs risquent d'être cohérentes uniquement à l'intérieur du student.
- **Ability rating factice :** `gAbilitiesInfo` est redéfini vers un tableau statique d'une seule capacité avec `aiRating=0` (`include/battle_ai_distill_compat.h:462-464`). Toute logique student qui lit les capacités autres que cette position ne correspond pas aux vrais talents du jeu.
- **Party state factice :** `GetBattlerPartyState()` renvoie toujours un objet statique avec `usedHeldItem=0` et `ateBerry=0` (`include/battle_ai_distill_compat.h:499-501`), occultant l'état réel de l'objet tenu et des baies.
- **Effectiveness neutralisée :** `AI_CalcDamage()` calcule les dégâts mais écrit `calc->typeEffectiveness = 4096` (`include/battle_ai_distill_compat.h:475-486`). `CompatTypeEff()` calcule correctement depuis `gTypeEffectiveness`, mais n'est pas utilisée par cette fonction. Le student peut donc surestimer/incorrectement sous-évaluer les immunités, résistances et faiblesses.
- **Fonctions décisionnelles neutralisées :** Plusieurs prédicats sont codés en constantes: `CanTargetBattler=TRUE`, `IsBattlerTrapped=FALSE`, `IsPartyMonOnFieldOrChosenToSwitch=FALSE`, `IsPartyMonPlannedToBeSwitchedInByPartner=FALSE`, `ShouldCureStatus=FALSE`, `MoveHasAdditionalEffect*=FALSE` (`include/battle_ai_distill_compat.h:91-100,449-461,499-519`). Cela rend une partie des branches student factice plutôt que représentative du battle engine.

## 5. Oublis & parties incomplètes
- **API partiellement absente:** plus de 100 effect IDs modernes sont inventés par plages numériques 4096–4185 (`include/battle_ai_distill_compat.h:96-280`) sans confirmation qu'ils correspondent aux enum réels de ce dépôt.
- **Enums held-effect fabriqués:** les held-effect 4352–4366 sont déclarés si absents (`include/battle_ai_distill_compat.h:344-390`) sans lien avec les identifiants de `constants/hold_effects.h` ni garantie de concordance numérique.
- **Move-effect fabriqués:** les `MOVE_EFFECT_*` 4608–4612 sont synthétiques (`include/battle_ai_distill_compat.h:406-418`).
- **Config entièrement neutre:** `GetConfig(x)` renvoie toujours 1 (`include/battle_ai_distill_compat.h:4`) alors que le student prétend que `Generation` est un vecteur de configuration.
- **Fonctions modernes absentes ou no-op:** `GetMoveNonVolatileStatus()=0`, `CanUseLastResort=FALSE`, `GetMoveWeatherType=0`, `GetMoveCriticalHitStage=0`, `IsSoundMove=FALSE`, `MoveHasAdditionalEffect*=FALSE` (`include/battle_ai_distill_compat.h:509-519`).

## 6. Code bizarre / à revoir
- Le header est un patchwork de compatibilité, de remplacements macros, de `#ifndef` sur des IDs synthétiques et de structures factices. Il masque les APIs modernes au lieu de les adapter directement aux structures battle existentes (`include/battle_ai_distill_compat.h:1-521`).
- Plusieurs appels sont volontairement neutralisés (`TRUE`, `FALSE`, `0`) avec des noms ressemblant à des fonctions réelles, ce qui peut rendre les tests student trompeurs: ils valident le bridge, pas nécessairement le comportement de combat.
- Les noms de champs `gMovesInfo`, `gAbilitiesInfo`, `MoveInfo` recouvrent des types du fork par macros plutôt que de réutiliser les types natifs de façon explicite (`include/battle_ai_distill_compat.h:67-82,449-464`).
