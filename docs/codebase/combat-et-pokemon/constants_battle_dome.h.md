# `include/constants/battle_dome.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_dome.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu — aucun changement fonctionnel récent n’est identifiable dans les cinq derniers commits; les ajouts visibles restent principalement historiques.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header décrit les rondes du tournoi Dome, les IDs du dispatch script, les champs sauvegardés, les états de sélection du tree, les cartes d’info, les textes de résultats, les catégories de style de combat et les points attribués aux catégories de moves.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les constantes sont utilisées par `battle_dome.c`, les scripts/macros Frontier, les affichages UI du bracket et les tables de styles/moves.
- **Structures & état global :** aucune variable n’est déclarée ici. `DOME_TOURNAMENT_TRAINERS_COUNT` vient de `include/global.h` et sert les tableaux dome; `DOME_DATA_*` sélectionne les champs de `gSaveBlock2Ptr->frontier`; les IDs cards/tree pilotent l’interaction UI.
- **Fonctions clés :** aucune fonction; familles clés: rondes, dispatch, champs Dome, infos tourney, textes, move-points et 32 styles.
- **Interactions avec le reste du dépôt :** utilisée par [`battle_dome.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_dome.c), [`asm/macros/battle_frontier/battle_dome.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/battle_dome.inc), les scripts Battle Dome et [`include/global.h`](/home/sakad/Botis/pokeemerald-sdl2pc/include/global.h:416).

## 4. Défauts, bugs & risques techniques
- Haute — `include/constants/battle_dome.h:16-38`, `src/battle_dome.c:2144-2147` — `BATTLE_DOME_FUNC_*` couvre 0–22, mais `CallBattleDomeFunction` indexe `sBattleDomeFunctions[gSpecialVar_0x8004]` sans borne. Un special externe invalide peut lire hors table.
- Moyenne — `include/constants/battle_dome.h:40-50`, `src/battle_dome.c:2170-2235` — `DOME_DATA_*` est dispatché par `gSpecialVar_0x8005` sans branche default dans Get/Set; une clé inconnue laisse silencieusement des valeurs inchangées ou non définies.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_dome.h:154-161` — `DOME_BATTLE_STYLE_UNUSED1/2/3/4` restent réservés; 1–3 sont présents avec des messages échantillons et 4 est explicitement exclu dans `battle_dome.c`.
- Faible — `include/constants/battle_dome.h:11` — `DOME_TOURNAMENT_MATCHES_COUNT` dépend d’une macro définie dans `global.h`; le header laisse elle-même cette dépendance implicite/commentée.

## 6. Code bizarre / à revoir
- Moyenne — `include/constants/battle_dome.h:146-161` — 32 styles sont énumérés avec plusieurs styles réservés/unused et un style explicitement considéré unreachable; l’ordre sert à indexer les tableaux de seuils et textes, donc ajouter/supprimer une valeur décale des interfaces multiples.
- Faible — `include/constants/battle_dome.h:52-66` — les constantes UI tree/card mélangent des modes d’affichage, des IDs de sélection et des directions de clavier dans plusieurs séries numériques différentes, toutes implictement transmises dans `gSpecialVar`/structures locales.
