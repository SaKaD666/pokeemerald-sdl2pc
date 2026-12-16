# `battle_transition.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_transition.c`, `include/battle_transition.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui. Le port ajoute le rendu wide 16:9, des copies centrées de tilemaps, des adaptations SDL2 HBlank/VBlank, l’offset HBlank après la ligne courante et plusieurs branches pour `UBFIX`. Les changements récents visibles incluent aussi le chargement de field-effect graphics depuis ROM.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente les transitions visuelles qui précèdent ou accompagnent les battles : fondu, swirl, wipe, mugshots Elite Four, effets Aqua/Magma, weather trio, logos et formes Frontier. C’est le moteur partagé piloté par `BattleTransition_StartOnField`/`BattleTransition_Start`, puis surveillé par `IsBattleTransitionDone` jusqu’au passage à la battle.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `DoSpecialTrainerBattle` appelle `BattleTransition_StartOnField(GetSpecialBattleTransition(...))`. `LaunchBattleTransitionTask` crée `Task_BattleTransition`, alloue `sTransitionData` et lance l’intro puis la table `sTasks_Main[transitionId]`. Les effets continuent dans des tasks/sprites/VBlank/HBlank; `IsBattleTransitionDone` nettoie `sTransitionData` une fois la task principale détruite.
- **Structures & état global :** `sTransitionData` conserve registres GBA simulés, caméra, windows, blend, wipe et buffers temporaires; `gTasks` transporte l’ID, l’état et les données par effet; les scanline buffers portent offsets/windows; les tilesets/tilemaps BG0 viennent de `INCBIN`/decompression; sprites mugshots/balls utilisent des matrices OAM.
- **Fonctions clés :** `LaunchBattleTransitionTask`/`Task_BattleTransition` orchestrent quatre états intro/wait/main/wait; `BattleTransition_StartOnField`; `InitTransitionData`, callbacks VBlank/HBlank et windows; chaque `Task_*` pilote un effet via une table de fonctions d’état; `FldEff_PokeballTrail` crée les Pokéballs d’une transition.
- **Interactions avec le reste du dépôt :** appelé par `battle_setup.c`, `battle_tower.c`, les scripts/map battle rooms et les modes Frontier; dépend de `bg.c`, `gpu_regs.c`, `palette.c`, `sprite.c`, `task.c`, `scanline_effect.c`, `decompress.c`, `field_effect.c` et `battle_transition_frontier.c`.

```mermaid
flowchart TD
  Caller[DoSpecialTrainerBattle / battle_setup] --> Start[BattleTransition_StartOnField]
  Start --> Launch[LaunchBattleTransitionTask]
  Launch --> Controller[Task_BattleTransition]
  Controller --> Intro[Task_Intro]
  Controller --> Main[sTasks_Main transitionId]
  Main --> Effect[Task/effect callbacks]
  Effect --> VBlank[VBlank/HBlank callbacks]
  Effect --> Cleanup[Destroy task]
  Cleanup --> Done[IsBattleTransitionDone]
  Done --> Battle[Task_StartBattleAfterTransition / battle init]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_transition.c:1117-1125,1148-1152` : `BattleTransition_StartOnField`, `BattleTransition_Start` et `LaunchBattleTransitionTask` ne bornent pas `transitionId` ni ne vérifient l’échec de `AllocZeroed`. Un ID hors `B_TRANSITION_COUNT` peut indexer `sTasks_Intro/sTasks_Main`; un échec d’allocation laisse `sTransitionData == NULL` dereféencé par les effets.
- Moyenne — `src/battle_transition.c:1134-1140` : `IsBattleTransitionDone` appelle `FindTaskIdByFunc(Task_BattleTransition)` puis indexe `gTasks[taskId]` sans vérifier `TASK_NONE`. Une interrogation après destruction peut lire hors la table des tâches.
- Moyenne — `src/battle_transition.c:1615,1635,1707,3622,4544,4615` : plusieurs branches wide allouent temporairement `0x1000` octets et appellent `LZ77UnCompWram`/`CopyCenteredTransitionTilemap` sans vérifier le pointeur retourné. Un échec peut provoquer un dereference nul au cours d’une transition.
- Faible — `src/battle_transition.c:2103-2109` : la branche historique `ClockwiseWipe_TopRight` passe `-1` hors `UBFIX` comme fin Y à `InitBlackWipe`, tandis que `UBFIX` utilise `0`; cette correction historique peut différer selon les flags de build.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_transition.c:393-408,956-1001,1111-1114` : des graphiques/palette/mugshots nommés `Unused` et `TestBattleTransition` restent présents sans chemin d’appel normal identifié.
- Faible — `src/battle_transition.c:113-125` : `unused1`, `unused2`, `unused3`, `unused4` sont conservés dans `struct TransitionData` sans rôle actif identifié.
- Aucun autre TODO/FIXME actif dans le fichier.

## 6. Code bizarre / à revoir
- Moyenne — `src/battle_transition.c:29-30,45-62,112-125` : le fichier mélange gros tableaux GBA, macros `data[]`, registres simulés et offsets wide SDL2; `BG0HOFS_Upper/Lower` etc. portent des détails matériels sans noms centralisés.
- Moyenne — `src/battle_transition.c:430-482,484-490,1155-1203` : quarante-deux transitions sont dispatchées par deux tables globales, puis des sous-machines locales `tState`; aucune validation centrale ne vérifie que toutes les entrées ont une task complète.
- Faible — `src/battle_transition.c:2103-2109` : branche compile-time legacy/UBFIX conservée dans le cycle d’un wipe, contrairement à un comportement natif uniforme.
