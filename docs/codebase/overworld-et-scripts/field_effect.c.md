# `field_effect.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_effect.c`, `include/field_effect.h`, `src/field_effect_helpers.c`, `include/field_effect_helpers.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — les graphismes de plusieurs effets ont été remplacés par des pointeurs initialisés depuis la ROM à offsets fixes, puis complétés par les patchs SDL2/ROM du fork; le fichier ajoute aussi les intégrations modernes de BG/tilemaps.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ces fichiers gèrent les effets visuels temporaires de l'overworld : déplacements de Pokémon sur Force/Cascade/Surf/Fly/Teleport, cendres, herbes, ombres, reflets, explosions de rocher, portes, arches Rayquaza, bannières de mouvements et ressources liées aux sprites. `field_effect_helpers.c` fournit les callbacks de sprites et l'apparition/mise à jour des effets d'objet.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `FieldEffectStart(id)` lit un bytecode enregistré dans `gFieldEffectScriptPointers[id]`, charge les feuilles/palettes demandées, puis appelle une fonction native. Les scripts appelants sont les commandes de mouvements, les transitions, les scripts de terrain et `qol_field_moves.c`. La tâche principale reste exécutée par `task.c`; les callbacks de sprite sont invoqués par `sprite.c`.
- **Structures & état global :** `gFieldEffectArguments[8]` transporte les paramètres entre appelant, script et tâche; `sActiveList[32]` suit les effets actifs. Les ressources utilisent `SpriteSheet`, `SpritePalette`, `SpriteTemplate`, les tâches et les buffers BG1-BG3. Les aides maintiennent des pointeurs vers objets du joueur, templates d'effets et états de surf/reflets.
- **Fonctions clés :** `FieldEffectStart`, les commandes `loadtiles/loadpal/callnative` exécutent le mini-langage; `FieldEffectStop`/`Free*` libèrent les ressources; `FieldEffectActiveList*` suivent l'activité. Les fonctions de guerre/ascenseur/Fly/Surf et de bannière mouvements pilotent les transitions de carte. `field_effect_helpers.c` expose les callbacks et fonctions de création pour herbes, cendres, sprites surf, ombres, reflets et effets d'objet.
- **Interactions avec le reste du dépôt :** appelé par `field_control_avatar.c`, `scrcmd.c`, `field_screen_effect.c`, `qol_field_moves.c`, `event_object_movement.c`, `secret_base.c` et les modules de warp; dépend de `task.c`, `sprite.c`, `palette.c`, `bg.c`, `field_camera.c`, `overworld.c`, `rom_graphics.c` et des tables d'objets/sprites.

```mermaid
flowchart TD
    A[Appelant field/script/mouvement] --> B[FieldEffectStart]
    B --> C[ActiveListAdd]
    C --> D[Lire gFieldEffectScriptPointers]
    D --> E[Load tiles/palettes]
    E --> F[CallNative]
    F --> G[Créer tâches/sprites/effects]
    G --> H[Task/Sprite callbacks]
    H --> I[FieldEffectStop]
    I --> J[Free resources + ActiveListRemove]
```

## 4. Défauts, bugs & risques techniques
- **Faible — `sActiveList` saturable** (`src/field_effect.c:872-879`) : `FieldEffectActiveListAdd` parcourt 32 emplacements et ignore silencieusement un nouvel effet si tous sont occupés. `FieldEffectStart` ajoute d'abord l'ID puis poursuit l'exécution du script sans vérifier la capacité, ce qui peut laisser une tâche/sprite actif sans possibilité de le retrouver via `FieldEffectActiveListContains`.

## 5. Oublis & parties incomplètes
- `LoadTrainerGfx_TrainerCard` (`src/field_effect.c:919`) est marquée `UNUSED` et n'est pas référencée hors de sa définition.
- Plusieurs graphiques supprimés du binaire ont été remplacés par des pointeurs externes initialisés uniquement dans `FieldEffect_InitRomGraphics`; le fichier ne vérifie pas `rom == NULL` ni que l'offset ROM existe avant ces conversions (`src/field_effect.c:4096-4123`, `src/platform/rom_graphics.c:316-327`).

## 6. Code bizarre / à revoir
- **Élevée — offsets ROM codés en dur** (`src/field_effect.c:4105-4123`) : les pointeurs vers effets, palettes, tilemaps, projecteur et fragments Deoxys dépendent d'adresses fixes de la ROM Emerald. Les modifications d'une autre ROM ou d'un layout différent peuvent produire des pointeurs silencieusement invalides. Cette intégration est centrale pour le fork PC mais fragile par rapport au nommage original des données.
- **Faible — listes graphiques initialisées à `NULL`** (`src/field_effect.c:259-269`, `361-403`) : les pointeurs/palettes/tables sont initialisés à vide avant `FieldEffect_InitRomGraphics`, laissant une fenêtre ou un chemin hors `RomGraphics_Init` susceptible d'utiliser des données NULL.
