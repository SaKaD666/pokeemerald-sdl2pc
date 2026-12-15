# `mirage_tower.c`

## 1. Carte d'identité
- **Fichiers :** `include/mirage_tower.h`, `src/mirage_tower.c`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui — après la fusion `pret`, le commit `a735b6e587` a supprimé les anciens branches GBA autour du rendu; les fonctions principales conservent les modifications larges de fusion du port.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module gère la présence animée de la Mirage Tower sur Route 111, son effet de pulsation, son effondrement, la chute du joueur, la disparition des métatuiles visibles, la désintégration du BG et la chute/désintégration du fossile restant.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetMirageTowerVisibility` est appelé depuis les scripts/transitions de Route 111. Les specials `DoMirageTowerCeilingCrumble`, `StartPlayerDescendMirageTower`, `StartMirageTowerDisintegration` et `StartMirageTowerFossilFallAndSink` lancent les tâches depuis `data/specials.inc`. `ClearMirageTowerPulseBlendEffect` est appelé par les transitions d'overworld.
- **Structures & état global :** Structure `MirageTowerPulseBlend` avec `PulseBlend`; tableaux statiques de métatuiles, positions de gravats et assets; buffers EWRAM pour le BG/tiles, l'animation du fossile, les offsets de shake et le PulseBlend. `sDebug_DisintegrationData[8]` conserve des valeurs de debug jamais utilisées hors mises à jour locales.
- **Fonctions clés :** `SetMirageTowerVisibility` choisit aléatoirement la tour et réagit au flag forcé; les fonctions PulseBlend chargent/déchargent l'effet; `DoMirageTowerCeilingCrumble` crée 16 sprites et une tâche de shake; `InitMirageTowerShake` remplace le fond; `DoMirageTowerDisintegration` efface progressivement les tuiles; `Task_FossilFallAndSink` anime/désintègre le fossile; `UpdateDisintegrationEffect` modifie les pixels/tiles 4bpp aléatoires.
- **Interactions avec le reste du dépôt :** Scripts Route111/Mirage Tower, `src/overworld.c`, `src/event_object_movement.c`, `src/field_camera.c`, `src/palette_util.c`, `src/sprite.c`, `src/task.c`, registre GPU/BG, assets graphics/misc et metatiles Mirage Tower.

```mermaid
stateDiagram-v2
    [*] --> Visibility
    Visibility --> PulseBlend: visible
    Visibility --> Hidden: non visible
    VisibleScript --> CeilingCrumble
    CeilingCrumble --> ScreenShake
    ScreenShake --> Disintegration
    Disintegration --> TowerHidden
    TowerHidden --> FossilFall
    FossilFall --> FossilSink
    FossilSink --> [*]
```

## 4. Défauts, bugs & risques techniques
- Risque d'allocation confirmé dans `TryStartMirageTowerPulseBlendEffect` (`src/mirage_tower.c:270-286`): `AllocZeroed` n'est pas vérifié avant `InitPulseBlend(&sMirageTowerPulseBlend->pulseBlend)`. Une faiblesse mémoire peut déréférencer `NULL`.
- `PlayerDescendMirageTower` ignore le booléen de `TryGetObjectEventIdByLocalIdAndMap` (`src/mirage_tower.c:345-360`), puis indexe `gObjectEvents[objectEventId]` sans vérifier `OBJECT_EVENTS_COUNT`.
- `Task_FossilFallAndSink` alloue plusieurs structures/buffers dans `src/mirage_tower.c:711-720` sans aucune vérification; crée ensuite un sprite dans `src/mirage_tower.c:721-736` sans vérifier `MAX_SPRITES`. Un échec peut déréférencer des pointeurs/buffers null ou `gSprites[MAX_SPRITES]`.
- Dans `DoMirageTowerDisintegration`, chaque entrée du tableau `sFallingTower[index].disintegrateRand` est allouée séparément sans vérification (`src/mirage_tower.c:600-620`).

## 5. Oublis & parties incomplètes
- `sDebug_DisintegrationData[8]` est écrit mais jamais lu dans `src/mirage_tower.c:261-264,783-813`; il est explicitement conservé pour debug et ne sert pas à l'effet.
- `sFossil_Pal` est déclarée mais commentée `Unused` dans `src/mirage_tower.c:61`; le fossile utilise d'autres templates/palettes.
- La désallocation de tous les allocations locales n'est pas centralisée en cas d'interruption; une fuite est possible si une tâche est détruite/tornée hors de son chemin normal.

## 6. Code bizarre / à revoir
- `UpdateDisintegrationEffect` conserve `sDebug_DisintegrationData` pour huit transformations intermédiaires dans `src/mirage_tower.c:782-813`, notamment des valeurs déjà disponibles dans les variables locales.
- Le commentaire en ligne 463 indique que les gravats utilisent la palette du joueur par index 11; le choix peut changer selon le genre, comme documenté dans `src/mirage_tower.c:461-467`.
- Plusieurs tâches sont des machines à états basées sur `tState`, dont les états sont décrits par nombres magiques plutôt que des enums dans `src/mirage_tower.c:554-700,706-759`.
