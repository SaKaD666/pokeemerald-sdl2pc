# `bike.c`

## 1. Carte d'identité
- **Fichiers :** `src/bike.c`, `include/bike.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout du basculement en cours de partie entre Mach Bike et Acro Bike sur `R` dans `MovePlayerOnBike` (`src/bike.c:127-151`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module implémente les deux modes de vélo du joueur en overworld. Il pilote l'accélération et les virages du Mach Bike, la machine à états du Acro Bike (wheelie, bunny hop, sauts latéraux et sauts demi-tour), la détection de collision propre au vélo, les historiques de touches permettant les tricks acrobatiques, les restrictions de course/monture et le changement entre vélo et marche.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `PlayerStep` appelle `Bike_TryAcroBikeHistoryUpdate` puis `MovePlayerAvatarUsingKeypadInput` ; ce dernier délègue à `MovePlayerOnBike` dès que l'avatar porte les drapeaux Mach ou Acro (`src/field_player_avatar.c:334-398`). Les scripts ou l'utilisation de l'objet vélo passent par `GetOnOffBike`, `BikeClearState` et `SetPlayerAvatarTransitionFlags` (`src/field_player_avatar.c:867-876`, `src/item_use.c:212-228`).
- **Structures & état global :** `gPlayerAvatar` contient les drapeaux, l'état Acro, les compteurs, vitesses, historiques direction/boutons et timers (`include/global.fieldmap.h:363-382`). Les métatuiles sont lues via `MapGridGetMetatileBehaviorAt`, les événements objets via `gObjectEvents`, et l'état cycliste global est partagé avec `gBikeCyclingChallenge`/`gBikeCollisions`.
- **Fonctions clés :** `MovePlayerOnBike` sélectionne Mach ou Acro. `GetMachBikeTransition` et `sMachBikeTransitions` gèrent face, virage et accélération ; `CheckMovementInputAcroBike` et `sAcroBikeInputHandlers` pilotent les états Acro avant les callbacks `sAcroBikeTransitions`. `GetBikeCollision`/`GetBikeCollisionAt` combinent collisions objet, métatuiles et rails. `AcroBike_TryHistoryUpdate`/`AcroBike_GetJumpDirection` interprètent les derniers inputs pour produire les sauts. `GetOnOffBike` change entre pied et vélo avec la musique cyclisme.
- **Interactions avec le reste du dépôt :** [`field_player_avatar.c`](./field_player_avatar.c.md) fournit l'entrée et l'état de l'avatar ; [`field_control_avatar.c`](./field_control_avatar.c.md) et `src/item_use.c` déclenchent monte/déscente ; `src/event_object_movement.c` fournit les animations `PlayerWalk*`, `PlayerStartWheelie`, jumps et collisions ; `src/metatile_behavior.c` fournit les prédicats de terrain ; [`overworld.c`](./overworld.c.md) fournit l'état de carte, musique et élévation ; `src/rotating_gate.c` consulte `GetPlayerSpeed`.

```mermaid
flowchart TD
    A[PlayerStep] --> B[Bike_TryAcroBikeHistoryUpdate]
    A --> C[MovePlayerOnBike]
    C --> D{Drapeau Mach ou Acro}
    D -- Mach --> E[GetMachBikeTransition]
    D -- Acro --> F[CheckMovementInputAcroBike]
    E --> G[Callback vitesse, virage ou collision]
    F --> H[Callback Acro selon état]
    G --> I[Animation joueur / collision]
    H --> I
```

## 4. Défauts, bugs & risques techniques
- **Faible — `GetPlayerSpeed`** (`src/bike.c:1039-1051`) : `machSpeeds[3]` est indexé par `gPlayerAvatar.bikeFrameCounter` sans borne. Les transitions Mach la maintiennent normalement à 0–2, mais `Bike_UpdateBikeCounterSpeed` accepte directement un octet externe sans validation. Une valeur supérieure à 2 produirait une lecture hors tableau sur la pile.
- **Faible — changement de vélo par `R`** (`src/bike.c:127-151`) : le fork bascule les drapeaux puis appelle `SetPlayerAvatarTransitionFlags` sur chaque pressé `R`, après la transition de mouvement du même appel. Si ce chemin est exécuté pendant une animation ou un déplacement forcé encore actif, les flags peuvent être modifiés au milieu de l'état courant ; aucun garde de verrouillage n'est testé avant le basculement. Risque comportemental possible, à vérifier avec un test interactif.

## 5. Oublis & parties incomplètes
- **Faible — `gUnusedBikeCameraAheadPanback`** (`src/bike.c:991-993`) : `GetOnOffBike` réinitialise ce drapeau à `FALSE`, mais aucune écriture à `TRUE` n'a été trouvée dans le dépôt. Le branchement associé à la caméra semble donc conservé sans producteur actif ; voir aussi [`field_camera.c`](./field_camera.c.md).
- Rien d'autre à signaler : les déclarations publiques annoncées par `include/bike.h` sont reliées à des implémentations dans `src/bike.c` ou à des appelants existants.

## 6. Code bizarre / à revoir
- **Faible — accélération Mach approximée** (`src/bike.c:253-255`) : `bikeSpeed = bikeFrameCounter + (bikeFrameCounter >> 1)` est une multiplication 1,5 conservée comme commentaire « compiler insistent ». Le découplage entre compteur 0–2 et vitesse enum devient implicite et mérite une constante/table explicite.
- **Faible — commentaires de dérivation `pret`** (`src/bike.c:243`, `src/bike.c:361`) : les commentaires « lazy way » et « wasting a jump » décrivent des détours historiques du code ; ils n'altèrent pas le comportement mais rendent l'intention difficile à auditer.
