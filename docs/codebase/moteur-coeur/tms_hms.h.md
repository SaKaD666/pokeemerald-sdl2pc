# `include/constants/tms_hms.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/tms_hms.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajouté lors du merge `pret/pokeemerald` PR `#1732`, commit `912a80e27`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Centralise la liste ordonnée des 50 CT (`FOREACH_TM`) et 8 CS (`FOREACH_HM`) sous forme de X-macros (`FOREACH_TMHM`), afin de générer de manière cohérente les énumérations, tables de capacités, masques d'apprentissage et données d'objets sans dupliquer la liste.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par les définitions de CT/CS (`include/constants/items.h`, `src/data/pokemon/tmhm_learnsets.h`, `src/party_menu.c`, `src/tm_case.c`, etc.).
- **Structures & état global :** Aucune structure ni variable globale ; trois macros X-macro (`include/constants/tms_hms.h:4-68`) :
  - `FOREACH_TM(F)` : 50 CT (`FOCUS_PUNCH` à `OVERHEAT`).
  - `FOREACH_HM(F)` : 8 CS (`CUT` à `DIVE`).
  - `FOREACH_TMHM(F)` : concaténation des deux.
- **Interactions avec le reste du dépôt :** Doit rester synchronisé avec son équivalent assembleur `constants/tms_hms.inc`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
