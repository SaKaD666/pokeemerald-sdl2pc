# `battle_factory.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_factory.c`, `include/battle_factory.h`, `include/constants/battle_factory.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — les fonctions sont conservées du code `pret`, sans modification fonctionnelle récente identifiable parmi les commits vérifiés. Le header/API est partagé avec les écrans Factory et les routines IA de combat.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module gère le Battle Factory: initialisation et sauvegarde du défi, génération des Pokémon à louer, construction des équipes du joueur et de l'adversaire, inspection du style de combat adverse, réglage des objets tenus, IV fixes, scripts IA et niveau des dresseurs du Factory/Slateport Tent.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les macros dans `asm/macros/battle_frontier/battle_factory.inc` passent une valeur à `VAR_0x8004`, puis appellent `special CallBattleFactoryFunction` déclaré dans `data/specials.inc:258`. `CallBattleFactoryFunction` dispatch vers `sBattleFactoryFunctions`.
- **Structures & état global :** `gSaveBlock2Ptr->frontier.rentalMons` contient les locations du joueur puis celles de l'adversaire, avec IDs, IV, personnalité et capacité. `gFrontierTempParty` porte temporairement les IDs des trois adversaires. `sPerformedRentalSwap` bloque la mise à jour du compteur de locations jusqu'à un swap confirmé.
- **Fonctions clés :** `GenerateInitialRentalMons` produit le draft initial; `GenerateOpponentMons` sélectionne adversaires sans doublon d'espèce ni d'objet; `SetPlayerAndOpponentParties` instancie les Pokémon; `GetOpponentBattleStyle` et `GetOpponentMostCommonMonType` analysent les équipes adverses pour les scripts/mapes; `GetFactoryMonFixedIV` augmente les IV avec les challenges; `FillFactoryBrainParty` construit la Brain.
- **Interactions avec le reste du dépôt :** `battle_factory_screen.c` ouvre les écrans de sélection/swap; `battle_ai_script_commands.c` lit `GetAiScriptsInBattleFactory`; `battle_tower.c` réutilise `SetMonMoveAvoidReturn`; `pokemon_summary_screen.c` détecte le Factory via `InBattleFactory`; les données viennent de `battle_frontier_mons.h`, `battle_frontier_trainers.h` et des constants Factory.

```mermaid
flowchart TD
  Script[Script Battle Factory] -->|gSpecialVar_0x8004| Dispatch[CallBattleFactoryFunction]
  Dispatch --> Generate[Generate / rental mons]
  Generate --> Save[(SaveBlock2 rentalMons)]
  Save --> Parties[SetPlayerAndOpponentParties]
  Parties --> Battle[Battle setup / AI]
  Dispatch --> Style[GetOpponentBattleStyle / Type]
```

## 4. Défauts, bugs & risques techniques
- **Haute — lecture hors tableau des IV**: `GetFactoryMonFixedIV` protège `challengeNum` avec `> ARRAY_COUNT(sFixedIVTable)` lorsque `BUGFIX` est désactivé, alors que les indices valides sont 0–7 dans `src/battle_factory.c:739-752`. Pour `challengeNum == 8`, le code indexe `sFixedIVTable[8]` hors tableau; avec `BUGFIX`, la borne est correcte (`>=`).
- **Moyenne — dispatch script sans borne**: `CallBattleFactoryFunction` utilise directement `gSpecialVar_0x8004` comme index de `sBattleFactoryFunctions` dans `src/battle_factory.c:193-195`; les fonctions déclarées couvrent 0–16 dans `include/constants/battle_factory.h:13-28`, mais aucune garde n'empêche un ID supérieur.
- **Moyenne — champs Factory sans default**: `GetBattleFactoryData` et `SetBattleFactoryData` ont des switch sur `gSpecialVar_0x8005` sans branche par défaut dans `src/battle_factory.c:217-270`; une clé inconnue laisse silencieusement le résultat ou la sauvegarde inchangés.
- **Moyenne — style sentinel hors domaine**: `GetOpponentBattleStyle` retourne `FACTORY_NUM_STYLES` (8) lorsque plus de deux styles qualifient l'équipe dans `src/battle_factory.c:650-705`, alors que les styles valides sont 1–7 et `NONE` vaut 0.

## 5. Oublis & parties incomplètes
- `BATTLE_FACTORY_FUNC_NULL` et `BATTLE_FACTORY_FUNC_NULL2` sont des handlers explicitement vides dans `src/battle_factory.c:278-287`.
- `GetFactoryMonFixedIV` dépend du mode `BUGFIX` pour corriger l'exception de la ronde 9 et des locations élevées de ronde 8; ce chemin est précisément commenté dans `src/battle_factory.c:734-752`.
- Plusieurs commentaires décrivent une erreur historique entre challenge Factory et challenge Tower dans `src/battle_factory.c:734-738`.

## 6. Code bizarre / à revoir
- Les plages de locations sont dupliquées pour Level 50/Open Level dans `sInitialRentalMonRanges`; tout décalage des IDs Frontier doit rester synchronisé avec les constantes 372–881 dans `src/battle_factory.c:163-190`.
- `GetFactoryMonId` contient une assignation inutile `challenge = challengeNum` puis la ramène à 7 dès que ce n'est pas déjà 7 dans `src/battle_factory.c:829-850`.
- Les trois espaces numériques `FACTORY_STYLE_*`, `BATTLE_FACTORY_FUNC_*` et `FACTORY_DATA_*` sont proches mais indépendants dans `include/constants/battle_factory.h:4-32`.
