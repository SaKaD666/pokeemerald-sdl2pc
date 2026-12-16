# `include/constants/battle_frontier.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_frontier.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu — aucun changement fonctionnel récent n’apparaît dans les cinq derniers commits; le contenu est essentiellement pret historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header est le catalogue central des IDs Battle Frontier: facilities, modes de combat, statuts de challenge, battles spéciales, limites de points/streak/niveau, positions du Ranking Hall/TV/maniac, paris du gambler, spreads EV et items admissibles.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** macros incluses lors de la compilation des modules Frontier, scripts/maps et tables de moniteurs/items.
- **Structures & état global :** aucune variable n’est déclarée. Les IDs servent à indexer les tableaux de streak, show TV, hall, maniac et les listes d’items; `FRONTIER_CHALLENGE(facility, mode)` combine un facility dans les 8 bits hauts et son mode dans les 8 bits bas.
- **Fonctions clés :** aucune fonction. Families clés: facilities/modes, statuts challenge, battles speciales, ranking/TV/gambler et `BATTLE_FRONTIER_ITEM_*`.
- **Interactions avec le reste du dépôt :** utilisée largement par `battle_setup.c`, `battle_tower.c`, les autres fichiers `battle_*`, `frontier_util.c`, `field_specials.c`, `tv.c`, `record_mixing.c`, `trainer_card.c` et les données/maps Frontier.

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/battle_frontier.h:5-20` — les identifiants 7–9 de facilities réutilisent `VAR_FRONTIER_FACILITY` pour des contextes hors Frontier; les valeurs ne sont pas séparées d’un enum commun, donc un dispatch utilisant la plage 0–6 sans exclure 7–9 peut accepter un contexte hors-subsystem.
- Moyenne — `include/constants/battle_frontier.h:100-190` — la liste `BATTLE_FRONTIER_ITEM_*` comporte 63 IDs artificiels indépendants des IDs `ITEM_*`. Toute insertion dans la table de données ou liste de scripts peut décrocher l’index sans validation centrale.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_frontier.h:45-47` — la macro `FRONTIER_STAGES_PER_CHALLENGE=7` comporte une exception documentée Dome/Pike, mais aucun tableau central ne garantit que chaque facility respecte sa durée réelle.
- Rien à signaler pour les modes 0–3 ou les statuts 1–4: ils sont largement reflétés dans les modules Facility.

## 6. Code bizarre / à revoir
- Moyenne — `include/constants/battle_frontier.h:66-91` — Ranking Hall, Frontier Maniac et Frontier TV utilisent chacun des systèmes d’indices indépendants pour les mêmes facilities (0–10, 1–13). Les correspondances sont humaines et peuvent diverger lors d’ajouts.
- Faible — `include/constants/battle_frontier.h:5` — `FRONTIER_CHALLENGE` encode facility/mode dans un u16 via shifts/mask implicites sans helper inverse central ni validation de plage.
