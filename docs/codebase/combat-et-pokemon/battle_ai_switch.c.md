# `battle_ai_switch.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_ai_switch.c`, `include/battle_ai_switch.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout complet fork d’un score moderne de switch basé sur HP, moves, types et capacités.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implante une décision moderne simplifiée de switch. Elle évalue chaque Pokémon de la partie selon HP restant, efficacité des moves, faiblesse aux types offensifs adverses et capacités; `AI_ShouldSwitch` décide ensuite si le meilleur remplaçant dépasse le seuil par rapport au mon actif.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AI_ShouldSwitch(battler)` parcourt les slots de partie et appelle `AI_GetSwitchinScore`; aucune occurrence appelante n’a été trouvée hors les déclarations/définitions. Le sous-système historique réellement appelé reste `battle_ai_switch_items.c::AI_TrySwitchOrUseItem`.
- **Structures & état global :** lit `gBattlerPositions`, `gPlayerParty`/`gEnemyParty`, `gBattleMons`, `gBattleMoves`, `gSpeciesInfo`, `gTypeEffectiveness`, `MAX_MON_MOVES`, `PARTY_SIZE` et capacités.
- **Fonctions clés :** `GetSwitchTypeEffectiveness` calcule une efficacité en base 40 via `gTypeEffectiveness`; `AI_GetSwitchinScore` combine santé, moves super efficaces/neutres/no-effect, résistance aux types adverses et capacités; `AI_ShouldSwitch` applique un seuil `25` après pénalité HP actuelle `-10` sous 25%.
- **Interactions avec le reste du dépôt :** dépend des helpers IA utilitaires, `pokemon.c`, `battle_main.h`, capacités/moves. Elle ne branche actuellement dans aucun contrôleur identifié.

```mermaid
flowchart TD
  Call[Appel potentiel AI_ShouldSwitch] --> Alive[IsBattlerAlive attacker/opponent]
  Alive --> Parties[PARTY_SIZE candidates]
  Parties --> Score[AI_GetSwitchinScore]
  Score --> HP[Health ratio]
  Score --> Moves[Move effectiveness]
  Score --> Weakness[Opposing STAB weakness]
  Score --> Ability[Intimidate/Regenerator]
  Score --> Threshold[bestScore >= currentScore + 25]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_ai_switch.c:95-117` : `AI_ShouldSwitch` n’a aucun appelant actif identifié dans les contrôleurs ou scripts; elle ne contrôle donc aucun switch réel actuel.
- Moyenne — `src/battle_ai_switch.c:34-44` : `battler` n’est pas borné avant `gBattlerPositions[battler]`; `partyId` n’est pas borné avant indexation de `gPlayerParty`/`gEnemyParty`; `opposingBattler` n’est pas borné avant `gBattleMons`.
- Moyenne — `src/battle_ai_switch.c:57-61` : `move` lu depuis la partie n’est pas borné avant `gBattleMoves[move]`; une donnée move invalide peut dépasser la table.
- Moyenne — `src/battle_ai_switch.c:11-31` : `GetSwitchTypeEffectiveness` parcourt `gTypeEffectiveness` avec incréments 3 sans borne propre sur i ni validation de la structure table; une table tronquée peut lire hors données.
- Faible — `src/battle_ai_switch.c:95-117` : calcule toujours `opposingBattler = battler ^ BIT_SIDE`, supposant exactement deux battlers/sides opposées et ignorant doubles où plusieurs adversaires peuvent exister.

## 5. Oublis & parties incomplètes
- Aucun appel actif à `AI_GetSwitchinScore` ou `AI_ShouldSwitch` hors elles-mêmes.
- Aucun champ `gAiLogicData` n’est utilisé dans ce module moderne malgré sa présence dans les structures IA voisines.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_ai_switch.c:34-91` : algorithme de score mélange santé, moves, types, STAB adverse et capacités dans des constantes magiques `20/15/10/-10/25` sans paramètres configurables.
- Faible — `src/battle_ai_switch.c:95-117` : fonction XOR `battler ^ BIT_SIDE` est correcte seulement pour les conventions de flanc actuelles, mais fragile dans les formats multi/two opponents.
