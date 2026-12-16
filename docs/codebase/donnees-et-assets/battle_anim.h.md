# `battle_anim.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_anim.h` (aucun `.h` associé propre à ce bloc)
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — le fichier a été importé puis renommé et ses données ont été déplacées/standardisées dans les travaux de fork historiques; les tables restent structurées comme celles du moteur de base.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier est inclus uniquement depuis `src/battle_anim.c` avec `#include "data/battle_anim.h"` ([src/battle_anim.c:118](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_anim.c:118)). Il fournit les descriptions OAM courantes des sprites d’animation, les tables reliant les tags d’animation aux feuilles graphiques et palettes compressées, puis les ressources d’arrière-plan des animations de combat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** données statiques utilisées pendant l’exécution des scripts d’animation de combat. `BattleAnim.c` charge/décharge les feuilles via `gBattleAnimPicTable[]` et `gBattleAnimPaletteTable[]` ([src/battle_anim.c:342](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_anim.c:342), [src/battle_anim.c:356](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_anim.c:356)); `gBattleAnimBackgroundTable[]` est consultée pour charger les arrière-plans ([src/battle_anim.c:1208](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_anim.c:1208)).
- **Structures & état global :** `struct OamData` décrit le mode affine, le mode objet, le BPP, la forme/taille, la priorité et la palette. `struct CompressedSpriteSheet` associe graphique, taille compressée et tag. `struct CompressedSpritePalette` associe une palette compressée à un tag. `struct BattleAnimBackground` associe image, palette et tilemap.
- **Fonctions clés :** ce fichier ne contient aucune fonction; il expose trois familles de données consommées par les moteurs d’effets, de chargement et de rendu.
- **Interactions avec le reste du dépôt :** consommé par les modules `battle_anim_*`, l’intro, le jeu de concours, les effets météo et plusieurs écrans via `#include "battle_anim.h"`; les constantes `ANIM_TAG_*` viennent de `include/constants/battle_anim.h`.
- Les données suivent une correspondance directe entre tag, index de table et ressource graphique.

```mermaid
flowchart LR
    C[Script/commande d’animation] -->|ANIM_TAG_*| L[BattleAnim.c]
    L --> P[src/data/battle_anim.h]
    P --> G[Table feuilles gBattleAnimPicTable]
    P --> Q[Table palettes gBattleAnimPaletteTable]
    P --> B[Table arrière-plans gBattleAnimBackgroundTable]
    G --> R[graphics/battle_anims]
    Q --> R
    B --> R
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut exécutable critique confirmé après vérification du contexte. Les tables sont des données `const` incluses dans un unique objet de traduction et sont indexées par les macros/tags prévus.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Pour les gouttes de sève, `gBattleAnimSpriteGfx_SapDrip` est référencée une fois avec `ANIM_TAG_SAP_DRIP` et une seconde avec `ANIM_TAG_SAP_DRIP_2` ([src/data/battle_anim.h:1058](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_anim.h:1058), [src/data/battle_anim.h:1059](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_anim.h:1059)). Dans la table palettes, la deuxième entrée utilise `gBattleAnimSpritePal_SapDrip2` mais porte par erreur `ANIM_TAG_SAP_DRIP` au lieu de `ANIM_TAG_SAP_DRIP_2` ([src/data/battle_anim.h:1351](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_anim.h:1351), [src/data/battle_anim.h:1352](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_anim.h:1352)). Les deux tags sont déclarés comme inutilisés ([include/constants/battle_anim.h:56](/home/sakad/Botis/pokeemerald-sdl2pc/include/constants/battle_anim.h:56), [include/constants/battle_anim.h:57](/home/sakad/Botis/pokeemerald-sdl2pc/include/constants/battle_anim.h:57)), donc aucun appel confirmé actuellement ne charge cette correspondance en désaccord. À conserver comme anomalie de données, pas comme bug critique sans preuve d’utilisation.
