# `include/constants/battle_ai.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/battle_ai.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — ajout récent de `AI_FLAG_DISTILL_STUDENT` au bit 10 pour activer le modèle IA distillé.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les identifiants utilisés par le bytecode IA: cible utilisateur/cible adverse, sélecteur de type, niveaux normalisés d’efficacité, météo, puissance relative d’une attaque et bits des scripts IA activés par trainer/type de bataille.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus et utilisé à la compilation par `battle_ai_script_commands.c`, les scripts d’IA dans `data/battle_ai_scripts.s`, les données trainer et les modules fork d’IA distillée.
- **Structures & état global :** aucune variable n’est déclarée. Les valeurs servent notamment à `AiThinkingStruct::funcResult`/`aiFlags` (`u32`) et aux fonctions bytecode qui comparent ces valeurs.
- **Fonctions clés :** aucune fonction; les familles clés sont les opérandes de battler/type, les multiplicateurs d’efficacité `AI_EFFECTIVENESS_*`, les états météo, les niveaux de puissance et les 32 bits de script.
- **Interactions avec le reste du dépôt :** utilisé massivement par [`battle_ai_script_commands.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_ai_script_commands.c), [`battle_ai_distill.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/battle_ai_distill.c), les scripts [`data/battle_ai_scripts.s`](/home/sakad/Botis/pokeemerald-sdl2pc/data/battle_ai_scripts.s) et les données trainer.

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/battle_ai.h:48-52`, `src/battle_ai_script_commands.c:405-412` — le bit 31 est réservé à `AI_SCRIPT_FIRST_BATTLE` et les scripts sont décalés avec une arithmétique `u32` ici; hors garde appropriée, des combinaisons entre les scripts special/trainer peuvent perdre la connaissance du sens du bit si une copie est élargie ou stockée dans un type signé.
- Faible — `include/constants/battle_ai.h:26`, `src/battle_ai_script_commands.c:1644-1662` — `AI_WEATHER_NONE` vaut `UINT32_MAX`, mais `funcResult` peut conserver une ancienne valeur hors `BUGFIX`; même avec le correctif, les effets météo sont testés dans l’ordre sans `else`, donc plusieurs catégories météo peuvent être écrasées si plusieurs drapeaux sont actifs.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/battle_ai.h:49` — les bits 11 à 28 sont explicitement non utilisés. Ils peuvent accueillir de nouveaux flags du fork mais aucun registre central n’énumère les plages occupées par les autres systèmes.
- Rien à signaler pour les battlers/types/efficacités: les définitions sont utilisées ou reflétées directement dans les handlers concernés.

## 6. Code bizarre / à revoir
- Moyenne — `include/constants/battle_ai.h:38-52` — les flags IA utilisent la même palette de 32 bits pour des scripts historiques (0–9), un ajout distillé (10), des trous (11–28) et des scripts spéciaux (29–31). Ajouter un flag nécessite aujourd’hui une coordination manuelle avec les shifts de bits et les fonctions du modèle distillé.
- Faible — `include/constants/battle_ai.h:32-35` — `MOVE_POWER_OTHER/NOT_MOST_POWERFUL/MOST_POWERFUL` est un tri par niveau plutôt qu’une enum typée; les valeurs sont comparées dans plusieurs branches bytecode avec des contrats numériques implicites.
