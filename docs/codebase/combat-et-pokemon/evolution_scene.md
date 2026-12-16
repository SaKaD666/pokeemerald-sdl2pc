# `src/evolution_scene.c`

## 1. Carte d'identité
- **Fichiers :** `src/evolution_scene.c`, `include/evolution_scene.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Modifié — migrations SDL2/native des allocations graphiques, palettes, VRAM/banques BG et suppression de chemins GBA historiques. Les machines à états normale et échange restent proches du moteur `pret`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier orchestre les scènes d'évolution normales et par échange. Il initialise les graphiques des deux Pokémon, exécute les animations de fond et étincelles, applique le changement d'espèce, gère l'apprentissage des nouvelles attaques ou le remplacement de moves, puis restaure le callback 2 d'origine.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `EvolutionScene()` est appelé après une évolution normale depuis les combats, objets ou menus; `TradeEvolutionScene()` est lancé depuis les routines d'échange. Les fonctions placent une task principale dans `ResetTasks()`, puis utilisent une machine à états pour attendre fades, sons, sprites, apprentissage de moves et callbacks.
- **Structures & état global :** `EvoInfo` contient les IDs des sprites pré/post, l'ID de task graphique, un timer et une copie palette 48 couleurs. `sEvoStructPtr` est une allocation EWRAM; `gCB2_AfterEvolution` est le retour après scène. Les communications de battle servent aux sous-tasks d'apprentissage/remplacement.
- **Fonctions clés :** `BeginEvolutionScene()` prépare une task de chargement différé; `EvolutionScene()` décompresse les deux sprites et configure la scène; `Task_EvolutionScene()` pilote 23 états; `CreateShedinja()` crée l'espèce spéciale après une évolution Ninjask; `TradeEvolutionScene()`/`Task_TradeEvolutionScene()` ont une variante d'échange avec remplacement de moves via résumé; `RestoreBgAfterAnim()` restaure les paramètres graphiques.
- **Interactions avec le reste du dépôt :** dépend de `evolution_graphics.c` pour les effets, `pokemon.c` pour stats/données/apprentissage/évolution, `pokedex.c` pour les flags, `sprite.c`, `palette.c`, `bg.c`, `task.c`, `battle_message.c`, `pokemon_summary_screen.c` pour les moves et les callbacks appelants `battle_main.c`, `party_menu.c`, `trade.c`, `item_use.c`.

```mermaid
stateDiagram-v2
  [*] --> FadeAndIntro
  FadeAndIntro --> Effects
  Effects --> CycleSprites
  CycleSprites --> FinalSparkle
  FinalSparkle --> SetSpecies
  SetSpecies --> LearnMove
  LearnMove --> End
  SetSpecies --> Cancel: B held
  Cancel --> End
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/evolution_scene.c:254-255,492-493,816-818,1223-1226`: `sEvoStructPtr = AllocZeroed(...)` n'est pas vérifié avant son écriture ou usage. Sous SDL2 native, un échec d'allocation peut provoquer un accès nul au démarrage ou dans les tasks de fin.
- Moyenne — `src/evolution_scene.c:637-646,1100-1105`: la task lit `gPlayerParty[gTasks[taskId].tPartyId]` sans validation locale de `partyId`; une entrée de menu/script hors `[0, PARTY_SIZE)` peut déréférencer hors de la partie.
- Faible — `src/evolution_scene.c:274-289,511-519`: les tableaux graphiques `gMonFrontPicTable[currSpecies/postEvoSpecies]`, palettes et noms sont indexés directement, sans garde locale `species < NUM_SPECIES`; les appels avec une espèce étendue invalide ou corrompue peuvent dépasser les tables.

## 5. Oublis & parties incomplètes
- Faible — `src/evolution_scene.c:48-51,56-61`: plusieurs palettes/tiles d'animation sont déclarées explicitement comme `sUnusedPal*` ou non référencées dans les fonctions actives.
- Faible — `src/evolution_scene.c:1590-1701`: `StopBgAnimation()` libère `sBgAnimPal`, mais certaines boucles annulent l'évolution avant que l'animation soit allumée; la libération dépend du chemin d'annulation et doit conserver une coordination exacte avec les tasks graphiques.

## 6. Code bizarre / à revoir
- Moyenne — `src/evolution_scene.c:637-646`: la vérification B utilise `gTasks[sEvoGraphicsTaskId].isActive` après que `gTasks` ait pu être invalide ou une task graphique terminée; l'accès utilise un ID global sans validation locale plus forte que `CreateTask`.
- Faible — `src/evolution_scene.c:738-759,1169-1174,1223-1226`: des transitions attendent `!gTasks[sEvoGraphicsTaskId].isActive`, puis libèrent la structure globale uniquement à la fin; le partage d'un seul `sEvoGraphicsTaskId` couple fortement deux machines à états.
