# `contest_text_tables.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/contest_text_tables.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Modifié (fork) — l’historique récent visible ne contient que le nettoyage historique des espaces en fin de ligne; aucune modification fonctionnelle SDL2 identifiable.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier expose les chaînes externes Contest et assemble les tables de pointeurs utilisées pour les descriptions d’effets, catégories de move, résultats d’appeal/rond, conditions, noms invalides et autres textes de l’interface.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les tableaux sont inclus dans `contest.c` et les pointeurs sont lus pendant l’affichage des descriptions de moves, des catégories, des resultats d’appeal et des résultats de round.
- **Structures & état global :** les principales tables sont `gContestEffectDescriptionPointers[48]`, `gContestMoveTypeTextPointers[5]`, `sAppealResultTexts[62]`, `sRoundResultTexts` et `sContestConditions[5]`; les tableaux statiques `sUnusedComboMoveNameTexts`, `sUnusedAppealResultTexts` et `sInvalidContestMoveNames` sont aussi conservés dans le fichier.
- **Fonctions clés :** `gContestEffectDescriptionPointers` traduit un `CONTEST_EFFECT_*` vers une description; `gContestMoveTypeTextPointers` traduit une catégorie; `sAppealResultTexts` traduit un `CONTEST_STRING_*`; `sRoundResultTexts` traduit le niveau d’attention d’un contestant; `sContestConditions` fournit les noms des cinq conditions.
- **Interactions avec le reste du dépôt :** les pointeurs sont consommés par `contest.c`, `menu_specialized.c` et `pokemon_summary_screen.c`; les IDs viennent de `include/constants/contest.h` et les textes provenant des chaînes globales incluses via `global.h`.

```mermaid
flowchart TD
    A[Effect/move/category ID] --> B[Table de pointeurs Contest]
    B --> C[gContestEffectDescriptionPointers]
    B --> D[gContestMoveTypeTextPointers]
    E[CONTEST_STRING ID] --> F[sAppealResultTexts]
    G[attentionLevel] --> H[sRoundResultTexts]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Plusieurs tables sont explicitement historiques ou inutilisées: `sUnusedComboMoveNameTexts`, `sUnusedAppealResultTexts`, ainsi que les entrées 6+ de `sRoundResultTexts` commentées comme inutilisées. `src/data/contest_text_tables.h:272-288,298-329`.
- Les trois derniers éléments de `sRoundResultTexts` sont des pointeurs vides répétés avant une entrée finale et leur plage n’est pas utilisée par les appels identifiés. `src/data/contest_text_tables.h:330-350`, appel `contest.c:2619`.

## 6. Code bizarre / à revoir
- `sUnusedComboMoveNameTexts` contient deux fois `gText_RainDance` et exclut plusieurs noms modernes, ce qui confirme son état d’ancien artefact. `src/data/contest_text_tables.h:272-288`.
- `sRoundResultTexts` mélange 0–5 comme plage active documentée puis de nombreux IDs gameplay 6+ explicitement marqués comme inutilisés, sans sentinelle structurée séparée. `src/data/contest_text_tables.h:313-350`.
