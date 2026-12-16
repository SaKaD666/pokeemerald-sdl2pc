# `src/data/object_events/object_event_graphics_info_pointers.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/object_event_graphics_info_pointers.h`, `src/data/object_events/object_event_graphics_info.h`, `include/constants/event_objects.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — ajout des remplacements alias follower/Poké Ball et prise en charge du patch SDL2 des sprites overworld chargés depuis la ROM GBA.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier déclare les 246 structures graphics-info nommées, puis assemble `gObjectEventGraphicsInfoPointers[NUM_OBJ_EVENT_GFX]`, la table centrale qui associe chaque `OBJ_EVENT_GFX_*` à sa structure. Les aliases du fork `OBJ_EVENT_GFX_POKE_BALL` et `OBJ_EVENT_GFX_OW_MON` réutilisent des slots historiques pour remplacer les graphiques Poké Ball/follower.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/event_object_movement.c:491` avec les autres données object-event; `GetObjectEventGraphicsInfo()` lit la table après validation des graphics IDs dynamiques (`src/event_object_movement.c:2105-2121`).
- **Structures & état global :** `gObjectEventGraphicsInfoPointers` est un tableau de pointeurs `const` vers `ObjectEventGraphicsInfo`; `gMauvilleOldManGraphicsInfoPointers` sélectionne les variantes du vieux homme de Mauville.
- **Fonctions clés :** aucune fonction locale. `GetObjectEventGraphicsInfo()` résout les IDs dynamiques via `VarGetObjectEventGraphicsId()`, traite le cas Bard spécial, retombe sur Ninja Boy si la valeur est hors plage, puis indexe ce tableau.
- **Interactions avec le reste du dépôt :** reçoit les structures de `object_event_graphics_info.h`; sert à `CopyObjectGraphicsInfoToSpriteTemplate`, `CreateObjectGraphicsSprite`, field effects et au patch SDL2 `PatchObjectEventGraphics()` dans `src/platform/rom_graphics.c:135-178`.

```mermaid
flowchart LR
    GfxId[Graphics ID] --> Resolve[GetObjectEventGraphicsInfo]
    Resolve --> PointerTable[gObjectEventGraphicsInfoPointers]
    PointerTable --> Info[ObjectEventGraphicsInfo]
    Info --> SpriteTemplate[CopyObjectGraphicsInfoToSpriteTemplate]
    SpriteTemplate --> Sprite[Sprite overworld]
    ROM[ROM GBA patchée] --> PatchObjectEventGraphics
    PatchObjectEventGraphics --> PointerTable
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture des déclarations, de la table principale et du getter. Les deux slots historiques commentés pour Quinty Plump et Regice sont remplacés respectivement par l’absence volontaire d’entrée et l’alias follower `OBJ_EVENT_GFX_OW_MON`.

## 5. Oublis & parties incomplètes
- Aucun oubli majeur. `OBJ_EVENT_GFX_ITEM_BALL` est masqué par son alias `OBJ_EVENT_GFX_POKE_BALL` (`include/constants/event_objects.h:318`) et reste initialisé dans la table via l’entrée Poke Ball. `OBJ_EVENT_GFX_REGICE` est remplacé par l’alias follower à la même valeur (`include/constants/event_objects.h:319`).

## 6. Code bizarre / à revoir
- Faible — `src/data/object_events/object_event_graphics_info_pointers.h:313`, symbole `OBJ_EVENT_GFX_ITEM_BALL`: l’ancien ID est commenté, puis réintroduit sous l’alias Poke Ball. C’est déroutant mais numériquement cohérent, car les deux noms valent 59.
- Faible — `src/data/object_events/object_event_graphics_info_pointers.h:493`, symbole `OBJ_EVENT_GFX_OW_MON`: l’ancien slot Regice est commenté puis repris par l’alias follower. L’alias vaut 201 et les entrées restent cohérentes.
