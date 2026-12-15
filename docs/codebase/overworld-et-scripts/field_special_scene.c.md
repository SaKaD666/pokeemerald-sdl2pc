# `field_special_scene.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_special_scene.c`, `include/field_special_scene.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — refactorisation du mouvement des caisses et caméra du camion, bornage explicite des index de table et restauration explicite des positions après arrêt pour éviter les transitions hors tableau.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier gère deux scènes overworld spécialisées : l'arrivée en camion dans Littleroot et la vue en hublot du S.S. Tidal. Le camion anime la caméra et les caisses sur plusieurs temps; le hublot affiche le navire, déplace le joueur par scripts et effectue la sortie après la traversée.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `overworld.c:1689` installe `ExecuteTruckSequence` comme callback de carte pour démarrer la séquence camion. `field_tasks.c` associe `EndTruckSequence` au callback de pas du camion. `field_screen_effect.c` appelle `FieldCB_ShowPortholeView` après un warp vers la vue hublot. `LookThroughPorthole` configure le warp dynamique et lance `DoPortholeWarp`.
- **Structures & état global :** `sTruckCamera_HorizontalTable` fournit les pans horizontaux du camion. Les tâches utilisent `data[0..3]` pour timers, état et identifiants des sous-tâches; la position des caisses utilise `gSaveBlock1Ptr->location` et les local IDs constants. Le hublot utilise `VAR_SS_TIDAL_STATE`, les drapeaux de transition musicale et `ScriptMovement`.
- **Fonctions clés :** `ExecuteTruckSequence`/`Task_HandleTruckSequence`/`Task_Truck1/2/3` orchestrent l'intro camion; `SetTruckBoxOffsets` et `BounceTruckBoxes` placent les trois caisses; `EndTruckSequence` restaure les caisses. `TrySetPortholeWarpDestination` configure les courants du S.S. Tidal; `Task_HandlePorthole` gère les mouvements/entrees-sorties; `FieldCB_ShowPortholeView` affiche le navire et masque le joueur.
- **Interactions avec le reste du dépôt :** `overworld.c` et `field_tasks.c` lancent/restaurent la scène camion; `field_screen_effect.c` fournit les fades et warps; `field_camera.c` applique les pans; `script_movement.c` déplace le joueur dans le hublot; `event_object_movement.c` récupère/positionne les objets; `fieldmap.c` modifie les métatuiles de la porte du camion.

```mermaid
flowchart TD
    A[Callback map / warp porthole] --> B{Camion ou hublot}
    B --> C[ExecuteTruckSequence]
    C --> D[Task_HandleTruckSequence]
    D --> E[Task_Truck1 mouvement]
    E --> F[Task_Truck2 arrêt]
    F --> G[Restaurer caméra/caisses]
    G --> H[Ouvrir métatuiles sortie]
    B --> I[FieldCB_ShowPortholeView]
    I --> J[Task_HandlePorthole]
    J --> K[ScriptMovement joueur]
    K --> L[DoDiveWarp sortie]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et vérification des callbacks camion/hublot.

## 5. Oublis & parties incomplètes
Rien à signaler. Les états porthole ont un chemin complet INIT/IDLE/EXECUTE/EXIT, et les tâches camion vérifient désormais les bornes de leur table.

## 6. Code bizarre / à revoir
- **Faible — séquence camion bornée par timers magiques** (`src/field_special_scene.c:180-248`) : les durées 90/150/300/120 frames sont codées directement dans les états; leur intention est lisible par les sons, mais rend toute modification visuelle fragile sans constantes nommées ou données animées.
