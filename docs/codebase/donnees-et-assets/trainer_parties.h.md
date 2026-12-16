# `trainer_parties.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/trainer_parties.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Non — fichier de données historique `pret`, conservé sans modification de fork identifiée.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier contient les 854 tableaux statiques de Pokémon des entraîneurs. Chaque tableau fournit les IV, niveaux, espèces et, selon sa variante, un objet tenu ou des attaques personnalisées. Les données sont associées aux structures `Trainer` de `src/data/trainers.h` puis instanciées dans les battles.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/data.c:325`, avec les tables d'entraîneurs incluses juste après. `gTrainers[]` référence les pointeurs via les macros `NO_ITEM_DEFAULT_MOVES`, `ITEM_DEFAULT_MOVES`, `NO_ITEM_CUSTOM_MOVES` et `ITEM_CUSTOM_MOVES` de `include/data.h:68-92`.
- **Structures & état global :** quatre variantes structurent les entrées: pas d'item/attaques par défaut, item/attaques par défaut, pas d'item/attaques custom, item/attaques custom. `union TrainerMonPtr` permet à `struct Trainer` de pointer sur la variante correspondante à `partyFlags`.
- **Fonctions clés :** les tableaux ne comportent pas de fonctions. Les entrées sont consommées lors de la création des Pokémon ennemis et du calcul des niveaux moyens; `partySize` vient de `ARRAY_COUNT(party)` et limite les boucles.
- **Interactions avec le reste du dépôt :** dépend des types déclarés dans `include/data.h:35-92`; consommé par `src/data/trainers.h`, `src/battle_main.c`, `src/battle_setup.c:749-790`, `src/battle_ai_*` et les Frontières via les structures Battle Tower/Trainer Hill.

```mermaid
flowchart LR
    A[trainer_parties.h] --> B[Tableaux sParty_*]
    C[trainers.h] --> D[gTrainers[]]
    B --> D
    D --> E[battle_setup/battle_main]
    E --> F[gEnemyParty]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après validation automatique de 854 tableaux: aucun niveau hors plage 1-100 ni partie dépassant six Pokémon.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Faible — le fichier contient uniquement des données statiques mais plus de 12 000 lignes réparties en variantes structurées sans commentaires de section. La correspondance avec `sParty_*` doit être maintenue manuellement dans `src/data/trainers.h`, bien que les pointeurs soient vérifiés à la compilation.
