# `battle_ai_switch_items.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_ai_switch_items.c`, `include/battle_ai_switch_items.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Modifié (le mécanisme principal est historique `pret`; le fork conserve les adaptations 32/64 bits, battlers modernes et types/capacités ajoutés)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Décide les switches et objets de l’IA adverse/partner. `AI_TrySwitchOrUseItem` est appelé depuis les contrôleurs opposant et partner pour remplacer l’action normale par un switch, l’usage d’un objet trainer ou une attaque.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** appelé par `battle_controller_opponent.c:1555` et `battle_controller_player_partner.c:1506` lors de `CONTROLLER_CHOOSEACTION`. Il sélectionne switch via `B_ACTION_SWITCH`, item via `B_ACTION_USE_ITEM`, ou move via `B_ACTION_USE_MOVE` dans `B_COMM_TO_ENGINE`.
- **Structures & état global :** lit `gActiveBattler`, parties joueur/ennemi, `gBattleMons`, statuts, weather/status, dernières attaques, flags équipe, `gBattleStruct` (`AI_monToSwitchIntoId`, `monToSwitchIntoId`, `AI_itemType`, `AI_itemFlags`, `chosenItem`), historique trainer/items et tables de types.
- **Fonctions clés :** `ShouldSwitch` centralise les interdictions puis les règles Perish Song/Wonder Guard/absorbtion/Natural Cure/super efficacité; `GetMostSuitableMonToSwitchInto` sélectionne un remplaçant offensivement; `ShouldUseItem` classe les objets et décide potion/cure/X item/Guard Spec; `AI_TrySwitchOrUseItem` émet la commande finale.
- **Interactions avec le reste du dépôt :** appelé depuis les contrôleurs player partner/opponent, dépend de `battle_controllers.h`, `battle_anim.h`, `battle_main.h`, `pokemon.c`, `random.c`, `item.h`, historiques battle et tables de type.

```mermaid
flowchart TD
  Controller[Controller CHOOSEACTION] --> Try[AI_TrySwitchOrUseItem]
  Try -->|trainer| Switch[ShouldSwitch]
  Switch --> Perish/Abilities/Absorb/Cure/Types
  Switch -->|switch| EmitSwitch[B_ACTION_SWITCH]
  Try -->|non switch| Item[ShouldUseItem]
  Item --> TrainerItems[trainerItems]
  Item -->|item| EmitItem[B_ACTION_USE_ITEM]
  Try -->|fallback| EmitMove[B_ACTION_USE_MOVE]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/battle_ai_switch_items.c:632-720` : branche en double choisit `opposingBattler = Random() & BIT_FLANK` puis corrige un absent. Le commentaire indique qu’elle ne considère qu’un côté joueur; c’est une logique consciente mais biaisée.
- Moyenne — `src/battle_ai_switch_items.c:632-639,708-747` : `bestDmg` est `u8` sans `BUGFIX`, tandis que le gain d’efficacité peut dépasser 255 selon multiplicateurs; les valeurs peuvent être tronquées. Le bloc `BUGFIX` corrige seulement le choix de compilation, pas l’appel par défaut.
- Moyenne — `src/battle_ai_switch_items.c:741-746` : la boucle de choix compare `bestDmg < typeDmg` et choisit donc le multiplicateur offensivement reçu le plus élevé, comme l’avertissement du commentaire le confirme: elle préfère probablement le type qui reçoit le plus de dégâts.
- Moyenne — `src/battle_ai_switch_items.c:808-944` : `item - ITEM_POTION` est utilisé comme index de `gItemEffectTable` sans vérifier que `item >= ITEM_POTION` ni que `item - ITEM_POTION <` nombre d’entrées. Un item malformé ou hors plage peut produire un index négatif/overflow.
- Faible — `src/battle_ai_switch_items.c:528-602` : si aucune entrée valide n’est trouvée dans la boucle fallback, `monToSwitchId` peut être `lastId` (une position hors partie), puis est écrit comme choix switch.

## 5. Oublis & parties incomplètes
- Aucun stub dans les fonctions principales.
- `AI_X_SPDEF` et `AI_X_EVASION` sont déclarés mais commentés unused dans `include/battle_ai_switch_items.h:20-21,26-27`.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_ai_switch_items.c:629-789` : `GetMostSuitableMonToSwitchInto` combine deux algorithmes, type effectiveness puis calcul direct de dégâts, tout en réinitialisant plusieurs globals battle après le premier passage.
- Moyenne — `src/battle_ai_switch_items.c:808-944` : logique d’objet mélange classification, seuil HP, statuts, isFirstTurn, side timers, consommation de l’historique et émission controller dans une seule fonction.
- Faible — `src/battle_ai_switch_items.c:429-523` : beaucoup de règles probabilistes utilisent `Random() % n`/bits de façon implicite sans centraliser les poids; difficulté à expliquer la politique effective.
