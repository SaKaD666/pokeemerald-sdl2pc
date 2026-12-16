# `menu_specialized.c`

## 1. Carte d'identité
- **Fichiers :** `src/menu_specialized.c`, `include/menu_specialized.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — migrations graphiques vers les APIs Pokémon ROM/RAM modernes, chargement de sprites/palettes via les données ROM et adaptations directes aux nouveaux layouts Gfx/SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier fournit les sous-systèmes d’interface réutilisés par plusieurs écrans spécialisés: liste de la boîte aux lettres, graphe des conditions PokéNav/Pokébloc, sprites Pokémon, icônes et sparkles, descriptions du move relearner, et fenêtres de statistiques de montée de niveau.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `MailboxMenu_*` est appelé par `player_pc.c`; les fonctions Condition sont appelées par `pokenav_conditions.c/gfx.c`, `use_pokeblock.c` et les écrans condition; `InitMoveRelearnerWindows`/`LoadMoveRelearnerMovesList` sont utilisés par `move_relearner.c`; les fonctions level-up alimentent les écrans de résumé/évolution.
- **Structures & état global :** `sMailboxWindowIds` conserve trois fenêtres et `sMailboxList` le tableau de noms/allocation; `ConditionGraph` contient les conditions, positions et buffers de scanline; les sparkles utilisent des pointeurs Sprite et des liens circulaires `sNextSparkleSpriteId`; les templates de fenêtres/listes sont statiques.
- **Fonctions clés :** `MailboxMenu_Alloc/CreateList/Free` gèrent la liste; `ConditionGraph_*` calcule et affiche le polygone des conditions; `GetBoxOrPartyMonData` agrège boîte/partie; `GetConditionMenuMonGfx/Conditions/Name` alimentent le graphe; `Create/Destroy/FreeConditionSparkleSprites` gèrent les effets; `InitMoveRelearnerWindows`/`LoadMoveRelearnerMovesList` construisent le relearner; les fonctions level-up formatent les statistiques.
- **Interactions avec le reste du dépôt :** dépend de `list_menu.c`, `menu.c`, `window.c`, `text.c`, `pokemon.c`, `pokemon_summary_screen.c`, `player_pc.c`, `move_relearner.c`, `pokenav_conditions*.c`, `use_pokeblock.c`, `scanline_effect.c`, `sprite.c` et des tables graphiques Pokémon/Contest.

```mermaid
flowchart TD
    A[MailboxMenu_Alloc] --> B[Allocate items + Cancel]
    B --> C[MailboxMenu_CreateList]
    C --> D[ListMenuInit]
    E[Condition Graph] --> F[ConditionGraph_Init]
    F --> G[Get mon conditions/Gfx]
    G --> H[Calculate positions/scanlines]
    H --> I[Draw window ranges]
    J[Move relearner] --> K[Init windows]
    K --> L[Load list]
    L --> M[Cursor callback loads battle/contest descriptions]
```

## 4. Défauts, bugs & risques techniques
- **Sparkle continue après un échec de création.** `CreateConditionSparkleSprites` interrompt la boucle sur `CreateSprite == MAX_SPRITES`, puis écrit quand même `sprites[count]->sNextSparkleSpriteId` et appelle `InitConditionSparkles(count...)`. Si moins de `count+1` sprites ont été créés, `sprites[count]` reste nul. `src/menu_specialized.c:1396-1421`, symbole `CreateConditionSparkleSprites`.
- **Indices Pokémon/boîte non bornés localement.** `GetBoxOrPartyMonData` utilise `boxId` pour `gPlayerParty[monId]` ou `GetAndCopyBoxMonDataAt`, sans garde contre `TOTAL_BOXES_COUNT`, les numéros hors boîte ni `MON_DATA` invalide. `src/menu_specialized.c:885-897`, symbole `GetBoxOrPartyMonData`. `GetConditionMenuMonGfx` indexe ensuite `gMonFrontPicTable[species]` avec l’espèce issue des données. `src/menu_specialized.c:1069-1082`, symbole `GetConditionMenuMonGfx`.
- **Descriptions move relearner non bornées.** `MoveRelearnerLoadBattleMoveDescription` indexe `gBattleMoves[chosenMove]` et `MoveRelearnerMenuLoadContestMoveDescription` indexe `gContestMoves[chosenMove]` après un test seulement sur Cancel/valeur spéciale. `src/menu_specialized.c:754-813,816-849`, symboles `MoveRelearnerLoadBattleMoveDescription`, `MoveRelearnerMenuLoadContestMoveDescription`.
- **Mailbox WindowId indexée sans garde.** `MailboxMenu_AddWindow`/`RemoveWindow` utilisent `windowIdx` directement dans `sMailboxWindowIds` et `sWindowTemplates_MailboxMenu`. `src/menu_specialized.c:214-230,232-238`, symboles `MailboxMenu_AddWindow`, `MailboxMenu_RemoveWindow`.
- **Comptage mailbox susceptible à l’overflow.** `MailboxMenu_Alloc(u8 count)` ajoute 1 puis alloue `(count + 1)`, donc `count=255` passe à 0 avant le calloc et alloue seulement une entrée Cancel. `src/menu_specialized.c:199-211`, symbole `MailboxMenu_Alloc`.

## 5. Oublis & parties incomplètes
- `MailboxMenu_GetWindowId` et `MoveRelearnerDummy` sont explicitement déclarés/implémentés comme UNUSED sans chemin appelant actif. `src/menu_specialized.c:241-244,735-738`.
- `RELEARNERWIN_YESNO` est commentée comme inutilisée et la fenêtre réelle Yes/No utilise un template séparé. `src/menu_specialized.c:95-120,690-703`, structure `sMoveRelearnerWindowTemplates`.
- Rien à signaler concernant les fonctions level-up, hormis l’absence d’un chemin actif confirmé pour certaines variantes externes.

## 6. Code bizarre / à revoir
- La macro `GET_NUM_CONDITION_SPARKLES` est définie avec une expression ternaire parenthésée ambiguë sous forme de macro `? :` sans protection complète par do/while. `include/menu_specialized.h:39-40`.
- `CreateConditionSparkleSprites` construit une liste circulaire et choisit `count` comme index de fermeture de cycle, sans conserver le nombre réel créé. `src/menu_specialized.c:1396-1421`.
- `MailboxMenu_CreateList` initialise chaque nom à une chaîne vide puis utilise `itemPrintFunc` pour remplir depuis la sauvegarde, masquant les entrées sans charger les noms dans le tableau. `src/menu_specialized.c:262-292`, symbole `MailboxMenu_CreateList`.
