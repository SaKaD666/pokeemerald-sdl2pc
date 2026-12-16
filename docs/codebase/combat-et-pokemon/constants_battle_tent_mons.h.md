# `include/constants/battle_tent_mons.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_tent_mons.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — les constantes ont été ajoutées au fork par une révision 2020 pour nommer les indices des tables Battle Tent; aucune modification SDL2 spécifique n’est visible.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header donne les indices nommés des Pokémon disponibles dans les trois Battle Tents: 70 entrées Slateport, 45 Verdanturf et 45 Fallarbor. Ces indices servent de clés dans les tableaux `FacilityMon` et permettent aux fonctions de génération/rental des tentes de sélectionner les ensembles mon.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les tableaux sont lus lors de la génération initiale des locations de rente Slateport, lors de la sélection des opponents des trois tents et pendant les processus Frontier qui utilisent `gFacilityTrainerMons`.
- **Structures & état global :** les macros ne définissent aucune structure. Elles indexent les tableaux `const struct FacilityMon gSlateportBattleTentMons`, `gVerdanturfBattleTentMons` et `gFallarborBattleTentMons` déclarés dans [`src/data/battle_frontier/battle_tent.h`](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_frontier/battle_tent.h:754).
- **Fonctions clés :** aucune fonction déclarée dans ce header; `NUM_*_TENT_MONS` borne le modulo aléatoire dans [`GenerateInitialRentalMons`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tent.c:313) et dimensionne les trois tableaux Frontier.
- **Interactions avec le reste du dépôt :** [`src/battle_tent.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tent.c:300) inclut ce header et pointe `gFacilityTrainerMons` vers les tables correspondantes; [`src/battle_tower.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tower.c:3332) inclut le même header pour le dispatch des parties tent;

```mermaid
flowchart LR
  A[Nom SLATEPORT_TENT_MON_*] --> B[Index 0..69]
  C[Nom VERDANTURF_TENT_MON_*] --> D[Index 0..44]
  E[Nom FALLARBOR_TENT_MON_*] --> F[Index 0..44]
  B --> G[gSlateportBattleTentMons]
  D --> H[gVerdanturfBattleTentMons]
  F --> I[gFallarborBattleTentMons]
  G --> J[GenerateInitialRentalMons]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte: les trois catalogues sont continus de 0 à 69/44/44 sans trou ni doublon, et une comparaison automatisée confirme que les 70, 45 et 45 labels du header ont tous une entrée correspondante dans les tableaux `FacilityMon` associés.

## 5. Oublis & parties incomplètes
- Rien à signaler: les compteurs `NUM_*_TENT_MONS` correspondent aux dimensions réelles des trois tableaux; il n’y a pas de TODO, stub ou définition absente dans ce fichier.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_tent_mons.h:4-171` — les trois catalogues sont copiés comme trois suites numériques indépendantes avec suffixes `_1/_2` manuels; toute insertion doit être répercutée dans les labels, le compteur et l’index désigné du tableau data pour éviter un décalage silencieux.
- Faible — `include/constants/battle_tent_mons.h:4-171` — les noms décrivent aussi une variante mon (`_1`, `_2`) mais pas leur provenance exacte dans `FacilityMon.moves/itemTableId/evSpread`; la correspondance réelle reste distribuée dans `src/data/battle_frontier/battle_tent.h`.
