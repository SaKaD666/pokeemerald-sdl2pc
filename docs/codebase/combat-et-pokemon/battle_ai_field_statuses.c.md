# `battle_ai_field_statuses.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_ai_field_statuses.c`, `include/battle_ai_field_statuses.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout complet fork pour les évaluations modernes de météo, terrain et états de champ.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Évalue si les conditions météo/terrain sont positives, neutres, négatives ou bloquées pour un battler, puis transforme l’usage de Sunny Day/Rain Dance/Sandstorm/Hail en score IA. Il fournit les checkers appelés par `battle_ai_main.c` pour la partie météo du score moderne.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AI_ScoreMoveModern` appelle `CalcWeatherScore` pour les coups sans puissance. `CalcWeatherScore` détecte les effets météo du move, vérifie la météo déjà active et interroge `WeatherChecker` sur l’attaquant. Les checker publics peuvent aussi être appelés directement par des modules IA modernes.
- **Structures & état global :** lit `gBattleMons`, `gBattleMoves`, `gBattleWeather`; consulte les capacités, types, moves, HP et terrain via helpers locaux. `aiData` est un paramètre reçu mais n’est pas utilisé dans `CalcWeatherScore`.
- **Fonctions clés :** `BenefitsFromSun/Rain/Sandstorm/HailOrSnow` évaluent les avantages individuels; `WeatherChecker` sélectionne la météo et compare le résultat demandé; `TerrainChecker` évalue les quatre terrains modernes; `FieldStatusChecker` route terrain ou Trick Room; `CalcWeatherScore` calcule +4/-4/+0/-5 selon le contexte.
- **Interactions avec le reste du dépôt :** appelé directement par [battle_ai_main.c](battle_ai_main.c); dépend de `gBattleMons`/`gBattleMoves`, des capacités et constants battle. Les helpers de battler doivent être cohérents avec `battle_ai_util.c`.

```mermaid
flowchart TD
  Score[AI_ScoreMoveModern] --> Weather[CalcWeatherScore]
  Weather --> MoveEffect[gBattleMoves[move].effect]
  Weather --> Active[gBattleWeather]
  Weather --> Checker[WeatherChecker]
  Checker --> Benefits[BenefitsFromSun/Rain/Sandstorm/Hail]
  Benefits --> Mons[gBattleMons / moves / abilities]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_ai_field_statuses.c:12-43,52-60,63-142` : tous les helpers indexent `gBattleMons[battler]` sans borne sur `battler`. Un appel externe hors `gBattlersCount` peut lire hors tableau.
- Moyenne — `src/battle_ai_field_statuses.c:12-43` : les parcours movelist ne bornent pas `move` avant `gBattleMoves[move]`, donc un slot corrompu peut dépasser la table de moves.
- Faible — `src/battle_ai_field_statuses.c:209-233` : `aiData` est reçu mais jamais utilisé; cette API donne une fausse impression qu’elle tient compte de l’état IA étendu alors qu’elle ne lit que le global météo.
- Faible — `src/battle_ai_field_statuses.c:209-225` : les valeurs de météo temporaire sont utilisées pour reconnaître l’effet demandé, puis comparées à `gBattleWeather`, qui peut contenir les flags permanents/temporaires combinés. Une condition déjà active peut donc être détectée selon les masks, mais la fonction ne distingue pas proprement toutes les variantes.

## 5. Oublis & parties incomplètes
- Aucun appel actif à `TerrainChecker` ou `FieldStatusChecker` hors déclarations; seuls `WeatherChecker` et `CalcWeatherScore` sont actuellement reliés à `battle_ai_main.c`.
- `aiData` est une paramètre incomplet du point de vue implémentation: aucune lecture ni mise à jour.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_ai_field_statuses.c:63-142` : sept règles de capacité sont dupliquées dans quatre fonctions, avec des listes modernes arbitraires (Protoshynthesis, Quark Drive, etc.) sans table centralisée ni constante de soutien.
- Faible — `src/battle_ai_field_statuses.c:194-207` : `FieldStatusChecker` ne représente que Trick Room et terrain; les autres bits `FIELD_STATUS_*` tombent silencieusement dans le résultat neutral.
- Faible — `src/battle_ai_field_statuses.c:209-233` : la signature utilise `battlerDef` sans lecture, le paramètre est donc résiduel dans cette implémentation.
