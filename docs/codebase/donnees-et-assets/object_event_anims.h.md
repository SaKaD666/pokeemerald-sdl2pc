# `src/data/object_events/object_event_anims.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/object_event_anims.h`, `include/constants/event_object_movement.h`, `src/event_object_movement.c`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — le commit `23cc9d1c9` ajoute les animations Pokémon follower, les variantes Poké Ball entrant/sortant, les frames 2F/asymétriques et les nouvelles entrées dans les tables suivant les constants.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient les commandes d’animation des sprites object events et les tables qui associent les indices `ANIM_*` aux séquences. Il couvre marche/course, orientation, vélo, surf, pêche, baies, obstacles, involontaires/field moves, légendaires, followers Pokémon et entrées/sorties de Poké Ball.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/event_object_movement.c:488`; les movement actions appellent `StartSpriteAnim`/`SetAndStartSpriteAnim` puis le moteur cherche la séquence dans la table `sAnimTable_*` du `ObjectEventGraphicsInfo` courant.
- **Structures & état global :** `union AnimCmd` encode une frame, une durée, le flip horizontal et des commandes jump/loop/end. Les tables sont des `union AnimCmd *const []`, indexées par les macros `ANIM_*`.
- **Fonctions clés :** aucune fonction C locale. Les données clés sont `sAnimTable_Standard`, `sAnimTable_BrendanMayNormal`, `sAnimTable_AcroBike`, `sAnimTable_Surfing`, `sAnimTable_BerryTree`, `sAnimTable_Following` et `sAnimTable_Following_Asym`.
- **Interactions avec le reste du dépôt :** utilisée par `src/event_object_movement.c`, `src/data/object_events/object_event_graphics_info.h`, `src/data/object_events/object_event_graphics_info_followers.h` et les actions de mouvement de `movement_action_func_tables.h`.

```mermaid
flowchart LR
    Action[MovementAction] --> AnimId[ANIM_*]
    Graphics[ObjectEventGraphicsInfo.anims] --> Table[sAnimTable_*]
    AnimId --> Table
    Table --> Frame[AnimCmd frame/duration/flip]
    Frame --> Sprite[Sprite animation SDL2/GBA]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/object_events/object_event_anims.h:1148-1202`, symbole `sAnimTable_Following`: pour l’entrée/sortie Poké Ball, les indices `ANIM_STD_GO_FASTER_*` et `ANIM_STD_GO_FASTEST_*` sont réaffectés à des séquences d’entrée/sortie spécifiques. Les mêmes indices sont utilisés aussi par les actions normales selon les tables graphics: une table follower mal associée à un Pokémon peut faire entrer/sortir du Poké Ball au lieu d’exécuter une marche « faster », mais le suivi du fork utilise explicitement ces indices pour le comportement follower.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/event_object_movement.h:276-279`, symboles `ANIM_EXIT_POKEBALL_FAST_*`: les constantes réutilisent les offsets `ANIM_STD_COUNT + 0..3`, déjà utilisés pour `ANIM_RUN_*`, `ANIM_BUNNY_*`, `ANIM_GET_ON_OFF_*` et d’autres familles selon la table. La réutilisation dépend entièrement du contexte de la table; aucune `_COUNT` de table ne la protège contre une confusion.

## 6. Code bizarre / à revoir
- Faible — `src/data/object_events/object_event_anims.h:1148-1202`, symbole `sAnimTable_Following`: les extensions follower modifient des IDs standard de vitesse pour fournir des animations Entrée/Sortie; le commentaire explique la correspondance, mais la surcharge rend la sémantique difficile à auditer hors contexte.
- Faible — `src/data/object_events/object_event_anims.h:1175-1202`, symbole `sAnimTable_Following_Asym`: la variante asymétrique duplique presque entièrement `Following` et ne diffère que sur certaines frames Est; la maintenance exige de garder les deux tables synchronisées.
