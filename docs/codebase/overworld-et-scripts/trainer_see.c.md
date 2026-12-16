# `trainer_see.c`

## 1. Carte d'identité
- **Fichiers :** `src/trainer_see.c`, `include/trainer_see.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — les graphiques des icônes exclamation/question/cœur ont été retirés des assets compilés et chargés depuis la ROM native aux offsets fixes 0x5505AC/0x55062C/0x5506AC; palette SDL2 migrée vers `SetSpritePaletteHandle`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier détecte les trainers visibles dans l'overworld, calcule leur distance/direction de vue et obstacle, lance les animations d'approche, gère les trainers déguisés ou enterrés, prépare les combats simples/doubles et restaure l'orientation du joueur après le combat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CheckForTrainersWantingBattle` parcourt les 64 Object Events pendant le contrôle joueur. Lors d'une détection, `InitTrainerApproachTask` crée une Task prioritaire 0x50 pilotée par `Task_RunTrainerSeeFuncList`; `DoTrainerApproach` démarre la séquence avec exclamation puis mouvement/faces. Le callback se termine via `ScriptContext_Enable` ou prépare un second trainer pour les doubles.
- **Structures & état global :** `gApproachingTrainers[2]` contient ID d'Object Event, rayon, pointeur script et Task; `gNoOfApproachingTrainers`, `gApproachingTrainerId`, `gTrainerApproachedPlayer` pilotent l'enchaînement. Une machine à états `TRSEE_*` est portée par `gTasks[].data[0]`; les sprites d'icône utilisent des `SpriteFrameImage` initialisés depuis la ROM native.
- **Fonctions clés :** `CheckTrainer` vérifie le flag trainer, la portée et double battle; `GetTrainerApproachDistance*` calcule la vue cardinale; `CheckPathBetweenTrainerAndPlayer` teste collisions/élévation jusqu'au joueur; `TrainerMoveToPlayer` avance le trainer; `PlayerFaceApproachingTrainer` gèle et tourne joueur/trainer; les fonctions Reveal gèrent les déguisements/cendres; `PlayerFaceTrainerAfterBattle` crée un script de mouvement pour tourner le joueur.
- **Interactions avec le reste du dépôt :** appelé depuis le contrôle de `field_control_avatar.c`/`overworld.c`, et les scripts battle via `battle_setup.c`, `scrcmd.c`, `event_object_lock.c`, `battle_pyramid.c`. Dépend de `event_object_movement.c`, `script_movement.c`, `field_effect.c`, `battle_setup.c`, `pokemon.c`, `fieldmap.c` et des assets graphiques patchés par `rom_graphics.c`.

```mermaid
flowchart TD
    A[Scan Object Events] --> B[CheckTrainer]
    B --> C[GetTrainerApproachDistance]
    C --> D[CheckPathBetweenTrainerAndPlayer]
    D --> E[Créer Task approchant]
    E --> F[Exclamation]
    F --> G[Reveal déguisé/enterré]
    G --> H[Avancer jusqu'au joueur]
    H --> I[Tourner joueur/trainer]
    I --> J[Configurer battle simple/double]
    J --> K[Post-battle face player]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — offsets graphiques ROM codés en dur** (`src/trainer_see.c:148-153`, `src/platform/rom_graphics.c:313-324`) : `TrainerSee_InitRomGraphics` pointe directement sur trois offsets spécifiques du fichier ROM et ne vérifie ni `rom != NULL` ni le type/version exacte de la ROM. Une ROM différente ou un chargement avant disponibilité du buffer fournit des données d'icône invalides sans garde locale.
- **Faible — index post-combat non borné localement** (`src/trainer_see.c:805-815`) : `gWhichTrainerToFaceAfterBattle` est lu comme index de `gApproachingTrainers[2]`; les appelants battle assignent 0/1, mais la fonction ne vérifie pas cette invariance. Une valeur corrompue peut lire hors tableau.

## 5. Oublis & parties incomplètes
- Aucun TODO/FIXME trouvé. Rien d'autre à signaler.

## 6. Code bizarre / à revoir
- Faible — gestion des trainers enterrés/déguisés dispersée entre deux tables `sTrainerSeeFuncList`/`sTrainerSeeFuncList2` et plusieurs fonctions de transition (`src/trainer_see.c:69-75,480-575`); la machine est cohérente mais difficile à réutiliser hors des mouvements GBA historiques.
