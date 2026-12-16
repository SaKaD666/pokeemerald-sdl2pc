# `src/data/object_events/base_oam.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/base_oam.h`, `include/gba/types.h`, `include/global.fieldmap.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — l’entrée est marquée modifiée dans le suivi, mais l’historique vérifié ne montre aucun changement de contenu depuis son déplacement en 2020; seuls les droits du fichier ont changé en 2021.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce petit fichier fournit les huit configurations OAM de base utilisées par les sprites des objets d’événement et les field effects. Elles fixent uniquement la forme, la taille et la priorité vidéo des sprites; les champs dynamiques tels que tile, palette, position, retournement et mode affine restent configurés par les templates et la machine sprites.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** le fichier est inclus dans `src/event_object_movement.c:489`; les pointeurs sont ensuite captés par `ObjectEventGraphicsInfo.oam` dans `include/global.fieldmap.h:286`, puis copiés dans les templates/sprites durant la création des objets.
- **Structures & état global :** les huit objets sont des `const struct OamData`. `struct OamData` encode les champs GBA par bitfields: y, modes, shape, x, size, tile, priority et palette (`include/gba/types.h:62-75`).
- **Fonctions clés :** aucune fonction. Les huit symboles sont: 8x8, 16x8, 16x16, 32x8, 64x32, 16x32, 32x32 et 64x64. Tous règlent `.priority = 2`.
- **Interactions avec le reste du dépôt :** les pointeurs sont largement repris par `src/data/object_events/object_event_graphics_info.h` pour personnages/objets et par `src/data/field_effects/field_effect_objects.h` pour les effets de terrain. `src/fldeff_misc.c:310` utilise aussi le format 32x8.

```mermaid
flowchart LR
    Base[base_oam.h] --> Graphics[ObjectEventGraphicsInfo / field effects]
    Graphics --> Sprite[SpriteTemplate / OAM GBA]
    Sprite --> Native[Sprite SDL2 natif / rendu]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture intégrale et vérification des huit formes contre les macros GBA (`include/gba/types.h:109-125`) ainsi que de leurs usages principaux. Les champs non initialisés restent les valeurs zéro attendues de `struct OamData` (affineMode, objMode, mosaic, bpp, tileNum, paletteNum).

## 5. Oublis & parties incomplètes
- Rien à signaler. Il n’y a aucune forme OAM manquante directement déclarée par ce fichier: les huit variantes définies sont toutes des dimensions valides selon les tables GBA.

## 6. Code bizarre / à revoir
- Rien à signaler. La priorité 2 est systématiquement identique dans les huit entrées et correspond à une donnée constante de base plutôt qu’à un emplacement modifiable localement.
