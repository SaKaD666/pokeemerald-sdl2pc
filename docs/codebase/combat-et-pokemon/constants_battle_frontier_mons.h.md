# `include/constants/battle_frontier_mons.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_frontier_mons.h`, `src/data/battle_frontier/battle_frontier_mons.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu — aucun changement fonctionnel récent n’apparaît dans les cinq derniers commits; le catalogue provient du code pret historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient les 882 identifiants numériques des équipes Pokémon disponibles dans la Battle Frontier. Chaque identifiant désigne un ensemble moves/objet/EV/nature dans `gBattleFrontierMons`, utilisé par les modes Tower, Dome, Palace, Factory, Pike/Pyramid et les Battle Tents.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les constantes sont utilisées à la compilation comme index de `gBattleFrontierMons` et dans les plages de génération des défis; les records sont créés depuis `src/data/battle_frontier/battle_frontier_mons.h`.
- **Structures & état global :** les données sont un tableau `const struct FacilityMon gBattleFrontierMons[NUM_FRONTIER_MONS]`; chaque entrée contient espèce, quatre moves, itemTableId, EV spread et nature.
- **Fonctions clés :** aucune fonction dans le header. Les familles clés sont les groupes de faibles à haut niveau, les variantes `_1` à `_10`, `FRONTIER_MONS_HIGH_TIER` et `NUM_FRONTIER_MONS`.
- **Interactions avec le reste du dépôt :** les IDs alimentent [`battle_factory.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_factory.c), les autres modules Battle Frontier et [`battle_frontier_mons.h`](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_frontier/battle_frontier_mons.h).

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/battle_frontier_mons.h:849,897`, `src/battle_factory.c:186-189` — `NUM_FRONTIER_MONS=882` est cohérent avec les 882 entrées vérifiées, mais les grandes plages sont codées manuellement; toute insertion en milieu de liste décale tous les IDs suivants sans mécanisme de contrôle.
- Faible — `include/constants/battle_frontier_mons.h:849` — `FRONTIER_MONS_HIGH_TIER=849` est à la fois un identifiant de mon (`LATIOS_8`) et une borne conceptuelle; les commentaires et le nom ne garantissent pas que tous les consommateurs interprètent « >849 » comme le tier attendu.

## 5. Oublis & parties incomplètes
- Aucun fichier numérique manquant détecté entre les désignateurs: les valeurs vérifiées vont de 0 à 881, et les 882 entrées du tableau sont présentes avec un index désigné.
- Faible — les grands blocs de variantes `_5.._10` sont mécaniquement répétitifs et ne disposent pas d’assertions de continuité dans le dépôt.

## 6. Code bizarre / à revoir
- Moyenne — `include/constants/battle_frontier_mons.h:4-897` — 882 constantes sont assignées numériquement une à une dans un header; l’ordre sert de contrat durable pour chaque tableau Frontier et est extrêmement sensible aux ajouts DLC/modernisation.
- Faible — `include/constants/battle_frontier_mons.h:849-895` — le même Pokémon peut avoir jusqu’à dix variantes tierées (`_1`..`_10`) regroupées en blocs dispersés plutôt que générées depuis une matrice espèce/tier.
