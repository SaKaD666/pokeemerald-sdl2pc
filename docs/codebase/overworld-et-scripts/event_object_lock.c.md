# `event_object_lock.c`

## 1. Carte d'identité
- **Fichiers :** `src/event_object_lock.c`, `include/event_object_lock.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Inconnu — aucun changement fonctionnel ciblé n'apparaît dans les cinq dernières entrées d'historique examinées; le port conserve principalement le code de synchronisation prét.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module gère les verrous temporaires des Object Events autour des scripts. Il fige le joueur, un NPC sélectionné ou les dresseurs approchants jusqu'à la fin de leurs mouvements, puis remet l'avatar à l'état arrêté ou déverrouille tous les événements à la fin d'une séquence.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les commandes script `lock`, `lockall`, `faceplayer` et la séquence d'approche dresseur appellent ses fonctions, puis installent une tâche native via `SetupNativeScript`. Les menueffects et les sorties de menu appellent `ScriptUnfreezeObjectEvents`; l'Union Room appelle son unlock dédié.
- **Structures & état global :** manipule `gPlayerAvatar`, `gObjectEvents[]`, `gSelectedObjectEvent`, `gNoOfApproachingTrainers`, `gTasks[]` et les fonctions de mouvement script. Les tâches utilisent `tPlayerFrozen`, `tObjectFrozen` et `tObjectId` pour attendre indépendamment les mouvements joueur/NPC.
- **Fonctions clés :** `FreezeObjects_WaitForPlayer` appelle `FreezeObjectEvents` puis crée `Task_FreezePlayer`. `FreezeObjects_WaitForPlayerAndSelected` fige tous les objets sauf le joueur/objet sélectionné puis attend leur arrêt. `FreezeForApproachingTrainers` exclut un ou deux dresseurs du gel initial puis les fige après leurs mouvements. `ScriptUnfreezeObjectEvents` restaure les mouvements script et tous les objets; `UnionRoom_UnlockPlayerAndChatPartner` fait la même chose avec le partenaire sélectionné.
- **Interactions avec le reste du dépôt :** [`scrcmd.c`](./scrcmd.c.md) déclenche les locks et les callbacks natifs; `event_object_movement.c` fournit `FreezeObjectEvent`, `FreezeObjectEvents*` et `UnfreezeObjectEvents`; `script_movement.c` dégel les mouvements script; [`field_player_avatar.c`](./field_player_avatar.c.md) fournit `PlayerFreeze/StopPlayerAvatar`; `trainer_see.c` fournit les IDs d'approche.

```mermaid
flowchart TD
    A[Script lock command] --> B[Freeze object events]
    B --> C{Selected or approaching trainers?}
    C -- selected --> D[Freeze all except selected/player]
    C -- trainers --> E[Freeze all except approaching trainers]
    C -- player only --> F[Freeze all objects]
    D --> G[Wait task for movement end]
    E --> G
    F --> G
    G --> H[StopPlayerAvatar]
    I[Script or menu completion] --> J[ScriptUnfreezeObjectEvents]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — index object event sans garde** (`src/event_object_lock.c:54-69`, `src/event_object_lock.c:130-145`) : les tâches accèdent directement à `gObjectEvents[gSelectedObjectEvent]` ou `gObjectEvents[objectEventId]` après la tâche créée. `gSelectedObjectEvent` peut valoir `OBJECT_EVENTS_COUNT` ou un objet devenu inactif, et `trainerObjectId` peut être invalide si aucun dresseur n'est réellement choisi. Les fonctions utilisent ensuite `singleMovementActive`/`FreezeObjectEvent` sans vérifier `active`.
- **Faible — plusieurs locks peuvent créer plusieurs tâches** (`src/event_object_lock.c:151-190`) : `FreezeForApproachingTrainers` crée une tâche par dresseur, priorité 80/81, mais ne vérifie pas une instance active préalable. Une répétition du script peut empiler les tâches `Task_FreezeObjectAndPlayer`; `IsFreezeObjectAndPlayerFinished` attend toutes les tâches de ce symbole, mais les objets dresseurs peuvent être gérés indépendamment.

## 5. Oublis & parties incomplètes
Rien à signaler. Les fonctions sont toutes appelées ou constituent des callbacks natifs explicites; les macros `tObjectId` sont correctement utilisées dans la tâche dédiée.

## 6. Code bizarre / à revoir
- **Faible — trois machines de gel presque dupliquées** (`src/event_object_lock.c:54-69`, `src/event_object_lock.c:130-145`) : `Task_FreezeSelectedObjectAndPlayer` et `Task_FreezeObjectAndPlayer` partagent exactement la logique joueur/NPC avec seulement l'identification de cible différente.
