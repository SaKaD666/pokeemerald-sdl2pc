# `braille_puzzles.c`

## 1. Carte d'identité
- **Fichiers :** `src/braille_puzzles.c`, `include/braille_puzzles.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout d'un garde `TASK_NONE` dans `FldEff_UsePuzzleEffect` (`src/braille_puzzles.c:264-273`) pour nettoyer l'effet de champ et restaurer les contrôles si aucun emplacement de tâche n'est disponible.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module contient les vérifications et effets de terrain des énigmes Braille de Hoenn. Il ouvre la Chambre Scellée via Dig, déclenche l'ouverture des tombes de Regirock et Registeel via Rock Smash/Flash, pilote les effets visuels/caméra des tombes, et vérifie le circuit complet du puzzle de Regice à l'Île Antique.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `fldeff_dig.c` appelle `ShouldDoBrailleDigEffect` puis `DoBrailleDigEffect`; `fldeff_rocksmash.c` appelle `ShouldDoBrailleRegirockEffect` pour programmer `SetUpPuzzleEffectRegirock`; `fldeff_flash.c` appelle `ShouldDoBrailleRegisteelEffect` pour programmer `SetUpPuzzleEffectRegisteel`. `FldEff_UsePuzzleEffect` est l'effet de champ lancé par le menu Pokémon et choisit le callback Regirock ou Registeel selon `sIsRegisteelPuzzle`. `field_control_avatar.c` vérifie `ShouldDoBrailleRegicePuzzle` au passage normal du joueur.
- **Structures & état global :** `sIsRegisteelPuzzle` mémorise en EWRAM quelle tombe doit être ouverte par `FldEff_UsePuzzleEffect`. `sRegicePathCoords` décrit les coordonnées exactes autorisées du circuit. Les fonctions partagent les flags sauvegardés des puzzles, les variables temporaires/permanentes Regice, la position joueur, `gFieldEffectArguments`, `gTasks` et la grille métatuiles.
- **Fonctions clés :** `ShouldDoBrailleDigEffect`/`DoBrailleDigEffect` ouvrent l'entrée Scellée; `ShouldDoBrailleRegirockEffect`/`ShouldDoBrailleRegisteelEffect` vérifient carte, position et drapeau; `SetUpPuzzleEffect*` transmet la sélection Pokémon à l'effet de champ; `FldEff_UsePuzzleEffect` crée une tâche et affecte le callback tombstone; `Task_SealedChamberShakingEffect` pilote les secousses; `ShouldDoBrailleRegicePuzzle` accumule les tuiles parcourues dans les trois variables Regice puis ouvre l'entrée au retour sur la Braille centrale.
- **Interactions avec le reste du dépôt :** appelle [`fldeff_dig.c`](./fldeff_dig.c.md), `fldeff_rocksmash.c`, `fldeff_flash.c`, `field_control_avatar.c`, `field_effect.c`, `field_camera.c`, `task.c`, `event_data.c`, `fieldmap.c` et les scripts de messages. Les flags/variables sont définis dans les constantes de sauvegarde et les scripts de jeu.

```mermaid
flowchart TD
    A[Field move from menu or player step] --> B{Puzzle and location valid?}
    B -- Dig --> C[DoBrailleDigEffect]
    B -- Rock Smash --> D[SetUpPuzzleEffectRegirock]
    B -- Flash --> E[SetUpPuzzleEffectRegisteel]
    D --> F[FldEff_UsePuzzleEffect]
    E --> F
    F --> G{Task available?}
    G -- non --> H[Restore controls]
    G -- oui --> I[Callback tombstone]
    I --> J[Modify metatiles and set completed flag]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.
- Les fonctions de détection sont séquentiellement simples et vérifient les flags avant modification de la carte; le garde fork `FldEff_UsePuzzleEffect` évite désormais le cas `TASK_NONE` sans corruption de pointeur de tâche.

## 5. Oublis & parties incomplètes
- `CheckRelicanthWailord` (`src/braille_puzzles.c:92-105`) n'a aucun appel externe trouvé dans le dépôt et n'est pas déclarée dans `include/braille_puzzles.h`; elle est donc un résidu historique non relié au circuit Braille actuel.
- `ShouldDoBrailleRegirockEffectOld` (`src/braille_puzzles.c:107-109`) est une fonction vide conservée sans appel ni déclaration.
- `DoBrailleWait` (`src/braille_puzzles.c:259`) est statique, marquée `UNUSED` et implémentée par un corps vide, sans tâche associée active.
- Les deux callbacks `UseRegirockHm_Callback` et `UseRegisteelHm_Callback` sont actifs via les pointeurs de tâche.

## 6. Code bizarre / à revoir
- **Faible — conjecture laissée dans le code** (`src/braille_puzzles.c:106`, `src/braille_puzzles.c:258`, `src/braille_puzzles.c:263`) : plusieurs commentaires théoriques (« THEORY », « another commented out », « why did GF merge ») documentent l'origine du jeu sous forme d'hypothèses au lieu de faits vérifiés.
- **Faible — résidus des anciennes implémentations** (`src/braille_puzzles.c:92-109`, `src/braille_puzzles.c:259`) : une détection Relicanth/Wailord, une ancienne fonction Regirock vide et une attente vide sont conservées alors que les chemins actifs sont les fonctions Emerald actuelles.
