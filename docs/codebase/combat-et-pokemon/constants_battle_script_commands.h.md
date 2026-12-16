# `include/constants/battle_script_commands.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_script_commands.h`, `include/battle_script_commands.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — ajout amont récent d’un enum `BattleScriptOpcode` pour les 249 opcodes (commit 2026); le reste contient les offsets/constantes bytecode hérités de pret.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header donne les identifiants des opcodes du bytecode de combat, ainsi que les positions `BattleScripting`, les entrées `gBattleCommunication`, les sélecteurs de battler, les opérateurs de comparaison et les sous-valeurs utilisées par les commandes battle.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts battle stockent un octet opcode puis `battle_util.c`/`battle_script_commands.c` lisent `gBattleScriptingCommandsTable[opcode]`. Les définitions ajoutent aussi les offsets des structures et les valeurs d’arguments des commandes.
- **Structures & état global :** le header référence `gBattleScripting`, `gBattleCommunication`, mais ne les définit pas. Les macros `s...` adressent des offsets matériels historiquement fixes dans `struct BattleScripting`.
- **Fonctions clés :** aucune fonction de fiche; l’interface principale est `enum BattleScriptOpcode`, dont les valeurs remplacent les anciens numéros hexadécimaux dans la table de dispatch.
- **Interactions avec le reste du dépôt :** `src/battle_script_commands.c` possède exactement 249 entrées correspondant aux 249 membres de l’enum; les scripts `data/battle_scripts_1.s` et `data/battle_scripts_2.s` compilent les macros/opcodes; `battle_util.c` lit les tables battle scripts.

```mermaid
flowchart LR
  A[Battle script bytecode] --> B[Opcode octet]
  B --> C[gBattleScriptingCommandsTable]
  C --> D[Cmd_* handler]
  E[enum BattleScriptOpcode] --> B
  E --> C
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte: une comparaison automatisée des 249 noms confirme que tous les membres de l’enum ont une entrée exacte dans `gBattleScriptingCommandsTable`, sans membre absent ou extra.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_script_commands.h:4-255` — aucun membre sentinelle `NUM_BATTLE_SCRIPT_OPCODES` n’est fourni après `B_SCR_OP_TRAINERSLIDEOUT`; les tailles doivent être recalculées par l’ordre de l’enum/table.
- Rien d’autre à signaler: le dispatch contrôlé est exhaustif pour les 249 opcodes actuels.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_script_commands.h:257-281` — les accès `sPAINSPLIT_HP...sSPECIAL_TRAINER_BATTLE_TYPE` sont des offsets numériques hexadécimaux codés à la main dans `gBattleScripting`; ils dépendent de la layout exacte de `struct BattleScripting` et sont donc fragiles à toute ajout/reordonnancement sans mise à jour du commentaire/offset.
- Faible — `include/constants/battle_script_commands.h:4-255` — l’enum remplace les valeurs hexadécimales historiques, améliorant la lisibilité mais toute insertion au milieu décale tout le bytecode sérialisé/script déjà écrit; les ajouts doivent rester à la fin pour préserver l’ordre historique.
