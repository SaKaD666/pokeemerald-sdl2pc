# `global.berry.h`

## 1. Carte d'identité
- **Fichiers :** `include/global.berry.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`ALIGN32` remplacé par `ALIGNED(4)` sur `struct BerryTree` pour le portage PC)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header inclus par `include/global.h` définissant les structures de données des baies (`Berry`, `Berry2`, `EnigmaBerry`, `BattleEnigmaBerry`) et des arbres à baies (`BerryTree`), utilisées dans `SaveBlock1`, l'overworld et les combats.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fichier purement déclaratif inclus via [`global.h`](global.h.md).
- **Structures & état global :**
  - `struct Berry` (`include/global.berry.h:7-23`) : métadonnées constantes d'une baie (nom, fermeté, taille, rendement, descriptions, saveurs).
  - `struct Berry2` (`include/global.berry.h:27-44`) : version non-`const` utilisée dans `struct EnigmaBerry` (`include/global.berry.h:46-53`), elle-même stockée dans `SaveBlock1` (`include/global.h:1123`).
  - `struct BattleEnigmaBerry` (`include/global.berry.h:55-61`) : sous-ensemble compact pour le combat.
  - `struct BerryTree` (`include/global.berry.h:63-75`) : état d'un arbre à baies planté (espèce, stade, temps restant, arrosage), stocké dans `SaveBlock1.berryTrees`.
- **Interactions avec le reste du dépôt :**
  - Inclus par [`global.h`](global.h.md) et utilisé par `berry.c`, `berry_blender.c`, `battle_main.c`, etc.

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte. *(Note : `struct Berry2` dans `SaveBlock1` contient des pointeurs `u8 *description1/2` dont la taille passe de 4 à 8 octets sur 64 bits, mais `EnigmaBerry` est une fonctionnalité e-Reader héritée de `pret`.)*

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler.
