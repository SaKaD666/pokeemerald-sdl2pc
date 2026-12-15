# `fldeff_dig.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_dig.c`, effets/constants référencés dans `include/constants/field_effects.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — déplacement du reset de l'état overworld après la création de l'effet, gestion explicite de `TASK_NONE`, branche Braille séparée et utilisation de `StartEscapeRopeFieldEffect()` pour le warp normal (`src/fldeff_dig.c:37-67`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu

Ce petit module orchestre l'utilisation du mouvement Champ Creuser. Il vérifie si la carte courante autorise la sortie, prépare la chaîne de callback du menu, crée une tâche Field Move, puis choisit entre l'effet Braille spécial de la Chambre Scellée, le warp standard Dig/Escape Rope ou le retour sécurisé des contrôles si aucune action n'est possible.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `SetUpFieldMove_Dig()` est appelé par la sélection du mouvement depuis le menu; il utilise `CanUseDigOrEscapeRopeOnCurMap()` puis installe `FieldCallback_Dig` dans `gPostMenuFieldCallback`. Le callback appelle `FieldEffectStart(FLDEFF_USE_DIG)`, enregistré dans `include/constants/field_effects.h:43`. `FldEff_UseDig()` crée `Task_DoFieldMove_Init`, dont `ptr.funcPtr` pointe vers `StartDigFieldEffect()`.
- **Structures & état global :** le fichier utilise `gFieldEffectArguments[0]` pour conserver le Pokémon sélectionné, `gPostMenuFieldCallback`/`gFieldCallback2` pour le callback de champ, `gTasks` pour la tâche native et les listes d'effets actifs. Il ne possède pas de structure ni d'allocation locale propre.
- **Fonctions clés :** `SetUpFieldMove_Dig()` valide la carte; `FieldCallback_Dig()` démarre l'effet d'utilisation; `FldEff_UseDig()` crée la tâche et gère l'échec d'allocation; `StartDigFieldEffect()` retire l'effet actif puis choisit Braille, Escape Rope/Dig normal ou restauration des commandes.
- **Interactions avec le reste du dépôt :** dépend de `src/item_use.c:919-925` pour la règle de carte autorisée, `src/braille_puzzles.c:61-90` pour l'effet spécial, `src/field_effect.c:2361-2367` pour `StartEscapeRopeFieldEffect()`, `src/overworld.c:390-398` pour le reset d'état, et `src/fldeff_rocksmash.c:49-61` pour la tâche Field Move commune et la restauration des contrôles.

```mermaid
flowchart LR
    Menu[SetUpFieldMove_Dig] -->|map allowed| Callback[FieldCallback_Dig]
    Callback --> Effect[FieldEffectStart FLDEFF_USE_DIG]
    Effect --> Task[FldEff_UseDig]
    Task --> Init[Task_DoFieldMove_Init]
    Init --> Start[StartDigFieldEffect]
    Start --> Braille[ShouldDoBrailleDigEffect]
    Start --> Rope[StartEscapeRopeFieldEffect]
    Start --> Restore[RestoreFieldControlsAfterFailedMove]
```

## 4. Défauts, bugs & risques techniques

Aucun défaut critique identifié après lecture et vérification du contexte. Le fichier utilise des pointeurs de fonction dans l'union de `Task` déjà portée par le fork, qui est initialisée via `ptr.funcPtr` sans arithmétique 16/32 bits maison.

## 5. Oublis & parties incomplètes

Rien à signaler. Toutes les branches de `StartDigFieldEffect()` restaurent les contrôles soit directement, soit via les routines Braille/Escape Rope; l'échec de création de tâche retire l'effet actif.

## 6. Code bizarre / à revoir

Rien à signaler. L'enchaînement est court, explicite et cohérent avec les autres implémentations de mouvements de terrain auditées.
