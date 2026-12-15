# `tms_hms.inc`

## 1. Carte d'identité
- **Fichiers :** `constants/tms_hms.inc`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (fichier hérité de pret, PR `#1732`; son historique ne montre pas de changement propre au fork)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Adaptateur entre la liste canonique des CT/CS écrite en X-macros C et les symboles utilisables en assembleur. Il génère les alias `ITEM_TM_<capacite>` et `ITEM_HM_<capacite>` à partir des indices numériques déjà établis pour `ITEM_TM01` et `ITEM_HM01`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `constants/constants.inc:3` inclut ce fichier, et `src/libgcnmultiboot.s:5` inclut cet agrégat pendant l'assemblage. Le préprocesseur développe `FOREACH_TM(EQUIV_TM)` et `FOREACH_HM(EQUIV_HM)` (`constants/tms_hms.inc:13-18`). Les macros `enum_start` et `enum` des macros assembleur placent la valeur de départ puis définissent chaque symbole et incrémentent le compteur (`asm/macros/asm.inc:5-11`).
- **Structures & état global :** Aucun état C. `EQUIV_TM` et `EQUIV_HM` sont des macros temporaires, supprimées après expansion (`constants/tms_hms.inc:13-20`).
- **Fonctions clés :** Sans fonction. `ITEM_TM01` et `ITEM_HM01` servent de bases numériques (`include/constants/items.h:325,375`); la liste partagée de 50 CT et 8 CS vient de `FOREACH_TM` / `FOREACH_HM` (`include/constants/tms_hms.h:4-64`). Le code C construit les mêmes identifiants par `ENUM_TM` / `ENUM_HM` (`include/item.h:90-95`).
- **Interactions avec le reste du dépôt :** Dépend de `include/constants/tms_hms.h` pour l'ordre des capacités, de `include/constants/items.h` pour les bases numériques et de `asm/macros/asm.inc` pour la mécanique d'énumération. Fiche liée : [tms_hms.h](tms_hms.h.md).
- **Historique :** L'historique du fichier indique son ajout par pret dans la PR `#1732` (`912a80e27`) puis l'ajout de garde d'inclusion (`4439253f3`); aucune modification propre au fork n'apparaît dans ces commits.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Faible — alias assembleur non consommés :** `EQUIV_TM` et `EQUIV_HM` génèrent les symboles `ITEM_TM_*` / `ITEM_HM_*` (`constants/tms_hms.inc:13-18`), mais aucune référence à ces noms n'est présente dans les sources assembleur (`asm/`, `src/*.s`, `constants/*.inc`). L'inclusion active vient de `src/libgcnmultiboot.s:5`, qui ne consomme aucun de ces alias. Ils constituent donc actuellement une interface assembleur inutilisée; vérifier avant de la retirer, car elle peut être conservée pour des sources générées ou des extensions externes.