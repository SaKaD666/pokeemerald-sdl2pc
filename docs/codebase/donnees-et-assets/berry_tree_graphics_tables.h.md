# `src/data/object_events/berry_tree_graphics_tables.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/berry_tree_graphics_tables.h`, `include/constants/berry.h`, `include/constants/items.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — marquée modifiée dans le suivi, mais l’historique vérifié montre surtout des déplacements/merges du dépôt `pret`; aucun changement fonctionnel récent spécifique au SDL2 n’est confirmé.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier associe chaque baie cultivée à ses images overworld, ses slots palette et les graphiques d’objet utilisés aux différents stades de croissance. Il fournit les tables consultées par `SetBerryTreeGraphics` lors de l’apparition, du rafraîchissement et des animations des arbres à baies.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/event_object_movement.c:719`; `SetBerryTreeGraphics` lit le stade et l’ID de baie à `src/event_object_movement.c:2081-2102`, puis configure le graphicsId, les images, la palette et l’animation.
- **Structures & état global :** les pic tables sont des tableaux `SpriteFrameImage`; les palettes sont des tableaux u8 donnant les slots pour les cinq phases actives; les pointeurs indexés sont construits avec `ITEM_*_BERRY - FIRST_BERRY_INDEX`.
- **Fonctions clés :** aucune fonction locale. Les tables clés sont `gBerryTreePicTablePointers`, `gBerryTreePaletteSlotTablePointers` et `gBerryTreeObjectEventGraphicsIdTablePointers`; les tables d’IDs distinguent les premiers stades des stades tardifs.
- **Interactions avec le reste du dépôt :** dépend des constantes berry et item, des ressources `gObjectEventPic_*BerryTree`, des OAM de la catégorie object events et de `SetBerryTreeGraphics` dans `src/event_object_movement.c`.

```mermaid
flowchart LR
    Save[Berry tree + type + stage] --> Getter[GetBerryType/Stage]
    Getter --> Pic[gBerryTreePicTablePointers]
    Getter --> Pal[gBerryTreePaletteSlotTablePointers]
    Getter --> Gfx[gBerryTreeObjectEventGraphicsIdTablePointers]
    Pic --> Sprite[Sprite overworld]
    Pal --> Sprite
    Gfx --> Sprite
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié. Les 43 baies réelles de Cheri à Enigma sont couvertes dans les pointeurs pic/palette/graphics. Chaque palette présente cinq entrées correspondant aux phases utilisées après décrémentation du stage 1–5.

## 5. Oublis & parties incomplètes
- Faible — `src/data/object_events/berry_tree_graphics_tables.h:562-564`, symboles `ITEM_UNUSED_BERRY_*`: trois baies inutilisées ont seulement une entrée graphicsId et ne disposent pas de pic/palette dédiée dans les tables principales. Elles sont explicitement conservées comme cases vides/réaffectées; aucun appel réaliste aux baies inutilisées n’a été confirmé.

## 6. Code bizarre / à revoir
- Faible — `src/data/object_events/berry_tree_graphics_tables.h:425-469`, symboles `gBerryTreePicTablePointers`, `gBerryTreePaletteSlotTablePointers`: plusieurs baies partagent volontairement des frames/palettes identiques (Razz/Bluk, Mago/Nanab, Iapapa/Pinap, etc.), ce qui est compact mais rend difficile de distinguer les ressources propres des alias visuels.
