# `include/constants/battle_pyramid.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_pyramid.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — ajout récent de `BATTLE_PYRAMID_FUNC_CURRENT_LOCATION` et des trois constantes `PYRAMID_LOCATION_*` pour remplacer/documenter l’ancien `IS_IN`; aucune autre modification fonctionnelle majeure identifiée.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les tailles du Pyramid (20 étages, 10 objets par round), les hints post-combat, le nombre de trainers, la grille 16 carrés, les modes de placement des objets/trainers, les 18 IDs du spécial script, les clés données save et les deux modes/light/location.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros `pyramid_*` préparent `VAR_0x8004/8005/8006/8007` puis appellent `special CallBattlePyramidFunction`; les scripts de map utilisent les constantes de données/localisation/lumière.
- **Structures & état global :** aucune structure ici. Les macros indexent `sBattlePyramidFunctions[]`, les switches données/save, `sPostBattleTexts`, les tables floor/template et les emplacements 4×4.
- **Fonctions clés :** aucune fonction dans le header. Les familles principales sont dispatch, hints, positions, light et location.
- **Interactions avec le reste du dépôt :** [`src/battle_pyramid.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_pyramid.c:787) utilise les fonctions; [`asm/macros/battle_frontier/battle_pyramid.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/battle_pyramid.inc:1) expose les macros; `battle_pyramid_bag.c`, fieldmap/wild encounter et scripts map utilisent les clés/layout.

```mermaid
flowchart LR
  A[Macros pyramid_*] --> B[VAR_8004-8007]
  B --> C[CallBattlePyramidFunction]
  C --> D[sBattlePyramidFunctions]
  D --> E[Floor / objects / bag]
  D --> F[Streak / prize / party]
  G[PYRAMID_LOCATION_*] --> H[Current location result]
  I[HINT_*] --> J[Post-battle hint text]
```

## 4. Défauts, bugs & risques techniques
- Haute — `include/constants/battle_pyramid.h:41-59`, `src/battle_pyramid.c:835-837` — les IDs 0–17 sont dispatchés directement par `gSpecialVar_0x8004` sans borne; une valeur script invalide peut lire hors `sBattlePyramidFunctions[]`.
- Moyenne — `include/constants/battle_pyramid.h:61-67`, `src/battle_pyramid.c:864-925` — Get expose les clés 50/Open/active 50/Open (3–6), mais Set ne fournit aucun case pour ces quatre clés: elles ne peuvent pas être écrites par `PYRAMID_DATA_*`, malgré leur présence publique.
- Moyenne — `include/constants/battle_pyramid.h:9-17,19-29` — hints et modes de placement sont des suites 0–8/0–4 sans sentinelles ni validation; des valeurs corrompues peuvent atteindre les switches/tableaux comme index implicite.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_pyramid.h:47,52,56` — `GIVE_PRIZE`, `UPDATE_STREAK`, `START_MENU` sont explicitement marquées unused; leurs handlers restent présents dans la table C.
- Faible — aucune sentinelle `NUM_BATTLE_PYRAMID_FUNCS`, `NUM_PYRAMID_DATA_TYPES`, `NUM_PYRAMID_HINTS` ou `NUM_PYRAMID_OBJECT_POSITION_TYPES` ne borne les tables dérivées.

## 6. Code bizarre / à revoir
- Moyenne — `include/constants/battle_pyramid.h:61-67` — le fichier expose des clés data dupliquées: les streak/active courants (1–2) et les variantes redondantes explicites 50/Open (3–6). Le commentaire mentionne la redondance, mais Set ignore les variantes 3–6.
- Faible — `include/constants/battle_pyramid.h:41-59` — deux valeurs deviennent des protocoles historiques de noms (`IS_IN` → `CURRENT_LOCATION`) tout en conservant seulement la valeur numérique 12; le header ne garde pas d’alias legacy visible.
