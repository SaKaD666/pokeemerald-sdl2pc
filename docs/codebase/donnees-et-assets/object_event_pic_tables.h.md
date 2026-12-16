# `src/data/object_events/object_event_pic_tables.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/object_event_pic_tables.h`, `src/data/object_events/object_event_graphics.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — ajout des tables follower Pokémon, formes Castform, Poké Balls overworld optionnelles et plusieurs variantes supplémentaires.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier construit les `SpriteFrameImage` utilisés par les sprites des personnages, objets, Pokémon follower et variantes object-event. Chaque `sPicTable_*` associe une ressource graphique à ses frames, dimensions et répétitions d’animation. Les structures graphics-info référencent directement ces tableaux.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis les données object-event; les pointeurs sont copiés dans `ObjectEventGraphicsInfo` puis lus lors de `CreateObjectGraphicsSprite` et les mises à jour de sprite.
- **Structures & état global :** principalement des tableaux statiques `const SpriteFrameImage`; ils utilisent `overworld_frame()` pour découper des ressources pixellisées ou `obj_frame_tiles()` pour une frame unique. L’ordre des frames correspond aux tables d’animation.
- **Fonctions clés :** aucune fonction locale; les helpers `overworld_frame` et `obj_frame_tiles` sont définis ailleurs et produisent les entrées `{data,size}`.
- **Interactions avec le reste du dépôt :** les tableaux sont référencés par `object_event_graphics_info.h`, `object_event_graphics_info_followers.h`, `object_event_anims.h` et les ressources bitmap dans `object_event_graphics.h`.

```mermaid
flowchart LR
    Bitmap[object_event_graphics.h] --> Frames[SpriteFrameImage]
    Frames --> PicTable[sPicTable_*]
    PicTable --> GraphicsInfo[ObjectEventGraphicsInfo]
    Anim[sAnimTable_*] --> Sprite[Sprite overworld]
    GraphicsInfo --> Sprite
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/object_events/object_event_pic_tables.h:1991-2115`, symbole `sPicTable_Ball_*`: 27 tables de Poké Ball sont entièrement masquées avec `OW_MON_POKEBALLS`, actuellement `FALSE` dans `include/constants/event_objects.h:324`. Elles ne constituent pas un bug actif dans cette configuration, mais toute activation nécessite une vérification de la couverture exacte des assets, constantes ITEM et POKEBALL_COUNT.
- Faible — `src/data/object_events/object_event_pic_tables.h:2126-2148`, symboles `sPicTable_Bulbasaur`, `sPicTable_Ivysaur`, `sPicTable_Venusaur`: trois suites de frames followers utilisent des slices 4x4 pour six frames. Les sprites source correspondants doivent rester exactement ces dimensions; ce point est vérifié comme cohérent mais fragile lors d’un remplacement d’assets.

## 5. Oublis & parties incomplètes
- Faible — `src/data/object_events/object_event_pic_tables.h:1991-2115`, symbole `POKEBALL_PIC_FRAMES`: les 27 tables optionnelles sont présentes mais la fonctionnalité est désactivée par `OW_MON_POKEBALLS = FALSE`; la branche représente donc un catalogue latent plutôt qu’un chemin actif.
- Rien à signaler pour les tables followers principales: Substitute, Bulbasaur, Ivysaur, Venusaur, Castform et Deoxys ont chacune une table et une ressource déclarée dans `object_event_graphics.h`.

## 6. Code bizarre / à revoir
- Faible — `src/data/object_events/object_event_pic_tables.h:5455-5463`, symbole `sPicTable_DeoxysOld`: huit des neuf frames utilisent des répétitions de frames 0/1 au lieu d’un ordre simple; ce format provient de l’ancien pattern GBA et reste cohérent avec les autres tables `*Old`, mais paraît moins lisible que les tables modernes.
- Faible — `src/data/object_events/object_event_pic_tables.h:1991-2115`, symbole `POKEBALL_PIC_FRAMES`: une macro génère les six frames en dupliquant volontairement la frame 0, typique des sprites stationnaires/idle, mais cette duplication doit être conservée lors d’une refonte des ball graphics.
