# `apprentice.c`

## 1. Carte d'identité
- **Fichiers :** `include/apprentice.h`, `include/constants/apprentice.h`, `src/apprentice.c`, avec les tables de données de `src/data/battle_frontier/apprentice.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — seul le changement identifiable parmi les 5 derniers commits est un ajustement de compatibilité GBA dans `src/apprentice.c`; le système Apprenti reste largement un port du code `pret`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module implémente le système des Apprentis du Battle Frontier: accueil dans le lobby, choix du niveau, constitution aléatoire d'une équipe de trois Pokémon, succession de questions pédagogiques, sauvegarde des réponses et des anciens Apprentis, puis conversion de cette équipe pour les combats du Battle Tower.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le jeu appelle `CallApprenticeFunction` depuis les scripts Battle Frontier via `special CallApprenticeFunction`/`data/specials.inc:424`. Les scripts appellent aussi `Apprentice_ScriptContext_Enable`; l'état est remis à zéro à la nouvelle partie par `ResetAllApprenticeData`; les textes de défi sont produits lors des rencontres de Battle Tower.
- **Structures & état global :** `struct PlayersApprentice` dans `include/global.h:514-527` contient l'état du courant Apprenti, ses trois espèces, son meneur et ses questions. `struct Apprentice` dans `include/global.h:307-321` représente un Apprenti sauvegardé ou reçu par échange d'enregistrements. Les pointeurs IWRAM temporaires `gApprenticePartyMovesData`, `gApprenticeQuestionData` et `gApprenticeFunc` servent aux choix de moves, aux buffers d'affichage et aux callbacks de boutons.
- **Fonctions clés :** `ResetApprenticeStruct`/`ResetAllApprenticeData` initialisent les sauvegardes; `SetRandomQuestionData` sélectionne les questions; `GetRandomAlternateMove` propose un move alternatif; `SaveApprenticeParty` applique les réponses à l'équipe; `TrySetApprenticeHeldItem` empêche les objets déjà suggérés; `SaveApprentice` calcule le checksum et archive l'apprenti; `ShiftSavedApprentices` déplace les anciens Apprentis vers un emplacement libre ou remplace l'ancien du même joueur avec le plus petit compteur.
- **Interactions avec le reste du dépôt :** Les scripts Battle Frontier utilisent `include/constants/apprentice.h`, `asm/macros/battle_frontier/apprentice.inc` et `data/battle_frontier/apprentice.h`. `src/battle_tower.c` affiche les anciens Apprentis et en construit les équipes; `src/pokemon.c` fournit `CreateApprenticeMon`; `src/new_game.c` réinitialise les données; `src/frontier_util.c` affiche les défis mixés; `src/item_menu.c` reprend le contexte script après l'ouverture du sac.

```mermaid
flowchart TD
  Script[Script Battle Frontier] -->|CallApprenticeFunction| Dispatch[sApprenticeFunctions]
  Dispatch --> Questions[Questions / choix UI]
  Questions --> SaveBlock[(SaveBlock2: PlayersApprentice)]
  SaveBlock --> Save[SaveApprentice]
  Save --> Archive[(apprentices[0..3])]
  Archive --> Tower[Battle Tower / record mixing]
```

## 4. Défauts, bugs & risques techniques
- Risque élevé : `GetRandomAlternateMove` contient plusieurs boucles `do...while` susceptibles de ne jamais terminer si les données Pokémon étendues par le fork ne permettent aucune alternative valide. Les cas sont explicitement identifiés dans `src/apprentice.c:363-375` et `src/apprentice.c:409-425`; aucune limite de tentatives ni chute à `MOVE_NONE` n'est ajoutée à ces boucles, contrairement à la borne externe de `while (i < 5)`.
- Risque moyen : `CallApprenticeFunction` indexe directement `sApprenticeFunctions[gSpecialVar_0x8004]` sans borne, avec une plage déclarée 0–25 dans `include/constants/apprentice.h:17-43` et `src/apprentice.c:722-725`. Une valeur corrompue peut lire hors du tableau.
- Risque moyen : `IsFinalQuestion` teste `questionNum > APPRENTICE_MAX_QUESTIONS - 1`, puis poursuit avec l'accès `PLAYER_APPRENTICE.questions[questionNum]` sans re-borner l'indice ni sans ramification `else`; ce handler pourtant inutilisé pourrait produire un résultat incohérent ou hors-table dans `src/apprentice.c:788-808`.

## 5. Oublis & parties incomplètes
- `APPRENTICE_FUNC_SET_ID`, `APPRENTICE_FUNC_IS_FINAL_QUESTION` et `APPRENTICE_FUNC_SET_GFX_SAVED` disposent de handlers explicitement non appelés ou marqués inutilisés dans `src/apprentice.c:765-808` et `src/apprentice.c:1201-1224`. Ils sont conservés pour compatibilité du bytecode historique, mais leurs chemins actifs ne sont pas vérifiés dans les scripts actuels.
- `GetShouldCheckApprenticeGone` et `GetShouldApprenticeLeave` sont des fonctions de départage qui ne font que fixer `gSpecialVar_0x8004=TRUE`, avec une réserve expliquant qu'elles ont pu être des chemins de débogage dans `src/apprentice.c:1226-1242`.
- Les boucles alternatives sont documentées comme potentiellement infinies en présence de données Pokémon inhabituelles, sans fichier de données actuel identifié pour déclencher ces cas dans `src/apprentice.c:363-425`.

## 6. Code bizarre / à revoir
- `QUESTION_ID_*` utilise les valeurs 0–3 alors que `APPRENTICE_QUESTION_*` utilise 1–5; les deux jeux décrivent des questions mais ne sont pas interchangeables, comme le montrent `include/constants/apprentice.h:51-57` et `include/constants/apprentice.h:59-65`.
- `APPRENTICE_ASK_*` saute volontairement la valeur 5 avant `APPRENTICE_ASK_YES_NO=6` dans `include/constants/apprentice.h:67-72`; il n'y a pas de commentaire local justifiant cette lacune.
- Le dispatch, les constantes de messages, les constantes de questions, les IDs de buffer et l'état sauvegardé sont dispersés entre `include/constants/apprentice.h`, `include/global.h`, `src/apprentice.c` et les données incluses, sans garde centralisée sur les plages comme dans `include/constants/apprentice.h:17-43`.
