# `level_up_learnsets.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon/level_up_learnsets.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Non identifié — le fichier est resté une migration/organisation des données prét historiques; l'historique visible ne contient pas d'ajout de listes modernes propres.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier contient les listes détaillées des attaques apprises par niveau pour les espèces historiques couvertes. Chaque tableau associe un niveau à une attaque via `LEVEL_UP_MOVE(lvl, move)` puis termine par `LEVEL_UP_END`. Ces tableaux sont les objets réellement pointeurs par `gLevelUpLearnsets`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les tableaux sont inclus dans `src/pokemon.c:2656` et consommés indirectement par `gLevelUpLearnsets` déclaré dans `level_up_learnset_pointers.h`. Les routines principales lisent chaque entrée jusqu'à `LEVEL_UP_END`, notamment `GiveBoxMonInitialMoveset`, `MonTryLearningNewMove` et les fonctions de réapprentissage de `src/pokemon.c:4254-4295,7628-7706`.
- **Structures & état global :** 411 tableaux `static const u16` sont présents, chacun terminé par `LEVEL_UP_END = 0xFFFF` défini dans `include/constants/pokemon.h:166`. L'entrée est encodée sur 16 bits avec `(niveau << 9) | move`; `LEVEL_UP_MOVE` est défini dans ce fichier à la ligne 1.
- **Fonctions clés :** aucune fonction n'est définie. `LEVEL_UP_MOVE` transforme les données statiques en valeurs consultées par les fonctions Pokémon; `LEVEL_UP_END` sépare la fin des listes.
- **Interactions avec le reste du dépôt :** dépend du catalogue `include/constants/moves.h`; fournit les pointeurs réels à `level_up_learnset_pointers.h`, puis aux chemins Pokémon et apprentissage d'`src/apprentice.c`.

```mermaid
flowchart LR
  Moves[include/constants/moves.h] --> Learnsets[src/data/pokemon/level_up_learnsets.h]
  Learnsets -->|pointeurs statiques| Dispatch[src/data/pokemon/level_up_learnset_pointers.h]
  Dispatch --> Pokemon[src/pokemon.c]
  Dispatch --> Apprentice[src/apprentice.c]
```

## 4. Défauts, bugs & risques techniques
- Critique — seules 411 listes nommées existent dans ce fichier, allant de Bulbizarre à `sChimechoLevelUpLearnset` à `src/data/pokemon/level_up_learnsets.h:3-5617`. `NUM_SPECIES` vaut `SPECIES_EGG` à `include/constants/species.h:1676`, donc les 1257 espèces/formes supplémentaires doivent utiliser des données externes ou des placeholders sans liste propre.
- Critique — les tableaux modernes vérifiables n'existent pas: aucune liste `sTurtwigLevelUpLearnset`, `sPecharuntLevelUpLearnset` ou `sSprigatitoLevelUpLearnset` n'est présente; le pointeur voisin les redirige donc vers Bulbizarre à `src/data/pokemon/level_up_learnset_pointers.h:415-1669`.
- Les enregistrements utilisent des ID de moves sur 16 bits combinés au niveau; tant que les niveaux restent ≤127 et les attaques dans les masques, l'encodage reste sûr. Aucun dépassement de tableau local n'a été confirmé dans les terminaisons vérifiées.

## 5. Oublis & parties incomplètes
- Critique — couverture absente pour les espèces post-Chimecho et pour la majeure partie des formes/megáformes ajoutées par le fork.
- Aucun `TODO`/`FIXME` local n'est présent, mais l'absence de données modernes constitue une incompletude réelle, pas un commentaire laissé dans le fichier.

## 6. Code bizarre / à revoir
- Faible — les listes sont uniquement nommées et aucune vérification compile-time ne relie chaque nom de tableau à son `SPECIES_*` correspondant. Cette relation est entièrement du ressort du fichier de pointeurs adjacent.
