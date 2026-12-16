# `mauville_old_man.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/mauville_old_man.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non — aucune modification fonctionnelle détectée avec `origin/battle`; le fichier a été ajouté puis conservé sans changement lors des synchronisations historiques.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header attribue les identifiants des différentes personnalités du vieil homme de Mauville. Ils permettent de choisir et conserver dans la sauvegarde l'un des cinq personnages actifs (Bard, Hipster, Trader, Storyteller ou Giddy), ainsi que deux slots historiques inutilisés.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetMauvilleOldMan()` sélectionne une personnalité à partir du chiffre du trainer ID (`src/mauville_old_man.c:114-138`) et initialise la structure correspondante de `gSaveBlock1Ptr->oldMan`. `Script_GetCurrentMauvilleMan()` expose ensuite l'ID au script (`src/mauville_old_man.c:141-149`), qui effectue le branchement dans `data/scripts/mauville_man.inc:1-8`.
- **Structures & état global :** Les ordinals correspondent au champ `id` commun des variantes de l'union `OldMan` dans `include/global.h:700-770`. Chaque structure stocke son ID dans la sauvegarde pour que `GetCurrentMauvilleOldMan()` puisse retrouver la variante active.
- **Fonctions clés :** Les constantes sont consommées par `SetMauvilleOldMan()`, `GetCurrentMauvilleOldMan()`, `ResetMauvilleOldManFlag()` et les initialisateurs `SetupBard()`, `SetupHipster()`, `SetupTrader()`, `StorytellerSetup()` et `SetupGiddy()`.
- **Interactions avec le reste du dépôt :** `src/mauville_old_man.c` contient le système principal, `src/trader.c` initialise l'identité Trader, `data/scripts/mauville_man.inc` branche les dialogues, `include/global.h` fournit l'union sauvegardée et `src/data/object_events/object_event_graphics_info_pointers.h:503-504` fournit des graphismes résiduels aux deux slots inutilisés.

```mermaid
flowchart LR
    A[Trainer ID] --> B[SetMauvilleOldMan]
    B --> C[ID 0..4]
    C --> D[Bard/Hipster/Trader/Storyteller/Giddy]
    D --> E[gSaveBlock1Ptr.oldMan.*.id]
    E --> F[Script_GetCurrentMauvilleMan]
    F --> G[Branchements scripts Mauville]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié dans ce header après lecture et vérification du contexte. Les valeurs 0–6 restent compatibles avec le champ `u8 id` des variantes de sauvegarde.

## 5. Oublis & parties incomplètes
- Faible — `MAUVILLE_MAN_UNUSED1` et `MAUVILLE_MAN_UNUSED2` sont déclarés mais ne participent à aucun `switch` de variante active ni à aucun script Mauville actif (`include/constants/mauville_old_man.h:9-10`). Ils sont seulement reliés à des entrées historiques de graphismes dans `src/data/object_events/object_event_graphics_info_pointers.h:503-504`.

## 6. Code bizarre / à revoir
- Faible — la série active 0–4 est suivie de deux ordinals sans rôle actif 5–6 (`include/constants/mauville_old_man.h:4-10`). Le tableau graphique les traite encore comme des variantes d'objet valides, mais aucun chemin d'initialisation ne les sélectionne.
