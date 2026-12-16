# `minigame_countdown.c`

## 1. Carte d'identité
- **Fichiers :** `src/minigame_countdown.c`, `include/minigame_countdown.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — les assets sont chargés via `INCGFX` depuis PNG; aucune branche de mécanisme historique majeure n’a été identifiée.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier affiche le countdown `3-2-1 START` utilisé avant certains mini-jeux Link/Wireless. Il charge les sprites 3/2/1 et START, anime les chiffres avec les matrices affines, puis libère la Task, les sprites, les tiles et la palette à la fin.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `StartMinigameCountdown` crée une Task prioritaire 80. La Task passe ensuite par chargement des graphiques, animation des chiffres, animation START, destruction des ressources. `berry_crush.c`, `dodrio_berry_picking.c` et les autres appelants attendent `IsMinigameCountdownRunning` pour avancer leur état.
- **Structures & état global :** Aucun buffer global persistant n’est ajouté; l’état est porté par les champs data de la Task, notamment tags, position, priorité, trois IDs de sprites. Les sprites utilisent leurs propres `data[]` pour les machines d’animation START et les champs sprite standard pour l’animation des chiffres.
- **Fonctions clés :** `StartMinigameCountdown` initialise la Task; `Task_MinigameCountdown` pilote les trois phases; `Load321StartGfx` charge tilesheet/palette; `CreateNumberSprite` et `CreateStartSprite` créent les objets; `RunMinigameCountdownDigitsAnim` anime les sauts 3/2/1; `SpriteCB_Start` anime la chute puis les rebonds de « START »; la phase finale détruit les sprites et libère les tags.
- **Interactions avec le reste du dépôt :** dépend de `task.c`, `sprite.c`, `decompress.c`, `palette.c`, `sound.c`, `trig.c`, `link_rfu.c`, et des assets `graphics/link/321start*`. Appelé notamment par `berry_crush.c`, `dodrio_berry_picking.c` et potentiellement les autres chemins mini-jeu.

```mermaid
flowchart TD
    A[Appelant StartMinigameCountdown] --> B[CreateTask priority 80]
    B --> C[Load tilesheet/palette]
    C --> D[Create chiffre + sprites START]
    D --> E[Animate 3-2-1]
    E --> F[Afficher START]
    F --> G[Anime chute/rebonds]
    G --> H[Destroy sprites/resources/Task]
```

## 4. Défauts, bugs & risques techniques
- **Création multiple non protégée.** `StartMinigameCountdown` crée toujours une nouvelle Task sans vérifier qu’un countdown actif existe. `src/minigame_countdown.c:381-390`, symbole `StartMinigameCountdown`. Plusieurs appels peuvent installer plusieurs timers/sprites sur les mêmes tags et libérer les mêmes ressources deux fois.
- **IDs de sprites non vérifiés.** `CreateNumberSprite` et `CreateStartSprite` retournent directement les IDs de `CreateSprite` sans vérifier `MAX_SPRITES`; la Task les utilise ensuite via `gSprites[tSpriteId]` et les callbacks. `src/minigame_countdown.c:669-760`, symboles `CreateNumberSprite`, `CreateStartSprite`. `Task_MinigameCountdown` et `InitStartGraphic` déréférencent aussi les IDs après création. `src/minigame_countdown.c:409-421,527-535`.
- **Double compteur START sans linkage visuel.** `CreateStartSprite` crée deux sprites avec les mêmes données callback séparées, puis `IsStartGraphicAnimRunning(tSpriteId2)` attend seulement que le callback du sprite droit cesse. `src/minigame_countdown.c:538-541,600-666`, symboles `IsStartGraphicAnimRunning`, `SpriteCB_Start`. Si les deux sprites divergent, la fin peut être calculée depuis le seul sprite droit.
- **Le mode statique est conservé sans usage actif.** Toutes les variantes `Task_StaticCountdown*` sont explicitement `UNUSED`, mais restent capables d’être instanciées via `CreateStaticCountdownTask`; elles déréférencent les IDs de sprites sans vérification similaire. `src/minigame_countdown.c:161-305`, symbole `Task_StaticCountdown_Init`.

## 5. Oublis & parties incomplètes
- `InitStartGraphic` reçoit `spriteId1` mais ne l’utilise pas; le commentaire de la fonction indique explicitement que son premier argument est unused. `src/minigame_countdown.c:527-535`, symbole `InitStartGraphic`.
- Les variantes statiques `CreateStaticCountdownTask`, `StartStaticCountdown`, `IsStaticCountdownRunning` sont explicitement `UNUSED`; aucune appelante active n’a été identifiée. `src/minigame_countdown.c:161-182`.
- Aucun TODO/FIXME explicite n’est présent.

## 6. Code bizarre / à revoir
- L’état utilise un mélange de données Task numériques `data[0]` et macros nommées, notamment `tTilesTag` commence à `data[2]`, laissant `data[1]` non initialisé sans commentaire de raison. `src/minigame_countdown.c:376-380`.
- La même machine dépend simultanément de quatre callbacks/états: état Task, états sprite du chiffre, champs affine, champs callback START. `src/minigame_countdown.c:409-421,438-516,600-666`.
- La fonction statique réutilise `tPrevTime` sur `data[10]` alors que `tY` utilise déjà `data[10]`, mais cette variante est inactive; le partage est un reliquat historique. `src/minigame_countdown.c:112-122,267-297`.
