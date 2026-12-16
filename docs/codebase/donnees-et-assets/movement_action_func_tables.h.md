# `src/data/object_events/movement_action_func_tables.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/movement_action_func_tables.h`, `include/constants/event_object_movement.h`, `src/event_object_movement.c`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — les commits récents ajoutent `MOVEMENT_ACTION_ENTER_POKEBALL`/`EXIT_POKEBALL` et les fonctions du follower Poké Ball. Le reste provient du moteur `pret` et couvre les actions de mouvement scriptées des objets.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient les déclarations anticipées, les tableaux d’étapes de chaque `MOVEMENT_ACTION_*` et la table centrale `gMovementActionFuncs`. Cette table convertit l’ID de mouvement stocké dans un `ObjectEvent` en une suite de callbacks qui déplacent, tournent, sautent, animent ou cachent le sprite associé.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ObjectEventExecHeldMovementAction` et `ObjectEventExecSingleMovementAction` indexent `gMovementActionFuncs[objectEvent->movementActionId][sprite->sActionFuncId]` dans `src/event_object_movement.c:5626-5634`.
- **Structures & état global :** chaque action est une liste `u8 (*const [])(struct ObjectEvent *, struct Sprite *)`; `sActionFuncId` contient l’étape courante. Après succès, les exécutants mettent `heldMovementFinished` ou réinitialisent l’action à `MOVEMENT_ACTION_NONE`.
- **Fonctions clés :** `gMovementActionFuncs` répartit 160 actions de mouvement sur leurs tableaux d’étapes. Les tableaux utilisent les fonctions définies dans `src/event_object_movement.c`, notamment face/walk/jump/delay/Acro/fly/exit/enter Poké Ball.
- **Interactions avec le reste du dépôt :** les constantes viennent de `include/constants/event_object_movement.h`; les scripts appelants viennent de `script_movement.c`, des scripts d’objets et des scènes champ; les callbacks modifient `ObjectEvent` et `Sprite` dans `src/event_object_movement.c`.
- Une vérification automatique montre que les 160 actions exécutables sont présentes dans `gMovementActionFuncs`; les seules constantes sans dispatch sont les sentinelles `MOVEMENT_ACTION_STEP_END` et `MOVEMENT_ACTION_NONE`.

```mermaid
flowchart TD
    Script[Script mouvement] --> Id[movementActionId]
    Id --> Dispatch[gMovementActionFuncs[action]]
    Dispatch --> Step0[Callback étape 0]
    Step0 --> Next[sActionFuncId++]
    Next --> Finish[heldMovementFinished / NONE]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/object_events/movement_action_func_tables.h:431-617`, symbole `gMovementActionFuncs`: le tableau est dimensionné implicitement par son plus grand index et ne possède aucune constante `_COUNT` ni `_Static_assert` vérifiant qu’une action scriptée possède toujours un pointeur. Une corruption ou une nouvelle constante ajoutée dans `event_object_movement.h` sans entrée peut produire un pointeur NULL lors de l’appel à `gMovementActionFuncs[action][step]` (`src/event_object_movement.c:5626-5632`).

## 5. Oublis & parties incomplètes
- Faible — `src/data/object_events/movement_action_func_tables.h:1-120`: les prototypes répètent parfois deux fois les fonctions identiques (premières lignes `MovementAction_FaceDown_Step0`, `MovementAction_FaceDown_Step0`) et plusieurs ajouts sont proches des sentinelles; ce fichier doit rester synchronisé avec les handlers C après chaque nouvel ID.

## 6. Code bizarre / à revoir
- Faible — `src/data/object_events/movement_action_func_tables.h:431-617`, symbole `gMovementActionFuncs`: la table est sparse et indexée par des valeurs hexadécimales jusqu’à `0x9F`, générant un grand tableau implicite alors que seules 160 entrées sont réellement utilisées. Les sentinelles `0xFE/0xFF` ne sont volontairement pas dispatchées.
- Faible — `src/data/object_events/movement_action_func_tables.h:1513-1541`, symboles `gMovementActionFuncs_ExitPokeball`, `gMovementActionFuncs_EnterPokeball`: les animations follower sont une extension récente du fork et dépendent de plusieurs handlers ajoutés dans `src/event_object_movement.c`; toute incohérence future devra être vérifiée à deux niveaux.
