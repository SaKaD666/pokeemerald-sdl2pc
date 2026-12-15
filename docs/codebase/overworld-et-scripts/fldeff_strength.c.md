# `fldeff_strength.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_strength.c`, aucun header propre; API déclarée dans `include/fldeff.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout d'une branche explicite `TASK_NONE` lors de la création de la tâche Field Move (`src/fldeff_strength.c:36-44`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce module prépare et execute l'utilisation du mouvement Champ Force. Il vérifie qu'un rocher poussable est devant le joueur, installe le callback du menu, écrit le surnom du Pokémon dans `gStringVar1`, lance le script `EventScript_UseStrength` et rend ensuite la main au script pour activer le drapeau Force.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `SetUpFieldMove_Strength()` est appelé par le menu/QoL Field Moves et vérifie `OBJ_EVENT_GFX_PUSHABLE_BOULDER`. Il prépare `gPostMenuFieldCallback = FieldCallback_Strength`. Le callback lance `EventScript_UseStrength`, dont `dofieldeffect FLDEFF_USE_STRENGTH` appelle `FldEff_UseStrength()`.
- **Structures & état global :** utilise `gFieldCallback2`, `gPostMenuFieldCallback`, `gFieldEffectArguments`, `gPlayerParty`, `gStringVar1`, `gTasks` et la liste active des effets. Aucun état local EWRAM/IWRAM n'est déclaré.
- **Fonctions clés :** `SetUpFieldMove_Strength()` détecte le rocher; `FieldCallback_Strength()` conserve le Pokémon sélectionné et lance le script; `FldEff_UseStrength()` crée la tâche commune des mouvements de terrain et copie le surnom; `StartStrengthFieldEffect()` retire l'effet actif et réactive le contexte script.
- **Interactions avec le reste du dépôt :** dépend de `src/fldeff_rocksmash.c:49-61` pour `CreateFieldMoveTask()`/`RestoreFieldControlsAfterFailedMove()`, de `src/field_effect.c` pour `dofieldeffect/waitfieldeffect`, de `src/party_menu.c` pour la sélection Pokémon et de `data/scripts/field_move_scripts.inc:139-145` pour le script Force.

```mermaid
flowchart LR
    Menu[SetUpFieldMove_Strength] --> Callback[FieldCallback_Strength]
    Callback --> Script[EventScript_UseStrength]
    Script --> Effect[FldEff_UseStrength]
    Effect --> MoveTask[CreateFieldMoveTask]
    MoveTask --> Start[StartStrengthFieldEffect]
    Start --> ScriptEnable[ScriptContext_Enable]
```

## 4. Défauts, bugs & risques techniques

- Faible — `src/fldeff_strength.c:36-44` : si `CreateFieldMoveTask()` retourne `TASK_NONE`, `FldEff_UseStrength()` retire `FLDEFF_USE_STRENGTH` mais ne appelle pas `RestoreFieldControlsAfterFailedMove()`. Les autres mouvements audités rétablissent explicitement les contrôles dans ce chemin, donc l'échec peut laisser le terrain gelé jusqu'à une autre routine de dégel.

## 5. Oublis & parties incomplètes

Rien à signaler. Le chemin nominal passe bien la main au script via `ScriptContext_Enable()`; le seul cas incomplet est l'échec de création de tâche documenté ci-dessus.

## 6. Code bizarre / à revoir

Rien à signaler. Le module est volontairement mince et délègue l'état réel à la tâche commune et au script.
