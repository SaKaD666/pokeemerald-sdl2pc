# `src/data/battle_frontier/apprentice.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/battle_frontier/apprentice.h`, `include/apprentice.h`, `include/constants/apprentice.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — maintenu comme bloc de données Battle Frontier; les commits récents ont surtout converti des identifiants hexadécimaux en décimaux et normalisé la notation des pointeurs.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier centralise les données des 16 apprentis de la Battle Frontier: déclarations des textes localisés, identité et OT ID, classe d’installation, 10 espèces candidates, discours de défaite et tables de textes pour chaque étape des questions. Il fournit aussi les règles de filtres des attaques, le tirage des questions possibles et les callbacks script d’apprenti. Il est inclus par `src/apprentice.c` ([src/apprentice.c:117](/home/sakad/Botis/pokeemerald-sdl2pc/src/apprentice.c:117)).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** chargé comme données statiques lors de la compilation de `apprentice.c`; les fonctions du module lisent `gApprentices[]` lors de la création des équipes, des combats, des réponses aux questions et de l’affichage des noms/discours.
- **Structures & état global :** `struct ApprenticeTrainer` contient six noms localisés hors langue inutilisée, un OT ID, une classe, dix espèces, un identifiant et six mots Easy Chat de défaite ([include/apprentice.h:6](/home/sakad/Botis/pokeemerald-sdl2pc/include/apprentice.h:6)). `gApprentices[NUM_APPRENTICES]` contient exactement 16 entrées ([src/data/battle_frontier/apprentice.h:286](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_frontier/apprentice.h:286)).
- **Fonctions clés :** aucune fonction n’est définie dans ce fichier. Les données importantes sont les tables de textes, `gApprentices`, `sValidApprenticeMoves`, `sQuestionPossibilities`, `sApprenticeFunctions` et `sInitialApprenticeIds`.
- **Interactions avec le reste du dépôt :** consommé par `src/apprentice.c`, `src/battle_tower.c`, `src/pokemon.c` et `src/frontier_util.c`; les textes sont définis dans `data/text/apprentice.inc`; les identifiants viennent de `include/constants/apprentice.h`.
- La sélection suit `sInitialApprenticeIds` pour le premier apprenti puis `Random() % NUM_APPRENTICES` dans les rencontres suivantes ([src/apprentice.c:180](/home/sakad/Botis/pokeemerald-sdl2pc/src/apprentice.c:180)).

```mermaid
flowchart LR
    T[Scripts Battle Frontier] --> A[apprentice.c]
    D[src/data/battle_frontier/apprentice.h] --> A
    I[data/text/apprentice.inc] --> D
    D --> G[gApprentices]
    D --> Q[Tables de questions et textes]
    D --> M[sValidApprenticeMoves]
    G --> BT[battle_tower.c / pokemon.c / frontier_util.c]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture intégrale du fichier et vérification de ses consommateurs. Les dimensions principales sont cohérentes: 16 apprentis, 10 espèces par apprenti et 16 entrées indexées pour les séquences textuelles.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Le commentaire explique explicitement que les critères exacts de validité des attaques sont peu clairs ([src/data/battle_frontier/apprentice.h:562](/home/sakad/Botis/pokeemerald-sdl2pc/src/data/battle_frontier/apprentice.h:562)). La table `sValidApprenticeMoves` mélange des attaques interdites et autorisées sans règle algorithmique unique, mais elle reproduit une donnée de filtre volontairement empirique.
