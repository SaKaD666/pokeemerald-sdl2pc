# `metatile_labels.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/metatile_labels.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Modifié — l'historique contient principalement des ajouts, nettoyages de commentaires et réorganisations héritées de `pret`; aucune modification propre récente distinguable face à `origin/battle` n'ajoute de comportement au fork.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier contient 692 constantes symboliques associées aux numéros de métatiles des différents tilesets. Il permet aux scripts C et assembleur de désigner des portes, ponts, glaces, sols fissurés, bases secrètes, escaliers et décorations par un nom lisible au lieu d'une valeur hexadécimale.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les macros sont incluses via des `.c`, `.s` et `.inc` qui manipulent ou comparent des métatiles. Elles remplacent les valeurs numériques lors de la compilation avec les identifiants produits par les tilesets/data maps.
- **Structures & état global :** Aucun état global. Les macros sont regroupées par commentaires de tileset (`gTileset_*`) et utilisent des valeurs hexadécimales de métatile locales à chaque tileset.
- **Fonctions clés :** Le header ne contient aucune fonction. Les principaux consommateurs sont les fonctions de terrain dans `field_tasks.c`, `field_door.c`, `secret_base.c`, `fldeff_cut.c`, `fldeff_misc.c`, `mirage_tower.c`, `field_specials.c`, `rotating_tile_puzzle.c` et les scripts assembleur de cartes.
- **Interactions avec le reste du dépôt :** Relié directement aux données de tilesets, aux IDs stockés dans `gMapHeader.mapLayout`/grilles de métatiles et au catalogue `metatile_behaviors.h`. Les labels ne modifient pas le comportement eux-mêmes; ils fournissent les indices utilisés par les tests comportementaux.

```mermaid
flowchart LR
    A[metatile_labels.h: METATILE_*] --> B[Scripts C/S] 
    B --> C[MapGridGetMetatileId]
    C --> D[Comparaisons/animations/remplacements]
    E[metatile_behaviors.h] --> D
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et vérification automatisée des macros. Les 692 définitions sont des noms uniques avec une valeur hexadécimale valide. Les nombres dupliqués entre tilesets sont attendus puisqu'ils représentent des positions locales différentes; ils ne sont pas comparables globalement sans tenir compte du tileset courant.

## 5. Oublis & parties incomplètes
Rien à signaler. Les macros sont un catalogue de données asset; le header ne déclare aucun stub ni registre requis au runtime.

## 6. Code bizarre / à revoir
- Faible — le fichier contient 692 valeurs sans mécanisme de vérification automatique reliant un label au tileset réel dans lequel il est utilisé (`include/constants/metatile_labels.h:1-790`). Une macro peut rester correcte syntaxiquement mais être employée avec le mauvais tileset courant; les autres fichiers doivent donc respecter les commentaires `gTileset_*`.
