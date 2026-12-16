# `battle_anim_internal.h`

## 1. Carte d'identité
- **Fichiers :** `include/battle_anim_internal.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — header ajouté par le fork en 2024 pour fournir `CMD_ARGS` aux fichiers d’animations modernes; son contenu n’est pas issu d’un ancien header `.h` présent dans la base GBA.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce petit header interne fournit une abstraction locale permettant aux fonctions des fichiers d’animation de combat de nommer les cases de `gBattleAnimArgs` comme des champs. Il relie les arguments reçus depuis l’interpréteur bytecode de [battle_anim.c](battle_anim.c.md) à des écritures lisibles telles que `cmd->x`, `cmd->duration` ou `cmd->relativeTo`, sans créer de stockage supplémentaire.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par les modules d’implémentation `battle_anim_*`. Chaque macro `CMD_ARGS(...)` est développée dans une fonction locale, juste avant la lecture des arguments partagés.
- **Structures & état global :** La macro ne déclare aucune donnée. Elle transforme uniquement l’accès à `gBattleAnimArgs`, tableau `EWRAM_DATA s16[ANIM_ARGS_COUNT]` déclaré dans [battle_anim.c](battle_anim.c.md:107). Le tableau est globalement exposé par [battle_anim.h](../../../include/battle_anim.h).
- **Fonctions clés :** `CMD_ARGS(...)` est la seule API du header. En build moderne (`MODERN=1`), elle déclare un pointeur `cmd` vers une struct anonyme dont les champs sont alignés sur `s16`. En build ancien (`MODERN=0`), elle déclare un type nommé `struct CMD_ARGS` dans le bloc courant puis définit une macro `cmd` pointant vers `gBattleAnimArgs`.
- **Interactions avec le reste du dépôt :** Le header est inclus notamment par `src/battle_anim_normal.c`, `src/battle_anim_dragon.c`, `src/battle_anim_bug.c`, `src/battle_anim_dark.c`, `src/battle_anim_water.c` et `src/battle_anim_effects_1.c`. Ces modules utilisent `gBattleAnimArgs` à partir des scripts chargés par `LaunchBattleAnimation` dans [battle_anim.c](battle_anim.c.md).

```mermaid
flowchart LR
  Script[Script battle_anim] --> Args[gBattleAnimArgs]
  Args --> Macro[CMD_ARGS]
  Macro --> Cmd[accès cmd->champ]
  Cmd --> Sprite[Callbacks sprites/tasks]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut propre à ce header identifié après lecture intégrale et vérification de ses appelants. La macro suppose que les types champs sont sur 16 bits (`s16`) et que leurs noms correspondent à l’ordre réel des arguments dans `gBattleAnimArgs`; cette convention est vérifiée par usage mais aucune validation automatique n’existe.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Faible — `include/battle_anim_internal.h:11-15` : `CMD_ARGS` possède deux expansions très différentes selon `MODERN`. Cette divergence est volontaire pour préserver la compatibilité avec les builds prét/GCC historique, mais elle rend les erreurs de layout plus difficiles à détecter hors du chemin moderne.
