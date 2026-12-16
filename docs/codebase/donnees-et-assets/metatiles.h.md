# `metatiles.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/tilesets/metatiles.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — le fichier est ajouté/certainement porté dans sa forme C par les travaux de conversion des tilesets du fork; `git log` le fait apparaître comme création lors de la conversion `tilesets.s` vers C.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier expose les données binaires des métatiles et leurs attributs pour tous les tilesets primaires et secondaires. Chaque métatile contient huit références de tiles; les attributs fournissent comportement, collision et données associées utilisées par le moteur de cartes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par `src/tilesets.c:7` avec les autres données de tileset. `headers.h` associe chaque `gTileset_*` à ses tableaux `gMetatiles_*` et `gMetatileAttributes_*`.
- **Structures & état global :** 70 paires de tableaux `u16` sont déclarées. Chaque fichier `metatiles.bin` contient les IDs de tiles composant les métatiles; `metatile_attributes.bin` contient un mot d'attribut par métatile.
- **Fonctions clés :** Le fichier ne contient aucune fonction. `INCBIN_U16` incorpore les fichiers binaires en tableaux ROM natifs consommés directement par les accès du moteur de cartes.
- **Interactions avec le reste du dépôt :** Référencé par `src/data/tilesets/headers.h` et utilisé via `struct Tileset` dans `include/global.fieldmap.h:64-76`. Les layouts de cartes sélectionnent les paires primaire/secondaire; les fonctions de map grid lisent les attributs et métatiles pour collision/terrain.

```mermaid
flowchart LR
    A[metatiles.bin] --> B[gMetatiles_*]
    C[metatile_attributes.bin] --> D[gMetatileAttributes_*]
    B --> E[struct Tileset]
    D --> E
    E --> F[Fieldmap / collision / rendering]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié. Les 70 paires vérifiées ont un rapport de taille cohérent: chaque métatile de 8 mots possède un mot d'attribut, et aucun des 140 fichiers binaires référencés n'est absent.

## 5. Oublis & parties incomplètes
Rien à signaler. Toutes les références `gMetatiles_*`/`gMetatileAttributes_*` utilisées par `headers.h` disposent d'une paire déclarée dans ce fichier.

## 6. Code bizarre / à revoir
Rien à signaler. Les tableaux INCBIN n'indiquent pas leur taille en type C, ce qui est une convention de pokeemerald; la cohérence est imposée par les fichiers binaires générés et les tests manuels de tailles effectués.