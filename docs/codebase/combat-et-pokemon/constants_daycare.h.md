# `include/constants/daycare.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/daycare.h`, `include/daycare.h`, `src/daycare.c`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — l’historique corrige les noms de compatibilité et adapte la taille de buffers aux movesets étendus; les états de pension, niveau d’œuf et flag de genre proviennent du projet pret d’origine.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header définit les scores de compatibilité des parents, les quatre états de la pension, le nombre d’IV hérités, le niveau initial des œufs, un flag de genre spécial et les tailles temporaires utilisées pour stocker les moves de l’œuf.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `GetDaycareState` retourne les états 0–3 vers les scripts; `GetDaycareCompatibilityScore` calcule les scores 0/20/50/70; `InheritIVs` utilise trois slots IV et les buffers egg/lvl-up sont dimensionnés à la compilation.
- **Structures & état global :** les constantes sont utilisées avec `struct DayCare` dans [`include/global.h`](/home/sakad/Botis/pokeemerald-sdl2pc/include/global.h:840); aucune nouvelle structure n’est déclarée dans ce header.
- **Fonctions clés :** aucune fonction déclarée directement. Les principaux consommateurs sont `GetDaycareState`, `GetDaycareCompatibilityScore`, `SetDaycareCompatibilityString`, `InheritIVs`, `CreateEggMon` et `ShowDaycareLevelMenu` dans [`src/daycare.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/daycare.c:1028).
- **Interactions avec le reste du dépôt :** [`include/daycare.h`](/home/sakad/Botis/pokeemerald-sdl2pc/include/daycare.h:4) inclut ce header; [`data/scripts/day_care.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/data/scripts/day_care.inc:168) utilise les états script; [`src/pokemon_summary_screen.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/pokemon_summary_screen.c:3597) utilise `EGG_HATCH_LEVEL` pour l’affichage; [`src/egg_hatch.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/egg_hatch.c:338) utilise le même niveau de création.

```mermaid
flowchart LR
  A[Parents / Daycare save] --> B[GetDaycareCompatibilityScore]
  B --> C[PARENTS_* score]
  C --> D[SetDaycareCompatibilityString]
  A --> E[CreateEgg / InheritIVs]
  E --> F[EGG_GENDER_MALE / 3 IV]
  E --> G[Egg move buffers]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte: les quatre états sont retournés exactement par `GetDaycareState`, les quatre scores sont consommés exclusivement comme valeurs 0/20/50/70, et les compteurs correspondent aux boucles de création/moves présentes dans `src/daycare.c`.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/daycare.h:21` — `DAYCARE_EXITED_LEVEL_MENU=2` est documentairement volontairement distinct de l’ID du bouton exit dans le menu (`DAYCARE_LEVEL_MENU_EXIT=5`) pour être renvoyé comme résultat script; aucun enum ne relie les deux domaines.
- Faible — `src/daycare.c:494-499` — `_TriggerPendingDaycareMaleEgg` est explicitement fonctionnellement inutilisée et son wrapper est marqué `UNUSED`; `EGG_GENDER_MALE` reste néanmoins un chemin historique conservé pour Nidoran/Illumise.

## 6. Code bizarre / à revoir
- Faible — `include/constants/daycare.h:20-21` — les constantes mélangent l’index de menu (5) et le code de sortie script (2), sans relation nominale directe qui explique pourquoi ils diffèrent.
- Faible — `include/constants/daycare.h:25` — `EGG_LVL_UP_MOVES_ARRAY_COUNT` utilise une expression ternaire dépendante de `MAX_LEVEL_UP_MOVES`; elle adapte bien les buffers du fork, mais ce macro est évalué comme taille globale sans validation compile-time maximale explicite.
