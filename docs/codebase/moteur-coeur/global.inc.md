# `global.inc`

## 1. Carte d'identité
- **Fichiers :** `constants/global.inc`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (identique au point de base `537dee8`; l'historique `pret` ajoute les gardes d'inclusion dans `4439253f`.)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit aux sources assembleur les booléens `TRUE`/`FALSE`, la constante nulle `NULL`, les codes de taille/forme des sprites OAM et les deux masques de retournement horizontal/vertical des animations d'image d'objet.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fichier de directives GNU Assembler, sans code exécuté à lui seul. Il est inclus par `constants/constants.inc`, après `constants/gba_constants.inc`, qui définit les symboles `OAM_SIZE_*`, `OAM_SQUARE` et `OAM_*_RECTANGLE` requis par les expressions `SPRITE_SIZE_*`.
- **Structures & état global :** Aucun stockage ni état d'exécution. Les `.set` définissent des symboles d'assemblage; `GUARD_CONSTANTS_GLOBAL_INC` évite les redéfinitions lors d'inclusions répétées.
- **Fonctions clés :** `TRUE`, `FALSE` et `NULL` fournissent les valeurs symboliques 1/0/0. Les douze `SPRITE_SIZE_*` combinent les champs OAM de taille et de forme en un octet (`(taille << 2) | forme`). `OBJ_IMAGE_ANIM_H_FLIP` et `OBJ_IMAGE_ANIM_V_FLIP` définissent les bits 6 et 7.
- **Interactions avec le reste du dépôt :** `constants/constants.inc` est l'unique inclusion directe; les sources assembleur qui incluent cet agrégateur héritent donc de ces symboles. Les macros de scripts utilisent `TRUE`, `FALSE` et `NULL`. Les valeurs `SPRITE_SIZE_*` reprennent les mêmes encodages que les macros C de `include/gba/types.h`; les constantes OAM sources sont définies dans [gba_constants.inc](gba_constants.inc.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et vérification des symboles dépendants.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Les douze symboles `SPRITE_SIZE_*` des lignes 9-22 ne sont pas référencés en assembleur hors de leur définition et dupliquent l'encodage C de `include/gba/types.h:109-122`. `OBJ_IMAGE_ANIM_H_FLIP` et `OBJ_IMAGE_ANIM_V_FLIP` (`constants/global.inc:24-25`) n'ont aucun consommateur dans le dépôt. Ces constantes mortes peuvent être conservées pour compatibilité, mais leur utilité actuelle n'est pas démontrée.