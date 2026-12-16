# `ai_distill_model.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/ai_distill_model.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui (nouveau modèle généré hors ligne ajouté avec le port IA distillée)
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Table statique du modèle de valeur Pokefish. Elle fournit 16 poids Q8 pour les features de recherche et une table de valeur pour les effets de move. `battle_ai_distill_student.c` calcule le score d'une action par produit scalaire et ajoute la valeur de l'effect du move courant.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le header est inclus dans `src/battle_ai_distill_student.c:44`. `NdScore()` parcourt les 16 poids à chaque évaluation de cellule. `NdEffectValue()` indexe `gAiDistillEffectValue` avec `mv->effect` après vérification `effect < 281`.
- **Structures & état global :** Aucun état mutable. Définit `AI_DISTILL_NUM_FEATURES=16`, `gAiDistillWeights[16]` et `AI_DISTILL_EFFECT_COUNT=281` avec `gAiDistillEffectValue[281]`.
- **Fonctions clés :** `gAiDistillWeights` pondère les features my/their coverage, alive diff, KO, damage, retaliation, speed, sweep, setup, status, heal, move-effect, orientation, field and switch cost. `gAiDistillEffectValue` attribue une valeur apparemment entraînée à chaque identifiant de `BattleMoveEffects`.
- **Interactions avec le reste du dépôt :** Consommé uniquement par `NdScore()` et `NdEffectValue()` dans `src/battle_ai_distill_student.c`. Les deux indices sont issus du tableur enum battle move effect dans `include/constants/battle_move_effects.h`.

```mermaid
flowchart LR
  A[NdComputeCellFeatures] --> B[sFeatures[16]]
  B --> C[NdScore]
  D[gAiDistillWeights[16]] --> C
  C --> E[Cell payoff]
  F[mv.effect] --> G[NdEffectValue]
  G --> H[gAiDistillEffectValue]
  H --> E
```

## 4. Défauts, bugs & risques techniques
- **Désalignement majeur des identifiants d'effets:** le modèle numérote l'entrée `[0]` comme `EFFECT_PLACEHOLDER`, tandis que le vrai enum commence à `EFFECT_HIT=0` (`src/data/ai_distill_model.h:32-35`, `include/constants/battle_move_effects.h:5-8`). Toutes les premières valeurs sont donc décalées d'un indice; par exemple l'effet réel `EFFECT_STAT_CHANGE=2` prendrait la valeur commentée `EFFECT_AUTOTOMIZE` de l'autre enum dans les premiers cas.
- **Enum réel trop petit:** le dépôt expose seulement `NUM_BATTLE_MOVE_EFFECTS=214` (`include/constants/battle_move_effects.h:213`). La table du modèle contient 281 entrées (`src/data/ai_distill_model.h:31-32`) dont les indices 214–280 sont hors enum réel et ne devraient jamais être atteints via les moves natifs actuels.
- **Import moderne incompatible:** les commentaires du modèle couvrent des effets modernes au-delà de l'enum natif, avec des IDs synthétiques; aucune construction de validation ne confirme que l'index 281 correspond à l'ordre réel des effets du dépôt.
- **Table en `s8` peut-être trop étroite pour les effets futurs:** les valeurs restent bornées à 55/0, mais elles sont des données apprises sans reproductibilité ni generator; une modification générée hors ligne peut être silencieusement divergente sans mise à jour du versionnement.

## 5. Oublis & parties incomplètes
- Aucune routine de génération, fichier source d'entraînement ou checksum n'accompagne les poids de 317 lignes. Le commentaire « Generated offline » ne fournit ni provenance ni moyen de vérifier que les valeurs correspondent au model version 2.
- Aucun garde compile ne vérifie que les 281 IDs sont encore alignés avec `NUM_BATTLE_MOVE_EFFECTS` ou que les 16 features sont exactement les indices écrits dans `NdComputeCellFeatures`.
- Le header ne documente pas explicitement le mapping réel index→`BattleMoveEffects`; les commentaires sont faux ou ambigus après le décalage trouvé.

## 6. Code bizarre / à revoir
- Les commentaires du tableau mélangent deux systèmes d'énumérations: une nomenclature moderne commençant par `EFFECT_PLACEHOLDER` et l'enum historique de pokeemerald commençant par `EFFECT_HIT=0` (`src/data/ai_distill_model.h:32-35`, `include/constants/battle_move_effects.h:5-8`).
- La table contient beaucoup de zéros et des IDs modernes absents de l'enum natif (`src/data/ai_distill_model.h:231-280`), donnant l'apparence de couverture complète alors que 67 entrées sont hors portée du code actuel.
