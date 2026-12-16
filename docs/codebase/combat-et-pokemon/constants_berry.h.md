# `include/constants/berry.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/berry.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — l’historique ajoute les IDs nommés des pieds de baie et corrige les deux IDs de Route 102; les firmesses, saveurs et stades viennent d’une base pret plus ancienne.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header centralise les types de fermeté, les cinq saveurs, les états de croissance des pieds de baie et les identifiants des 89 emplacements nommés. Il fournit aussi `BERRY_TREES_COUNT=128`, dimension réelle du tableau de sauvegarde.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts et fonctions world utilisent les macros pour planter, arroser, faire pousser ou retirer des baies; les objets du world passent un `BERRY_TREE_*` qui est utilisé comme index dans `gSaveBlock1Ptr->berryTrees`.
- **Structures & état global :** les constantes indexent `struct BerryTree berryTrees[BERRY_TREES_COUNT]` dans [`include/global.h`](/home/sakad/Botis/pokeemerald-sdl2pc/include/global.h:1081). Les stades pilotent les transitions de `BerryTreeGrow` et les états visuels des object events.
- **Fonctions clés :** aucune fonction déclarée; les consommateurs principaux sont `ClearBerryTrees`, `BerryTreeGrow`, `PlantBerryTree`, `GetBerryTypeByBerryTreeId` et `GetStageByBerryTreeId` dans [`src/berry.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/berry.c:1044).
- **Interactions avec le reste du dépôt :** [`asm/macros/event.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/event.inc:1183) expose les IDs aux scripts; [`src/event_object_movement.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/event_object_movement.c:2089) utilise les stades pour l’affichage; les modules Berry Blender/Pokéblock utilisent `FLAVOR_COUNT`.

```mermaid
flowchart LR
  A[BERRY_TREE_*] --> B[Index berryTrees]
  C[BERRY_STAGE_*] --> D[BerryTreeGrow / animation]
  E[FLAVOR_*] --> F[Berry Blender / Pokeblocks]
  B --> G[gSaveBlock1Ptr->berryTrees]
  D --> G
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/berry.h:35-130`, `src/berry.c:994-996,1138-1149` — aucun garde sur les IDs des pieds de baie dans le header ni dans `GetBerryTreeInfo`/les getters; des IDs hors 0–127 peuvent dépasser `gSaveBlock1Ptr->berryTrees`, tandis que l’ID 0 n’est pas représenté par une constante `BERRY_TREE_*` et que les IDs 90–127 sont réservés mais non nommés.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/berry.h:94` — `BERRY_TREE_UNUSED=57` est explicitement conservé comme emplacement non utilisé sans objet/map actif identifiable.
- Faible — `include/constants/berry.h:128-130` — le tableau contient 128 slots alors que seuls les IDs 1–89 sont nommés; les 38 slots restants sont implicitement réservés sans commentaire ou sentinelle plus explicite.

## 6. Code bizarre / à revoir
- Faible — `include/constants/berry.h:38-126` — les 89 constantes sont une liste manuelle ordonnée par parcours cartographique plutôt qu’une énumération reconstruite à partir des positions des objets; toute insertion/decalage doit rester synchronisée avec les scripts et sauvegardes existantes.
- Faible — `include/constants/berry.h:26` — `BERRY_STAGE_SPARKLING=255` est hors de la séquence normale 0–5 et a un traitement d’état spécial via les object events; aucun enum typé ne documente cette valeur sentinelle.
