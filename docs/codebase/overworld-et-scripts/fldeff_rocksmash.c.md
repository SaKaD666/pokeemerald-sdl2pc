# `fldeff_rocksmash.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_rocksmash.c`, aucun header propre; API déclarée dans `include/fldeff.h` et utilisée par les autres `fldeff_*`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout de la détection fiable des échecs de création de tâche via `TASK_NONE`, ajout de `RestoreFieldControlsAfterFailedMove()` et conversion des pointeurs de fonction stockés dans les tâches (`src/fldeff_rocksmash.c:49-61,108-112`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce fichier est la base commune des mouvements de terrain: il vérifie un objet devant le joueur, crée la tâche d'animation du Pokémon, affiche temporairement l'animation du monstre sélectionné, puis exécute la fonction native propre au mouvement. Il contient aussi la chaîne spécifique de Rock Smash et les primitives réutilisées par Coupe, Force, Creuser, Téléport, Flash, Sweet Scent et autres.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `SetUpFieldMove_RockSmash()` est appelé depuis le menu Field Move ou par QoL; il vérifie le puzzle Braille puis l'objet rocher. `FieldCallback_RockSmash()` lance `EventScript_UseRockSmash`, qui appelle `dofieldeffect FLDEFF_USE_ROCK_SMASH`. `FldEff_UseRockSmash()` crée la tâche commune et lui affecte `FieldMove_RockSmash` comme fonction finale.
- **Structures & état global :** utilise `gPlayerFacingPosition`, `gPlayerAvatar`, `gObjectEvents`, `gTasks`, `gFieldEffectArguments`, `gSpecialVar_LastTalked` et les listes d'effets actifs. La fonction finale du mouvement est conservée directement dans `gTasks[taskId].ptr.funcPtr`, évitant les anciens data[8]/[9].
- **Fonctions clés :** `CheckObjectGraphicsInFrontOfPlayer()` vérifie la position/elevation/graphicsId et renseigne `gSpecialVar_LastTalked`; `CreateFieldMoveTask()` crée la machine d'animation commune; `Task_DoFieldMove_Init/ShowMonAfterPose/WaitForMon/RunFunc` immobilisent le joueur, exécutent la pose, attendent l'effet visuel puis lancent la fonction native; `RestoreFieldControlsAfterFailedMove()` dégèle objets et contrôles.
- **Interactions avec le reste du dépôt :** appelé par `src/fldeff_*.c`, `src/qol_field_moves.c` et les scripts; dépend de `src/field_effect.c`, `src/event_object_movement.c`, `src/event_object_lock.c`, `src/field_player_avatar.c`, `src/task.c`, `src/party_menu.c` et `src/script.c`.

```mermaid
flowchart LR
    Setup[SetUpFieldMove_*] --> ObjectCheck[CheckObjectGraphicsInFrontOfPlayer]
    ObjectCheck --> Script[FieldCallback / Script]
    Script --> Effect[FldEff_Use*]
    Effect --> Create[CreateFieldMoveTask]
    Create --> Init[Task_DoFieldMove_Init]
    Init --> Pose[Task_DoFieldMove_ShowMonAfterPose]
    Pose --> Wait[Task_DoFieldMove_WaitForMon]
    Wait --> Run[Task_DoFieldMove_RunFunc]
    Run --> Native[gTasks.ptr.funcPtr]
```

## 4. Défauts, bugs & risques techniques

- Moyenne — `src/fldeff_rocksmash.c:49-57` : `CreateFieldMoveTask()` utilise `taskId == 0 && gTasks[0].isActive` pour distinguer `TASK_NONE` de l'allocation réelle à l'ID 0. Cette convention duplique un défaut du système `CreateTask` déjà marqué ailleurs et reste ambiguë si l'état de la tâche 0 change pendant l'appel.
- Faible — `src/fldeff_rocksmash.c:108-112` : `Task_DoFieldMove_RunFunc()` appelle `ptr.funcPtr()` sans vérifier que cette fonction a été affectée ni que `taskId` est toujours valide. Un appelant qui crée une tâche mais oublie d'installer son callback peut provoquer un appel via pointeur non initialisé.
- Faible — `src/fldeff_rocksmash.c:160-166` : `FldEff_UseRockSmash()` gère `TASK_NONE` en retirant l'effet et incrémentant la statistique, mais n'appelle pas `RestoreFieldControlsAfterFailedMove()`; le module central fournit pourtant cette routine aux autres effets.

## 5. Oublis & parties incomplètes

- `src/fldeff_rocksmash.c:49-61` : aucune vérification uniforme des appels à `CreateFieldMoveTask()` au niveau du gestionnaire central; chaque `FldEff_*` doit dupliquer le traitement `TASK_NONE`, et certains (Strength) ne restaurent pas les contrôles.

## 6. Code bizarre / à revoir

- Faible — `src/fldeff_rocksmash.c:31-47` : `CheckObjectGraphicsInFrontOfPlayer()` suppose que `GetObjectEventIdByPosition()` retourne un ID valide et déréférence immédiatement `gObjectEvents[objEventId]`; aucune validation de l'ID n'est faite avant d'accéder au graphicsId.
