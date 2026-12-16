# `include/constants/battle_factory.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_factory.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu — aucun changement fonctionnel récent n’apparaît dans les cinq derniers commits; le header provient de l’implémentation pret historique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les huit styles de combat du Battle Factory, les IDs des handlers script et les trois clés de données sauvegardées pour streak, activité du streak et swaps de rental.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les styles servent à classifier les moves d’une équipe; les handlers pilotent initialisation, sauvegarde, choix/échange des rentals, génération des adversaires et restauration des objets tenus.
- **Structures & état global :** aucune variable n’est déclarée. Les IDs servent `gSpecialVar_0x8004/8005/8006`; les styles alimentent `gSpecialVar_Result` et les tables `sMoveStyles`/`sRequiredMoveCounts`.
- **Fonctions clés :** aucune fonction; familles `FACTORY_STYLE_*`, `BATTLE_FACTORY_FUNC_*`, `FACTORY_DATA_*`.
- **Interactions avec le reste du dépôt :** utilisée par [`battle_factory.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_factory.c), [`battle_factory_screen.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_factory_screen.c), les scripts Factory et les macros [`asm/macros/battle_frontier/battle_factory.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/battle_factory.inc).

## 4. Défauts, bugs & risques techniques
- Haute — `include/constants/battle_factory.h:13-28`, `src/battle_factory.c:193-195` — `BATTLE_FACTORY_FUNC_*` couvre 0–16 mais `CallBattleFactoryFunction` utilise `gSpecialVar_0x8004` directement comme index sans borne.
- Moyenne — `include/constants/battle_factory.h:30-32`, `src/battle_factory.c:224-270` — `FACTORY_DATA_*` commence à 1, sans champ 0; les switchs Get/Set n’ont pas de `default` et ignorent silencieusement une clé inconnue ou 0.
- Faible — `include/constants/battle_factory.h:4-11`, `src/battle_factory.c:650-705` — si plus de deux styles atteignent leur seuil, `GetOpponentBattleStyle` retourne `FACTORY_NUM_STYLES (=8)`, hors la plage normale des styles documentés 1–7.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_factory.h:15-16` — `BATTLE_FACTORY_FUNC_NULL`/`NULL2` sont conservés comme placeholders sans aucun effet dans `FactoryDummy1/FactoryDummy2`.
- Rien à signaler pour les styles 1–7: ils sont utilisés dans les tables de moves et les calculs de seuil.

## 6. Code bizarre / à revoir
- Moyenne — `include/constants/battle_factory.h:4-11`, `src/battle_factory.c:650-705` — le même domaine encode les huit styles réels/none, mais le résultat spécial « no singular style » retourne une valeur égale à `FACTORY_NUM_STYLES`, hors le bloc zéro-based des styles; cela doit rester une sentinelle explicitement séparée.
- Faible — `include/constants/battle_factory.h:30-32` — les clés data commencent à 1 sans constante explicite pour `NONE`; la convention diffère des autres dispatch/data Facility déjà audités.
