# `malloc.c`

## 1. Carte d'identité
- **Fichiers :** `src/malloc.c`, `include/malloc.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (remplacement complet de l'allocateur `gHeap` statique par un allocateur adossé à `malloc`/`free` du système avec deux arènes `ALLOC_ARENA_SCENE` et `ALLOC_ARENA_PERSISTENT`, et ajout de l'instrumentation `BOTIS_DEBUG_TOOLS`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit l'allocateur mémoire dynamique du moteur (`Alloc`, `AllocZeroed`, `Free`, `InitHeap`, `GetAllocatedBlockSize`) utilisé par les écrans, menus, tâches, buffers temporaires et ressources de jeu, tout en permettant le suivi des fuites par arène (`SCENE` vs `PERSISTENT`) sous `BOTIS_DEBUG_TOOLS`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `InitHeap(NULL, 0)` est appelé au démarrage dans `AgbMain()` (`src/main.c:168`) et lors d'un reset dans `PortableSoftReset()` (`src/main.c:459`). Il parcourt `sArenaHeads[0..1]` et libère tous les blocs encore alloués.
  - `Alloc` / `AllocZeroed` (mappés vers `AllocDebug` / `AllocZeroedDebug` si `BOTIS_DEBUG_TOOLS` est défini) allouent via `malloc(sizeof(struct MemBlock) + alignedSize)` et chaînent le bloc dans l'arène courante `gCurrentAllocArena`.
  - `Free` vérifie `block->magic == MALLOC_SYSTEM_ID` (`0xA3A3A3A3u`), déchaîne le bloc et appelle `free(block)`.
- **Structures & état global :**
  - `struct MemBlock` (`src/malloc.c:14-23`) : en-tête contenant `magic`, `size` (aligné sur 4 octets), `arena`, `line`, `file`, `prev`, `next`.
  - `sArenaHeads[2]` (`src/malloc.c:25`) : têtes de listes doublement chaînées pour `ALLOC_ARENA_SCENE` (0) et `ALLOC_ARENA_PERSISTENT` (1).
  - `gCurrentAllocArena` (`src/malloc.c:12`) : arène active par défaut (`ALLOC_ARENA_SCENE`).
  - Compteurs debug (`BOTIS_DEBUG_TOOLS`) : `sHeapUsed`, `sHeapPeak`, `sHeapBlocks`, `sHeapPeakBlocks`, `sHeapFailCount`.
- **Fonctions clés :**
  - `AllocImpl` (`src/malloc.c:60`) : alignement 4 octets, allocation `malloc`, chaînage dans `sArenaHeads[arena]`, mise à zéro optionnelle.
  - `InitHeap` (`src/malloc.c:96`) : libère tous les blocs des deux arènes et réinitialise les compteurs debug.
  - `Free` (`src/malloc.c:146`) : libération sécurisée par `magic`.
  - `CheckMemBlock` (`src/malloc.c:185`), `CheckHeap` (`src/malloc.c:196`) : validation d'intégrité.
  - `HeapDebug_Dump` (`src/malloc.c:215`), `HeapDebug_ReportSceneLeaks` (`src/malloc.c:241`) : diagnostic des fuites.
- **Interactions avec le reste du dépôt :**
  - Initialisé par [`main.c`](main.c.md) (`AgbMain`, `PortableSoftReset`).
  - Utilisé massivement dans tout le moteur (`bg.c`, `window.c`, `task.c`, `battle_*`, menus, etc.).

## 4. Défauts, bugs & risques techniques
- **Overflow potentiel sur `alignedSize` (`src/malloc.c:62`) :** `(size + 3u) & ~3u` déborde sur `u32` si `size > 0xFFFFFFFCu`, allouant un bloc minuscule.
- **Absence de vérification de `magic` dans `GetAllocatedBlockSize` (`src/malloc.c:174-183`) :** Contrairement à `Free()`, `GetAllocatedBlockSize()` lit `block->size` sans vérifier `block->magic == MALLOC_SYSTEM_ID`.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **`HEAP_SIZE` inutilisé (`include/malloc.h:12`) :** `#define HEAP_SIZE 0x40000` est conservé alors que `InitHeap(void *heapStart, u32 heapSize)` ignore ses deux paramètres (`src/malloc.c:99-100`).
