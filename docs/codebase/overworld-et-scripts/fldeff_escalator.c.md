# `fldeff_escalator.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_escalator.c`, aucun header propre; API utilisée depuis `include/field_effect.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — uniquement portage des masques de métatile vers `MAPGRID_IMPASSABLE`; aucune autre modification SDL2 structurelle identifiée (`src/fldeff_escalator.c:126-132`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce fichier anime les escaliers roulants du centre Pokémon en mettant progressivement à jour les métatiles des sept sections composant l'escalator. Il sert de sous-système visuel appelé pendant les warp d'entrée/sortie des escaliers dans `src/field_effect.c`.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `StartEscalatorWarp()` dans `src/field_effect.c` démarre les tâches de warp sortant; la tâche d'entrée `EscalatorWarpIn_Init` appelle `StartEscalator()`. Après chaque trajectoire de joueur, `EscalatorWarpIn_WaitForMovement()` attend `IsEscalatorMoving()` puis appelle `StopEscalator()`.
- **Structures & état global :** `sEscalatorAnim_TaskId` garde l'ID de la tâche d'animation dans EWRAM. La tâche utilise les champs `tPlayerX/Y`, `tState`, `tTransitionStage`, `tGoingUp` et `tDrawingEscalator`. Sept tableaux statiques décrivent les frames des métatiles 1F/2F.
- **Fonctions clés :** `CreateEscalatorTask()` initialise la tâche et lance immédiatement une frame; `Task_DrawEscalator()` parcourt les sept sections puis avance `tTransitionStage` après chaque cycle complet; `SetEscalatorMetatile()` transforme les métatiles en respectant la direction montée/descente et masque d'impassabilité; `IsEscalatorMoving()` informe la tâche warp lorsque l'animation est terminée.
- **Interactions avec le reste du dépôt :** dépend de `src/field_effect.c` pour les transitions warp in/out, `src/fieldmap.c`/`MapGrid*` pour modifier les métatiles, `src/field_player_avatar.c` pour les coordonnées du joueur, `src/field_camera.c` pour le redraw indirect et `src/task.c` pour la tâche. `src/field_screen_effect.c:548-552` déclenche le warp escaliers depuis les comportements métatile.

```mermaid
flowchart LR
    FieldEffect[field_effect.c] -->|StartEscalator| Create[CreateEscalatorTask]
    Create --> Task[Task_DrawEscalator]
    Task --> Set[SetEscalatorMetatile]
    Set --> MapGrid[fieldmap.c]
    Task --> Draw[DrawWholeMapView]
    FieldEffect -->|IsEscalatorMoving| Status[IsEscalatorMoving]
    Status --> FieldEffect
    FieldEffect -->|StopEscalator| Destroy[DestroyTask]
```

## 4. Défauts, bugs & risques techniques

- Faible — `src/fldeff_escalator.c:156-166` : `CreateEscalatorTask()` ne vérifie pas que `CreateTask()` a réussi ni ne traite `TASK_NONE`; elle transforme tout retour en une tâche valide et `StartEscalator()` stocke l'ID. Dans une saturation des 64 tâches, les appels suivants peuvent partager une valeur de tâche incorrecte. Toutefois `CreateTask` retourne 0 en cas d'échec ambigu, tandis que `tDrawingEscalator`/`tTransitionStage` peuvent masquer ce cas; vérifier dans le contexte de `Task` est nécessaire avant de qualifier ce défaut comme critique.
- Faible — `src/fldeff_escalator.c:179-184` : `IsEscalatorMoving()` accède directement à `gTasks[sEscalatorAnim_TaskId]` sans vérifier que `sEscalatorAnim_TaskId` correspond à une tâche active. Un appel après `StopEscalator()` ou avant `StartEscalator()` peut lire une tâche détruite/réutilisée.

## 5. Oublis & parties incomplètes

Rien à signaler. Les sept sections, les directions montante/descendante et les trois frames sont toutes implémentées.

## 6. Code bizarre / à revoir

- Faible — `src/fldeff_escalator.c:9` : `sEscalatorAnim_TaskId` est initialisé à `0` mais peut désigner une tâche réelle avant que l'escalator soit lancé; les fonctions publiques ne présentent pas de garde explicite sur cet état.
