# `src/evolution_graphics.c`

## 1. Carte d'identité
- **Fichiers :** `src/evolution_graphics.c`, `include/evolution_graphics.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Modifié — retrait de chemins GBA/Makefile historiques; la mécanique native des sprites, matrices OAM et animations scintillantes reste en place, avec migrations graphiques/palette du port SDL2.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module fournit les effets visuels de l'écran d'évolution: chargement du sprite/palette des étincelles, cinq formes d'animation des étincelles, allocation des matrices OAM réservées et alternance de taille des sprites avant/après évolution.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** appelé depuis `src/evolution_scene.c` via `LoadEvoSparkleSpriteAndPal()`, `EvolutionSparkles_*()` et `CycleEvolutionMonSprite()` pendant la machine à états normale ou l'évolution par échange.
- **Structures & état global :** contient les ressources graphics/palette statiques `sEvoSparkle_Gfx`/`sEvoSparkle_Pal`, les tables OAM/animations, `sEvoSparkleMatrices`, l'état global local `sEvolutionMatricesReserved` et les champs `data[]` des tasks/sprites pour timers, amplitude, vitesse et IDs de sprites.
- **Fonctions clés :** `LoadEvoSparkleSpriteAndPal()` charge les ressources; les quatre familles `EvolutionSparkles_*` créent des tâches temporisées; `ReserveOamMatrices()`/`SetOamMatrix()` gèrent l'affichage affine; `CycleEvolutionMonSprite()` alterne les deux Pokémon en agrandissant/rétrécissant leurs matrices; `ReleaseEvolutionMatrices()` libère la plage réservée 20–31.
- **Interactions avec le reste du dépôt :** [src/evolution_scene.c](../../../src/evolution_scene.c) orchestre les appels. Dépend de `sprite.c` pour OAM/matrices/sprites, `palette.c` pour fades, `trig.c` pour Sin/Cos, `task.c` pour les callbacks temporisés, `random.c` et les sons d'évolution.

```mermaid
flowchart LR
  Scene[evolution_scene.c] --> Load[LoadEvoSparkleSpriteAndPal]
  Scene --> Spiral[EvolutionSparkles_SpiralUpward]
  Scene --> Arc[EvolutionSparkles_ArcDown]
  Scene --> Cycle[CycleEvolutionMonSprite]
  Scene --> Circle[EvolutionSparkles_CircleInward]
  Scene --> Spray[EvolutionSparkles_SprayAndFlash]
  Cycle --> OAM[SetOamMatrix 30/31]
  Spiral --> Matrices[ReserveOamMatrices 20-31]
  Matrices --> Release[ReleaseEvolutionMatrices]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique confirmé. Les entrées sprites sont bien vérifiées contre `MAX_SPRITES` lors de la création et `SetOamMatrix()` borne `matrixNum` contre `OAM_MATRIX_COUNT` dans `src/sprite.c:1090-1095`; `ReserveOamMatrices()` vérifie les collisions avant réservation dans `src/sprite.c:2116-2123`.

## 5. Oublis & parties incomplètes
- Faible — `src/evolution_graphics.c:74-83`: `sUnused[]` est défini mais aucun lecteur n'est identifié dans le fichier.
- Faible — `src/evolution_graphics.c:438-441,492-495`: `tSpecies data[2]` est explicitement commenté `Never read`; les paramètres `species` de `EvolutionSparkles_SprayAndFlash()` et `_Trade()` ne modifient donc pas l'effet graphique actuel.

## 6. Code bizarre / à revoir
- Faible — `src/evolution_graphics.c:74-83,94-96`: `sUnused[]` contient des offsets trigonométriques historiques mais reste déconnecté de toute création de sprite, tandis que les matrices principales sont codées par plages littérales `20–31` et `30/31`.
- Faible — `src/evolution_graphics.c:567-577`: si la réservation des matrices échoue, `CycleEvolutionMonSprite()` positionne directement `tScaleSpeed=128`; le task bascule alors vers le Pokémon final sans animation affine, ce qui est un mode de repli mais n'est pas explicité dans l'API.
