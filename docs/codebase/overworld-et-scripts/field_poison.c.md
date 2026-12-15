# `field_poison.c`

## 1. Carte d'identité
- **Fichiers :** `src/field_poison.c`, `include/field_poison.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non — aucune modification fonctionnelle SDL2 détectée dans les cinq derniers commits examinés; le fichier conserve la logique pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce module applique les dégâts de poison au groupe pendant la marche dans l'overworld, détecte les Pokémon tombés KO et prépare le résultat de white out. Il distingue l'évanouissement normal du contexte Battle Frontier/Pyramid/Pike/Trainer Hill.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `field_control_avatar.c` appelle `DoPoisonFieldEffect` tous les quatre pas depuis `UpdatePoisonStepCounter`. Les scripts de terrain appellent `TryFieldPoisonWhiteOut` via le spécial enregistré dans `data/specials.inc`, qui suspend le script et attend une tâche. `ScriptContext_Enable/Stop` synchronise le résultat avec le bytecode.
- **Structures & état global :** aucune grosse structure locale; lit/écrit `gPlayerParty`, `gStringVar1`, `gSpecialVar_Result`, puis utilise `gTasks[].data` pour parcourir les six emplacements du groupe. Les constantes de retour proviennent de `constants/field_poison.h`.
- **Fonctions clés :** `DoPoisonFieldEffect` décrypte le statut poison, décrémente les HP puis déclenche `FldEffPoison_Start`; `TryFieldPoisonWhiteOut` crée la tâche synchronisée; `Task_TryFieldPoisonWhiteOut` affiche les messages de K.O. un à un, recalculates tous les membres et écrit `gSpecialVar_Result`; `AllMonsFainted`/`MonFaintedFromPoison` séparent espèces, œufs, HP et statut.
- **Interactions avec le reste du dépôt :** `field_control_avatar.c` déclenche les dégâts; `fldeff_misc.c` affiche l'effet écran; `field_message_box.c` affiche les messages; `script.c` suspend/reprend l'exécution; `battle_pike.c`, `battle_pyramid.c`, `trainer_hill.c` déterminent les whiteouts spécifiques aux facilities.

```mermaid
flowchart TD
    A[4e pas overworld] --> B[DoPoisonFieldEffect]
    B --> C{Poisonnés / KO ?}
    C --> D[FldEffPoison_Start]
    D --> E[Retour FLDPSN_PSN/FLDPSN_FNT]
    F[Script field_poison] --> G[TryFieldPoisonWhiteOut]
    G --> H[Stop script + tâche]
    H --> I[Traiter chaque Pokémon KO]
    I --> J[Afficher message K.O.] 
    J --> K[Calcul groupe entier]
    K --> L[gSpecialVar_Result]
    L --> M[Enable script + DestroyTask]
```

## 4. Défauts, bugs & risques techniques
- **Faible — opérateur bit-à-bit non corrigé** (`src/field_poison.c:95`) : avec `BUGFIX` désactivé par défaut (`include/config.h:48`), la branche tente `CurrentBattlePyramidLocation() | InBattlePike() || InTrainerHillChallenge()`. L'opérateur `|` force une évaluation inutile de `CurrentBattlePyramidLocation()` et `InBattlePike()`, au lieu du court-circuit de `||`; cela peut masquer une logique booléenne ou provoquer des effets secondaires, alors que la branche corrigée utilise uniquement `||`.

## 5. Oublis & parties incomplètes
Rien à signaler : toutes les fonctions publiques sont utilisées dans le flux terrain/script; les branches facility disposent de prédicats appelants vérifiables.

## 6. Code bizarre / à revoir
- **Faible — doublons de logique activés par `BUGFIX`** (`src/field_poison.c:92-96`) : le fork conserve une ancienne expression avec `|` dans le fallback `#else` et une nouvelle expression correcte sous `BUGFIX`. Comme `BUGFIX` est commenté dans `include/config.h:48`, le mode de production actuel utilise explicitement l'ancien comportement.
