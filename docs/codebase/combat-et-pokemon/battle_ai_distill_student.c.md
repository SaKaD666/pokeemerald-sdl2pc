# `battle_ai_distill_student.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_ai_distill_student.c`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui (nouveau moteur « student » ajouté par le commit `7d281be18ef72f9529c142ed22229877abe2eb0e`)
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Implémentation complète du moteur IA distillé Pokefish. Elle génère des priors de beliefs, évalue les couvertures 1v1, construit une matrice simultanée move/switch, résout une stratégie par regret matching, puis expose des fonctions de choix move/switch/item. Elle dépend fortement de l'observation construite dans `battle_ai_distill.c` et des définitions factices de `battle_ai_distill_compat.h`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AiDistill_SearchBegin()` initialise `sSearch`, construit l'observation et Particle 0, puis `AiDistill_SearchTick()` traite les phases bench, particles, forcing, solveur et duel en tranches budgétaires. `AiDistill_DecideTurn()` appelle ensuite `AiDistill_SearchBest()` avant de mettre à jour les structures de décision engine.
- **Structures & état global :** `NdSearchState sSearch` est stocké en EWRAM; il contient la partie observable, les bench candidates, les actions, jusqu'à quatre particles adverses, les payoffs, les regrets et les statistiques. `sFeatures[16]` est un cache global EWRAM pour le score du modèle; `sTotalLeakChecks/Failures` compte les tests de fuite.
- **Fonctions clés :** `NdLoadRuleset()` résout les règles generation, `NdTypeEffectivenessPct()`/`NdFastMoveDamage()` évaluent les dégâts, `NdBuildBeliefParticle()` infère les moves/stats/role, `NdComputeCellFeatures()` calcule les features, `NdScore()` applique le modèle s16, `NdStepRegretMatching()` résout la matrice, `AiDistill_SearchTick()` est l'API resumable, `AiDistill_DecideTurn()` mappe les actions vers le battle AI engine.
- **Interactions avec le reste du dépôt :** Consomme `AiDistillObs` et les fonctions de `battle_ai_distill.h/c`, utilise `battle.h`, `gAiLogicData`, `gBattleMons`, `gBattleMoves`, parties et timers, puis écrit les structures de compatibilité locales `gAiBattleData`/`gAiThinkingStruct`. Aucun appelant actif externe n'a été trouvé pour les entry points public `AiDistill_ChooseMoveIndex`, `ShouldSwitch`, `MostSuitableMonToSwitchInto` ou `ShouldUseItem`.

```mermaid
flowchart TD
  A[AiDistill_DecideTurn] --> B[AiDistill_SearchBegin]
  B --> C[Observation + belief particles]
  C --> D[Actions moves/switch]
  D --> E[AiDistill_SearchTick]
  E --> F[Bench/particles/forcing/matrix/endgame]
  F --> G[AiDistill_SearchBest]
  G --> H[Move/target/switch result]
  H --> I[gAiLogicData / gBattleStruct]
```

## 4. Défauts, bugs & risques techniques
- **Aucun branchement actif depuis le moteur battle:** `AiDistill_ChooseMoveIndex()`, `AiDistill_ShouldSwitch()`, `AiDistill_MostSuitableMonToSwitchInto()` et `AiDistill_ShouldUseItem()` ne sont appelés nulle part hors du fichier/l'en-tête (`src/battle_ai_distill_student.c:3753-3876`). Le système reste donc sans effet sur les décisions réelles même si le code compile.
- **Décision score déconnectée des globals battle réels:** `AiDistill_DecideTurn()` écrit dans `gAiBattleData`/`gAiThinkingStruct`, mais le header compat les redirige vers des structures locales statiques et `SET_SCORE()` est un no-op (`include/battle_ai_distill_compat.h:38-39,48-63`; `src/battle_ai_distill_student.c:3640-3750`). Les scores retournés ne sont pas les scores BattleAI du moteur.
- **Switch candidate omet la dernière entrée de partie:** `GetAILastPartyIndex()` est redéfini à `PARTY_SIZE - 1` dans le compat, et les boucles utilisent `i < lastId` (`include/battle_ai_distill_compat.h:40`; `src/battle_ai_distill_student.c:3818-3869`). Avec PARTY_SIZE=6, cela visite typiquement les slots 0 à 4 et peut jamais examiner le slot 5.
- **Détournement RNG du student dans le test leak:** `AiDistill_RunLeakCheck()` sauvegarde/restaure `gRngValue`, mais `AiDistill_DecideTurn()` appelle `RandomUniform()` lors des égalités; un test explicite pourrait dépendre d'un choix tie non restauré car seule une partie du résultat est observée (`src/battle_ai_distill_student.c:3500-3623,3688-3748`).
- **Mutation/restoration partielle des battlers:** `NdDamageUnderBelief()` sauvegarde et restaure `gBattleMons[foe]`, trois champs gAiLogicData et gRngValue, mais `AI_CalcDamage()` peut lire ou modifier d'autres états battle; aucun snapshot complet n'est effectué (`src/battle_ai_distill_student.c:628-804`). La description « zero hidden fields or RNG leak » peut donc être plus forte que la restauration effective.
- **Borne 32-bit potentielle:** plusieurs produits intermediates utilisent `u32`/`s32` dans les branches `NdFastMoveDamage`, coverage and matrix, sans clamps systématiques avant multiplication (`src/battle_ai_distill_student.c:346-360,2235-2310`).

## 5. Oublis & parties incomplètes
- `AiDistill_ShouldUseItem()` est un stub qui retourne toujours FALSE (`src/battle_ai_distill_student.c:3873-3876`).
- `EFFECT_SPIT_UP` et `EFFECT_SWALLOW` possèdent des conditions artificielles `0 == 0`, donc les stratégies ne vérifient pas réellement les ressources/timers correspondants (`src/battle_ai_distill_student.c:1282-1284`).
- `GetMoveAdditionalEffectById()` renvoie toujours NULL via le compat (`include/battle_ai_distill_compat.h:463-461`) même si les fonctions student tentent d'en lire les effets supplémentaires. Plusieurs branches tactiques deviennent alors inactives.
- Les fonctions de reveal ne sont pas appelées avant les recherches; `AiDistill_SearchBegin()` construit l'observation mais aucun hook battle externe ne remplit les révélations clean (`src/battle_ai_distill_student.c:3265-3306`, `src/battle_ai_distill.c:88-175`).
- `AiDistill_RunLeakCheck()` retourne TRUE immédiatement si le foe est absent ou omniscient, donc il ne teste pas ces cas en profondeur (`src/battle_ai_distill_student.c:3497-3505`).

## 6. Code bizarre / à revoir
- Le fichier est très long (3877 lignes) et mélange 6 phases, beliefs, model features, règles, scenarios tactiques, matrix game, switching, testing et entry points engine, sans séparation plus fine.
- Les constantes de hardware prétendent être calibrées sur ARM7TDMI, mais `NdReadHwCycles()` lit les timers TM2/TM3 sans garantir que les timers sont démarrés/configurés dans tous les chemins native/host (`src/battle_ai_distill_student.c:210-220`).
- Nombreuses valeurs magiques de scoring (`-140`, `-75`, `25`, `45`, `100`, `-120`, etc.) dans les tactiques; elles sont difficiles à calibrer ou à expliquer hors du fork (`src/battle_ai_distill_student.c:1260-1500,1946-2235`).
- Le compat bridge duplique des APIs modernes avec des constantes factices; le student utilise donc simultanément le vrai engine et des substituts locaux, ce qui rend les décisions et les tests difficiles à interpréter (`src/battle_ai_distill_student.c:27-40`, `include/battle_ai_distill_compat.h:1-521`).
