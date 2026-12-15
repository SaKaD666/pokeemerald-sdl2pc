# `field_control_avatar.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_control_avatar.c`, `include/field_control_avatar.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout du raccourci de menu debug `R+Start` derrière `BOTIS_DEBUG_TOOLS`, gestion du script du follower, intégration des mouvements de terrain QoL et adaptation de l'union des données d'objet de fond pour les objets cachés.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce module transforme l'entrée joueur en actions de terrain : interactions avec les objets et métatuiles, déclenchement des scripts sur pas/coordonnées, combats et rencontres, changements de carte et warps. Il fournit également des routines partagées pour résoudre les scripts d'interaction en multijoueur et les destinations de plongée.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `CB1_Overworld` appelle `DoCB1_Overworld` à chaque frame de terrain ([`overworld.c`](./overworld.c.md), lignes 1584-1605), qui met à jour l'état de déplacement, réinitialise `FieldInput`, lit les touches, puis appelle `ProcessPlayerFieldInput` avant `PlayerStep`. Une action traitée verrouille les commandes du joueur et masque la fenêtre du nom de carte. Les fonctions de warp et d'interaction exposées sont aussi appelées par `union_room.c`, `field_effect.c`, `qol_field_moves.c`, `party_menu.c` et `berry.c`.
- **Structures & état global :** `FieldInput` (`include/field_control_avatar.h`) rassemble les boutons, directions, indicateurs de pas et bits réservés; il est local à `DoCB1_Overworld`. `sWildEncounterImmunitySteps` et `sPrevMetatileBehavior` sont des états statiques `EWRAM_DATA` pour l'immunité aux rencontres. Le module lit/écrit notamment `gSelectedObjectEvent`, `gSpecialVar_LastTalked`, `gSpecialVar_Facing` et des coordonnées `MapPosition` (`include/global.h:1141-1146`).
- **Fonctions clés :**
  - `FieldClearPlayerInput`, `FieldGetPlayerInput`, `ProcessPlayerFieldInput` filtrent les touches selon l'état de déplacement, priorisent scripts/warps/rencontres/interactions, puis laissent le déplacement normal s'effectuer si aucune action ne prend la main.
  - `GetInteractionScript` essaie successivement les scripts d'objet, d'événement de fond, de métatuile et d'eau. `TryStartInteractionScript` choisit un contexte de script normal ou associé à la carte d'un objet.
  - `TryStartStepBasedScript`, `TryStartWarpEventScript`, `SetupWarp` et leurs helpers gèrent événements de coordonnées, pas de terrain, sorties et warps spéciaux.
  - `CheckStandardWildEncounter`, `UpdateFriendshipStepCounter`, `UpdatePoisonStepCounter` et `TryStartStepCountScript` mettent à jour les effets associés à la marche.
  - `TryDoDiveWarp` et `TrySetDiveWarp` préparent/engagent les warps plongée; `GetObjectEventScriptPointerPlayerFacing`, `GetInteractedLinkPlayerScript`, `GetCoordEventScriptAtMapPosition` et `SetCableClubWarp` sont les points d'entrée publics réutilisés par d'autres modules.
- **Interactions avec le reste du dépôt :** [`overworld.c`](./overworld.c.md) pilote l'entrée par frame et les changements de carte; [`script.c`](./script.c.md) exécute les scripts sélectionnés; `src/event_object_movement.c`, `src/field_player_avatar.c`, `src/fieldmap.c` et `src/metatile_behavior.c` fournissent les états de déplacement, les coordonnées, les événements de carte et la classification des métatuiles. `src/union_room.c` appelle `SetCableClubWarp`; `src/qol_field_moves.c` et `src/field_effect.c` utilisent les fonctions de plongée.

```mermaid
flowchart TD
    A[CB1_Overworld] --> B[DoCB1_Overworld]
    B --> C[FieldGetPlayerInput]
    C --> D{Contrôles verrouillés ?}
    D -- non --> E[ProcessPlayerFieldInput]
    E -->|action/script/warp| F[Verrouillage des contrôles]
    E -->|aucune action| G[PlayerStep]
    G --> B
```

## 4. Défauts, bugs & risques techniques

- **Faible — `SetCableClubWarp` / `SetupWarp`** (`src/field_control_avatar.c:1057`, `src/field_control_avatar.c:843-887`) : le résultat `WARP_ID_NONE` de `GetWarpEventAtMapPosition` n'est pas vérifié avant l'indexation de `gMapHeader.events->warps[warpEventId]` dans `SetupWarp`. Si la position courante ne correspond à aucun événement de warp, la conversion vers `s8` vaut `-1` et la lecture est hors limites. L'appel normal vient de `WarpForCableClubActivity` (`src/union_room.c:1600-1607`), qui dépend donc implicitement de la présence d'un warp à la position du joueur.

## 5. Oublis & parties incomplètes

Rien à signaler après vérification des fonctions et des chemins de déclenchement de ce fichier.

## 6. Code bizarre / à revoir

- **Faible — `SetCableClubWarp`** (`src/field_control_avatar.c:1054-1055`) : appelle `GetPlayerMovementDirection()` et `MapGridGetMetatileBehaviorAt()` en jetant leurs résultats; les commentaires les qualifient eux-mêmes d'inutiles. Ces appels n'ont aucun effet visible ici et encombrent le chemin de préparation du warp.
