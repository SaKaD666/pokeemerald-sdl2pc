# `battle_script_commands.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_script_commands.c`, `include/battle_script_commands.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout des commandes natives `callnative`/`jumpifterrain`, division physique/spéciale moderne, formules de dégâts modernes, correction parallaxe de 32/64 bits, neige/terrain et plusieurs scripts modernes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Interpréteur des commandes bytecode du moteur de combat. Chaque opcode de `gBattlescriptCurrInstr` est dépêché vers une fonction `Cmd_*` qui modifie les Pokémon, dégâts, accuracy, statuts, fenêtres, contrôleurs, scripts empilés, expérience, captures, objets et effets de terrain. C'est la couche de sémantique entre les fichiers de données `BattleScript_*` et l'état combat partagé dans `battle.h`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `BattleMainCB2`, `RunBattleScriptCommands` et les boucles battle exécutent `gBattleScriptingCommandsTable[gBattlescriptCurrInstr[0]]()` tant que `gBattleControllerExecFlags == 0`. Les scripts sont positionnés via `BattleScriptExecute`, les commandes `call`/`goto` utilisent la pile battle et les scripts peuvent attendre les contrôleurs graphiques.
- **Structures & état global :** état dans `gBattlescriptCurrInstr`, `gBattleScripting`, `gBattleMons`, `gBattleStruct`, `gProtectStructs`, `gSpecialStatuses`, `gStatuses3`, buffers texte et flags `gMoveResultFlags`/`gHitMarker`. Les opcodes lisent des bytes, halfwords, words ou pointeurs encodés via les macros `T1_READ_*`/DSIZE; la table couvre environ 250 ordinals historiques.
- **Fonctions clés :** `Cmd_attackcanceler`, `Cmd_accuracycheck`, `Cmd_critcalc`, `Cmd_damagecalc`/`AI_CalcDmg`, `Cmd_typecalc`, `Cmd_adjustnormaldamage` calculent l'action; `Cmd_datahpupdate` applique les HP et traces physical/special; `Cmd_jumpif*`, `Cmd_copyarray`, `Cmd_setbyte` fournissent branchements/état script; `Cmd_playanimation`, `Cmd_waitmessage`, `Cmd_healthbarupdate`, `Cmd_draw/lvlupbox` synchronisent les contrôleurs; `Cmd_callnative`/`Cmd_jumpifterrain` sont les ajouts modernes au bytecode.
- **Interactions avec le reste du dépôt :** produit les actions consommées par `battle_main.c`, `battle_controller_*`, `battle_util.c`, `battle_ai_script_commands.c`; lit les tables `gBattleMoves`, `gSpeciesInfo`, `gBattleScriptsForMoveEffects`, les objets/abilités et les scripts externes `BattleScript_*`.

```mermaid
flowchart TD
    Script[BattleScript bytecode] --> Cursor[gBattlescriptCurrInstr]
    Cursor --> Dispatch[gBattleScriptingCommandsTable[opcode]]
    Dispatch --> Cmd[Cmd_*]
    Cmd --> State[BattleMons / flags / buffers]
    Cmd --> Controller[Emit BtlController / wait]
    Cmd --> Branch[jump/call/return]
    Branch --> Cursor
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_script_commands.c:10350-10354` : `Cmd_callnative` lit un pointeur natif directement depuis le bytecode via `T1_READ_PTR` puis l'appelle sans registre explicite ni validation. Sur SDL2, les ROM/scripts malformés peuvent exécuter une adresse arbitraire/invalid pointer; sur PC 64 bits, `T1_READ_PTR` lit en 64 bits via `include/global.h:137` tandis que les scripts historiques utilisent potentiellement des layouts 32 bits.
- Moyenne — `src/battle_script_commands.c:10357-10363` : `Cmd_jumpifterrain` lit une valeur 32 bits puis un pointeur encodé depuis le script sans borne ni validation. Un opcode de terrain externe ou un script malformé peut charger un pointeur invalide dans `gBattlescriptCurrInstr`.
- Moyenne — `src/battle_script_commands.c:3498-3501` / `6231-6255` / `7213-7400` : plusieurs branches `BUGFIX` ont des chemins historiques désactivés qui peuvent dépasser des tableaux ou dupliquer des champs. Symbole exact: le bloc spécial exp/doubles dans `Cmd_getexp` et les branches de `Cmd_forcerandomswitch`; le build doit documenter clairement lequel des deux chemins est actif.
- Faible — `src/battle_script_commands.c:1286-1318` : les nouvelles formules appliquent `gBattleMoveDamage * gBattleScripting.dmgMultiplier` puis ajoutent un facteur critique non entier en `(damage*3)/2`. Cela peut accroître les risques de débordement `s32` avant réductions ultérieures pour des valeurs extrêmes modernes.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_script_commands.c:1662` : `Unused_ApplyRandomDmgMultiplier` est conservée avec `UNUSED` et ne possède aucun chemin actif identifié.
- Faible — `src/battle_script_commands.c:10346-10363` : les nouveaux opcodes 0xF9/0xFA sont ajoutés directement dans la table numérique mais ne sont pas déclarés dans `enum BattleScriptOpcode`/`include/constants/battle_script_commands.h`; ils restent hors du namespace de constantes typé.
- Faible — `src/battle_script_commands.c:7377-7400` : des variantes `#ifndef BUGFIX`/`#ifdef BUGFIX` conservent volontairement les anciens comportements pour certains switches forcés, sans test actif visible pour les deux variantes.

## 6. Code bizarre / à revoir
- Haute — `src/battle_script_commands.c:332-584` : la table des commandes est une longue table indexée par des valeurs numériques/ordinals historiques, dont les nouvelles entrées fork 0xF9/0xFA sont hors enum et peuvent devenir incohérentes si l'enum ou les macros assembly sont réordonnés.
- Faible — `asm/macros/battle_script.inc:1442-1447` : les macros `callnative` et `jumpifterrain` introduisent des pointeurs en quatre/8 octets selon `T1_READ_PTR`; les scripts ne disposent pas d'une représentation de pointeur indépendante de l'adresse native.
- Faible — `src/battle_script_commands.c:1-10364` : le fichier contient plus de dix mille lignes de commandes bytecode, avec formules, UI, lien, capture, expérience et effets mêlés dans une seule unité; l'audit doit vérifier chaque groupe par petite tranche plutôt qu'une lecture isolée.
