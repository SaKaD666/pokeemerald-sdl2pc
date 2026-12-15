# `include/constants/event_objects.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/event_objects.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout du follower Pokémon via `LOCALID_FOLLOWER`/`OBJ_EVENT_ID_FOLLOWER`, des tags palette dynamiques, de l'alias graphique Poké Ball et des options `OW_MON_*`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header est le catalogue des graphiques disponibles pour les objets visibles de l'overworld, ainsi que les identifiants locaux réservés pour l'objet caméra, le joueur, le follower et les joueurs Berry Blender. Il fournit aussi les tailles d'ombre, les traces au sol, les caractéristiques graphiques et les valeurs dynamiques `VAR_OBJ_GFX_ID_*`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les templates de cartes utilisent `OBJ_EVENT_GFX_*` dans `ObjectEventTemplate.graphicsId`; les scripts peuvent sélectionner les graphiques dynamiques; `event_object_movement.c` résout l'ID vers une structure `ObjectEventGraphicsInfo`.
- **Structures & état global :** les constantes décrivent des champs des structures `ObjectEventTemplate` et `ObjectEventGraphicsInfo` définies dans `include/global.fieldmap.h` et `include/event_object_movement.h`. Les IDs locaux sont stockés dans `ObjectEvent.localId` et ne désignent pas directement un index de `gObjectEvents[]`.
- **Fonctions clés :** aucune fonction. Les familles clés sont `OBJ_EVENT_GFX_*`, `NUM_OBJ_EVENT_GFX`/`OBJ_EVENT_GFX_VAR_*`, `SHADOW_SIZE_*`, `TRACKS_*`, `F_*`, `LOCALID_*` et les configurations follower.
- **Interactions avec le reste du dépôt :** [`event_object_movement.c`](./event_object_movement.c.md) construit les sprites et gère le follower; [`field_player_avatar.c`](./field_player_avatar.c.md) utilise les graphismes du joueur; les scripts de carte utilisent les IDs graphiques dans `data/maps/**/events.inc`; `src/data/object_events/object_event_graphics_info_pointers.h` associe les IDs aux structures graphiques.

```mermaid
flowchart LR
    A[Template map / script] --> B[graphicsId]
    B --> C[OBJ_EVENT_GFX_*]
    C --> D[ObjectEventGraphicsInfoPointers]
    D --> E[Sprite overworld]
    F[LOCALID_*] --> G[ObjectEvent.localId]
    G --> H[Références scripts / follower / caméra]
```

## 4. Défauts, bugs & risques techniques
- **Faible — plafond 1 octet du graphique et ajout de graphiques dynamiques** (`include/constants/event_objects.h:239-255`) : les ID graphiques sont codés en `u8`; `NUM_OBJ_EVENT_GFX` vaut 239 et réserve les valeurs 240–255 aux 16 variantes dynamiques. Toute nouvelle entrée statique sans migration du type ou du catalogue dépasserait ce plafond et pourrait écraser l'espace dynamique.

## 5. Oublis & parties incomplètes
- `SHADOW_SIZE_XL` est conservé comme alias de `SHADOW_SIZE_NONE` (`include/constants/event_objects.h:257-260`) ; sa valeur est définie mais le nom historique est explicitement redirigé vers le comportement « sans ombre », comme documenté dans le header.

## 6. Code bizarre / à revoir
- Les options follower sont des `#define` booléennes/visuelles dans le même header que les IDs statiques (`include/constants/event_objects.h:318-323`) : `OW_MON_POKEBALLS FALSE` désactive les Poké Balls spécifiques au follower, tandis que `OBJ_EVENT_GFX_POKE_BALL` reste lié à `OBJ_EVENT_GFX_ITEM_BALL`; cette configuration doit rester cohérente avec `event_object_movement.c` lors d'une mise à jour des followers.
