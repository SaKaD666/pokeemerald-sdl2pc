# `field_tasks.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/field_tasks.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non (aucune différence détectée avec `origin/battle`; seul le bit d'exécution du fichier apparaît dans l'historique local)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier définit les identifiants numériques des callbacks exécutés à chaque passage de tâche de terrain. Les scripts de carte utilisent ces constantes pour choisir l'effet overworld actif : cendres, ponts, glace, camion, base secrète ou sol fissuré.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les constantes sont incluses par `src/field_tasks.c` pour initialiser `sPerStepCallbacks` et sont incluses par `data/event_scripts.s` afin que les scripts puissent passer un ordinal à `setstepcallback`.
- **Structures & état global :** Aucune structure ni variable globale; huit macros ordinales (`STEP_CB_DUMMY` à `STEP_CB_CRACKED_FLOOR`) indexent le tableau statique `sPerStepCallbacks` dans `src/field_tasks.c:60-69`.
- **Fonctions clés :** Le header ne déclare aucune fonction. Les symboles clés sont consommés par `ActivatePerStepCallback()` (`src/field_tasks.c:196-211`) et par `ScrCmd_setstepcallback` (`src/scrcmd.c:727-730`).
- **Interactions avec le reste du dépôt :** Le header est chargé depuis `src/field_tasks.c` et depuis les scripts assemblés. Il pilote indirectement les tâches persistantes documentées dans [field_tasks.c](field_tasks.c.md), ainsi que les scripts de cartes qui sélectionnent chaque callback (Fortree, Pacifidlog, Sootopolis, Route 113, Mirage Tower, Sky Pillar, etc.).

```mermaid
flowchart LR
    A[Script de carte setstepcallback] --> B[scrcmd.c: ScrCmd_setstepcallback]
    B --> C[field_tasks.c: ActivatePerStepCallback]
    C --> D[sPerStepCallbacks]
    D --> E[Callback terrain correspondant]
    F[include/constants/field_tasks.h] -. identifiants -.-> B
    F -. identifiants -.-> D
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Les ordinals sont des macros numériques dispersées dans un petit header plutôt qu'un enum; cette organisation est cohérente avec le style de scripts GBA et évite de modifier l'encodage historique des scripts. `include/constants/field_tasks.h:4-11`, symboles `STEP_CB_*`.
