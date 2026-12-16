# `lilycove_lady.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/lilycove_lady.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Non dans son contenu principal; une modification historique remplace l’ancien ID `ITEM_TM15_HYPER_BEAM` par `ITEM_TM_HYPER_BEAM`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les constantes graphiques, questions, réponses, prix, préférences d’objets, noms de monstres et catégories utilisées par les trois variantes de la Lilycove Lady: Quiz, Favor et Contest.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/lilycove_lady.c:20` inclut ce fichier; `InitLilycoveLady` initialise une variante déterminée par l’ID de trainer, puis les tableaux statiques alimentent ses états sauvegardés.
- **Structures & état global :** les données sont principalement `static const`; chaque Lady partage l’union sauvegardée `LilycoveLady` à `include/global.h:895-902`, stockée dans `gSaveBlock1Ptr->lilycoveLady` à `include/global.h:1130`.
- **Fonctions clés :** les 16 questions Easy Chat sont indexées via `sQuizLadyQuizQuestions[]` avec une réponse/prix parallèle dans `sQuizLadyQuizAnswers[]` et `sQuizLadyPrizes[]`. Les préférences Favor sont représentées par six listes terminées par `ITEM_NONE`, avec récompenses parallèles dans `sFavorLadyPrizes[]`. Le Contest Lady associe catégories, objets graphiques, espèces, noms et noms de concours.
- **Interactions avec le reste du dépôt :** les questions utilisent `QUIZ_QUESTION_LEN=9`; les structures utilisent `include/constants/lilycove_lady.h`; le runtime est dans `src/lilycove_lady.c`, avec appels depuis scripts, TV et mélange d’enregistrements.
- **Historique du fork :** le seul changement identifié sur ce fichier est la référence modernisée à `ITEM_TM_HYPER_BEAM` au lieu de `ITEM_TM15_HYPER_BEAM` dans le commit `912a80e27`.

```mermaid
flowchart LR
    A[src/data/lilycove_lady.h] --> B[src/lilycove_lady.c]
    B --> C[LilycoveLady save union]
    C --> D[Quiz / Favor / Contest Lady]
    D --> E[Scripts / TV / record mixing]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture intégrale et vérification des tableaux utilisés par `src/lilycove_lady.c`.

## 5. Oublis & parties incomplètes
- Rien à signaler dans ce fichier de données; les pointeurs graphiques et tableaux ont des tableaux consommateurs de tailles cohérentes avec leurs catégories constantes.

## 6. Code bizarre / à revoir
- Les données Quiz utilisent plusieurs tableaux parallèles: questions, réponses et prix doivent rester alignés aux mêmes indices: `src/data/lilycove_lady.h:199-296`. C’est robuste tant que ces trois catalogues sont modifiés ensemble, mais une extension future peut facilement les désynchroniser.
