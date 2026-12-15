# `field_door.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_door.c`, `include/field_door.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — remplacement des copies CPU directes vers VRAM par `Bg_WriteCharSheet` et intégration des helpers graphiques SDL2 modernes.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce module anime les portes de l'overworld lors des entrées/sorties de bâtiments, redresse ou ferme les métatuiles de porte, sélectionne les graphiques/palettes correspondant au type de porte et fournit l'effet sonore approprié. Il couvre aussi les portes larges à deux tuiles et les portes synchronisées du corridor multi du Battle Tower.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `scrcmd.c` appelle les fonctions publiques depuis les commandes script `opendoor`, `closedoor`, `setdooropen` et `setdoorclosed`; `field_screen_effect.c` les utilise pour les warps, la sortie d'une carte, les ascenseurs Battle Tower et les transitions liées au joueur. Une animation ouverte/fermée active une `Task_AnimateDoor` jusqu'à épuisement de la séquence.
- **Structures & état global :** `sDoorAnimGraphicsTable` associe chaque métatile de porte à ses tiles 4 bpp, ses palettes de banques, sa taille (`1` ou `2` métatiles) et son type sonore. `DoorAnimFrame` donne une durée et un offset dans les données d'animation. Les tiles sont déposées dans la zone finale du charsheet BG0 réservée par `DOOR_TILE_START_SIZE1/SIZE2`; les variables globales du script special (`gSpecialVar_0x8004/5`) servent aux portes multi corridor.
- **Fonctions clés :** `FieldAnimateDoorOpen/Close` vérifient la métatuile puis démarrent la tâche; `Task_AnimateDoor` et `AnimateDoorFrame` avancent les frames; `CopyDoorTilesToVram` écrit les tuiles via le backend SDL2; `DrawCurrentDoorAnimFrame` construit les entrées BG; `FieldSetDoorOpened/Closed` redessinent immédiatement la porte ouverte/fermée; `GetDoorSoundEffect` choisit l'effet sonore normal, coulissant ou arena.
- **Interactions avec le reste du dépôt :** `scrcmd.c` orchestre les scripts; `field_screen_effect.c` synchronise la porte avec les animations de sortie/entrée; `field_camera.c` redessine les métatuiles via `DrawDoorMetatileAt`/`CurrentMapDrawMetatileAt`; `metatile_behavior.c` valide le comportement de porte; `task.c` fournit le cycle de tâche; `bg.c`/`platform/gfx.c` exécutent les écritures charsheet.

```mermaid
flowchart TD
    A[Script or field screen effect] --> B{Métatile porte ?}
    B -- non --> C[Retour -1]
    B -- oui --> D{Ouvrir / fermer / fixer}
    D --> E[FieldAnimateDoorOpen/Close]
    E --> F[Create Task_AnimateDoor]
    F --> G[AnimateDoorFrame]
    G --> H[CopyDoorTilesToVram]
    H --> I[Build/DrawDoorMetatile]
    I --> J[FieldCamera redraw]
    G -->|frame finale| K[DestroyTask]
    D --> L[FieldSetDoorOpened/Closed]
    L --> J
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et vérification des appels dans les scripts, les effets d'écran et la couche caméra/BG.

## 5. Oublis & parties incomplètes
- `Debug_FieldAnimateDoorOpen` (`src/field_door.c:503-506`) est une fonction debug statique marquée `UNUSED`; elle ne vérifie pas que la métatile ciblée est une porte, contrairement aux APIs publiques. Elle n'a aucun appel dans le dépôt et ne constitue pas un chemin runtime actif.

## 6. Code bizarre / à revoir
- **Faible — tableaux de remplissage** (`src/field_door.c:54-57`) : `sFiller1[0x5900]` et `sFiller2[0x140]` sont des zéros explicites placés autour de graphismes de portes; leur taille semble servir d'alignement/layout ROM historique plutôt qu'à une logique runtime. Ils méritent une relecture seulement si les graphismes stockés dans `door_anims/unused_*` sont retraités ou déplacés.
- **Faible — métatile spéciale codée en dur** (`src/field_door.c:263`) : `0x3B0` est utilisée pour une porte Battle Frontier « unused » sans constante de métatile correspondante. Le commentaire du tableau explique l'origine probable, mais la valeur demeure fragile à une re-génération ou renumérotation des métatuiles.
