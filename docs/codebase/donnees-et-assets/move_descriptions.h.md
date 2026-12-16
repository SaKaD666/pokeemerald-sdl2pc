# `move_descriptions.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/move_descriptions.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — le fork étend les constantes jusqu’à 848 attaques et ajoute 493 entrées explicites avec la description factice « A Gen 4-9 move. » pour les mouvements 355 à 847.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier fournit les descriptions affichées pour les attaques dans les écrans résumé, réapprentissage et contest. Elle couvre la table des attaques sans l’entrée `MOVE_NONE`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `gMoveDescriptionPointers` est utilisé par `src/pokemon_summary_screen.c:4174`, `src/menu_specialized.c:812` et les écrans associés. L’indexeur soustrait systématiquement 1 à l’ID move.
- **Structures & état global :** `gMoveDescriptionPointers[MOVES_COUNT - 1]` contient 847 pointeurs, de `MOVE_POUND-1` à `MOVE_MALIGNANT_CHAIN-1`. `MOVES_COUNT` vaut 848 dans `include/constants/moves.h:854`.
- **Fonctions clés :** Les 355 anciennes descriptions nommées restent pour les attaques jusqu’à `MOVE_PSYCHO_BOOST`; les nouveaux IDs pointent vers des littéraux `_("A Gen 4-9 move.")`.
- **Interactions avec le reste du dépôt :** Dépend de `include/constants/moves.h` et du mapping `MOVE_* - 1`; consommé par summary Pokémon, menu Move Relearner et descriptions Contest.

```mermaid
flowchart LR
    A[MOVE ID] -->|move - 1| B[gMoveDescriptionPointers]
    B --> C[pokemon_summary_screen.c]
    B --> D[menu_specialized.c]
    B --> E[Contest description]
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/data/text/move_descriptions.h:1777-2269`, symboles `gMoveDescriptionPointers`, `MOVE_ROOST` à `MOVE_MALIGNANT_CHAIN`: les 493 attaques modernes 355–847 utilisent toutes « A Gen 4-9 move. » au lieu d’une description propre. Tout écran summary/move relearner affichera le même placeholder pour ces attaques.
- Moyenne — `src/data/text/move_descriptions.h:1421,1541-2269`, symbole `gMoveDescriptionPointers`: chaque nouvelle ligne pointe vers un littéral `_()` sans chaîne source séparée, rendant la vérification de 493 descriptions plus difficile et masquant leur état placeholder sous une initialisation valide.

## 5. Oublis & parties incomplètes
- Les attaques modernes 355–847 n’ont aucune description mécanique dédiée: `src/data/text/move_descriptions.h:1777-2269`.

## 6. Code bizarre / à revoir
- Le bloc moderne répétitif utilise exactement le même texte pour 493 entrées; `src/data/text/move_descriptions.h:1777-2269` devrait être remplacé par des descriptions individuelles ou au minimum par une étiquette de provenance explicite si les placeholders sont temporaires.
