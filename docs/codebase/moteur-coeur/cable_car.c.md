# `cable_car.c`

## 1. Carte d'identité
- **Fichiers :** `src/cable_car.c`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (adaptation au rendu SDL2 : `SetFrameViewToGbaSize`, `Bg_ResetDynamicResources`, `Gfx_ResetLayers`, `INCGFX_U16`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
`src/cable_car.c` gère la cinématique complète du téléphérique du Mont Chimnée (montée et descente selon `gSpecialVar_0x8004` / `GOING_DOWN`), incluant :
- Le défilement parallaxe sur 4 couches de BG (`ground`, `trees`, `bg_mountains`, `pylon`).
- Les sprites de la cabine, de la porte, du câble, du joueur et des randonneurs (`SpriteCB_CableCar`, `SpriteCB_Player`, `SpriteCB_HikerGoingUp`/`Down`).
- La gestion de la météo de cendres volcaniques (`WEATHER_VOLCANIC_ASH`) et de la musique (`MUS_CABLE_CAR`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Lancée depuis le script du téléphérique via `CableCar()` (`src/cable_car.c:238`), qui crée `Task_LoadCableCar`, puis bascule sur `CB2_LoadCableCar` (machine à états en 10 étapes) → `CB2_CableCar` → `CB2_EndCableCar` → `CB2_LoadMap`.
- **Structures & état global :**
  - `sCableCar` (`struct CableCar *`, `EWRAM_DATA`) : allouée par `AllocZeroed` dans `CB2_LoadCableCar` (`src/cable_car.c:261`) et libérée avec ses 4 tilemaps décompressées dans `CB2_EndCableCar` (`src/cable_car.c:396-400`).
- **Adaptations du fork :**
  - `SetFrameViewToGbaSize(TRUE)` à l'entrée (`src/cable_car.c:254`) et `(FALSE)` à la sortie (`src/cable_car.c:406`).
  - `Bg_ResetDynamicResources(); Gfx_ResetLayers();` (`src/cable_car.c:258,401`).
  - Tilemaps migrées vers `INCGFX_U16` (`src/cable_car.c:136-138,140`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
