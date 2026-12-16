# `src/move_relearner.c`

## 1. Carte d'identité
- **Fichiers :** `src/move_relearner.c`, `include/move_relearner.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Modifié — portage graphique natif/SDL2 des listes, flèches, fenêtres et assets UI; la machine à états du move relearner reste issue du moteur d'origine.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit l'écran où le joueur choisit un Pokémon puis une capacité déjà atteignable à réapprendre. Il affiche les statistiques Battle/Contest, confirme l'apprentissage, propose de remplacer une capacité existante via le résumé Pokémon et applique la modification.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `TeachMoveRelearnerMove()` est appelé depuis les scripts via `VAR_0x8004` contenant l'ID du Pokémon. La scène s'ouvre après fade et pilote une longue machine à états jusqu'au retour Overworld.
- **Structures & état global :** `sMoveRelearnerStruct` contient état, 16 sprites de hearts, jusqu'à `MAX_RELEARNER_MOVES` moves/menu items, index du Pokémon/de la slot, offsets et tasks. `sMoveRelearnerMenuState` conserve offset/rangée/contexte Contest.
- **Fonctions clés :** `CreateLearnableMovesList()` construit la liste via `GetMoveRelearnerMoves()`; `DoMoveRelearnerMain()` gère tous les états; `HandleInput()` lit liste/fade/cancel; `GetCurrentSelectedMove()` résout le move courant; `MoveRelearnerShowHideHearts()` affiche Appeal/Jam; `FreeMoveRelearnerResources()` nettoie les ressources.
- **Interactions avec le reste du dépôt :** appelé par les scripts et `party_menu.c` pour choisir le Pokémon. Dépend de `pokemon.c` pour `GetMoveRelearnerMoves/GiveMoveToMon`, `menu_specialized.c` pour les fenêtres, `list_menu.c`, `pokemon_summary_screen.c`, `contest_effect.c`/`contest_moves.h`, sprites/tasks/palettes et textes.

```mermaid
stateDiagram-v2
  [*] --> FadeIn
  FadeIn --> ChooseMove
  ChooseMove --> Confirm
  Confirm --> GiveMove
  Confirm --> ReplacePrompt
  ReplacePrompt --> Summary
  Summary --> OverwriteMove
  GiveMove --> Fanfares
  ReplacePrompt --> Cancel
  Cancel --> ChooseMove
  Fanfares --> FadeOut
  FadeOut --> [*]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/move_relearner.c:385-430,432-450`: les deux initialisations allouent `sMoveRelearnerStruct` avec `AllocZeroed()` sans vérifier le pointeur avant d'affecter `partyMon/state` et lancer les fenêtres.
- Moyenne — `src/move_relearner.c:392,426,712-718,776-790`: `partyMon = gSpecialVar_0x8004` est utilisé comme index direct de `gPlayerParty[]`/`GetMoveRelearnerMoves()` sans bornes `[0, PARTY_SIZE)`.
- Moyenne — `src/move_relearner.c:826-838,862-875`: `CreateUISprites()` stocke les IDs retournés par `CreateSprite()` sans vérifier `MAX_SPRITES`, puis initialise/déréférence jusqu'à 16 `gSprites[heartSpriteIds[i]]`.

## 5. Oublis & parties incomplètes
- Faible — `src/move_relearner.c:104-107,776-790`: les états numériques `7`, `10/11`, `21/22/23` sont laissés hors table ou dans des branches dormantes; ils rendent la numérotation de la machine à états moins lisible.
- Faible — `src/move_relearner.c:140-141`: `gText_MoveRelearnerType` est commenté comme unused dans la couche textuelle; aucun affichage actif confirmé dans ce écran.

## 6. Code bizarre / à revoir
- Faible — `src/move_relearner.c:597-611`: la branche cancel de `MENU_STATE_CONFIRM_STOP_TEACHING` remet temporairement l'état Battle/Contest puis écrase directement l'état vers `PRINT_TRYING_TO_LEARN_PROMPT`, comme indiqué par le commentaire existant.
- Faible — `src/move_relearner.c:160-169`: `MAX_RELEARNER_MOVES` utilise `max(MAX_LEVEL_UP_MOVES,25)`, mais `numMenuChoices` est un `u8` et la liste ajoute une entrée Cancel après les moves; toute divergence avec `MAX_LEVEL_UP_MOVES` doit être vérifiée au chargement de la liste.
