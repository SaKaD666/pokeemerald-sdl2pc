# `field_effect_objects.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/field_effects/field_effect_objects.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — ajout du chargement natif des images/palettes depuis les offsets de la ROM par `FieldEffectObjects_InitRomGraphics`, afin de remplacer les assets inutilisés et conserver les templates pour SDL2/PC.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier définit les 37 templates `SpriteTemplate` utilisés par les effets visuels de l’overworld: ombres, herbes, ondulations, éclaboussures, traces, déguisements, étincelles, cendres, bulles et l’effet Rayquaza. Il contient aussi les tables d’animations, de frames et les pointeurs de données graphiques chargés depuis la ROM du jeu.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les templates sont référencés via `gFieldEffectObjectTemplatePointers[]` incluse dans `src/event_object_movement.c:486`; les sprites sont créés par `field_effect.c`, `field_effect_helpers.c`, `fldeff_misc.c` et `faraway_island.c`. Sur le port PC, `platform/rom_graphics.c:317-328` appelle `FieldEffectObjects_InitRomGraphics` après chargement de la ROM.
- **Structures & état global :** 37 templates globaux `const`, plusieurs palettes globales/statique, animations `union AnimCmd`, affine animations et `SpriteFrameImage` dont les champs `data` sont initialisés à `NULL` puis remplis depuis la ROM.
- **Fonctions clés :** `FieldEffectObjects_InitRomGraphics` affecte les 143 pointeurs/palettes de données vers leurs offsets; les callbacks spécifiques déplacent, animent ou détruisent les sprites selon l’effet; les templates sont uniquement des données de création.
- **Interactions avec le reste du dépôt :** lié à `src/data/field_effects/field_effect_object_template_pointers.h`, aux constantes `FLDEFFOBJ_*` dans `include/constants/field_effects.h:67-103`, aux palettes/OAM d’object-events et aux callbacks déclarés dans `field_effect.c`, `field_effect_helpers.c`, `fldeff_misc.h`.

```mermaid
flowchart TD
    A[ROM chargée] --> B[platform/rom_graphics.c]
    B --> C[FieldEffectObjects_InitRomGraphics]
    C --> D[Frames/palettes avec offsets ROM]
    E[FLDEFFOBJ_*] --> F[gFieldEffectObjectTemplatePointers]
    F --> G[SpriteTemplate]
    D --> G
    G --> H[CreateSprite/CreateSpriteAtEnd]
```

## 4. Défauts, bugs & risques techniques
- **Potentiellement bloquant au démarrage du port:** `FieldEffectObjects_InitRomGraphics` dépend de plusieurs offsets hexadécimaux fixes de la ROM dans `src/data/field_effects/field_effect_objects.h:1291-1436`; si la ROM chargée n’est pas exactement la version attendue ou si certains offsets sont absents, les données graphiques restent erronées sans validation locale de taille/adresse. Les ressources sont vérifiées par `platform/rom_graphics.c:317-328` sans contrôle autour de cette routine.

## 5. Oublis & parties incomplètes
- `sSpritePalette_Unused` est déclarée statique mais aucune référence locale ou externe n’est retrouvée: `src/data/field_effects/field_effect_objects.h:1289`.

## 6. Code bizarre / à revoir
- Les trois templates `UNUSED_GRASS`, `UNUSED_GRASS_2` et `UNUSED_SAND` ont des noms historiques mais restent définis, chargés depuis la ROM et appelés explicitement par `field_effect_helpers.c:909-941`.
