# `fldeff_teleport.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_teleport.c`, API déclarée dans `include/fldeff.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout d'une gestion explicite de `TASK_NONE`, déplacement de l'état avatar uniquement après succès de `FldEff_TeleportWarpOut()` et restauration des contrôles sur échec (`src/fldeff_teleport.c:31-51`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu

Ce module prépare l'utilisation du mouvement Champ Téléport. Il vérifie que le type de map autorise Téléport/Vol, installe le callback post-menu, reset l'état cyclisme/aventure lié à l'overworld puis lance l'effet de warp sortant vers le dernier Centre Pokémon.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `SetUpFieldMove_Teleport()` est appelé par le menu/QoL et exige `Overworld_MapTypeAllowsTeleportAndFly()`. `FieldCallback_Teleport()` reset l'état puis appelle `FieldEffectStart(FLDEFF_USE_TELEPORT)`. `FldEff_UseTeleport()` crée la tâche commune des mouvements et pointe vers `StartTeleportFieldEffect()`.
- **Structures & état global :** utilise `gFieldCallback2`, `gPostMenuFieldCallback`, `gFieldEffectArguments`, `gTasks` et les effets actifs. Aucun buffer ou stockage local spécifique n'est ajouté dans ce fichier.
- **Fonctions clés :** `SetUpFieldMove_Teleport()` valide le type de carte; `FieldCallback_Teleport()` reset l'avatar/flags; `FldEff_UseTeleport()` gère l'échec de tâche; `StartTeleportFieldEffect()` appelle `FldEff_TeleportWarpOut()`, passe l'avatar à pied uniquement en cas de succès, sinon restaure les contrôles.
- **Interactions avec le reste du dépôt :** dépend de `src/overworld.c:379-386,1512-1520` pour reset/types autorisés, `src/fldeff_rocksmash.c:49-61` pour la tâche commune, `src/field_effect.c:2478-2573` pour l'animation warp sortante/retour, `src/party_menu.c` pour le callback menu et `src/qol_field_moves.c` pour le chemin QoL.

```mermaid
flowchart LR
    Menu[SetUpFieldMove_Teleport] --> Callback[FieldCallback_Teleport]
    Callback --> Reset[Overworld_ResetStateAfterTeleport]
    Callback --> Field[FldEff_UseTeleport]
    Field --> MoveTask[CreateFieldMoveTask]
    MoveTask --> Start[StartTeleportFieldEffect]
    Start -->|success| Warp[FldEff_TeleportWarpOut]
    Start -->|failure| Restore[RestoreFieldControlsAfterFailedMove]
```

## 4. Défauts, bugs & risques techniques

Aucun défaut critique identifié après lecture et vérification du contexte. Les deux chemins de tâche vérifient l'échec et retirent ou restaurent l'effet/contrôles selon le cas.

## 5. Oublis & parties incomplètes

Rien à signaler. `FldEff_TeleportWarpOut()` possède sa propre vérification `TASK_NONE`; `StartTeleportFieldEffect()` traite son booléen de retour et restaure les contrôles en cas d'échec.

## 6. Code bizarre / à revoir

Rien à signaler. Le fichier est court et délègue la machine d'états complexe au module `field_effect.c` déjà responsable des warp de sortie/entrée.
