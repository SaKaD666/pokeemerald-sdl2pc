# `fldeff_cut.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_cut.c`; aucun header `.h` propre au module
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — remplacement des graphismes embarqués par des pointeurs/frames initialisés depuis la ROM, remplacement du tableau dynamique alloué par des IDs fixes dans EWRAM et ajout de chemins de fallback en cas d'échec d'allocation (`src/fldeff_cut.c:117-129, 350-373, 595-625`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu

Ce fichier implémente les mouvements de terrain liés à Coupe : détection des arbres coupables et carrés d'herbes, conversion des métatiles coupés, animation des touffes d'herbe, capacité Hyper Cutter étendant la zone, nettoyage des effets et reprise des commandes joueur/scripts.

## 3. Fonctionnement interne & contexte

- **Cycle de vie / déclenchement :** `SetUpFieldMove_Cut()` est appelé par le menu Field Move pour sélectionner arbre ou herbe; il prépare `gFieldCallback2`/`gPostMenuFieldCallback`. `FldEff_UseCutOnGrass()` et `FldEff_UseCutOnTree()` créent une tâche de mouvement; elles sont exécutées depuis les scripts/Field Effects. `FldEff_CutGrass()` modifie la carte et lance les sprites d'herbe.
- **Structures & état global :** utilise `gPlayerFacingPosition`, `gFieldEffectArguments`, `gTasks`, `gSprites`, `gObjectEvents` et les métatiles via `fieldmap.c`. `sHyperCutTiles[25]` stocke les cases Coupe étendue, `sCutGrassSpriteIds[8]` garde les IDs de sprites dans EWRAM et `sCutSquareSide`/les compteurs délimitent la zone selon Hyper Cutter.
- **Fonctions clés :** `SetUpFieldMove_Cut()` teste les collisions, hauteurs et comportements métatiles; `SetCutGrassMetatile()` et `SetCutGrassMetatiles()` convertissent herbes/tall grass/grasses de base secrète; `FldEff_CutGrass()` lance jusqu'à huit sprites d'herbe; les callbacks font tourner les touffes puis `FinishCutGrass()` nettoie, libère les contrôles et déclenche l'événement Mew si nécessaire.
- **Interactions avec le reste du dépôt :** appelé par les scripts via `field_effect.c` et les menus via `party_menu.c`; dépend de `fieldmap.c`, `field_camera.c`, `field_player_avatar.c`, `event_object_movement.c`, `event_object_lock.c`, `overworld.c`, `sprite.c`, `task.c` et `script.c`. Les graphismes sont initialisés par `src/platform/rom_graphics.c:318-329`.

```mermaid
flowchart LR
    Menu[SetUpFieldMove_Cut] --> Callback[Field callback]
    Callback --> Task[FldEff_UseCut*]
    Task --> Effect[FldEff_CutGrass]
    Effect --> Map[MapGrid / DrawWholeMapView]
    Effect --> Sprites[8 grass sprites]
    Sprites --> Cleanup[FinishCutGrass]
    Cleanup --> Unlock[Unfreeze / unlock controls]
```

## 4. Défauts, bugs & risques techniques

- Moyenne — `src/fldeff_cut.c:117-129` : `FldeffCut_InitRomGraphics()` utilise des adresses ROM fixes `0x4F6E58` et `0x4F6E98` sans vérifier `rom != NULL`, la taille de la ROM ou sa variante. Une ROM incompatible peut fournir des pointeurs invalides pour le sprite et la palette de l'herbe.

## 5. Oublis & parties incomplètes

- `src/fldeff_cut.c:29-30` : `gFieldEffectPic_CutGrass` et `gFieldEffectPal_CutGrass` restent déclarés `extern` mais ne sont pas référencés après l'introduction de `FldeffCut_InitRomGraphics`; ce sont des reliquats d'ancienne représentation graphique.
- Aucun `TODO`/`FIXME` actif ni stub principal n'a été trouvé dans les chemins Coupe actifs.

## 6. Code bizarre / à revoir

- Faible — `src/fldeff_cut.c:595-625` : `FinishCutGrass()` possède deux branches selon `sCutGrassSpriteCount`, permettant à une allocation sans sprite de nettoyer directement la palette/active-list. Elle est appelée aussi potentiellement depuis plusieurs sprites, donc son code doit rester idempotent via le compteur remis à zéro; vérifier les callbacks encore actifs reste prudent.
- Faible — `src/fldeff_cut.c:350-373` : huit identifiants fixes remplacent l'ancien buffer dynamiquement alloué. Le fork supprime une fuite possible, mais suppose que `CUT_SPRITE_ARRAY_COUNT` suffit toujours et ne vérifie pas d'incohérence entre le compteur et les entrées supprimées.
