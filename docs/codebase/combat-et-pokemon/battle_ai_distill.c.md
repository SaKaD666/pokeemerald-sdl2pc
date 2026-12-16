# `battle_ai_distill.c` + `battle_ai_distill.h`

## 1. Carte d'identité
- **Fichiers :** `include/battle_ai_distill.h`, `src/battle_ai_distill.c`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui (nouveau code du port Battle AI distillé ajouté par le commit `0e0116f50179ccfdcea4582a433307d56263d2e2`)
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Ce pair fournit la couche d'observation du moteur IA « student » Pokefish: structures de données publiques dans `include/battle_ai_distill.h`, suivi séparé des révélations, estimation de statistiques canoniques et construction d'une observation normale du combat dans `src/battle_ai_distill.c`. L'observation est destinée à être consommée par `src/battle_ai_distill_student.c`, sans lire directement les informations cachées de l'adversaire sauf lorsque les flags du battle AI les autorisent.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AiDistill_BuildObservation()` devrait être appelé par une recherche/decision student au moment du choix IA. `sReveal` est initialement un stockage EWRAM vide et doit suivre les révélations via `AiDistill_ResetReveals()` puis les fonctions `AiDistill_NoteReveal*`.
- **Structures & état global :** `struct AiDistillObs` agrège quatre battlers, la partie, la météo, le terrain, les statuts de side et les quatre moves courants. `struct AiDistillMonObs` décrit les données visibles/croyances d'un Pokémon. `sReveal[2][6]` conserve espèces, HP, moves, objet, effet tenu et capacités révélés séparément pour les deux côtés.
- **Fonctions clés :** `AiDistill_BuildObservation()` appelle `AiDistill_FillMonObs()` pour chaque battler actif puis calcule l'ordre de vitesse. `AiDistill_FillMonObs()` applique les permissions own/omniscience/party, les révélations, les capacités uniques, et les informations de partie. `AiDistill_EstimateCanonicalStat()` construit les statistiques cachées par espèces, niveau et spreads canoniques. Les fonctions `AiDistill_NoteReveal*` mettent à jour `sReveal`.
- **Interactions avec le reste du dépôt :** Produit `AiDistillObs` consommé par `src/battle_ai_distill_student.c` lorsqu'il est appelé. Dépend de `gBattleMons`, `gPlayerParty`/`gEnemyParty`, `gBattleResources`, `gBattlerPartyIndexes`, `gBattleMoves`, `gSpeciesInfo`, `gSideStatuses` et des tables de constantes battle.

```mermaid
flowchart LR
  A[Battle state gBattleMons/gParties] --> B[AiDistill_BuildObservation]
  C[AI flags] --> B
  D[Révélations sReveal] --> B
  B --> E[AiDistillObs]
  E --> F[Distill student search]
```

## 4. Défauts, bugs & risques techniques
- **Inactivité du système student dans le moteur battle courant :** aucune référence à `AiDistill_ChooseMoveIndex`, `AiDistill_ShouldSwitch`, `AiDistill_MostSuitableMonToSwitchInto`, `AiDistill_ShouldUseItem` ou `AI_FLAG_DISTILL_STUDENT` n'est trouvée hors de leurs définitions dans `src/battle_ai_distill.c`/`src/battle_ai_distill_student.c`/`include/battle_ai_distill.h`. Les fonctions ne sont donc pas branchées depuis `src/battle_ai_main.c` ou les contrôleurs battle identifiés. Preuves: `src/battle_ai_distill.c:53-60`, `src/battle_ai_distill_student.c:3753-3876`, `include/constants/battle_ai.h:48`.
- **Suivi des révélations non raccordé :** `AiDistill_ResetReveals()` et `AiDistill_NoteReveal*()` n'ont aucun appelant hors du fichier et ne reçoivent donc pas les événements de switch, move, ability ou item du moteur battle. Preuves: `src/battle_ai_distill.c:88-175`; aucune occurrence externe vérifiée par `git grep`.
- **Type-effectiveness calculée puis écrasée à 1.0 :** `AiDistill_BuildObservation()` construit les dégâts via `CalculateBaseDamage()`, puis affecte explicitement `m->effectiveness[targetCount] = UQ_4_12(1.0)` pour les moves offensifs et status (`src/battle_ai_distill.c:546-565`). Cette valeur peut être incohérente avec la multiplicité réelle consommée par le student.

## 5. Oublis & parties incomplètes
- Les hooks de révélation pour moves, capacités et objets sont présents mais aucun caller battle ne les invoque (`src/battle_ai_distill.c:116-175`).
- `AiDistill_IsStudentBattler()` lit `AI_THINKING_STRUCT->aiFlags` avec une macro propre, mais aucune sélection active ne redirige les décisions battle vers les fonctions student (`src/battle_ai_distill.c:53-60`).
- Les champs `volSaltCure`, `volSemiInvulnerable`, `volAquaRing` existent dans `struct AiDistillMonObs` mais ne sont pas remplis dans `AiDistill_FillMonObs()` (`include/battle_ai_distill.h:61-70`, `src/battle_ai_distill.c:283-487`).
- Les champs `m->effectiveness` sont renseignés mais à une valeur neutre même pour des résistances/faiblesses réelles (`src/battle_ai_distill.c:546-565`).

## 6. Code bizarre / à revoir
- Le pair compatibilité démontre plusieurs définitions locales historiques (`AI_FLAG_*`, `GetBattlerAbility`, `CalculateBaseDamage`) tandis que le moteur possède déjà ses propres APIs; ces macros masquent les différences et rendent la portée blindée plus difficile à auditer (`src/battle_ai_distill.c:29-51`).
- `AiDistill_FillMonObs()` mélange permissions de connaissance, inférence de party, révélations locales et lecture directe de l'état pour les battlers alliés; il faut distinguer clairement état joueur/IA et état caché adverse pour éviter une omniscience accidentelle (`src/battle_ai_distill.c:283-487`).
