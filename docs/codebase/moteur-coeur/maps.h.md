# `include/constants/maps.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/maps.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (merges `pret` + permissions `40d09fdcf` ; contenu issu de `pret/pokeemerald`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit l'accès aux identifiants de cartes (`map_groups.h`), les macros de décodage d'un ID de carte 16 bits (`MAP_GROUP`, `MAP_NUM`), ainsi que les sentinelles de cartes et de warps (`MAP_DYNAMIC`, `MAP_UNDEFINED`, `WARP_ID_SECRET_BASE`, `WARP_ID_DYNAMIC`, `WARP_ID_NONE`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Header pur inclus à la compilation par `src/overworld.c`, `src/field_control_avatar.c`, `src/save.c`, `src/scrcmd.c` et les données de cartes.
- **Structures & état global :**
  - Inclut `map_groups.h` (`include/constants/maps.h:4`).
  - Sentinelles de carte (`include/constants/maps.h:6-13`) : `MAP_DYNAMIC` (`0x7F7F`), `MAP_UNDEFINED` (`0xFFFF`).
  - Macros de décodage (`include/constants/maps.h:15-16`) : `MAP_GROUP(map)` (`map >> 8`), `MAP_NUM(map)` (`map & 0xFF`).
  - Sentinelles de warp (`include/constants/maps.h:23-28`) : `WARP_ID_SECRET_BASE` (`0x7E`), `WARP_ID_DYNAMIC` (`0x7F`), `WARP_ID_NONE` (`-1`).
- **Interactions avec le reste du dépôt :** Utilisé partout où une destination de warp ou une carte courante est manipulée.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `include/constants/maps.h:15-16` : `MAP_GROUP(map)` et `MAP_NUM(map)` ne parenthèsent pas le paramètre `map` (`(map >> 8)`, `(map & 0xFF)`), ce qui pourrait poser problème avec une expression composée.
