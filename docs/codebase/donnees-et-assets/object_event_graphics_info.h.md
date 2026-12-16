# `src/data/object_events/object_event_graphics_info.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/object_event_graphics_info.h`, `src/data/object_events/object_event_graphics_info_pointers.h`, `include/global.fieldmap.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — ajout du follower, du Poké Ball overworld et ajustement récent du slot palette du Poké Ball. Les 246 entrées complètent les données historiques des object events.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier assemble les métadonnées de chaque objet de l’overworld: tag, réflexion, taille tile, largeur/hauteur, slot palette, ombre, animation inanimée, tracks, OAM, sous-sprites, animations, frames image et animation affine. C’est la description centrale utilisée pour instancier les sprites correspondant aux graphics IDs.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/event_object_movement.c:491`; les pointeurs sont ensuite consultés par `GetObjectEventGraphicsInfo` via `gObjectEventGraphicsInfoPointers` dans `object_event_graphics_info_pointers.h`.
- **Structures & état global :** `ObjectEventGraphicsInfo` comporte 15 champs sur 36 octets (`include/global.fieldmap.h:270-288`). Les 246 entrées nommées sont individuelles; la table pointeurs mappe les 245 graphics IDs/alias principaux vers ces structures.
- **Fonctions clés :** aucune fonction locale. Les fonctions consommatrices sont `GetObjectEventGraphicsInfo`, `CopyObjectGraphicsInfoToSpriteTemplate`, `CreateObjectGraphicsSprite` et les helpers follower SDL2 dans `src/platform/rom_graphics.c`.
- **Interactions avec le reste du dépôt :** dépend de `base_oam.h`, des tables OAM subsprites, des tables d’animation, des pic tables, des palettes object-event et des constantes `OBJ_EVENT_GFX_*`.

```mermaid
flowchart LR
    GfxId[OBJ_EVENT_GFX_*] --> PointerTable[gObjectEventGraphicsInfoPointers]
    PointerTable --> Info[ObjectEventGraphicsInfo]
    Info --> OAM[base OAM/subsprites]
    Info --> Anims[Anim tables]
    Info --> Pics[SpriteFrameImage]
    OAM --> Sprite[Sprite overworld]
    Anims --> Sprite
    Pics --> Sprite
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après vérification des 246 structures, de leurs pointeurs principaux et de l’alias `OBJ_EVENT_GFX_ITEM_BALL = OBJ_EVENT_GFX_POKE_BALL` (`include/constants/event_objects.h:318`). La seule ligne commentée pour l’ancien ID item ball est neutralisée par l’entrée active `[OBJ_EVENT_GFX_POKE_BALL]` dans la table pointeurs.

## 5. Oublis & parties incomplètes
- Rien à signaler. Toutes les entrées nommées sont uniques; les pointeurs OAM, animations et images utilisés sont déclarés dans les autres tables objet-event liées.

## 6. Code bizarre / à revoir
- Faible — `src/data/object_events/object_event_graphics_info_pointers.h:313`, symbole `OBJ_EVENT_GFX_ITEM_BALL`: l’ancien ID item ball apparaît commenté tandis que la même valeur est ensuite exposée comme `OBJ_EVENT_GFX_POKE_BALL`; cette notation historique est déroutante mais cohérente grâce à l’alias constant.
