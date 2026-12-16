# `battle_ai_items.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_ai_items.c`, `include/battle_ai_items.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout complet fork pour décider séparément l’usage d’objet par l’IA.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Expose une règle simplifiée indiquant si un battler adverse peut/bénéficie d’utiliser un objet: soins sous 35% HP ou guérison d’un des principaux statuts lorsque l’historique du dresseur contient une potion/Full Restore/Full Heal.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `AI_ShouldUseItem(battler)` est appelée potentiellement par les modules IA modernes; aucune occurrence active de cet appel n’a été trouvée hors sa déclaration/définition. `AI_TrySwitchOrUseItem` dans `battle_ai_switch_items.c` pilote réellement les choix depuis les contrôleurs opposant/partner.
- **Structures & état global :** lit `gBattleMons[battler]`, `gBattleTypeFlags`, `gEnemyParty`, `gBattleResources->battleHistory->trainerItems`, puis retourne un booléen.
- **Fonctions clés :** `AI_ShouldHealMon` calcule le pourcentage HP et seuil 35; `AI_ShouldUseItem` vérifie vie, types de battle interdits, présence de Pokémon ennemis, inventaire trainer et statuts.
- **Interactions avec le reste du dépôt :** utilise `IsBattlerAlive` depuis `battle_ai_util.c`, les données trainer/items, mais n’est pas relié directement aux contrôleurs actifs identifiés. `battle_ai_switch_items.c` contient une logique d’items plus complète et est appelé réellement par les contrôleurs.

```mermaid
flowchart TD
  Call[Appel potentiel AI_ShouldUseItem] --> Alive[IsBattlerAlive]
  Alive --> Types[Exclusion link/recorded/frontier]
  Types --> Party[Scan gEnemyParty]
  Party --> Heal[AI_ShouldHealMon]
  Party --> Status[Check status1]
  Heal --> Items[trainerItems]
  Status --> Items
  Items --> Result[TRUE/FALSE]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_ai_items.c:21-62` : `AI_ShouldUseItem` n’a aucun appelant actif identifié. La logique peut donc être du code fork mort, sans influence sur les décisions actuelles des contrôleurs.
- Moyenne — `src/battle_ai_items.c:9-19,21-62` : `AI_ShouldHealMon` reçoit `battler` sans borne et `AI_ShouldUseItem` applique `IsBattlerAlive` puis lit à nouveau `gBattleMons[battler]` sans vérifier que les compteurs rendent l’entrée valide.
- Faible — `src/battle_ai_items.c:43-46,53-56` : `ARRAY_COUNT(trainerItems)` ne garantit pas que la mémoire pointeur `gBattleResources`/`battleHistory` est non nulle; les fonctions sont appelées sans garde d’existence, alors que plusieurs branches battle peuvent ne pas initialiser cet historique.

## 5. Oublis & parties incomplètes
- Aucun appel actif à `AI_ShouldUseItem` trouvé hors sa déclaration/définition.
- La logique ne sélectionne pas réellement un item ni le cible; elle ne retourne qu’un booléen d’autorisation.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_ai_items.c:21-62` : les objets sont codés en listes inline sans modèle extensible; une nouvelle potion/cure/status nécessite modifier la table conditionnelle.
- Faible — `src/battle_ai_items.c:38-56` : le seuil 35% et les statuts/objets sont tous codés dans une même fonction, donc `AI_ShouldHealMon` ne tient pas compte du montant exact du soin ni de l’inventaire disponible.
