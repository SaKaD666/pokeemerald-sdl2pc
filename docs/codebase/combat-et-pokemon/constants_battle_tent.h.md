# `include/constants/battle_tent.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_tent.h`, `include/battle_tent.h`, `src/battle_tent.c`, `asm/macros/battle_tent.inc`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — les limites `TENT_MIN_LEVEL` et `TENT_STAGES_PER_CHALLENGE` ont été ajoutées dans une révision de constantes Frontier; les ensembles de fonctions sont hérités du portage pret d’origine.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header centralise les deux paramètres communs des trois Battle Tents (niveau minimum 30 et défi de trois combats) ainsi que les indices utilisés par les specials scriptés pour dispatcher les opérations propres à Verdanturf, Fallarbor et Slateport.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros de `asm/macros/battle_tent.inc` placent un index dans `gSpecialVar_0x8004`, puis appellent `CallVerdanturfTentFunction`, `CallFallarborTentFunction` ou `CallSlateportTentFunction` depuis les scripts de map.
- **Structures & état global :** aucune structure n’est déclarée dans ce header. Les indices pilotent `gSaveBlock2Ptr->frontier`, les récompenses des trois tentes, les listes de trainers/monsets, `gTrainerBattleOpponent_A` et les états temporaires de sauvegarde.
- **Fonctions clés :** aucune fonction déclarée dans le header; les tables `sVerdanturfTentFuncs`, `sFallarborTentFuncs` et `sSlateportTentFuncs` dans [`src/battle_tent.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tent.c:62) font correspondre chaque macro à un handler.
- **Interactions avec le reste du dépôt :** les macros sont utilisées par les scripts des six maps Battle Tent; [`src/battle_tower.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_tower.c:3328) utilise `TENT_MIN_LEVEL`/`TENT_STAGES_PER_CHALLENGE` pour configurer les opponents et niveaux; [`src/battle_factory.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_factory.c:417) et `battle_factory_screen.c` réutilisent aussi le niveau minimum.

```mermaid
flowchart LR
  A[Macro battle_tent] --> B[gSpecialVar_0x8004]
  B --> C{Tent concernée}
  C -->|Verdanturf| D[sVerdanturfTentFuncs]
  C -->|Fallarbor| E[sFallarborTentFuncs]
  C -->|Slateport| F[sSlateportTentFuncs]
  D --> G[Handler/prize/save/opponent]
  E --> G
  F --> G
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/battle_tent.h:10-36`, `src/battle_tent.c:105,167,222` — les trois fonctions spécial utilisent directement `gSpecialVar_0x8004` comme index des tableaux `s*TentFuncs[]` sans borne. Une valeur script/corrompue hors 0–7, 0–6 ou 0–9 peut lire hors du tableau et appeler un pointeur invalide.
- Faible — `include/constants/battle_tent.h:4-8`, `src/battle_tower.c:3378`, `src/battle_tent.c:384` — `TENT_STAGES_PER_CHALLENGE=3` est dupliquée dans les conditions de progression mais aucune garantie centrale n’empêche une modification du tableau/save challenge qui laisserait les deux tests divergents.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_tent.h:10-36` — aucune sentinelle `VERDANTURF_TENT_NUM_FUNCS`, `FALLARBOR_TENT_NUM_FUNCS` ou `SLATEPORT_TENT_NUM_FUNCS` ne définit compile-time la taille/max de chaque sous-espace.
- Faible — `asm/macros/battle_tent.inc:23-25` — `verdanturftent_setopponentgfx` est documentée « unused » et ne semble pas être placée dans un flux script actif; elle reste néanmoins dans la table de dispatch.

## 6. Code bizarre / à revoir
- Faible — `include/constants/battle_tent.h:10-36` — les trois familles réutilisent localement les mêmes nombres 0–7/0–6/0–9 avec des significations complètement différentes; les noms réduisent l’ambiguïté mais aucune structure d’enum séparée ne typifie chaque protocole.
- Faible — `include/constants/battle_tent.h:4` — `TENT_MIN_LEVEL=30` est réutilisée dans des fichiers au-delà des trois scripts Battle Tent, donc une simple modification peut affecter Battle Factory, Slateport rental mons et le Battle Tower sans dépender explicitement d’une convention commune.
