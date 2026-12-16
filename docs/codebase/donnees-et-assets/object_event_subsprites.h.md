# `src/data/object_events/object_event_subsprites.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/object_event_subsprites.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — ajout du support large overworld, nouveaux formats géométriques, variantes follower/grass et remplacement de formes codées en dur par les macros `SUBSPRITE_*`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier contient les tables OAM découpées en sous-sprites utilisées pour représenter les object events. Selon l’élévation, la réflexion ou l’herbe, il sélectionne les sous-sprites visibles, leurs positions, leurs offsets de tiles et leurs priorités.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les tableaux sont référencés par `ObjectEventGraphicsInfo.subspriteTables` et appliqués aux sprites via `SetSubspriteTables()` dans le moteur de sprites.
- **Structures & état global :** 66 blocs `Subsprite`, 15 tables `SubspriteTable` principales, et plusieurs variantes sous `LARGE_OW_SUPPORT`; les indices correspondent à cinq états environnants (réflexion/élévation/grass/hot springs).
- **Fonctions clés :** aucune fonction locale. Les macros `SUBSPRITE_TABLE_ENTRY` et `SUBSPRITE_SHAPE` évitent la répétition des compteurs et des champs shape/size.
- **Interactions avec le reste du dépôt :** consommé par `object_event_graphics_info.h`, `object_event_graphics_info_followers.h`, `CopyObjectGraphicsInfoToSpriteTemplate`, `SetSubspriteTables` et les traitements elevation/reflection/grass.

```mermaid
flowchart LR
    GraphicsInfo --> SubspriteTable[SubspriteTable]
    SubspriteTable --> Elevation[Index elevation/état]
    Elevation --> Subsprites[Tableaux Subsprite]
    Subsprites --> OAM[Compositing sprite GBA/SDL]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après vérification structurale des 66 blocs: les positions sont des entiers s8, les offsets sont des valeurs 10-bit et les dimensions restent dans les formes GBA prévues. Aucun dépassement évident n’a été trouvé dans les blocs statiques.

## 5. Oublis & parties incomplètes
- Faible — `src/data/object_events/object_event_subsprites.h:83,179,275`, symboles `sOamTables_16x16`, `sOamTables_16x32`, `sOamTables_32x32`: l’entrée index 0 est un `{}` vide, cohérente avec le fait que l’élévation ou l’état 0 représente une absence/réflexion, mais aucune constante nommée ne documente ce contrat localement.

## 6. Code bizarre / à revoir
- Faible — `src/data/object_events/object_event_subsprites.h:1419-2896`, bloc `LARGE_OW_SUPPORT`: l’extension large overworld est conditionnée par `TRUE` (`include/constants/event_objects.h:323`) et ajoute des variantes nombreuses autour des 64x64, avec plusieurs commentaires sur followers/grass. La taille est utile, mais la matrice de variantes mérite une validation d’automatisation pour éviter des offsets incohérents lors d’ajouts futurs.
