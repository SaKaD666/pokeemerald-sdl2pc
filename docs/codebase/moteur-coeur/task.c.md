# `task.c` / `task.h`

## 1. Carte d'identité
- **Fichiers :** `src/task.c`, `include/task.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (`NUM_TASKS` augmenté à `64`, `NUM_TASK_DATA` à `32`, ajout de `union ptr` avec `uintptr_t intPtr[2]` dans `struct Task` pour le portage 64 bits, adaptation de `SetWordTaskArg`/`GetWordTaskArg` et `COMMON_DATA` sur `gTasks`).
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ordonnanceur coopératif de tâches (`gTasks`) utilisé dans tout le moteur (`overworld`, `battle`, `menu`, `pokenav`, etc.). Chaque tâche possède une fonction de rappel (`TaskFunc func`), une priorité (`u8 priority`), un tableau de données (`s16 data[32]`) et une liste chaînée doublement liée par indices (`prev`/`next`) triée par priorité croissante. `RunTasks()` exécute séquentiellement toutes les tâches actives à chaque frame.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `ResetTasks()` est appelé lors de l'initialisation et des transitions majeures d'état (ex. `CB2_InitCopyrightScreenAfterBootup`, `Overworld_ResetStateAfterTeleport`, etc.).
  - `RunTasks()` est appelé à chaque frame depuis les callbacks principaux (`CB2_Overworld`, `BattleMainCB2`, etc. via `main.c`).
  - Les tâches sont créées via `CreateTask(func, priority)` et détruites via `DestroyTask(taskId)` (souvent par la tâche elle-même en fin d'exécution).
- **Structures & état global :**
  - `COMMON_DATA struct Task gTasks[NUM_TASKS] = {0};` (`src/task.c:4`), avec `NUM_TASKS = 64` et `NUM_TASK_DATA = 32` (`include/task.h:8-9`).
  - `struct Task` (`include/task.h:13-30`) contient `func`, `isActive`, `prev`, `next`, `priority`, `s16 data[32]`, `followupFunc`, et un `union ptr` ajouté par le fork contenant notamment `uintptr_t intPtr[2]`.
  - Sentinelles de liste chaînée : `HEAD_SENTINEL` (`0xFE`), `TAIL_SENTINEL` (`0xFF`, alias `TASK_NONE`).
- **Fonctions clés :**
  - `ResetTasks()` (`src/task.c:9-25`) : réinitialise les 64 entrées de `gTasks`.
  - `CreateTask(func, priority)` (`src/task.c:27-45`) : alloue le premier slot inactif, l'insère dans la liste triée par priorité via `InsertTask()`, remet `data` à zéro et active la tâche.
  - `DestroyTask(taskId)` (`src/task.c:84-108`) : désactive la tâche et la déchaîne de la liste `prev`/`next`.
  - `RunTasks()` (`src/task.c:110-122`) : trouve la première tâche active (`prev == HEAD_SENTINEL`) et parcourt `next` jusqu'à `TAIL_SENTINEL` en appelant `gTasks[taskId].func(taskId)`.
  - `SetTaskFuncWithFollowupFunc()` / `SwitchTaskToFollowupFunc()` (`src/task.c:139-148`) : permet d'enchaîner une fonction de suite.
  - `SetWordTaskArg()` / `GetWordTaskArg()` (`src/task.c:184-198`) : stocke/lit un `uintptr_t` (pointeur 32/64 bits) dans `gTasks[taskId].ptr.intPtr[dataElem]`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`main.c`](main.c.md) et la quasi-totalité des modules du jeu (`overworld`, `combat`, `interfaces`).

## 4. Défauts, bugs & risques techniques
- **Critique — Dépassement de tableau (Buffer Overflow) dans `SetWordTaskArg` et `GetWordTaskArg` (`src/task.c:184-198`, `include/task.h:24`) :**
  - `struct Task` définit `uintptr_t intPtr[2];` (taille **2**).
  - Or `SetWordTaskArg` (`src/task.c:186`) et `GetWordTaskArg` (`src/task.c:194`) vérifient `if (dataElem < NUM_TASK_DATA - 1)` (soit `< 31`) au lieu de `< 2` !
  - **Preuve d'exploitation active dans le dépôt :** `src/pokemon_jump.c:549` et `src/pokemon_jump.c:3038` appellent `SetWordTaskArg(..., 2, ...)` (hérité de l'époque où l'argument était stocké dans `s16 data[2..3]`). Cela écrit **hors des bornes** de `intPtr[2]` et corrompt la mémoire adjacente (la tâche suivante dans `gTasks` ou la fin de `struct Task`).
- **Moyen — `CreateTask` retourne `0` en cas de saturation (`src/task.c:44`) :**
  - Si les 64 tâches sont actives, `CreateTask` retourne `0` (qui est un ID de tâche valide, celui de la tâche 0) au lieu de `TASK_NONE` (`0xFF`). L'appelant risque ensuite de manipuler ou détruire la tâche `0`.
- **Faible — Absence de validation de `taskId` dans `DestroyTask`, `SetWordTaskArg`, `GetWordTaskArg` (`src/task.c:84,184,192`) :**
  - Passer `TASK_NONE` (`0xFF`) ou un `taskId >= NUM_TASKS` provoque un accès hors bornes sur `gTasks[taskId]`.

## 5. Oublis & parties incomplètes
- **`ptr` et `followupFunc` non réinitialisés dans `ResetTasks()` et `CreateTask()` (`src/task.c:20,38`) :**
  - `memset(gTasks[i].data, 0, sizeof(gTasks[i].data));` ne remet pas à zéro `gTasks[i].ptr` ni `gTasks[i].followupFunc`, laissant d'anciens pointeurs ou callbacks résiduels lors de la réutilisation d'un slot.

## 6. Code bizarre / à revoir
- **`priority = -1` dans `ResetTasks()` (`src/task.c:19`) :**
  - `priority` est de type `u8`, donc `-1` devient `0xFF` (`255`) par conversion implicite.
- **Mélange d'indexation `s16 data[]` vs `intPtr[2]` (`include/task.h:20-29`) :**
  - Le portage 64 bits a ajouté `union ptr` séparément de `data[]`, mais plusieurs appelants (`src/pokemon_jump.c`, `src/easy_chat.c`, `src/menu.c`, `src/pokenav.c`) continuent d'utiliser des indices conçus pour `data[]` ou des constantes arbitraires (`0`, `1`, `2`), ce qui rend l'API fragile.
