# `global.fieldmap.h`

## 1. Carte d'identité
- **Fichiers :** `include/global.fieldmap.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (palettes saisonnières `palettesSummer`/`palettesAutumn`/`palettesWinter` dans `struct Tileset`, champ `extra.mon` pour les followers Pokémon dans `struct ObjectEvent`, `FOLLOWER_INVISIBLE_FLAGS`, `uintptr_t offset` dans `struct MapConnection`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Header fondamental inclus par `include/global.h` qui définit toutes les structures de données de la carte overworld (tilesets, layouts, événements, connexions, en-tête de carte), des objets d'événement (`ObjectEvent`, `ObjectEventTemplate`, `ObjectEventGraphicsInfo`), de l'avatar joueur (`PlayerAvatar`) et de la caméra (`Camera`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fichier déclaratif inclus via [`global.h`](global.h.md) dans la quasi-totalité des unités de compilation.
- **Structures & état global :**
  - `gObjectEvents[OBJECT_EVENTS_COUNT]` (`include/global.fieldmap.h:392`) : tableau des événements objets actifs sur la carte.
  - `gSelectedObjectEvent` (`include/global.fieldmap.h:393`), `gMapHeader` (`include/global.fieldmap.h:394`), `gPlayerAvatar` (`include/global.fieldmap.h:395`), `gCamera` (`include/global.fieldmap.h:396`).
  - `struct Tileset` (`include/global.fieldmap.h:64-77`) : inclut les pointeurs de palettes saisonnières ajoutés par le fork.
  - `struct ObjectEvent` (`include/global.fieldmap.h:203-271`) : état d'un PNJ/objet/follower sur la carte.
- **Macros clés :**
  - `PACK_METATILE` / `UNPACK_METATILE`, `PACK_COLLISION` / `UNPACK_COLLISION`, `PACK_ELEVATION` / `UNPACK_ELEVATION` (`include/global.fieldmap.h:23-28`).
  - `PACK_BEHAVIOR` / `UNPACK_BEHAVIOR`, `PACK_LAYER_TYPE` / `UNPACK_LAYER_TYPE` (`include/global.fieldmap.h:44-47`).
  - `FOLLOWER_INVISIBLE_FLAGS` (`include/global.fieldmap.h:315-316`).
- **Interactions avec le reste du dépôt :**
  - Inclus par [`global.h`](global.h.md) et consommé par [`fieldmap.c`](fieldmap.c.md), `overworld.c`, `event_object_movement.c`, etc.

## 4. Défauts, bugs & risques techniques
- **Troncature de l'espèce des followers à 10 bits :** `include/global.fieldmap.h:264` (`u16 species:10; // 1024 species`) ne peut stocker que les espèces `0..1023`, alors que le fork a étendu `NUM_SPECIES` à 1667. Tout Pokémon follower dont l'ID d'espèce est `>= 1024` aura son `species` tronqué dans `ObjectEvent.extra.mon.species`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler.
