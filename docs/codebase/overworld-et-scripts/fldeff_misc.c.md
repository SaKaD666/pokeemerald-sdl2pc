# `fldeff_misc.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_misc.c`, `include/fldeff_misc.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — les graphismes Secret Power, pilier de sable et lumières Record Mixing ont été remplacés par des pointeurs initialisés depuis la ROM, avec des offsets fixes dans `FldeffMisc_InitRomGraphics()` (`src/fldeff_misc.c:274-290`, `include/fldeff_misc.h:34-36`). D'autres modifications ont été ajoutées pour les APIs graphiques étendues du fork.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce fichier regroupe des effets de terrain divers qui ne relèvent pas d'un mouvement principal : ouverture/fermeture de l'écran style PC, création des entrées Secret Base, bases décoratives interactives, pilier de sable, poison sur le terrain, arrosage d'arbuste à baies et lumières pendant le Record Mixing. Il sert aussi de pont entre scripts, objets/sprites et l'éditeur de métatiles.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `ComputerScreenOpenEffect()`/`Close()` sont appelés depuis les écrans PC et le Hall of Fame; les fonctions `FldEff_*` sont enregistrées comme effets natifs par les scripts via `field_effect.c`. `SetUpFieldMove_SecretPower()` prépare le callback après utilisation du Secret Power. Les décorations secrètes sont déclenchées depuis `src/secret_base.c` et les effets de notation/ballons utilisent des tâches locales.
- **Structures & état global :** le module utilise `gPlayerFacingPosition`, `gFieldEffectArguments`, `gTasks`, `gSprites`, `gObjectEvents` et les métatiles Secret Base. Les templates/sprites sont principalement statiques; leurs pointeurs de graphismes/palettes peuvent être patchés au démarrage depuis la ROM du fork.
- **Fonctions clés :** `FldeffMisc_InitRomGraphics()` initialise les frames/palettes provenant de la ROM; les tâches écran ouvrent/ferment une fenêtre avec découpes/dispositifs GPU. `SetUpFieldMove_SecretPower()` détecte une grotte/arbre/buisson admissible et installe les callbacks scripts. Les callbacks Sprite créent les animations d'entrée, le pilier de sable et les lumières; les fonctions décoratives modifient les métatiles et jouent les sons.
- **Interactions avec le reste du dépôt :** dépend de `field_effect.c` pour les effets actifs, `field_player_avatar.c` pour le joueur, `secret_base.c` pour les structures et métatiles, `record_mixing.c` pour les lumières, `field_poison.c` pour l'effet poison et `palette.c`/`sprite.c`/`task.c`/`gpu_regs.c` pour les primitives graphiques. `RomGraphics_Init()` appelle `FldeffMisc_InitRomGraphics()` (`src/platform/rom_graphics.c:315-326`).

```mermaid
flowchart LR
    Script[Script / Secret Base / PC] --> Native[FldEff_* / public effect]
    Native --> Task[Task callbacks]
    Native --> Sprite[Sprite callbacks]
    Task --> Map[MapGrid / metatile updates]
    Sprite --> Map
    Task --> GPU[GPU/window/blend/Mosaic]
    Sprite --> Resources[sprite/palette resources]
    ROM[RomGraphics_Init] --> Init[FldeffMisc_InitRomGraphics]
    Init --> Resources
```

## 4. Défauts, bugs & risques techniques

- Moyenne — `src/fldeff_misc.c:274-290` : `FldeffMisc_InitRomGraphics()` pose des pointeurs sur des offsets fixes de la ROM Emerald sans vérifier `rom != NULL`, la taille du blob ROM ou l'identité/version de la ROM. Une ROM de layout différent peut produire des pointeurs graphiques/palettes invalides sans détection immédiate. Risque comparable à l'intégration déjà documentée dans `src/field_effect.c:4105-4123`.

## 5. Oublis & parties incomplètes

- `src/fldeff_misc.c:960-968` : `FldEff_Nop47()` et `FldEff_Nop48()` sont deux stubs explicitement nommés qui retournent simplement `FALSE`. Ils semblent être des emplacements réservés dans les scripts et sont incomplets uniquement si ces effets doivent avoir un comportement réel.
- `src/fldeff_misc.c:64` : `sFiller[32]` est déclaré mais aucun usage n'est trouvé dans le fichier; il s'agit d'un reliquat statique sans rôle actif identifié.

## 6. Code bizarre / à revoir

- Faible — `src/fldeff_misc.c:64` : le tableau `sFiller[32]` est conservé sans note ni référence, probablement un filler historique de structure graphique/binaire.
- Faible — `src/fldeff_misc.c:718-729` : `TryCreateSecretBaseDecorationTask()` contient un contournement spécifique lié à l'implémentation de `CreateTask` retournant `0` en cas d'échec ou d'allocation sur l'emplacement 0. Le mécanisme dépend d'autres fonctions/tasks déjà auditées et mérite une API `TASK_NONE` plus robuste.
