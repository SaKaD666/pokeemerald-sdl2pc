# `include/constants/battle_anim.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_anim.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — ajout récent de constantes pour choisir la palette Surf/Muddy Water; les autres constantes proviennent principalement de pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier centralise les tags de particules et palettes d’animation, les rôles de battler, les familles de fonds, les IDs d’animations générales/special/status, les flags de palettes et les codes de secousse des animations de combat.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros sont utilisées au chargement des assets, dans les scripts bytecode d’animation, les callbacks sprites/tasks et les fonctions du moteur `battle_anim*.c`.
- **Structures & état global :** aucune variable n’est définie ici. `ANIM_TAG_*` indexe les tables `gBattleAnimPicTable`/`gBattleAnimPaletteTable` après soustraction de `ANIM_SPRITES_START`; les flags palettes sont passés à `UnpackSelectedBattlePalettes`.
- **Fonctions clés :** aucune fonction, mais `GET_TRUE_SPRITE_INDEX` convertit un tag global 10000+ en index local de table; les enums de shake et les macros `ANIM_ATTACKER/…`, `B_ANIM_*`, `F_PAL_*` décrivent les arguments bytecode.
- **Interactions avec le reste du dépôt :** utilisée par [`battle_anim.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_anim.c), toutes les implémentations `src/battle_anim*.c`, [`data/battle_anim_scripts.s`](/home/sakad/Botis/pokeemerald-sdl2pc/data/battle_anim_scripts.s), les tables dans `src/data/battle_anim.h` et les macros ASM correspondantes.

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/battle_anim.h:5-8,255-288`, `src/battle_anim.c:342-359` — `GET_TRUE_SPRITE_INDEX(i)` ne valide ni le minimum ni le maximum avant d’indexer les tables; une valeur d’animation autre que les tags 10000–10288 produit un index négatif ou hors tableau.
- Faible — `include/constants/battle_anim.h:311` — `ANIM_ATTACKER_FORCE` vaut `MAX_BATTLERS_COUNT + 4`, donc 8 avec quatre battlers; cet espace hors les battlers normaux est implicite et dépend du nombre global de battlers.

## 5. Oublis & parties incomplètes
- Faible — tout le bloc `ANIM_TAG_*` marque plusieurs centaines de tags avec `// unused`; le header conserve ces tags sans preuve de lien actif dans les scripts/source.
- Faible — `include/constants/battle_anim.h:398` — `B_ANIM_STATUS_WRAPPED` est explicitement absent malgré sa constante; cette valeur ne correspond à aucune animation dans la table générale vérifiée.
- Faible — `include/constants/battle_anim.h:425-426` — `F_PAL_ANIM_1/ANIM_2` sont conservés avec deux commentaires indiquant un usage inefficace ou unused; l’absence de comportement actif doit rester documentée.

## 6. Code bizarre / à revoir
- Moyenne — `include/constants/battle_anim.h:8-288` — près de 290 tags partagent une base + offset manuel. Toute insertion ou suppression décale toutes les valeurs suivantes utilisées dans les données/bytecode, sans validation de collision ni nommage central de comptage.
- Faible — `include/constants/battle_anim.h:420-422` — les ajouts Surf/Muddy Water sont des valeurs 0/1 locales au format de palette, ajoutés après la définition météo sans enum global partagé.
- Faible — `include/constants/battle_anim.h:436-437` — les modes shake sont des enums anononymes ajoutés pour une famille de tâches; leur ordre numérique est une interface implicite avec les scripts/arguments `gBattleAnimArgs`.
