# `pokenav.c`

## 1. Carte d'identité
- **Fichiers :** `include/pokenav.h`, `src/pokenav.c`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — adaptation 16:9/native retirant/restylisant la vue GBA, mais la machine centrale reste issue de l’implémentation Pokémon
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair est le coordinateur central du PokéNav. Il ouvre la machine principale, sélectionne les sous-menus (Carte, Condition, Match Call, Rubans), partage un pool de sous-structures EWRAM entre eux, pilote les tâches bouclées et ferme proprement l’application avant de rendre la main au champ ou au script appelant.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CB2_InitPokeNav()` alloue `gPokenavResources`, initialise les sous-menus et lance `Task_Pokenav`. `OpenPokenavForTutorial()` utilise une seconde entrée de démarrage avec `POKENAV_MODE_FORCE_CALL_READY`.
- **Structures & état global :** `PokenavResources` conserve le callback actif, son index, le mode/tutorial, l’identifiant de recherche Condition, la présence de rubans et 19 pointeurs de sous-structures. `PokenavCallbacks[15]` associe chaque menu à ses callbacks init/open/loop/free.
- **Fonctions clés :** `SetActivePokenavMenu()` borne implicitement et initialise un menu; `Task_Pokenav()` gère init, transitions, sortie et fade; `CreateLoopedTask()`/`Task_RunLoopedTask()` exécutent les tâches longues par états; `AllocSubstruct()`/`FreePokenavSubstruct()` répartissent l’EWRAM des modules; `FreePokenavResources()` ferme toutes les sous-structures.
- **Interactions avec le reste du dépôt :** délègue au menu principal, carte région, Condition, Match Call et Rubans. Ces implémentations sont déjà présentes dans les fiches `pokenav_menu_handler*.c`, `pokenav_region_map.c`, `pokenav_conditions*.c`, `pokenav_match_call*.c` et `pokenav_ribbons*.c`.

```mermaid
flowchart TD
  A[CB2_InitPokeNav] --> B[Alloc PokenavResources]
  B --> C[InitPokenavResources]
  C --> D[Task_Pokenav]
  D --> E[SetActivePokenavMenu]
  E --> F[PokenavCallbacks.init/open]
  F --> G[Tâches LoopedTask]
  G --> H{Menu suivant / Exit}
  H -->|Sous-menu| I[free1/free2 + SetActive]
  H -->|Exit| J[Fade + FreePokenavResources]
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `Task_Pokenav()` accepte tout `menuId >= POKENAV_MENU_IDS_START`, puis calcule un index et lit `PokenavMenuCallbacks[index]` sans borne supérieure: `src/pokenav.c:459-474,507-520`. Un callback corrompu ou une valeur hors plage peut indexer hors le tableau de 15 entrées.
- **Faible — confirmé:** `AllocSubstruct()` ne vérifie ni `index < POKENAV_SUBSTRUCT_COUNT` ni `size` ni le retour de `Alloc()`: `src/pokenav.c:548-552`. Les appelants peuvent donc fournir un index hors tableau ou recevoir un pointeur NULL et continuer leur initialisation.
- **Faible — confirmé:** `SetPokenavMode()` permet une valeur arbitraire à un champ `u16` sans validation contre les trois modes déclarés: `src/pokenav.c:569-572`.

## 5. Oublis & parties incomplètes
- `PokenavMenuCallbacks` contient 15 entrées mais aucune garde centrale ne vérifie que `menuId` reste dans `[POKENAV_MENU_IDS_START, POKENAV_MENU_IDS_START + 15)` avant soustraction.
- Le champ `POKENAV_SUBSTRUCT_UNUSED` est conservé dans l’énumération centrale sans usage nommé local; plusieurs sous-structures sont réparties dans les modules clients.
- `SetActiveMenuLoopTasks()` conserve encore des signatures `void *`/types à corriger dans `include/pokenav.h:382`.

## 6. Code bizarre / à revoir
- `PokenavCallbacks` contient des pointeurs de tâches via des types différents, notamment `createLoopTask(s32)` et `isLoopTaskActive(void)`; `SetActiveMenuLoopTasks` reçoit des pointeurs `void *`, rendant les conversions implicites fragiles: `src/pokenav.c:28-36,517`, `include/pokenav.h:382`.
