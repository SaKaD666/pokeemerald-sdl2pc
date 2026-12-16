# `include/constants/apprentice.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/apprentice.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Inconnu — l’historique disponible ne montre qu’un changement de mode de fichier; aucun fork spécifique reconnu dans les cinq derniers commits.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header centralise les constantes du sous-système des Apprentis: nombre d’apprentis, taille des données proposées, modes de niveau, IDs de dispatch script, types de messages/questions, choix de menus et indices de buffers de chaînes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros sont incluses indirectement par `apprentice.c` et les scripts; elles sont utilisées à la compilation pour dimensionner les tableaux, choisir les handlers et coder les types de questions.
- **Structures & état global :** aucune variable n’est définie ici. Les constantes dépendent de `MULTI_PARTY_SIZE`, `FRONTIER_LVL_50/OPEN`, `APPRENTICE_MAX_QUESTIONS`, `APPRENTICE_COUNT` et des structs `Apprentice`/`PlayersApprentice` dans `global.h`.
- **Fonctions clés :** aucune fonction; les familles clés sont `APPRENTICE_FUNC_*` (dispatch vers les handlers), `APPRENTICE_MSG_*` (texte), `APPRENTICE_QUESTION_*`/`QUESTION_ID_*` (questions), `APPRENTICE_ASK_*` (menus) et `APPRENTICE_BUFF_*` (buffers).
- **Interactions avec le reste du dépôt :** les constantes alimentent [`apprentice.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/apprentice.c), les scripts [`data/scripts/apprentice.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/data/scripts/apprentice.inc), les macros ASM [`asm/macros/battle_frontier/apprentice.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/apprentice.inc) et les données `src/data/battle_frontier/apprentice.h`.

## 4. Défauts, bugs & risques techniques
- Moyenne — `include/constants/apprentice.h:17-43`, `src/apprentice.c:722-725` — `APPRENTICE_FUNC_*` définit une plage 0–25 pour `gSpecialVar_0x8004`, mais `CallApprenticeFunction` indexe directement `sApprenticeFunctions[]` sans borne. Toute valeur script externe hors plage peut lire hors table.
- Faible — `include/constants/apprentice.h:72-79` — les constantes `APPRENTICE_ASK_*` ne forment pas une plage contiguë (`5` est absent avant `APPRENTICE_ASK_YES_NO = 6`). Cela peut être intentionnel pour éviter une collision/menu historique, mais il n’y a aucune définition commentée dans le header pour expliquer cette lacune.

## 5. Oublis & parties incomplètes
- Faible — `include/constants/apprentice.h:17-43` — plusieurs IDs de fonctions déclarés peuvent avoir des handlers marqués non appelés dans `apprentice.c`, notamment `SET_ID`, `IS_FINAL_QUESTION` et `SET_GFX_SAVED`; la constante elle-même reste correcte mais ces entrées sont historiques ou mortes.
- Rien à signaler pour les questions: les IDs 1–5 et les IDs de choix complémentaires sont cohérents avec les branches de `ApprenticeGetQuestion`.

## 6. Code bizarre / à revoir
- Faible — `include/constants/apprentice.h:51-57` — les `QUESTION_ID_*` ont des valeurs 0–3 alors que `APPRENTICE_QUESTION_*` utilise 1–5; les deux jeux ne sont pas interchangeables, malgré des noms proches. Ils représentent deux protocoles distincts mais cette distinction n’est pas documentée ici.
- Faible — `include/constants/apprentice.h:12-13` — les modes apprenti sont décalés par `+1` par rapport aux modes Frontier (`LVL_MODE_50 = 1`, `OPEN = 2`) pour réserver 0 comme « non assigné»; le contrat est diffus dans `struct PlayersApprentice` mais centralisé uniquement par convention.
