# `field_tasks.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_tasks.c`, `include/field_tasks.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non (aucune différence détectée avec `origin/battle` sur ce couple; code hérité de la branche de jeu synchronisée)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier installe les tâches persistantes de terrain et implémente les effets globaux déclenchés par le déplacement du joueur. Il gère notamment l'évolution du temps, les cris ambients, les ponts de Fortree, les rondins flottants de Pacifidlog, la glace de Sootopolis, les sols fissurés, les pentes boueuses, les cendres et les bases secrètes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetUpFieldTasks()` crée trois tâches prioritaires 80 depuis l'initialisation/reprise des cartes (`overworld.c:2333`). `ScrCmd_setstepcallback` active dynamiquement un callback global via `ActivatePerStepCallback()` (`scrcmd.c:729`). `ResetFieldTasksArgs()` est appelé lors des transitions de carte (`overworld.c:962`).
- **Structures & état global :** `Task_RunPerStepCallback` possède un indice de callback dans `data[0]`; les autres tâches utilisent les slots restants de `gTasks[].data` pour leur machine à états, positions précédentes, délais et coordonnées animées. Elles lisent/modifient `gSaveBlock1Ptr`, `gMain.vblankCounter1`, `gMapHeader`, `gCamera`, les variables temporaires du script et la grille de métatiles courante.
- **Fonctions clés :** `SetUpFieldTasks()` installe les tâches persistantes; `ActivatePerStepCallback()` sélectionne ou neutralise un callback par script; `Task_RunTimeBasedEvents()` applique le temps et les cris ambients; les callbacks spécifiques mettent à jour des métatiles et jouent des sons lors des déplacements.
- **Interactions avec le reste du dépôt :** Appelé depuis `overworld.c` et `scrcmd.c`, dépend de `fieldmap.c`, `field_player_avatar.c`, `field_camera.c`, `field_effect_helpers.c`, `secret_base.c`, `clock.c`, `event_data.c`, `metatile_behavior.c` et `task.c`. Le retour au champ utilise ces tâches pour maintenir les effets indépendamment des scripts cartes.

```mermaid
flowchart LR
    A[overworld.c] -->|SetUpFieldTasks| B[Task_RunPerStepCallback]
    A --> C[Task_MuddySlope]
    A --> D[Task_RunTimeBasedEvents]
    E[scrcmd.c setstepcallback] -->|ActivatePerStepCallback| B
    B --> F[sPerStepCallbacks]
    F --> G[Cendres / ponts / glace / sol fissuré / base secrète]
```

## 4. Défauts, bugs & risques techniques
- Avec `BUGFIX` désactivé, `FortreeBridgePerStepCallback()` ne teste que `isFortreeBridgePrev` dans le bloc de changement de métatile. En conséquence, quand le joueur arrive directement sur un pont depuis une position non pont, le nouveau pont n'est pas abaissé; le correctif existe seulement sous `#ifdef BUGFIX`. `src/field_tasks.c:528-543`, symbole `FortreeBridgePerStepCallback`.

## 5. Oublis & parties incomplètes
- Aucun fichier d'en-tête supplémentaire ne déclare les tâches internes ni les tableaux de métatiles, mais elles restent volontairement locales au `.c`.
- Rien à signaler pour des stubs : `DummyPerStepCallback()` est vide mais constitue intentionnellement le callback neutre `STEP_CB_DUMMY`.

## 6. Code bizarre / à revoir
- `sSootopolisGymIceRowVars` encode les rangées du puzzle par des `VAR_TEMP_*`; la hauteur/map size est limitée au tableau et la largeur réelle est limitée implicitement à 16 positions par bit. `src/field_tasks.c:98-126`.
- `CrackedFloorPerStepCallback()` utilise `VAR_ICE_STEP_COUNT` comme variable secondaire pour annuler l'état des sols fissurés, malgré son nom lié à la glace. `src/field_tasks.c:790-836`.
- `SetCrackedFloorHoleMetatile()` choisit entre deux familles de métatiles selon l'ID du métatile courant, avec une dépendance de nombres hérités aux tilesets Cave/Pacifidlog/Mirage Tower. `src/field_tasks.c:762-769`.
